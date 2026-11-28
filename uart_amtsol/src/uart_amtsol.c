/*
 * uart_amtsol.c — loadable PCI ID shim for Intel AMT KT Redirection UART
 *
 * Adds PCI IDs missing from older OPNsense/FreeBSD kernels so the existing
 * uart(4) ns8250 driver claims the Intel 300/400 Series KT UART (SOL) without
 * requiring a patched kernel binary.  Survives kernel updates; becomes a no-op
 * if the IDs are later added to the in-kernel uart_bus_pci.c table.
 *
 * PCI device 0:22.3 — vendor 0x8086:
 *   0xa363  300/C240 Series Chipset KT Redirection (Cannon Lake / Coffee Lake)
 *   0xa3bd  400/C400 Series Chipset KT Redirection (Comet Lake)
 */

#include <sys/param.h>
#include <sys/systm.h>
#include <sys/bus.h>
#include <sys/conf.h>
#include <sys/kernel.h>
#include <sys/module.h>
#include <machine/bus.h>
#include <sys/rman.h>
#include <machine/resource.h>

#include <dev/pci/pcivar.h>
#include <dev/pci/pcireg.h>

#include <dev/uart/uart.h>
#include <dev/uart/uart_bus.h>
#include <dev/uart/uart_cpu.h>

static int
uart_amtsol_probe(device_t dev)
{
	struct uart_softc *sc;
	const char *desc;
	int result;

	if (pci_get_vendor(dev) != 0x8086)
		return (ENXIO);

	switch (pci_get_device(dev)) {
	case 0xa363:
		desc = "Intel 300/C240 Series Chipset KT Redirection (AMT SOL)";
		break;
	case 0xa3bd:
		desc = "Intel 400/C400 Series Chipset KT Redirection (AMT SOL)";
		break;
	default:
		return (ENXIO);
	}

	sc = device_get_softc(dev);
	sc->sc_class = &uart_ns8250_class;

	/*
	 * regshft=0, regiowidth=0, rclk=0 (default), rid=PCIR_BAR(0)=0x10,
	 * chan=0, quirks=0 — matches what uart_bus_pci.c uses for these IDs.
	 * No MSI: these devices use legacy INTx only.
	 */
	result = uart_bus_probe(dev, 0, 0, 0, PCIR_BAR(0), 0, 0);
	if (result > 0)
		return (result);

	device_set_desc(dev, desc);
	return (result);
}

static int
uart_amtsol_attach(device_t dev)
{
	return (uart_bus_attach(dev));
}

static int
uart_amtsol_detach(device_t dev)
{
	return (uart_bus_detach(dev));
}

static device_method_t uart_amtsol_methods[] = {
	DEVMETHOD(device_probe,  uart_amtsol_probe),
	DEVMETHOD(device_attach, uart_amtsol_attach),
	DEVMETHOD(device_detach, uart_amtsol_detach),
	DEVMETHOD(device_resume, uart_bus_resume),
	DEVMETHOD_END
};

static driver_t uart_amtsol_driver = {
	uart_driver_name,		/* "uart" — creates uartX devices */
	uart_amtsol_methods,
	sizeof(struct uart_softc),
};

DRIVER_MODULE(uart_amtsol, pci, uart_amtsol_driver, NULL, NULL);
MODULE_DEPEND(uart_amtsol, pci, 1, 1, 1);
MODULE_VERSION(uart_amtsol, 1);
