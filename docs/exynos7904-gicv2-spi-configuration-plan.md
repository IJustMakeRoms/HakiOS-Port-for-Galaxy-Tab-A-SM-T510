# Exynos 7904 GICv2 SPI configuration plan

This change adds a pure helper that calculates the register values needed to
configure one shared peripheral interrupt (SPI). It does not access hardware.

## Planned sequence

For a validated SPI ID, implemented-interrupt limit and CPU target mask, the
helper produces:

1. GICD_ICENABLER offset and bit to mask the SPI before reconfiguration.
2. GICD_IPRIORITYR byte lane and priority value.
3. GICD_ITARGETSR byte lane and CPU target mask.
4. GICD_ICFGR edge/level configuration bit.
5. GICD_ISENABLER offset and bit to enable the SPI after configuration.

The caller must preserve unrelated bytes when updating packed priority,
target and configuration registers. It must serialize shared-register access
and use the required architecture barriers/readback rules.

## Safety checks

The helper rejects non-SPI IDs, IDs above the implemented range, a zero CPU
target mask and null output. It does not assume that the tablet's Wi-Fi IRQ
numbers or CPU target mask are confirmed.

## Important limitations

This is a register-value plan only. It does not map MMIO, read-modify-write
registers, mask or enable an interrupt, determine the correct trigger type,
choose a priority policy, route to a CPU, or register a handler. It has not
been compiled or executed in the target build environment.

The SCSC mailbox IRQs remain unverified against the final merged DTB/DTBO.
Do not use this plan to enable them until the active GIC node, SPI numbering,
trigger flags, GICD resource and CPU target mapping have been validated.

The caller's sequence must also account for a device source that may already
be asserting a level interrupt; masking in the GIC alone does not quiet the
peripheral.
