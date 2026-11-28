/* SPDX-License-Identifier: GPL-2.0 */
/*
 * FreeBSD LinuxKPI stub for <linux/pm_runtime.h>.
 * All runtime-PM calls are no-ops; compile MEI with CONFIG_PM undefined.
 */
#ifndef _LKPI_STUB_PM_RUNTIME_H
#define _LKPI_STUB_PM_RUNTIME_H

#include <linux/device.h>

static inline void pm_runtime_set_autosuspend_delay(struct device *dev, int ms) {}
static inline void pm_runtime_use_autosuspend(struct device *dev) {}
static inline void pm_runtime_dont_use_autosuspend(struct device *dev) {}
static inline int  pm_runtime_set_active(struct device *dev) { return 0; }
static inline void pm_runtime_set_suspended(struct device *dev) {}
static inline void pm_runtime_allow(struct device *dev) {}
static inline void pm_runtime_forbid(struct device *dev) {}
static inline void pm_runtime_enable(struct device *dev) {}
static inline void pm_runtime_disable(struct device *dev) {}
static inline int  pm_runtime_get_sync(struct device *dev) { return 0; }
static inline int  pm_runtime_get(struct device *dev) { return 0; }
static inline int  pm_runtime_get_noresume(struct device *dev) { return 0; }
static inline int  pm_runtime_put(struct device *dev) { return 0; }
static inline int  pm_runtime_put_sync(struct device *dev) { return 0; }
static inline int  pm_runtime_put_autosuspend(struct device *dev) { return 0; }
static inline int  pm_runtime_put_noidle(struct device *dev) { return 0; }
static inline void pm_runtime_mark_last_busy(struct device *dev) {}
static inline int  pm_runtime_autosuspend(struct device *dev) { return 0; }
static inline int  pm_runtime_resume(struct device *dev) { return 0; }
static inline int  pm_runtime_suspend(struct device *dev) { return 0; }
static inline bool pm_runtime_active(struct device *dev) { return true; }
static inline bool pm_runtime_suspended(struct device *dev) { return false; }
static inline bool pm_runtime_enabled(struct device *dev) { return false; }
static inline int  pm_runtime_idle(struct device *dev) { return 0; }
static inline void pm_runtime_no_callbacks(struct device *dev) {}

/* Atomic get-and-resume (Linux 5.9+) */
static inline int  pm_runtime_resume_and_get(struct device *dev) { return 0; }

/* pm_request_* variants (asynchronous scheduling) */
static inline int  pm_request_resume(struct device *dev) { return 0; }
static inline int  pm_request_autosuspend(struct device *dev) { return 0; }
static inline int  pm_request_idle(struct device *dev) { return 0; }

#endif /* _LKPI_STUB_PM_RUNTIME_H */
