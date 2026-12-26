# Exynos 7904 GICv2 CPU-interface transaction layer

This change adds a mockable transaction layer for the memory-mapped GICv2
CPU interface. It is deliberately not a hardware driver.

## Register contract

The GICv2 CPU-interface offsets used here are:

| Register | Offset |
| --- | ---: |
| GICC_CTLR | 0x000 |
| GICC_PMR | 0x004 |
| GICC_BPR | 0x008 |
| GICC_IAR | 0x00c |
| GICC_EOIR | 0x010 |

The helper validates that the supplied region covers the EOIR register and
that both read and write callbacks exist. The region base and mapping are
owned by a future platform layer and must come from the final merged device
tree, not from a guessed physical address.

## Transaction rules

- Acknowledge reads IAR once and stores the complete 13-bit acknowledge token.
- A second acknowledge is rejected while a valid acknowledge is outstanding.
- INTIDs 1020 through 1023 are treated as special/spurious and do not create
  an outstanding transaction.
- Completion writes the preserved token to EOIR exactly once, then clears the
  outstanding state.
- A missing callback, undersized region, null argument, or invalid state is
  rejected before register access.

The host test uses fake callbacks and verifies read/write counts, SGI source
CPU token preservation, spurious handling, and pre-access validation.

## Explicit limitations

This does not map MMIO, install an exception handler, configure GICC_CTLR or
GICC_PMR, initialise the Distributor, establish interrupt grouping/security
state, provide memory barriers, or attach any device IRQ. It has not been
compiled or run in this repository's target build environment. The mock test
is source-only until a host test runner is added.

Before hardware use, the port still needs the final merged DTB/DTBO GIC node,
validated GICC base/size and access attributes, CPU-interface initialisation,
exception-entry integration, architecture-required ordering/barriers, and
an audited interrupt-group/EOImode policy.

Reference: Arm GIC Architecture Specification, IHI 0048B, CPU interface
register descriptions and interrupt acknowledgement rules:
https://documentation-service.arm.com/static/5f8ff196f86e16515cdbf969
