/* SPDX-License-Identifier: GPL-2.0 */
/* FreeBSD LinuxKPI stub for <linux/sysfs.h>: adds sysfs_notify. */
#ifndef _LKPI_STUB_SYSFS_H
#define _LKPI_STUB_SYSFS_H

#include_next <linux/sysfs.h>

/* sysfs_notify is absent from FreeBSD LinuxKPI sysfs.h.
 * MEI uses it to tell userspace the device state changed; no-op is safe. */
#ifndef sysfs_notify
static inline int
sysfs_notify(struct kobject *kobj, const char *dir, const char *attr)
{ return 0; }
#define sysfs_notify sysfs_notify
#endif

#endif /* _LKPI_STUB_SYSFS_H */
