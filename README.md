# freebsd-amt

Intel AMT support for FreeBSD / OPNsense — kernel modules and local management tooling.

Tested on **OPNsense 26.7 / FreeBSD 15**, Intel Core i5-8500 (Cannon Lake / Coffee Lake, 300 Series chipset), AMT 12.0.6.

---

## Contents

### `mei_me/` — MEI/HECI kernel module

FreeBSD port of the Linux `drivers/misc/mei/` driver. Exposes `/dev/mei0` for PTHI (Platform Trust Host Interface) communication with the AMT firmware over the HECI bus — no network required.

- `src/` — C source (ported from Linux 6.x, adapted for FreeBSD LinuxKPI)
- `linuxkpi_stubs/linux/` — stub headers for Linux symbols not covered by FreeBSD's LinuxKPI

**Key FreeBSD-specific fixes:**

- `uio_offset = -1` quirk in `char.c`: FreeBSD initialises `uio_offset` to `-1` for character device reads (Linux uses `0`). Without the fix, `if (*offset >= buf_idx)` treats `-1` as `UINT64_MAX` and silently returns 0 bytes on every PTHI read.
- `static const struct class` → `static struct class` — FreeBSD's `class_register` writes `bsdclass` and requires a mutable struct.
- `kobject_set_name` before `cdev_add` — FreeBSD's `cdev_add` uses `kobject_name()` as the `/dev/` node name.
- `mei_cl_bus` stubs — the Linux MEI sub-driver bus has no FreeBSD equivalent; stub implementations allow the core driver to build and run.

#### Build

Requires a FreeBSD 15 kernel source tree at `/usr/src`.

```sh
cd mei_me/src
make
# produces mei_me.ko
```

---

### `uart_amtsol/` — KT UART (AMT SOL) kernel module

A minimal PCI ID shim that claims the Intel AMT KT Redirection UART device (`0x8086:0xa363`, `0x8086:0xa3bd`) for the existing FreeBSD `uart(4)` ns8250 driver, exposing it as `/dev/cuau2`.

#### Build

```sh
cd uart_amtsol/src
make
# produces uart_amtsol.ko
```

---

### `meshcmd/` — meshcmd build for FreeBSD

[meshcmd](https://github.com/Ylianst/MeshCentral) is MeshCentral's command-line AMT management tool. It communicates with AMT locally via `/dev/mei0` (no network required) and also runs MicroLMS — a local proxy that exposes AMT's WSMAN interface over HECI, plus a MeshCommander web UI on port 16994.

#### `patches/`

Modified source files applied on top of the upstream MeshAgent tree:

| File | Change |
|---|---|
| `meshcmd.js` | Guard against double-start of `startMeshCommanderLms()` — LME fires two error events; the second call overwrote the server reference before the socket was tracked, leaving port 16994 unbound. Fix: `if (amtLms.meshCommander) { return; }` at function entry. |
| `amt-wsman-duk.js` | Five bare references to `globalDebugFlags` (undefined global) replaced with `typeof globalDebugFlags !== 'undefined' && globalDebugFlags` guards to prevent ReferenceError during MicroLMS startup. |

#### `scripts/make_meshcmd.py`

Assembles the meshcmd binary from a pre-built `meshagent_freebsd_x86-64` base binary and the patched `meshcmd.js`:

```sh
python3 scripts/make_meshcmd.py \
    --binary meshagent_freebsd_x86-64 \
    --script meshcmd/patches/meshcmd.js \
    --output meshcmd_freebsd_x86-64
# produces meshcmd_freebsd_x86-64
```

The binary format is: `meshagent` + `meshcmd.js` bytes + 4-byte big-endian JS length + 16-byte GUID `B996015880544A19B7F7E9BE44914C18`.

---

## Deployment (OPNsense)

```sh
TARGET=<opnsense-ip>

scp mei_me/src/mei_me.ko uart_amtsol/src/uart_amtsol.ko root@$TARGET:/boot/kernel/
scp meshcmd/meshcmd_freebsd_x86-64 root@$TARGET:/usr/local/bin/meshcmd

ssh root@$TARGET '
  chmod 555 /boot/kernel/mei_me.ko /boot/kernel/uart_amtsol.ko
  chown root:wheel /boot/kernel/mei_me.ko /boot/kernel/uart_amtsol.ko
  chmod 755 /usr/local/bin/meshcmd
  grep -q mei_me_load      /boot/loader.conf.local || echo mei_me_load=\"YES\"      >> /boot/loader.conf.local
  grep -q uart_amtsol_load /boot/loader.conf.local || echo uart_amtsol_load=\"YES\" >> /boot/loader.conf.local
  grep -q procfs /etc/fstab || printf "proc\t/proc\tprocfs\trw\t0\t0\n" >> /etc/fstab
'

ssh root@$TARGET 'reboot'
```

After reboot:
```sh
ssh root@$TARGET 'meshcmd amtversions && meshcmd amtinfo'
```

---

## Supported hardware

| Chipset | MEI Device ID | KT UART Device ID | Status |
|---|---|---|---|
| Cannon Lake / Coffee Lake (300 Series) | `0x8086:0xa360` | `0x8086:0xa363` | ✅ Confirmed — AMT 12.0.6 |
| Comet Lake (400 Series) | — | `0x8086:0xa3bd` | PCI ID added, untested |

---

## Known issues

- **`kldunload mei_me.ko` causes kernel panic** — do not unload on a running system; reboot to swap a new version. Root cause: Phase-1 `mei_cl_bus` stubs lack proper teardown.
- **`meshcmd` requires procfs** — reads `/proc/curproc/file` to locate its own binary. Mount procfs or add it to `/etc/fstab`.
