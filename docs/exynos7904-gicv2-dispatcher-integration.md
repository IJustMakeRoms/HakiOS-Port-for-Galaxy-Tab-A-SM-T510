# Exynos 7904 GICv2 to HakiOS interrupt-dispatcher integration

## Source audit

The inspected HakiOS upstream source is
`oosexgang/hakios-xnu-kernel` at
`af2c28996adea7dabcc63fe323a8170e1e8b9dd3`.

Its generic GICv3 implementation installs its top-level interrupt callback with
`ml_install_interrupt_handler(NULL, 0, NULL, gic_irq_handler, NULL)`.
That callback reads `ICC_IAR1_EL1`, dispatches the virtual timer PPI, two
kernel SGIs, and attached SPIs, then writes the same acknowledge value to
`ICC_EOIR1_EL1`. Per-CPU setup uses GICv3 redistributors and ICC system
registers. Those are not GICv2 interfaces.

## Safe integration design

The SM-T510 port must retain the kernel's generic exception/interrupt entry
and replace only the controller-specific implementation behind the same
interrupt-handler installation point, subject to confirming the actual source
tree's build configuration and initialization ordering.

A GICv2 implementation needs to:
1. Map and validate the distributor and CPU-interface regions from the final
   merged device tree, not from guessed fixed addresses.
2. Initialise distributor Group 1 and SPIs without disturbing firmware-owned
   or secure Group 0 state.
3. Initialise the banked CPU interface on each online CPU.
4. Read `GICC_IAR`, classify spurious IDs 1020-1023, and preserve the full
   acknowledge token for `GICC_EOIR`.
5. Dispatch the virtual timer PPI, HakiOS inter-processor SGIs, and registered
   device SPIs through the same kernel services used by the GICv3 path.
6. Configure SPI target CPUs through `GICD_ITARGETSR`; GICv2 has no
   `GICD_IROUTER` or redistributor frames.
7. Reinitialise banked CPU-interface state across CPU online/offline and
   sleep/wake transitions.
8. Install the top-level callback using the kernel's existing
   `ml_install_interrupt_handler` mechanism only after controller state is
   valid.

## Important distinction

The previously added register and CPU-interface headers only calculate
register offsets, masks, acknowledge fields and SGI values. They do not
implement MMIO, exception entry, interrupt registration, CPU lifecycle, or
the kernel dispatcher. The helper tests are not hardware tests.

## SCSC Wi-Fi dependency

The SCSC MIF requires three platform interrupts (mailbox, alive and watchdog).
Do not attach them until the GICv2 dispatcher is integrated, the final
SM-T510 DTB/DTBO interrupt-parent and resource ranges are verified, and the
controller has passed timer and SMP regression tests. A broken GIC port can
prevent the entire kernel from booting.

## Remaining evidence required

- Exact HakiOS source-tree paths and build hooks for the interrupt callback.
- Final merged DTB/DTBO GIC node, parent, register lengths and interrupt
  specifiers for this regional board.
- GICD_TYPER-reported implemented interrupt count on the actual device.
- CPU topology and firmware handoff state.
- Successful build, static analysis, host-model tests, and staged device tests.

No hardware registers are accessed by this document or by the calculation
helpers. No Wi-Fi firmware is started by this milestone.
