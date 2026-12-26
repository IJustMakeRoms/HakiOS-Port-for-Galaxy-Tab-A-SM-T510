# Exynos 7904 SCSC interrupt integration audit

Date: 2026-12-26

## Finding

The earlier MIF gap analysis said HakiOS had no general interrupt API. That was incomplete. HakiOS's generic GICv3 driver already implements an SPI registration interface suitable in principle for the SCSC WLBT interrupt lines.

This correction is based on source inspection, not hardware testing.

## HakiOS GICv3 API found

In `arch/arm64/kernel/gic_v3_irq.c`, HakiOS defines:

- `gic_v3_spi_attach(intid, edge, handler, context)`
- `gic_v3_spi_mask(intid)`
- `gic_v3_spi_unmask(intid)`
- `gic_v3_spi_detach(intid)`
- `gic_v3_spi_count(intid)`

The handler signature is `void handler(void *context, uint32_t intid)`. The handler runs in interrupt context with interrupts disabled. For a level-triggered interrupt, it must quiet the source or mask the interrupt before returning. Detach masks the line and waits for any active handler to finish.

The API accepts GIC SPI INTIDs, validates the range and distributor capacity, configures trigger mode and routing, and enables the interrupt. It does not accept raw Linux device-tree interrupt specifier cells.

The HakiOS Wi-Fi and Bluetooth source demonstrates the intended usage pattern by declaring the GIC functions and attaching an SPI handler. That is evidence of an existing API, not evidence that the tablet's interrupt controller is already supported.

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
- Confirmation that HakiOS's GICv3 controller driver supports the SM-T510's GIC implementation and address layout.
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
| HakiOS GICv3 SPI API | Found in source |
| SCSC interrupt specifiers | Found in source DTS |
| Conditional standard-GIC INTID translation | Calculated, not confirmed |
| Final merged DT interrupt parent | Not verified |
| Exynos 7904 GIC compatibility | Not verified |
| SCSC interrupt handlers | Not implemented |
| Compiled or hardware-tested | No |
