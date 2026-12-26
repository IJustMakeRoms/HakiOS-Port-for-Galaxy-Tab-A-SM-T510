# Exynos 7904 GICv2 to HakiOS IRQ-hook design

Date: 2026-12-26

## Purpose

This note records the newly verified HakiOS interrupt-hook boundary needed before the SM-T510 SCSC WLAN MIF interrupts can be attached. It is a source audit and integration design, not a GICv2 implementation.

HakiOS source revision inspected: `oosexgang/hakios-xnu-kernel`, commit `af2c28996adea7dabcc63fe323a8170e1e8b9dd3`.

## Verified HakiOS interrupt entry contract

The existing generic ARM64 GICv3 backend is `arch/arm64/kernel/gic_v3_irq.c`.

Its interrupt callback has the machine interrupt-handler signature:

```c
static void gic_irq_handler(
    __unused void *target,
    __unused void *refCon,
    __unused void *nub,
    __unused int source);
```

The backend installs that callback using:

```c
ml_install_interrupt_handler(NULL, 0, NULL, gic_irq_handler, NULL);
```

This establishes that a GICv2 backend can use the same kernel interrupt registration boundary. It does not require inventing a second exception entry path for the tablet.

The GICv3 source comment states that per-CPU setup is performed by `gic_v3_irq_cpu_init()` from `PE_init_cpu()`. The CPU-init routine configures the local interrupt interface, enables Group 1 delivery, and installs the machine interrupt callback. A GICv2 port must preserve this per-CPU lifecycle, but replace all GICv3-only operations with GICv2 CPU-interface and banked-register operations.

## Verified handler semantics to preserve

The existing GICv3 dispatcher:

- Reads the interrupt acknowledge register until it receives a spurious INTID (1020–1023).
- Retains the full acknowledge token for the matching end-of-interrupt write.
- Handles SGI 0 as the CPU signal and SGI 1 as the stop signal.
- Handles PPI 27 as the virtual timer.
- Dispatches registered SPIs in interrupt context.
- Masks and counts unhandled interrupts to prevent repeated interrupt storms.
- Completes each acknowledged non-spurious interrupt exactly once.

For GICv2, the corresponding CPU interface is memory-mapped: read GICC_IAR and write the original acknowledge token to GICC_EOIR. Do not copy GICv3 ICC system-register accesses, redistributor accesses, affinity routing, or GICD_IROUTER writes into the GICv2 backend.

The already-tested pure helpers in this repository cover IAR token decoding, spurious classification, dispatch classification, register offsets, SPI setup planning, and SPI registry slot selection. They do not yet implement the kernel callback or MMIO operations.

## Required GICv2 backend stages

1. Discover and validate distributor and CPU-interface mappings from the final SM-T510 device tree. Do not hard-code physical addresses from an unmerged source DTS.
2. Implement distributor initialization and per-CPU GICC initialization using the actual GICv2 security/group configuration inherited from firmware.
3. Install the shared machine callback through `ml_install_interrupt_handler(NULL, 0, NULL, gicv2_irq_handler, NULL)` only after the controller mappings and CPU interface are valid.
4. Implement the dispatcher with GICC_IAR/GICC_EOIR token preservation, SGI 0/1 handling, PPI 27 timer handling, SPI registry dispatch, and bounded handling of unknown interrupts.
5. Implement SPI attach/mask/unmask/detach with safe shared-register locking and bounded distributor RWP waits where applicable.
6. Connect per-CPU start, stop, sleep, wake, and kernel quiesce paths to the GICv2 backend. Do not leave acknowledged interrupts active across CPU shutdown or return to the boot loader.
7. Add host tests for the backend's state machine and failure paths, then build the HakiOS kernel before enabling hardware writes.

## SCSC WLAN dependency

The SM-T510 SCSC MIF node exposes MBOX, ALIVE, and WDOG interrupt resources. The source DTS suggests candidate GIC INTIDs 89, 53, and 318 only if its parent uses the expected three-cell ARM GIC binding. The final merged DTB/DTBO and effective trigger/polarity still need verification.

These interrupts must not be registered until the GICv2 backend is initialized and the final interrupt specifiers are confirmed. The mailbox's internal INTGR/INTCR/INTMR bits are a separate notification layer and are not GIC interrupt IDs.

## Explicit non-goals

This document does not add a GICv2 kernel backend, change upstream HakiOS, start WLBT, write PMU/mailbox registers, load firmware, or provide Wi-Fi connectivity. It defines the next integration boundary from the inspected source.

## Current status

- [x] Confirmed HakiOS uses `ml_install_interrupt_handler()` as the generic ARM64 IRQ callback hook.
- [x] Confirmed the existing GICv3 backend installs its callback during per-CPU controller initialization.
- [x] Recorded GICv3 dispatch semantics that the GICv2 backend must preserve.
- [x] Linked the GICv2 backend requirement to the SCSC MIF interrupt dependency.
- [ ] Implement and compile the GICv2 kernel backend in the upstream HakiOS source tree.
- [ ] Verify final SM-T510 merged DT interrupt specifiers.
- [ ] Attach and validate SCSC MBOX/ALIVE/WDOG interrupts.
- [ ] Boot the SCSC firmware and validate WLAN scan, association, and data traffic on hardware.
