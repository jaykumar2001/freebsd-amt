/* SPDX-License-Identifier: GPL-2.0 */
/* FreeBSD LinuxKPI stub for <linux/init.h>.
 * FreeBSD does not ship this file; module_init/module_exit are in module.h. */
#ifndef _LKPI_STUB_INIT_H
#define _LKPI_STUB_INIT_H

/* Section markers — no-ops on FreeBSD (linker script doesn't use them). */
#ifndef __init
#define __init
#endif
#ifndef __exit
#define __exit
#endif
#ifndef __initdata
#define __initdata
#endif
#ifndef __exitdata
#define __exitdata
#endif

#include <linux/module.h>

#endif /* _LKPI_STUB_INIT_H */
