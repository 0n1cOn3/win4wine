/* The session's spawn-rate watch: see spawn-watch.c.
 * License LGPL-2.1-or-later. */
#ifndef SPAWN_WATCH_H
#define SPAWN_WATCH_H

#include <glib.h>

void spawn_watch_configure(double rate, double window, gboolean enabled);
int spawn_watch_tick(void);

#endif
