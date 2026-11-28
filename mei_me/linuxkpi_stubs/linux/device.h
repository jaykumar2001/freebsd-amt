/* SPDX-License-Identifier: GPL-2.0 */
/* FreeBSD LinuxKPI stub for <linux/device.h>: adds missing APIs.
 * class_find_device_by_devt is not needed after char.c sysfs-notify removal. */
#ifndef _LKPI_STUB_DEVICE_H
#define _LKPI_STUB_DEVICE_H

#include_next <linux/device.h>

#endif /* _LKPI_STUB_DEVICE_H */
