# Exynos 7904 GICv2 integration map for HakiOS

## Scope

This is a source-level integration audit against HakiOS kernel commit
`af2c28996adea7dabcc63fe323a8170e1e8b9dd3`. It does not add a live
interrupt controller driver and does not enable hardware access.

The SM-T510 device-tree source identifies a GICv2-compatible interrupt
controller (`arm,cortex-a15-gic` / `arm,cortex-a9-gic`). HakiOS's inspected
generic ARM64 interrupt implementation is GICv3-only. These interfaces are
not interchangeable.

## What the HakiOS GICv3 implementation currently owns

The upstream `arch/arm64/kernel/gic_v3_irq.c` does considerably more than
acknowledge and complete interrupts:

1. Maps the Distributor and per-CPU Redistributor frames from a HakiOS-specific
   `/arm-io/gic` device-tree node containing four 64-bit offset/size values.
2. Enables the GICv3 system-register CPU interface with `ICC_SRE_EL1`.
3. Finds each CPU's Redistributor using MPIDR affinity and GICR_TYPER.
4. Configures the virtual timer PPI and SGIs 0 and 1 per CPU.
5. Configures Distributor affinity routing and Group 1 delivery.
6. Enables the CPU interface with priority mask, binary point and group enable.
7. Installs `gic_irq_handler` through
   `ml_install_interrupt_handler(NULL, 0, NULL, gic_irq_handler, NULL)`.
8. Handles the virtual timer, CPU signal, CPU stop, registered SPIs and
   unhandled interrupts, preserving the acknowledge token until EOIR.
9. Implements SPI attach/mask/unmask/detach/count, including handler lifetime
   synchronisation.
10. Implements per-CPU shutdown, sleep entry/exit, quiesce and SGI signalling
    used by SMP and power-management paths.

A GICv2 port must replace or abstract all applicable responsibilities. Merely
changing the IAR/EOIR register access is insufficient.

## GICv2 replacement architecture

A GICv2 implementation needs a memory-mapped Distributor and CPU interface.
The CPU interface is not a GICv3 Redistributor and does not use the
`ICC_*_EL1` system registers.

| GICv3 responsibility | GICv2 direction |
| --- | --- |
| Distributor mapping | Map GICD from validated final DT resources |
| Redistributor discovery | No GICR; initialise banked CPU-interface and private interrupt state per CPU |
| `ICC_IAR1_EL1` | Read `GICC_IAR` once and preserve the complete acknowledge token |
| `ICC_EOIR1_EL1` | Write the preserved token to `GICC_EOIR` for valid acknowledgements |
| `ICC_SGI1R_EL1` | Program `GICD_SGIR` with validated target-list/filter semantics |
| GICR private interrupt registers | Use banked GICD SGI/PPI registers from the current CPU |
| `GICD_IROUTER` | Use GICv2 SPI target registers, after validating target CPU mask |
| Affinity routing | No GICv3 affinity-routing mode; use GICv2 routing model |
| Per-CPU setup/shutdown | Explicit GICC and banked private-interrupt setup/teardown |
| SPI registration | Retain HakiOS handler lifecycle while replacing GICv3 register programming |

## Important device-tree gate

Do not derive physical addresses from the source DTS excerpt or reuse the
GICv3 `/arm-io/gic` parser. The Samsung kernel uses a base DTB plus board
DTBO. The final merged tree must be inspected to establish:

- the active GIC node and its compatible string;
- its interrupt-controller cell format and parent relationships;
- Distributor and CPU-interface register ranges and sizes;
- interrupt parent and SPI numbering;
- CPU topology and GICv2 target CPU bit assignments.

Until those are verified, no MMIO base is approved for a HakiOS driver.

## Required HakiOS integration work

1. Introduce a controller-neutral interface for interrupt acknowledge,
   completion, mask/unmask, private interrupt setup and SGI send.
2. Keep the existing GICv3 backend unchanged for platforms that use it.
3. Add a separate GICv2 backend selected by validated board capability.
4. Adapt the generic IRQ exception path and install the correct handler.
5. Port timer PPI 27 and SGIs 0/1, including SMP signal/stop paths.
6. Port SPI registration, routing, masking, detach synchronisation and counts.
7. Port CPU init/shutdown and sleep/quiesce behaviour.
8. Add the HakiOS board feature/configuration, build integration and host
   model tests following the upstream driver process.
9. Build, run static analysis and host tests; then begin on-device with a
   read-only probe before enabling controller writes.

## Current port status

The port repository contains pure GICv2 register-calculation helpers,
acknowledge-token helpers, interrupt classification helpers and a mockable
CPU-interface transaction layer. These are building blocks only. No actual
GICv2 MMIO mapping, interrupt exception hook, timer delivery, SPI attachment
or SMP signalling has been implemented or tested.

## Upstream source reference

HakiOS source inspected: `arch/arm64/kernel/gic_v3_irq.c` at commit
`af2c28996adea7dabcc63fe323a8170e1e8b9dd3`.
