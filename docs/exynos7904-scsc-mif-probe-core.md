# Exynos 7904 SCSC MIF read-only probe core

This is the first executable HakiOS-side SCSC platform code, not merely a
register-value calculator. It defines a mockable, read-only probe contract.

## What it does

- Validates separately supplied R4 and M4 mailbox ranges.
- Validates the reserved WLBT shared-memory range and PMU range.
- Requires three distinct, nonzero interrupt identifiers.
- Reads only `MIF_INIT` and `IS_VERSION` from each mailbox window through
  caller-supplied read callbacks.
- Leaves the result unchanged if any read fails.

## What it deliberately does not do

It does not discover resources from the live Device Tree, map physical
addresses, attach GIC interrupts, write PMU/mailbox registers, configure
TZASC, power on WLBT, allocate shared memory, or load/start firmware.
The interrupt identifiers in the host test are examples of translated
values, not validated runtime IRQs for the tablet.

## Integration requirements

The HakiOS board layer must supply resources from the final merged SM-T510
DTB/DTBO and reserve the exact WLBT memory before invoking this helper.
The platform adapter must map the two mailbox banks separately and provide
bounded, read-only `rd()` callbacks that reject offsets outside each mapping.
Only after the passive probe is validated on hardware should a separately
reviewed MIF lifecycle implementation add interrupt and power operations.

The helper does not prove that the radio is present, powered, or operational.
No firmware is bundled. No Wi-Fi functionality is claimed.
