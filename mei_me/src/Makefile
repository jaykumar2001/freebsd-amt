# FreeBSD kmod Makefile for intel mei_me (LinuxKPI port)
# Build on a FreeBSD 15 host that has /usr/src and linuxkpi headers.
# Usage: make  (from this directory, as root or with SYSDIR set)

KMOD=	mei_me

SRCS=	\
	pci-me.c	\
	hw-me.c		\
	hbm.c		\
	client.c	\
	char.c		\
	init.c		\
	interrupt.c	\
	dma-ring.c	\
	mei_freebsd.c	\
	opt_ddb.h	\
	vnode_if.h	\
	device_if.h	\
	bus_if.h	\
	pci_if.h

# Point to our LinuxKPI stubs BEFORE the system linuxkpi headers so our
# stub headers shadow missing ones.
CFLAGS+=	-I${.CURDIR}/../linuxkpi_stubs

# System LinuxKPI headers
CFLAGS+=	-I${SYSDIR}/compat/linuxkpi/common/include

# Disable runtime PM (pm_runtime.h is stubbed to no-ops)
CFLAGS+=	-UCONFIG_PM -UCONFIG_PM_SLEEP

# Linux build-system identifier used in driver_name strings
CFLAGS+=	-DKBUILD_MODNAME='"mei_me"'

# Suppress Linux-isms that clang on FreeBSD may warn about
CFLAGS+=	-Wno-gnu-variable-sized-type-not-at-end
CFLAGS+=	-Wno-address-of-packed-member
CFLAGS+=	-Wno-unused-function
CFLAGS+=	-Wno-error=gnu-pointer-arith
CFLAGS+=	-Wno-error=cast-qual
CFLAGS+=	-Wno-error=unused-but-set-variable
CFLAGS+=	-Wno-error=unused-variable
CFLAGS+=	-Wno-error=incompatible-pointer-types-discards-qualifiers

# mei-trace.h uses a trace stub — no tracefs on FreeBSD
CFLAGS+=	-DCONFIG_TRACING=0

.include <bsd.kmod.mk>
