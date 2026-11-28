/* SPDX-License-Identifier: GPL-2.0 */
/* FreeBSD LinuxKPI stub for <linux/interrupt.h>: adds IRQF_ONESHOT. */
#ifndef _LKPI_STUB_INTERRUPT_H
#define _LKPI_STUB_INTERRUPT_H

#include_next <linux/interrupt.h>

/* FreeBSD LinuxKPI only defines IRQF_SHARED; add the missing flag. */
#ifndef IRQF_ONESHOT
#define IRQF_ONESHOT	0x0020
#endif

#endif /* _LKPI_STUB_INTERRUPT_H */
