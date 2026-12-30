/* screen-feed: the session's screen, continuously, for Wine's captures.
 *
 * Wine programs capture the screen (Snipping Tool, Print Screen, BitBlt of a
 * screen device context) through the X11 root of Xwayland, which holds only
 * Wine's own windows: the Linux applications' pixels live in the
 * compositor's other surfaces and never appear in such a capture. This
 * daemon connects to the compositor instead, copies the composed screen
 * (wlr-screencopy, as session/screenshot.c does for Print Screen) into a
 * shared file in XDG_RUNTIME_DIR, and keeps it current. Wine reads that file
 * for its screen captures (the Wine patch winex11-external-screen-feed).
 *
 * The file starts with a 32-byte header: "W4WF", width, height, stride
 * (uint32 each) and a sequence counter (uint32; odd while the frame is
 * inconsistent, even when it can be read), then the frame as rows of RGB.
 *
 * License LGPL-2.1-or-later, as the rest of the session's files.
 */
#define _GNU_SOURCE
#include <sys/file.h>
#include <ctype.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <linux/memfd.h>
#include <wayland-client.h>
#include "wlr-screencopy-unstable-v1-client-protocol.h"

struct output
{
    struct wl_output *output;
    char name[64];
    int done;
    uint32_t format, width, height, stride, flags;
    void *data;
    struct wl_buffer *buffer;
    struct output *next;
};

static struct wl_shm *shm;
static struct zwlr_screencopy_manager_v1 *screencopy;
static struct output *outputs;
static volatile sig_atomic_t stopping;

static void on_signal(int signo) { stopping = 1; }

static void output_geometry(void *data, struct wl_output *o, int32_t x, int32_t y, int32_t pw, int32_t ph,
                            int32_t subpixel, const char *make, const char *model, int32_t transform) {}
static void output_mode(void *data, struct wl_output *o, uint32_t flags, int32_t w, int32_t h, int32_t refresh) {}
static void output_done(void *data, struct wl_output *o) {}
static void output_scale(void *data, struct wl_output *o, int32_t factor) {}
static void output_name(void *data, struct wl_output *o, const char *name)
{
    struct output *out = data;
    snprintf(out->name, sizeof(out->name), "%s", name);
}
static void output_description(void *data, struct wl_output *o, const char *description) {}
static const struct wl_output_listener output_listener =
{
    output_geometry, output_mode, output_done, output_scale, output_name, output_description,
};

static void global(void *data, struct wl_registry *registry, uint32_t name, const char *interface, uint32_t version)
{
    if (!strcmp(interface, wl_shm_interface.name))
        shm = wl_registry_bind(registry, name, &wl_shm_interface, 1);
    else if (!strcmp(interface, zwlr_screencopy_manager_v1_interface.name))
        screencopy = wl_registry_bind(registry, name, &zwlr_screencopy_manager_v1_interface, version < 3 ? version : 3);
    else if (!strcmp(interface, wl_output_interface.name))
    {
        struct output *out = calloc(1, sizeof(*out));
        if (!out) return;
        out->output = wl_registry_bind(registry, name, &wl_output_interface, version < 4 ? version : 4);
        wl_output_add_listener(out->output, &output_listener, out);
        out->next = outputs;
        outputs = out;
    }
}
static void global_remove(void *data, struct wl_registry *registry, uint32_t name) {}
static const struct wl_registry_listener registry_listener = {global, global_remove};

static void frame_buffer(void *data, struct zwlr_screencopy_frame_v1 *frame, uint32_t format, uint32_t width,
                         uint32_t height, uint32_t stride)
{
    struct output *out = data;
    out->format = format;
    out->width = width;
    out->height = height;
    out->stride = stride;
}
static void frame_flags(void *data, struct zwlr_screencopy_frame_v1 *frame, uint32_t flags)
{
    ((struct output *)data)->flags = flags;
}
static void frame_ready(void *data, struct zwlr_screencopy_frame_v1 *frame, uint32_t hi, uint32_t lo, uint32_t ns)
{
    ((struct output *)data)->done = 1;
}
static void frame_failed(void *data, struct zwlr_screencopy_frame_v1 *frame)
{
    ((struct output *)data)->done = -1;
}
static void frame_damage(void *data, struct zwlr_screencopy_frame_v1 *frame, uint32_t x, uint32_t y, uint32_t w, uint32_t h) {}
static void frame_dmabuf(void *data, struct zwlr_screencopy_frame_v1 *frame, uint32_t format, uint32_t w, uint32_t h) {}

