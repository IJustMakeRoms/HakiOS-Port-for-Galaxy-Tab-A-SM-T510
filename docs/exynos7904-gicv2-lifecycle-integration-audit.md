# Exynos 7904 GICv2: HakiOS lifecycle integration audit

Status: source-mapped porting requirements; not an implemented kernel backend.

Audited upstream HakiOS source at `oosexgang/hakios-xnu-kernel`, commit
`af2c28996adea7dabcc63fe323a8170e1e8b9dd3`. This document records the
call sites that a future Exynos 7904 GICv2 backend must replace or abstract.
It does not modify the upstream kernel and does not claim that interrupts or
Wi-Fi work on the SM-T510.

## Confirmed HakiOS integration points

### 1. Per-CPU interrupt-controller initialisation

The upstream patch `kernel/patches/0002-platform-arm64.patch` adds the generic
interrupt-controller branch in `pexpert/arm/pe_fiq.c`. Its
`pe_init_fiq()` calls `gic_v3_irq_cpu_init()` when
`GENERIC_GIC_V3_IRQ` is selected.

For the tablet, the board build must select a GICv2 backend instead. The
per-CPU initialisation hook must initialise the banked GICv2 CPU-interface
state for the current CPU and install the HakiOS interrupt callback exactly
once in the appropriate boot path. It must not execute GICv3 ICC system
register accesses or expect a GICv3 redistributor.

### 2. Interrupt callback contract

The current GICv3 backend installs its callback with:

```c
ml_install_interrupt_handler(NULL, 0, NULL, gic_irq_handler, NULL);
```

The callback signature is:

```c
static void gic_irq_handler(
    __unused void *target,
    __unused void *refCon,
    __unused void *nub,
    __unused int source);
```

The GICv2 backend must preserve this HakiOS callback contract. Its handler
must read GICC_IAR, distinguish spurious IDs 1020–1023, dispatch the timer,
CPU signals and registered SPIs, and write the original acknowledge token to
GICC_EOIR exactly once for every non-spurious acknowledgement. The full
acknowledge token must be retained, not reconstructed from the INTID.

### 3. CPU-to-CPU signals

The GICv3 backend exports `gic_v3_irq_signal()` and
`gic_v3_irq_signal_stop()`. They are declared in
`arch/arm64/kernel/psci_smp.h` and called by the SMP implementation and
`drivers/iokit/GenericARMPE.cpp`.

The Exynos GICv2 implementation needs equivalent GICD_SGIR-based operations
using the tablet's validated CPU target map. It must preserve the meanings of
SGI 0 (CPU signal) and SGI 1 (stop), and must not reuse GICv3 MPIDR affinity
routing or ICC_SGI1R_EL1 encodings.

### 4. CPU shutdown and whole-system quiesce

`arch/arm64/kernel/psci_smp.c` calls
`gic_v3_irq_quiesce()` when the system is ending, then calls
`gic_v3_irq_cpu_shutdown()` before PSCI CPU_OFF.

The GICv2 port needs equivalent operations:
- whole-system quiesce masks the SPIs owned by this kernel before handing
  control back to the loader;
- per-CPU shutdown completes any outstanding acknowledgement and disables
  that CPU's banked private interrupt and CPU-interface state;
- a CPU brought back by firmware is initialised again before it receives
  interrupts.

The loader-return path in `arch/arm64/kernel/loader_return.c` also declares
the GICv3 quiesce and CPU-shutdown functions under
`GENERIC_GIC_V3_IRQ`. The eventual GICv2 build selection must update this
conditional and the matching calls, not merely add a new C file.

### 5. Sleep and wake lifecycle

`arch/arm64/kernel/psci_smp.c` declares and uses
`gic_v3_irq_sleep_enter()` and `gic_v3_irq_sleep_exit()` for the boot
CPU's sleep/wake path. The current design leaves device interrupts pending
while the boot CPU waits and permits its virtual timer to wake it.

A GICv2 backend must provide equivalent sleep/wake semantics using the
GICv2 CPU interface and distributor. It must restore CPU-interface state
after wake and must not accidentally lose pending device interrupts. The
tablet's final merged device tree and actual wake wiring must be validated
before enabling this path.

## GICv2-specific implementation constraints

- Use the SM-T510's GICv2-compatible controller and its validated distributor
  and CPU-interface resources. Do not use GICR redistributors,
  ICC_*_EL1 registers, affinity routing, or GICD_IROUTER.
- Use GICC_IAR/GICC_EOIR for acknowledge and completion. Preserve the complete
  IAR token for EOIR.
- Use GICD_SGIR and a verified target-list mapping for SGIs.
- Treat private interrupt registers as banked per CPU.
- Bound distributor RWP waits; the current GICv3 code's unbounded wait is not
  an acceptable template for a new bring-up path.
- Preserve the SPI registry's attach/mask/unmask/detach lifetime guarantees.
  Handlers execute in interrupt context; detach must prevent new dispatches
  and wait for in-flight handlers before slot reuse.
- Keep hardware writes disabled until the controller resources, security
  group, interrupt parent, CPU target map, and firmware handoff state have
  been verified on the actual tablet.

## Wi-Fi dependency chain

The Samsung SCSC WLAN driver requests the MBOX, ALIVE and WDOG platform
interrupts. Those interrupts cannot be attached safely until the GICv2
backend and the final merged device tree are validated. The source DTS
interrupt tuples are only candidates until the actual SM-T510 DTB/DTBO
combination is confirmed.

The next implementation gate is therefore the real GICv2 kernel backend
and its host-tested MMIO model, followed by safe read-only device validation.
Only after that can the SCSC MIF interrupt path be connected. This document
contains no hardware driver and does not make Wi-Fi functional.
