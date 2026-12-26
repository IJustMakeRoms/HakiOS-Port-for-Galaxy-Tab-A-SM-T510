# Exynos 7904 GICv2 register helper port

This is a host-testable, calculation-only first step toward the SM-T510 interrupt
controller port. It is deliberately **not** a GICv2 interrupt-controller driver.

## Why this is needed

The SM-T510 device-tree source identifies an ARM GICv2-compatible interrupt
controller. The inspected HakiOS generic ARM64 interrupt implementation is
GICv3-specific: it uses the GICv3 system-register CPU interface
(`ICC_IAR1_EL1`, `ICC_EOIR1_EL1`, `ICC_SRE_EL1`), redistributor frames,
and `GICD_IROUTER`. Those mechanisms cannot be used as the GICv2 CPU interface.

## Added helper

`drivers/scsc/exynos7904_gicv2_regs.h` provides pure helpers for:
- Validating a Shared Peripheral Interrupt (SPI) against the implemented range.
- Computing banked enable/disable register offsets and bit masks.
- Computing priority and target byte positions.
- Computing the configuration register and edge-trigger bit position.
- Naming the GICv2 CPU-interface register offsets for later integration.

`tests/exynos7904_gicv2_regs_test.c` checks boundary conditions, offsets,
bit positions and null output pointers. The helpers perform no MMIO and cannot
enable, disable, acknowledge or otherwise change a real interrupt.

## Still required before Wi-Fi can use interrupts

1. Confirm the final merged SM-T510 DTB/DTBO GIC node, register ranges,
   interrupt-parent relationship, and implemented interrupt count.
2. Add a real GICv2 distributor and per-CPU interface implementation.
3. Integrate its acknowledge/dispatch/EOI path with HakiOS's ARM64 exception
   entry and generic interrupt dispatcher.
4. Preserve the kernel's timer, inter-processor signals, CPU start/stop and
   sleep/wake behaviour. GICv2 SGI delivery and CPU-interface handling differ
   from GICv3.
5. Add board-data keys, boot-argument gating, level-1 read-only probing,
   cleanup, build integration and hardware-model tests following
   `Documentation/writing-a-driver.md`.
6. Only then attach the SCSC MIF mailbox, ALIVE and watchdog interrupts.
   The candidate INTIDs previously derived from source DTS are not confirmed
   until the final interrupt-parent and merged device tree are verified.

No hardware registers are accessed by this commit. No Wi-Fi firmware is started.
