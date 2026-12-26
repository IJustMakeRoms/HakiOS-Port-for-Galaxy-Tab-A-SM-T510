> **Superseded compatibility finding (2026-12-26):** The tablet's Exynos DTS identifies a GICv2-compatible controller (`arm,cortex-a15-gic`, `arm,cortex-a9-gic`). The HakiOS API discussed below belongs to a GICv3-only implementation and is **not compatible with this tablet as-is**. Do not attach the SCSC IRQs through it. See [the GICv2 compatibility audit](exynos7904-gicv2-porting-gap.md) for the evidence and required porting work.

# Exynos 7904 SCSC interrupt integration audit

Date: 2026-12-26

## Finding

The earlier MIF gap analysis said HakiOS had no general interrupt API. That was incomplete: HakiOS has a GICv3 SPI registration API. However, later inspection of the SM-T510's actual SoC DTS found a GICv2-compatible controller, so the GICv3 API is not suitable for this tablet without a separate GICv2 implementation.

This correction is based on source inspection, not hardware testing.

## HakiOS GICv3 API found (reference only, not usable on SM-T510 yet)

In `arch/arm64/kernel/gic_v3_irq.c`, HakiOS defines:

- `gic_v3_spi_attach(intid, edge, handler, context)`
- `gic_v3_spi_mask(intid)`
- `gic_v3_spi_unmask(intid)`
- `gic_v3_spi_detach(intid)`
- `gic_v3_spi_count(intid)`

The handler signature is `void handler(void *context, uint32_t intid)`. The handler runs in interrupt context with interrupts disabled. For a level-triggered interrupt, it must quiet the source or mask the interrupt before returning. Detach masks the line and waits for any active handler to finish.

The API accepts GIC SPI INTIDs, validates the range and distributor capacity, configures trigger mode and routing, and enables the interrupt. It does not accept raw Linux device-tree interrupt specifier cells.

The HakiOS Wi-Fi and Bluetooth source demonstrates the intended usage pattern by declaring the GIC functions and attaching an SPI handler. That is evidence of an existing API only. The SM-T510 uses a GICv2-compatible controller, so this API must not be used for its interrupts.

## SM-T510 SCSC interrupt source facts

The Samsung Exynos 7885-family base DTS node `samsung,scsc_wifibt` names three interrupts:

- `MBOX`: specifier `<0 57 4>`
- `ALIVE`: specifier `<0 21 4>`
- `WDOG`: specifier `<0 286 4>`

The final cell `4` is a trigger-type value in the device-tree binding. These values must be checked against the actual interrupt-controller node and binding in the final merged device tree.

If, and only if, the parent is a standard three-cell ARM GIC binding where cell 0 selects SPI and cell 1 is the SPI number, the corresponding GIC INTIDs would be 89, 53, and 318 (SPI number + 32). This is a conditional translation, not a confirmed SM-T510 interrupt mapping. Do not attach these values until the final DT confirms the parent and the board's GIC is the controller HakiOS initialized.

## Safe integration sequence

1. Confirm the final merged DTB/DTBO parent for each named interrupt and the GIC compatible/controller node.
2. Confirm HakiOS's GICv3 initialization is valid for the Exynos 7904 interrupt controller, distributor and redistributor ranges, and security group configuration.
3. Confirm the Linux trigger flags and convert them to HakiOS's `edge` boolean only after checking the binding definitions. Do not infer polarity from the numeric cell alone.
4. Implement a probe-only stage that records the translated IDs and checks they fall within the GIC distributor's supported SPI range. Do not attach or unmask interrupts in this stage.
5. In a later MIF stage, attach handlers only after the mailbox status/mask/clear semantics are ported and validated. The handler must acknowledge/quiet the SCSC source correctly; simply registering a callback can cause an interrupt storm.
6. Detach all handlers and restore a safe state during teardown.

## What is still missing

- Runtime confirmation of the final merged interrupt parent and effective node status.
- A GICv2 driver for the SM-T510's controller; the inspected HakiOS driver is GICv3-only.
- Confirmation of trigger type and polarity from the exact binding.
- SCSC mailbox interrupt status/mask/clear register semantics ported into HakiOS.
- Any HakiOS SCSC MIF implementation, build, boot, or hardware test.

## References

- HakiOS GICv3 implementation: `arch/arm64/kernel/gic_v3_irq.c`
- HakiOS WCN6750 integration example: `drivers/board/wifi.c`
- HakiOS Bluetooth SPI integration example: `drivers/board/bt_wcn6750.c`
- Samsung SM-T510 base device tree: `arch/arm64/boot/dts/exynos/exynos7885.dts` (SCSC node inherited unless an applied overlay changes it)
- Samsung MIF implementation: `drivers/misc/samsung/scsc/platform_mif.c`

## Status

| Item | Status |
| --- | --- |
| HakiOS GICv3 SPI API | Found in source, but incompatible with tablet GICv2 |
| SCSC interrupt specifiers | Found in source DTS |
| Conditional standard-GIC INTID translation | Calculated, not confirmed |
| Final merged DT interrupt parent | Not verified |
| Exynos 7904 GIC compatibility | Not verified |
| SCSC interrupt handlers | Not implemented |
| Compiled or hardware-tested | No |
