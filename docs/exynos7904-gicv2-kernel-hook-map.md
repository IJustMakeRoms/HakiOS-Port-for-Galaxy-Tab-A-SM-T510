# HakiOS GICv2 kernel hook map for Exynos 7904

## Audited upstream revision

`oosexgang/hakios-xnu-kernel` at
`af2c28996adea7dabcc63fe323a8170e1e8b9dd3`.

This note records source-level integration points found in that revision. It
does not add a controller implementation or change the upstream kernel.

## Confirmed integration points

### Controller initialisation

The generic ARM64 platform patch adds the GICv3 initialisation call to the
ARM64 per-CPU initialisation path. The GICv3 source then installs the common
exception callback with:

`ml_install_interrupt_handler(NULL, 0, NULL, gic_irq_handler, NULL)`

A GICv2 backend should preserve this callback contract and replace the
controller-specific setup, not create a second exception-entry path.

### PSCI and SMP dependencies

The generic PSCI header currently exposes GICv3-named functions:
- `gic_v3_irq_signal(uint32_t phys_id)`
- `gic_v3_irq_signal_stop(uint32_t phys_id)`
- `gic_v3_irq_quiesce(void)`
- `gic_v3_irq_cpu_shutdown(void)`

The PSCI implementation uses the signal functions for inter-processor
communication and stop requests. CPU lifecycle code also needs the quiesce
and per-CPU shutdown semantics. These names and declarations are currently
GICv3-specific and must be abstracted or conditionally mapped for a GICv2
backend. Merely adding a GICv2 SPI attach function would leave SMP incomplete.

## GICv2 backend contract

A complete backend must provide equivalents for:
- Boot CPU distributor and CPU-interface initialisation.
- Per-CPU banked CPU-interface initialisation.
- Top-level IRQ dispatch and full IAR-token EOI.
- Virtual timer PPI dispatch.
- Kernel SGI used by `cpu_signal_handler()`.
- Kernel SGI used by `psci_smp_stop_here()`.
- Physical-CPU targeting through the GICv2 target-byte mechanism.
- SPI attach, mask, unmask, detach and interrupt count.
- CPU shutdown and system/loader quiesce.
- Sleep/wake priority handling, or a documented safe alternative.

GICv2 must not use GICv3 ICC system registers, redistributors, affinity
routing, or `GICD_IROUTER`. Its CPU interface is memory-mapped and its
per-CPU banked registers are accessed through the CPU-interface region.

## Integration order

1. Add a board-selected GICv2 build option, mutually exclusive with the
   GICv3 option.
2. Add the GICv2 backend to the kernel build source list and host-test list.
3. Route ARM64 CPU initialisation to the selected backend.
4. Abstract the PSCI-facing signal, stop, quiesce and CPU-shutdown calls.
5. Verify boot CPU timer delivery before enabling secondary CPUs.
6. Verify SGI delivery and PSCI startup/shutdown on all online CPUs.
7. Verify SPI dispatch, masking, EOI and detach behaviour with a modelled
   interrupt source.
8. Only then connect the three SCSC MIF interrupts.

## Stop conditions

Do not enable SCSC interrupts if any of the following remain unknown:
- The final merged board DT's GIC compatible string, register ranges and
  interrupt parent.
- The final board's GIC interrupt line count and secure/non-secure handoff.
- The physical CPU target mapping and actual MPIDR values.
- The timer PPI and PSCI conduit behaviour on this kernel build.

Do not start WLBT, write PMU control registers, or load firmware as part of
GIC bring-up. A controller error can break the system timer and SMP, so
this work must be validated independently of Wi-Fi.

## Status

The port repository contains register-calculation helpers, CPU-interface
calculation helpers, tests, and design notes. These are not a working
interrupt controller. No GICv2 MMIO driver has been built or run on the
tablet, and Wi-Fi is not yet operational.
