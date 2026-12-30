/* Spawn-rate watch: a shell or its programs may enter a loop in which they
 * start new processes of one kind again and again (a session froze with about
 * eleven iexplore.exe a second). Each tick of the session's loop this looks
 * at /proc for the session's Wine processes, groups them by name, and when a
 * name gained more instances in the last seconds than any natural use does,
 * the young ones die. The session config's "spawn_rate" sets the instances
 * (default 12), "spawn_window" the seconds (default 3) and "spawn_watch"
 * false turns the watch off.
 *
 * License LGPL-2.1-or-later, as the rest of the session's files.
 */
#include <ctype.h>
#include <dirent.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <glib.h>

#include "spawn-watch.h"

typedef struct { pid_t pid; double birth; } Member;

typedef struct {
    GArray *members;   /* Member, oldest first */
    time_t last_kill;  /* a second's grace after a kill, so that the young
                          ones' deaths are not counted as new births */
    time_t last_say;
} Watched;

static GHashTable *watched;  /* comm -> Watched */
static double rate = 12;     /* spawn_rate: instances within the window */
static double window = 3;    /* spawn_window: seconds */
static gboolean on = TRUE;

static Watched *watched_get(const char *name)
{
    Watched *w = g_hash_table_lookup(watched, name);
    if (!w) {
        w = g_malloc(sizeof(*w));
        w->members = g_array_new(FALSE, FALSE, sizeof(Member));
        w->last_kill = 0;
        w->last_say = 0;
        /* the table owns its key: name is a /proc read's stack buffer */
        char *key = g_strdup(name);
        g_hash_table_insert(watched, key, w);
    }
    return w;
}

static void watched_free(gpointer data)
{
    Watched *w = data;
    g_array_free(w->members, TRUE);
    g_free(w);
}

void spawn_watch_configure(double rate_new, double window_new, gboolean enabled)
{
    if (!watched)
        watched = g_hash_table_new_full(g_str_hash, g_str_equal, NULL, watched_free);
    if (rate_new > 0) rate = rate_new;
    if (window_new > 0) window = window_new;
    on = enabled;
}

/* The session's Wine processes' names end in ".exe"; nothing else does. */
static gboolean wine_name(const char *name)
{
    size_t n = strlen(name);
    return n > 4 && !strcasecmp(name + n - 4, ".exe");
}

/* The process's monotonic birth time, /proc/PID/stat's starttime (field 22)
 * against /proc/uptime. -1 when it is gone or cannot be read. */
static double birth_time(pid_t pid)
{
    char path[64], line[2048];
    snprintf(path, sizeof(path), "/proc/%d/stat", (int)pid);
    FILE *f = fopen(path, "r");
    if (!f || !fgets(line, sizeof(line), f)) { if (f) fclose(f); return -1; }
    fclose(f);
    char *p = strrchr(line, ')');
    if (!p) return -1;
    unsigned long long starttime = 0;
    /* fields after comm: the state (3) is a letter, starttime is 22 */
    p++;
    while (*p == ' ') p++;
    p++;                                  /* the state's letter */
    for (int field = 4; field <= 22 && p && *p; field++) {
        while (*p == ' ') p++;
        char *end;
        unsigned long long value = strtoull(p, &end, 10);
        if (end == p) return -1;
        if (field == 22) starttime = value;
        p = end;
    }
    long ticks = sysconf(_SC_CLK_TCK);
    if (ticks <= 0) ticks = 100;
    double uptime = 0;
    FILE *u = fopen("/proc/uptime", "r");
    if (u) { if (fscanf(u, "%lf", &uptime) != 1) uptime = 0; fclose(u); }
    return uptime - (double)starttime / ticks;
}

static gboolean member_known(Watched *w, pid_t pid)
{
    for (size_t i = 0; i < w->members->len; i++)
        if (g_array_index(w->members, Member, i).pid == pid) return TRUE;
    return FALSE;
}

/* Kill all the window's members but the oldest RATE of them. Returns how many
 * died; the array keeps the survivors. */
static int cull(Watched *w, const char *name)
{
    size_t n = w->members->len;
    if (n <= (size_t)rate) return 0;
    /* A burst is never natural: all of the kind die, not only the young ones,
     * and the loop that started them has to begin anew (which the cooldown
     * below throttles). */
    int killed = 0;
    for (size_t i = 0; i < n; i++) {
        pid_t pid = g_array_index(w->members, Member, i).pid;
        if (pid > 1 && kill(pid, SIGKILL) == 0) killed++;
    }
    g_array_remove_range(w->members, 0, n);
    w->last_kill = time(NULL);
    time_t now = time(NULL);
    if (now - w->last_say >= 5) {
        w->last_say = now;
        printf("spawn-watch: %s grew by more than %.0f in %.0f s: all %d killed\n",
               name, rate, window, killed);
        fflush(stdout);
    }
    return killed;
}

/* One tick of the session's loop: look at /proc for Wine processes of kinds
 * not seen before, and keep each kind's count within the window's rate.
 * Returns how many processes this tick killed. */
int spawn_watch_tick(void)
{
    if (!on || !watched) return 0;
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    double now = (double)ts.tv_sec + (double)ts.tv_nsec / 1e9;

    /* A grace after a kill: the dying ones and the loop's next tries are not
     * counted, or the watch would kill its own effect again and again. */
    time_t wall = time(NULL);

    DIR *d = opendir("/proc");
    if (!d) return 0;
    struct dirent *entry;
    int killed = 0;
    while ((entry = readdir(d))) {
        if (!isdigit((unsigned char)entry->d_name[0])) continue;
        pid_t pid = (pid_t)atoi(entry->d_name);
        char path[64];
        snprintf(path, sizeof(path), "/proc/%d/comm", (int)pid);
        FILE *f = fopen(path, "r");
        if (!f) continue;
        char comm[64] = "";
        size_t got = fread(comm, 1, sizeof(comm) - 1, f);
        fclose(f);
        if (!got) continue;
        comm[got] = 0;
        for (char *c = comm; *c; c++) if (*c == '\n') *c = 0;
        if (!wine_name(comm)) continue;

        Watched *w = watched_get(comm);
        if (member_known(w, pid)) continue;         /* already counted */

        double birth = birth_time(pid);
        if (birth < 0) continue;
        /* Births from before the window are the running ones, not new: keep
         * only each name's newest WINDOW-count of births as the comparison. */
        while (w->members->len && g_array_index(w->members, Member, 0).birth > window + 1) {
            /* aged out; keep it as a survivor by forgetting it */
            g_array_remove_index(w->members, 0);
        }
        Member m = { pid, birth };
        g_array_append_val(w->members, m);
    }
    closedir(d);

    /* One cull per tick and watched kind: the kinds that bursted lose their
     * young instances all at once, a cooldown keeps the watch from killing
     * again while the loop's next tries die on their own. */
    GHashTableIter iter;
    gpointer key, value;
    g_hash_table_iter_init(&iter, watched);
    while (g_hash_table_iter_next(&iter, &key, &value)) {
        Watched *w = value;
        /* drop the ones older than the window: they are normal residents */
        while (w->members->len && g_array_index(w->members, Member, 0).birth > window + 1)
            g_array_remove_index(w->members, 0);
        if (wall - w->last_kill >= 5)
            killed += cull(w, (const char *)key);
    }
    return killed;
}
