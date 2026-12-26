# SM-T510 memory map and boot handoff research

## Result so far

The available SM-T510 kernel source gives one concrete reserved-memory range, but it does **not** establish the tablet's complete DRAM map or UEFI boot handoff.

## Verified reserved region in the tablet kernel DTS

The SM-T510-specific common device-tree source includes:

`arch/arm64/boot/dts/exynos/exynos7884-rmem_7884.dtsi`

That include defines:

- Label: `abox_rmem`
- Physical base: `0xE9400000`
- Size: `0x400000` (4 MiB)
- Compatible: `exynos,abox_rmem`

Source:
https://github.com/ibanezbass/gta3xlwifi-infinity-kernel/blob/ef6551e1bf0e53417f1a2b148c319cc555903eaa/arch/arm64/boot/dts/exynos/exynos7884-rmem_7884.dtsi

The tablet common DTS includes that file:
https://github.com/ibanezbass/gta3xlwifi-infinity-kernel/blob/ef6551e1bf0e53417f1a2b148c319cc555903eaa/arch/arm64/boot/dts/exynos/exynos7904-gta3xlwifi_common.dtsi

This is only the ABOX reserved-memory region. It is not the total RAM size, RAM base, firmware reservation, framebuffer allocation, or a complete memory map.

## Device-tree overlay identification

The kernel tree builds the tablet DTBO variants:
- `exynos7904-gta3xlwifi_eur_open_03.dtbo`
- `exynos7904-gta3xlwifi_eur_open_04.dtbo`

The corresponding source overlay identifies the board as `samsung,GTA3XLWIFI EUR OPEN 02` and the SoC as `samsung,EXYNOS7904`. The overlay includes the common tablet DTSI and board GPIO settings.

Source:
https://github.com/ibanezbass/gta3xlwifi-infinity-kernel/blob/ef6551e1bf0e53417f1a2b148c319cc555903eaa/arch/arm64/boot/dts/exynos/dtbo/exynos7904-gta3xlwifi_eur_open_03.dts

## Important source-quality warning

The TWRP device tree's old `BoardConfig.mk` labels the platform `exynos7885` and `universal7885`. That conflicts with the current Lineage device tree's `universal7904` / `exynos7904` identifiers. It is a recovery build configuration, not a trustworthy source for the tablet's silicon identity or physical memory map.

Current device-tree source:
https://github.com/gta3xlwifi-dev/device_samsung_gta3xlwifi/blob/lineage-19.1/BoardConfig.mk

Older recovery configuration:
https://github.com/gta3xlwifi-dev/android_device_samsung_gta3xlwifi_twrp/blob/twrp-11/BoardConfig.mk

## Still unknown

Do not fill these values from the Galaxy M20 or another Exynos device:

1. Full DRAM physical base and size as handed off by Samsung S-Boot.
2. Other reserved regions and their lifetimes.
3. Kernel, initrd, DTB/DTBO, and framebuffer placement at handoff.
4. Whether the display is already initialized and how its framebuffer is described.
5. Exact SM-T510 boot protocol and CPU execution state at the point a custom UEFI stage would start.

The Android device tree is a Linux handoff description. It does not by itself prove what S-Boot passes to a different firmware.

## Next evidence needed

Use read-only information from the running tablet and its existing boot images to identify the live device tree's `/memory`, `/reserved-memory`, and `/chosen` nodes, then compare those with the bootloader's actual handoff. Do not write to boot, recovery, or firmware partitions for this research.

## Status

- Confirmed: one ABOX reserved region at `0xE9400000`, size 4 MiB, in the referenced tablet kernel DTS.
- Not confirmed: total DRAM base/size or complete reserved-memory map.
- Not confirmed: Samsung S-Boot memory handoff for an independent UEFI stage.
- No SM-T510 UEFI firmware or flashable HakiOS image has been created.
