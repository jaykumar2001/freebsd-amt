/* SPDX-License-Identifier: GPL-2.0 */
/* FreeBSD LinuxKPI stub for <linux/poll.h>: adds poll_requested_events. */
#ifndef _LKPI_STUB_POLL_H
#define _LKPI_STUB_POLL_H

#include_next <linux/poll.h>

/* Returns the events mask requested by poll() caller.
 * FreeBSD LinuxKPI doesn't expose this; return all events so drivers don't skip checks. */
#ifndef poll_requested_events
static inline __poll_t poll_requested_events(const poll_table *p)
{ return (__poll_t)~0; }
#define poll_requested_events poll_requested_events
#endif

#endif /* _LKPI_STUB_POLL_H */
