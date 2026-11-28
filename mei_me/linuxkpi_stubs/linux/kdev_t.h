/* SPDX-License-Identifier: GPL-2.0 */
/* FreeBSD LinuxKPI stub for <linux/kdev_t.h>: adds MINORMASK. */
#ifndef _LKPI_STUB_KDEV_T_H
#define _LKPI_STUB_KDEV_T_H

#include_next <linux/kdev_t.h>

/* kdev_t.h defines MINORBITS=20 but not MINORMASK. */
#ifndef MINORMASK
#define MINORMASK	((1U << MINORBITS) - 1)
#endif

#endif /* _LKPI_STUB_KDEV_T_H */
