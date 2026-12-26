# Exynos 7904 GICv2 SMP and shutdown hook audit

## Source basis

Audited HakiOS kernel commit
`af2c28996adea7dabcc63fe323a8170e1e8b9dd3`, specifically:

- `arch/arm64/kernel/gic_v3_irq.c`
- `arch/arm64/kernel/psci_smp.c`
- `arch/arm64/kernel/loader_return.c`
- `kernel/patches/0002-platform-arm64.patch`

This is an integration audit only. No upstream HakiOS source or platform hook
has been modified by this document.

## Why a GICv2 backend cannot be an isolated driver file

The existing GICv3 backend is directly called by the generic ARM64 platform
initialisation path, PSCI CPU power-management code and return-to-loader path.
A new backend must replace those call sites under a board-selected controller
configuration. Leaving the GICv3 calls enabled would execute GICv3 system
register instructions on this GICv2 target.

## Required hook substitutions

| Existing GICv3 hook | Required GICv2 backend responsibility |
| --- | --- |
| `gic_v3_irq_cpu_init()` | Initialise Distributor once, banked private interrupts and memory-mapped CPU interface on each CPU; install IRQ handler |
| `gic_v3_irq_quiesce()` | Mask owned shared interrupts and complete any outstanding acknowledge token before returning control to loader |
| `gic_v3_irq_cpu_shutdown()` | Disable this CPU's private interrupts and CPU-interface group delivery; leave no pending active state that blocks restart |
| `gic_v3_irq_sleep_enter()` | Adjust timer priority/mask using GICC registers and required barriers |
| `gic_v3_irq_sleep_exit()` | Restore CPU-interface priority mask and timer priority |
| `gic_v3_irq_signal(phys_id)` | Send SGI using GICD_SGIR target-list/filter encoding |
| `gic_v3_irq_signal_stop(phys_id)` | Send the stop SGI using GICD_SGIR |
| SPI attach/mask/unmask/detach/count | Preserve the HakiOS handler lifecycle while using GICv2 Distributor registers and ITARGETSR routing |

The exact functions present in each source call site must be confirmed during
the kernel patch integration; this table describes responsibilities, not a
ready-to-apply patch.

## Important PSCI dependency

`psci_smp.c` invokes GIC quiesce and per-CPU shutdown as part of CPU-off.
Its stop-other-CPUs path depends on the GIC stop SGI being delivered to every
target CPU. A GICv2 port therefore needs correct MPIDR-to-GIC-target-bit
mapping, SGI delivery, interrupt handling and CPU-off cleanup before SMP can
be enabled.

The tablet's eight-core count alone does not establish its GICv2 target-list
mapping. That mapping must be read from the final platform data and validated
against the active CPU topology.

## Return-to-loader dependency

`loader_return.c` calls the GIC quiesce and CPU shutdown hooks before
transferring control back to the loader. The replacement must preserve this
ordering and must not leave a shared interrupt enabled or an active CPU
acknowledgement behind.

## Build-selection requirement

The upstream platform patch currently selects the generic GICv3 backend via
`GENERIC_GIC_V3_IRQ` and uses that macro to guard GIC-specific hooks. The
SM-T510 platform configuration must select a distinct GICv2 backend and
provide matching declarations/call-site guards. Do not define both backends
for this board.

The final implementation should keep GICv3 available to boards that require
it, rather than globally replacing upstream GICv3 support.

## Blocking prerequisites

Before implementing or enabling hardware writes:

1. Obtain and inspect the exact HakiOS kernel tree used by the port build.
2. Verify the final merged SM-T510 DTB/DTBO GIC node, GICD/GICC ranges and
   interrupt-parent cells.
3. Confirm GICv2 Distributor version/capabilities and CPU target masks.
4. Confirm exception-level access to the memory-mapped CPU interface.
5. Define bounded wait/error behaviour for Distributor RWP and CPU-interface
   initialisation, with no unbounded boot-time loops.
6. Add host tests for SGI target mapping, per-CPU state transitions, active
   acknowledge cleanup and shutdown ordering.
7. Build and statically analyse the selected backend before any device test.

## Current state

The port repository has pure GICv2 register/token helpers, a mockable CPU
interface transaction layer and source-level integration maps. It still has
no integrated GICv2 backend, no verified final DT resource mapping and no
tested interrupt delivery. Wi-Fi remains nonfunctional until the interrupt
backend and SCSC platform integration are completed and tested.
