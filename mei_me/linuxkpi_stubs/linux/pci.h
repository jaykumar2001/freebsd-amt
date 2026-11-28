/* SPDX-License-Identifier: GPL-2.0 */
/* FreeBSD LinuxKPI stub for <linux/pci.h>:
 * Pull in the real system header then add macros absent in FreeBSD 15.1. */
#ifndef _LKPI_STUB_PCI_H
#define _LKPI_STUB_PCI_H

#include_next <linux/pci.h>

/* Linux 5.5+ helper: builds a pci_device_id initialiser from symbolic IDs.
 * PCI_DEVICE_ID_INTEL_MEI_* are defined in hw-me-regs.h. */
#ifndef PCI_DEVICE_DATA
#define PCI_DEVICE_DATA(vend, dev, data)			\
	.vendor = PCI_VENDOR_ID_##vend,				\
	.device = PCI_DEVICE_ID_##vend##_##dev,			\
	.subvendor = PCI_ANY_ID,				\
	.subdevice = PCI_ANY_ID,				\
	.driver_data = (kernel_ulong_t)(data)
#endif

/* PCI BIOS error → errno mapping.  Absent from FreeBSD LinuxKPI. */
#ifndef pcibios_err_to_errno
#include <linux/errno.h>
static inline int pcibios_err_to_errno(int err)
{
	if (err == 0)
		return 0;
	return -EIO;
}
#endif

/* Query whether MSI/MSI-X is active on a PCI device. */
#ifndef pci_dev_msi_enabled
static inline bool pci_dev_msi_enabled(struct pci_dev *pdev)
{
	return pdev->msi_enabled || pdev->msix_enabled;
}
#endif

/* pci_bus_read_config_dword is absent from FreeBSD LinuxKPI.
 * MEI uses it to read HFSTS registers from a neighbouring PCH function.
 * Phase-1 stub: return 0xFFFFFFFF (device absent / error). */
#ifndef pci_bus_read_config_dword
static inline int
pci_bus_read_config_dword(struct pci_bus *bus, unsigned int devfn,
    int pos, u32 *val)
{
	*val = 0xFFFFFFFF;
	return -EIO;
}
#endif

#endif /* _LKPI_STUB_PCI_H */