static void frame_buffer_done(void *data, struct zwlr_screencopy_frame_v1 *frame)
{
    struct output *out = data;
    size_t size = (size_t)out->stride * out->height;
    int fd = syscall(SYS_memfd_create, "screen-feed", MFD_CLOEXEC);
    if (!out->width || fd < 0 || ftruncate(fd, size) < 0)
    {
        if (fd >= 0) close(fd);
        out->done = -1;
        return;
    }
    out->data = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (out->data == MAP_FAILED)
    {
        out->data = NULL;
        close(fd);
        out->done = -1;
        return;
    }
    struct wl_shm_pool *pool = wl_shm_create_pool(shm, fd, size);
    out->buffer = wl_shm_pool_create_buffer(pool, 0, out->width, out->height, out->stride, out->format);
    wl_shm_pool_destroy(pool);
    close(fd);
    zwlr_screencopy_frame_v1_copy(frame, out->buffer);
}
static const struct zwlr_screencopy_frame_v1_listener frame_listener =
{
    frame_buffer, frame_flags, frame_ready, frame_failed, frame_damage, frame_dmabuf, frame_buffer_done,
};

#define FEED_MAGIC 0x57345746u /* "W4WF" */
struct feed_header
{
    unsigned int magic, width, height, stride;
    unsigned int seq; /* odd while the frame is being written */
};

static unsigned char *shm_frame;
static size_t shm_size, shm_capacity;
static struct feed_header *shm_header;

