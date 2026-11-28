/*
 * mei_freebsd.c — FreeBSD-specific glue for the LinuxKPI MEI port.
 *
 * This file provides:
 *   - MODULE_DEPEND declarations so the kmod links against linuxkpi
 *   - Phase-1 stubs for mei_cl_bus functions (sub-driver bus not yet ported)
 *   - mei-trace no-op shim
 */

#include <sys/param.h>
#include <sys/module.h>
#include <sys/kernel.h>
#include <sys/systm.h>

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/workqueue.h>

#include "mei_dev.h"
#include "client.h"

/*
 * Phase-1 mei_cl_bus stubs.
 * These satisfy the symbols called from hbm.c, client.c, char.c and init.c
 * without pulling in the full Linux bus subsystem port.
 */

bool mei_cl_bus_notify_event(struct mei_cl *cl)
{
	return false;
}

bool mei_cl_bus_rx_event(struct mei_cl *cl)
{
	return false;
}

int mei_cl_bus_init(void)
{
	return 0;
}

void mei_cl_bus_exit(void)
{
}

void mei_cl_bus_remove_devices(struct mei_device *dev)
{
}

void mei_cl_bus_rescan_work(struct work_struct *work)
{
}

bool mei_cldev_enabled(const struct mei_cl_device *cldev)
{
	return false;
}

/*
 * Run mei_init before SI_SUB_DRIVERS so alloc_chrdev_region has allocated
 * the char-dev major before the PCI probe calls mei_register.
 */
extern int  mei_init(void);
extern void mei_exit(void);

static void
mei_freebsd_init(void *arg __unused)
{
	int ret = mei_init();
	if (ret)
		printf("mei: mei_init failed: %d\n", ret);
}

static void
mei_freebsd_exit(void *arg __unused)
{
	mei_exit();
}

SYSINIT(mei_freebsd_init,   SI_SUB_DRIVERS - 1, SI_ORDER_ANY,
    mei_freebsd_init, NULL);
SYSUNINIT(mei_freebsd_exit, SI_SUB_DRIVERS - 1, SI_ORDER_ANY,
    mei_freebsd_exit, NULL);

MODULE_DEPEND(mei_me, linuxkpi, 1, 1, 1);
