/* SPDX-License-Identifier: GPL-2.0 */
/*
 * mei-trace.h — no-op stub for FreeBSD (no tracefs/ftrace).
 * Uses variadic macros so arg-count changes in upstream don't break the build.
 */
#ifndef _MEI_TRACE_H_
#define _MEI_TRACE_H_

#define trace_mei_pci_cfg_read(...)	do {} while (0)
#define trace_mei_reg_read(...)		do {} while (0)
#define trace_mei_reg_write(...)	do {} while (0)
#define trace_mei_hbm_cmd(...)		do {} while (0)
#define trace_mei_hbm_hdr(...)		do {} while (0)

#endif /* _MEI_TRACE_H_ */
