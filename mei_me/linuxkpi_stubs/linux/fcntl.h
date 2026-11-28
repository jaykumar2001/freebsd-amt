/* SPDX-License-Identifier: GPL-2.0 */
/* FreeBSD LinuxKPI stub for <linux/fcntl.h>. */
#ifndef _LKPI_STUB_FCNTL_H
#define _LKPI_STUB_FCNTL_H

#include <sys/fcntl.h>  /* FreeBSD O_* definitions */

/* Linux aliases — FreeBSD values match on amd64 */
#ifndef O_RDONLY
#define O_RDONLY	0
#endif
#ifndef O_WRONLY
#define O_WRONLY	1
#endif
#ifndef O_RDWR
#define O_RDWR		2
#endif
#ifndef O_NONBLOCK
#define O_NONBLOCK	FNONBLOCK
#endif

#endif /* _LKPI_STUB_FCNTL_H */
