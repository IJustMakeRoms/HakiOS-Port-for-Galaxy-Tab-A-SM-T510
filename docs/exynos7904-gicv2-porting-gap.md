# Exynos 7904 GICv2 compatibility audit

Date: 2026-12-26

## Result

The SM-T510's Exynos 7885-family base device tree describes a **GICv2** interrupt controller. HakiOS's currently inspected generic interrupt implementation is **GICv3-only**. Therefore the existing HakiOS `gic_v3_spi_attach()` API must not be used for the tablet's SCSC WLAN interrupts.

This is a source-level compatibility finding. No GIC driver has been ported, compiled, or tested on the tablet.

## Device-tree evidence

Source: `gta3xlwifi-dev/android_kernel_gta3xlwifi`, `arch/arm64/boot/dts/exynos/dtbo/exynos7885.dts`.

The SoC DTS declares:

```dts
gic:interrupt-controller@123001000 {
    compatible = "arm,cortex-a15-gic", "arm,cortex-a9-gic";
    #interrupt-cells = <3>;
    #address-cells = <0>;
    interrupt-controller;
    reg = <0x0 0x12301000 0x1000>,
          <0x0 0x12302000 0x1000>,
          <0x0 0x12304000 0x2000>,
          <0x0 0x12306000 0x2000>;
    interrupts = <1 9 0xf04>;
};
```

The compatible strings identify the ARM GICv2 family. The four register windows are the GICv2-style distributor, CPU interface, and virtualization interface windows. This is not a GICv3 distributor plus per-CPU redistributor layout.

The device tree root sets `interrupt-parent = <&gic>`, so the SCSC node's interrupt specifiers resolve through this controller in the source DTS. The final runtime DTB/DTBO still needs validation to ensure no overlay changes it.

## HakiOS implementation mismatch

Inspected upstream HakiOS source: `oosexgang/hakios-xnu-kernel/arch/arm64/kernel/gic_v3_irq.c`.

The implementation is explicitly a minimal GICv3 driver and relies on GICv3-only mechanisms:

- `ICC_IAR1_EL1`, `ICC_EOIR1_EL1`, `ICC_SRE_EL1`, `ICC_IGRPEN1_EL1` system registers.
- A distributor plus redistributor mapping and per-CPU redistributor discovery through `GICR_TYPER` / `GICR_WAKER`.
- GICv3 affinity routing through `GICD_IROUTER`.
- GICv3 distributor register behavior including `GICD_CTLR.ARE_NS`.

Its initialization also expects a non-Linux-style device-tree node at `/arm-io/gic` with four 64-bit offset/size values relative to the SoC base. The tablet DTS instead describes a labelled `gic:interrupt-controller@...` node with four standard 32-bit-cell address/size tuples. The HakiOS parser and address assumptions are not directly compatible.

A search of the HakiOS source path used for this audit found no `arch/arm64/kernel/gic_v2_irq.c` implementation. GICv2 support must be implemented or brought in from a compatible source before using tablet SPIs.

## SCSC interrupt values

The inherited Exynos DTS SCSC node uses:

| Name | DTS specifier | Conditional GIC INTID |
| --- | --- | ---: |
| MBOX | `<0 57 4>` | 89 |
| ALIVE | `<0 21 4>` | 53 |
| WDOG | `<0 286 4>` | 318 |

The INTIDs in the last column are the standard GIC SPI translation (SPI number + 32), based on the root DTS's three-cell GIC binding. They are source-DTS-derived candidates, not runtime-confirmed values. Trigger flags and electrical polarity must be interpreted using the exact binding and checked against the final merged device tree.

## Required work before SCSC interrupt integration

1. Add a GICv2 driver path appropriate to the Exynos controller, including distributor and CPU-interface access.
2. Confirm the kernel's actual GIC version, security/group setup, CPU-interface access mode, and boot firmware hand-off requirements on this board.
3. Parse the actual tablet device tree rather than assuming HakiOS's `/arm-io/gic` layout.
4. Translate the SCSC interrupt specifiers using the verified interrupt parent and binding.
5. Implement safe mask, acknowledge, end-of-interrupt, trigger configuration, and handler lifecycle semantics for GICv2.
6. Only then attach SCSC MBOX/ALIVE/WDOG handlers, after the MIF mailbox status/mask/clear behavior is ported.

Do not copy the HakiOS GICv3 register programming into a GICv2 path. Do not enable or attach the three SCSC interrupts using the conditional INTIDs above yet.

## Status

| Item | Status |
| --- | --- |
| Tablet source DTS identifies GICv2-compatible controller | Confirmed in source |
| HakiOS inspected generic interrupt driver is GICv3 | Confirmed in source |
| Existing HakiOS GICv3 API safe for SM-T510 | No |
| HakiOS GICv2 driver | Not found in inspected source path |
| Runtime merged-DT confirmation | Not done |
| GICv2 driver port | Not implemented |
| SCSC IRQ handlers | Not implemented |
| Compiled or hardware-tested | No |
