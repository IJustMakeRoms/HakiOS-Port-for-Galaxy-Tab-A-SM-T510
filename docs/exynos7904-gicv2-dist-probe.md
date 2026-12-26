# GICv2 distributor read-only identification helper

This milestone adds a host-testable read-only probe for the GICv2 distributor's
`GICD_TYPER` register.

## What it does

`drivers/scsc/exynos7904_gicv2_dist_probe.h` accepts a validated memory-region
length and a read-only 32-bit callback. It reads offset `0x004` exactly once
and decodes:

- `ITLinesNumber` into the maximum INTID and SPI count;
- `CPUNumber` into the number of CPU interfaces;
- the raw `GICD_TYPER` value for diagnostics.

The interface deliberately has no write callback. This helper cannot enable,
disable, route, acknowledge, or otherwise alter an interrupt.

The calculation treats `ITLinesNumber == 0` as 32 IDs (SGIs and PPIs only),
therefore zero SPIs. For a field value N, the total ID capacity is
`32 * (N + 1)`, and the maximum INTID is one less than that capacity.
This matches the GIC architecture's GICD_TYPER definition. See
[Arm's GICD_TYPER register description](https://support.arm.com/documentation/111107/2026-06/External-Registers/GICD-TYPER--Interrupt-Controller-Type-Register?lang=en).

## Tests

`tests/exynos7904_gicv2_dist_probe_test.c` verifies zero-SPI, ordinary and
maximum field values, CPU-interface counts, exact read offset, one-read
behaviour, and invalid region/callback/output cases. It is included in
`make test` and the existing host-test CI workflow.

## Limitations

This is not the GICv2 kernel backend and does not inspect the tablet's live
hardware. The distributor physical address, mapped region, security state,
effective DTB/DTBO, CPU target mapping and implemented interrupt availability
remain unverified on-device. A GICD_TYPER maximum does not guarantee that every
SPI ID in that range is implemented. Wi-Fi is not functional as a result of
this helper.
