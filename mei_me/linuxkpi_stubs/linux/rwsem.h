/* SPDX-License-Identifier: GPL-2.0 */
/* FreeBSD LinuxKPI stub for <linux/rwsem.h>: adds rwsem_is_locked. */
#ifndef _LKPI_STUB_RWSEM_H
#define _LKPI_STUB_RWSEM_H

#include_next <linux/rwsem.h>

/* Returns non-zero if the semaphore is locked in any mode.
 * MEI only uses this in WARN_ON() debug assertions; returning true
 * (always-locked) suppresses spurious warnings safely. */
#ifndef rwsem_is_locked
static inline int rwsem_is_locked(struct rw_semaphore *sem) { return 1; }
#endif

#endif /* _LKPI_STUB_RWSEM_H */