static int feed_open(size_t size)
{
    const char *runtime = getenv("XDG_RUNTIME_DIR");
    if (!runtime) return -1;
    char path[256];
    snprintf(path, sizeof(path), "%s/win4wine-screen-feed", runtime);
    int fd = open(path, O_RDWR | O_CREAT, 0600);
    if (fd < 0) return -1;
    /* never shrink: readers keep their mapping across resizes */
    struct stat st = {0};
    if (fstat(fd, &st) == 0 && (size_t)st.st_size > shm_capacity)
        shm_capacity = (size_t)st.st_size;
    size_t needed = sizeof(struct feed_header) + size;
    size_t total = needed > shm_capacity ? needed : shm_capacity;
    if (ftruncate(fd, (off_t)total) < 0) { close(fd); return -1; }
    void *map = mmap(NULL, total, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    close(fd);
    if (map == MAP_FAILED) return -1;
    struct feed_header *h = map;
    h->magic = FEED_MAGIC;
    h->seq &= ~1u; /* a dead writer's odd counter must not become our even */
    /* release the superseded mapping */
    if (shm_frame) munmap(shm_header, shm_capacity);
    shm_capacity = total;
    shm_frame = (unsigned char *)map + sizeof(struct feed_header);
    shm_header = h;
    shm_size = size;
    return 0;
}

static unsigned char *capture_screen(unsigned *out_width, unsigned *out_height)
{
    struct wl_display *wl = wl_display_connect(NULL);
    unsigned char *rgb = NULL;
    unsigned width = 0, height = 0;
    int placed = 0;
    if (!wl) return NULL;
    struct wl_registry *registry = wl_display_get_registry(wl);
    wl_registry_add_listener(registry, &registry_listener, NULL);
    wl_display_roundtrip(wl);
    wl_display_roundtrip(wl);
    if (!shm || !screencopy || !outputs) { wl_display_disconnect(wl); return NULL; }
    for (struct output *out = outputs; out; out = out->next)
    {
        out->done = 0;
        struct zwlr_screencopy_frame_v1 *frame = zwlr_screencopy_manager_v1_capture_output(screencopy, 0, out->output);
        zwlr_screencopy_frame_v1_add_listener(frame, &frame_listener, out);
        if (zwlr_screencopy_manager_v1_get_version(screencopy) < 3)
        {
            wl_display_roundtrip(wl);
            frame_buffer_done(out, frame);
        }
        while (!out->done && wl_display_dispatch(wl) >= 0) ;
        if (out->done == 1)
        {
            width += out->width;
            if (out->height > height) height = out->height;
            placed++;
        }
    }
    if (placed)
    {
        rgb = calloc((size_t)width * height, 3);
        if (rgb)
        {
            unsigned ox = 0;
            for (struct output *out = outputs; out; out = out->next)
            {
                if (out->done != 1) continue;
                for (uint32_t row = 0; row < out->height; row++)
                {
                    const unsigned char *in = (unsigned char *)out->data +
                        (size_t)(out->flags & ZWLR_SCREENCOPY_FRAME_V1_FLAGS_Y_INVERT ? out->height - 1 - row : row) * out->stride;
                    unsigned y = row < height ? row : height - 1;
                    for (uint32_t col = 0; col < out->width; col++)
                    {
                        unsigned x = ox + col < width ? ox + col : width - 1;
                        unsigned char *o = rgb + ((size_t)y * width + x) * 3;
                        const unsigned char *p = in + col * 4;
                        int bgr;
                        if (out->format == WL_SHM_FORMAT_XRGB8888 || out->format == WL_SHM_FORMAT_ARGB8888) bgr = 1;
                        else if (out->format == WL_SHM_FORMAT_XBGR8888 || out->format == WL_SHM_FORMAT_ABGR8888) bgr = 0;
                        else continue; /* a format this copy loop cannot decode */
                        o[0] = bgr ? p[2] : p[0];
                        o[1] = p[1];
                        o[2] = bgr ? p[0] : p[2];
                    }
                }
                ox += out->width;
            }
            *out_width = width;
            *out_height = height;
        }
    }
    for (struct output *out = outputs; out; out = out->next)
        if (out->data) { munmap(out->data, (size_t)out->stride * out->height); out->data = NULL; }
    /* the list is per connection: drop it, or cycles would pile up outputs */
    for (struct output *out = outputs; out;) {
        struct output *next = out->next;
        wl_output_destroy(out->output);
        free(out);
        out = next;
    }
    outputs = NULL;
    wl_display_disconnect(wl);
    return placed ? rgb : NULL;
}

int main(void)
{
    signal(SIGTERM, on_signal);
    signal(SIGINT, on_signal);
    signal(SIGPIPE, SIG_IGN);
    /* one writer per user: a second instance would corrupt the seqlock */
    char lock_path[256];
    snprintf(lock_path, sizeof(lock_path), "%s/win4wine-screen-feed.lock", getenv("XDG_RUNTIME_DIR") ? getenv("XDG_RUNTIME_DIR") : "/tmp");
    int lock_fd = open(lock_path, O_RDWR | O_CREAT, 0600);
    if (lock_fd < 0 || flock(lock_fd, LOCK_EX | LOCK_NB) < 0)
    {
        fprintf(stderr, "screen-feed: another instance holds the lock\n");
        return 1;
    }

    unsigned frame_width = 0, frame_height = 0;
    while (!stopping)
    {
        unsigned width = 0, height = 0;
        unsigned char *rgb = capture_screen(&width, &height);
        if (rgb && width && height)
        {
            size_t size = (size_t)width * height * 3;
            if (!shm_frame || shm_size != size)
            {
                if (feed_open(size) != 0) { free(rgb); sleep(1); continue; }
            }
            unsigned int seq = shm_header->seq + 1; /* odd: writing */
            shm_header->seq = seq;
            __sync_synchronize();
            shm_header->width = width;
            shm_header->height = height;
            shm_header->stride = width * 3;
            memcpy(shm_frame, rgb, size);
            __sync_synchronize();
            shm_header->seq = seq + 1; /* even: stable */
        }
        free(rgb);
        /* The frame file is only read on captures; a few a second are plenty. */
        for (int i = 0; i < 5 && !stopping; i++) usleep(100 * 1000);
    }
    return 0;
}
