# Exynos 7904 GICv2: HakiOS MMIO backend integration contract

Status: source-verified integration contract for a future kernel implementation.
No GIC registers are mapped or written by this port-repository document.

Audited upstream HakiOS at
`oosexgang/hakios-xnu-kernel`, commit
`af2c28996adea7dabcc63fe323a8170e1e8b9dd3`.

## Confirmed HakiOS MMIO interfaces

HakiOS already has the primitives a board driver is expected to use:

- `drivers/board/kernel.h` declares
  `ml_io_map(vm_offset_t phys_addr, vm_size_t size)` and
  `ml_io_unmap(vm_offset_t addr, vm_size_t size)`.
- `drivers/board/mmio.h` provides 32-bit `rd(address)` and
  `wr(address, value)` operations over the mapped address.
- `HAKIOS_MMIO_SYNC` adds `dsb sy` after writes when device ordering
  requires it.
- `HAKIOS_MMIO_TEST` redirects accesses to
  `hakios_test_rd()` and `hakios_test_wr()`, allowing the same driver
  source to run against a host-side register model.
- `Documentation/writing-a-driver.md` requires a boot-argument gate,
  a board-feature check, register addresses from board data, a read-only
  level 1, checks before writes, logging, non-blocking startup, cleanup,
  a host model and build integration.

This means the GICv2 implementation should use HakiOS's existing MMIO
abstraction rather than inventing a separate volatile-pointer layer.

## Required GICv2 backend shape

The future backend should be split into:

1. A small architecture interrupt-controller implementation that owns
   distributor and per-CPU CPU-interface state, and exports the interrupt
   operations needed by HakiOS' ARM64 exception path.
2. A board-data description for the distributor and CPU-interface physical
   resources, sizes, interrupt-controller compatibility, and CPU target
   mapping. No physical address should be embedded in the driver.
3. A testable register model behind `HAKIOS_MMIO_TEST`, including
   distributor write-one-to-set/clear behaviour, banked CPU-interface
   state, pending interrupts, spurious acknowledgements and bounded
   RWP transitions.
4. Build/configuration changes selecting GICv2 for the SM-T510 without
   compiling or calling the GICv3 system-register implementation on this
   board.
5. A read-only boot-argument level that maps and reads only the validated
   controller identification registers. It must not enable interrupts or
   alter controller state.

## Register and lifecycle requirements

- Distributor accesses must use GICv2 GICD registers; CPU-interface accesses
  must use GICC registers.
- Read GICD_TYPER only after the board-provided distributor range has been
  mapped and checked to cover the register.
- Treat the reported maximum INTID as a capacity bound, not proof that every
  interrupt is wired or usable.
- Use bounded waits for GICD_CTLR.RWP and other hardware transitions.
- Configure private interrupt state on each CPU, because those registers are
  banked.
- Keep the original GICC_IAR acknowledgement token through dispatch and
  write that token to GICC_EOIR exactly once for each non-spurious interrupt.
- Use GICD_SGIR for CPU signals only after the CPU target-list mapping is
  established from trusted platform data.
- Preserve HakiOS' existing interrupt callback contract, timer delivery,
  CPU signal/stop semantics, SPI handler lifetime rules, sleep/wake and
  quiesce behaviour.
- Unmap any controller resources on failed initialisation and on the
  appropriate shutdown path.

## What this unblocks, and what it does not

The MMIO mapping and test seam are confirmed in HakiOS source. This removes
uncertainty about how a board-level GICv2 driver can access and model
registers.

It does not provide the GICv2 backend itself. The exact SM-T510 runtime
distributor/CPU-interface resources, security state, CPU target map, final
merged DTB/DTBO and exception-entry integration still need validation.
No SCSC mailbox interrupt can safely be attached until those pieces exist.
Wi-Fi remains non-functional.
