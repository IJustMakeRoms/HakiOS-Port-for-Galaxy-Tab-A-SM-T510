# Exynos 7904 UEFI platform reference

## Verified silicon-family reference

The Project Silicium Mu-Silicium repository contains:

- Silicon package: `Silicon/Samsung/S5E7885Pkg`
- Package DSC include: `S5E7885Pkg.dsc.inc`
- Galaxy M20 platform: `Platforms/Samsung/m20ltePkg`

Although the package directory is named S5E7885Pkg, its DSC include explicitly supports two silicon variants:
- `SOC_TYPE=0`: Exynos 7885 / S5E7885
- `SOC_TYPE=1`: Exynos 7904 / S5E7904

The Exynos 7904 conditional branch identifies the processor as “Exynos 7904” and sets the 7904 ACPI OEM identifiers. Shared silicon definitions include 8 CPU cores across 2 clusters and GICv2 distributor/interface bases at `0x12301000` and `0x12302000`.

Source:
https://github.com/Project-Silicium/Mu-Silicium/blob/afbb34fc538b63ded6b767e644f800c55313e854/Silicon/Samsung/S5E7885Pkg/S5E7885Pkg.dsc.inc

## M20 board reference, not SM-T510 firmware

The Galaxy M20 UEFI platform is documented here:
https://github.com/txorav/mu-silicium-m20lte/tree/main/Platforms/Samsung/m20ltePkg

Its platform README describes a Galaxy M20 with Exynos 7904, ARMv8-A, 8 CPU cores, GICv2, generic timer, and an S-Boot handoff. This is a useful reference implementation.

However, the M20 board's memory map, framebuffer address, display resolution, USB configuration, firmware placement, BootShim, and device-specific libraries belong to the M20. None are assumed valid for the SM-T510.

## SM-T510 board evidence

The SM-T510 device tree and kernel sources are the correct starting point for board-specific comparisons:

- Device tree: https://github.com/gta3xlwifi-dev/device_samsung_gta3xlwifi
- Kernel: https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi
- Additional kernel reference: https://github.com/ibanezbass/gta3xlwifi-infinity-kernel

The Infinity kernel's `exynos7904-gta3xlwifi_common.dtsi` identifies the tablet family as `GTA3`, uses a 26 MHz oscillator, describes the 8-core CPU clusters, and lists the touchscreen as an STM FTS device at I²C address `0x49`. Those details align with previously collected SM-T510 hardware observations, but the full tree and board revision still need to be checked before translating any values into UEFI.

## Required next comparison

Before creating an SM-T510 EDK2 platform package, establish from the tablet's own sources and live boot environment:

1. Actual DRAM base, size, reserved regions, and bootloader handoff.
2. CPU MPIDR mapping and PSCI/secondary-core startup behavior.
3. GIC and generic timer setup as exposed to the tablet.
4. Display engine and framebuffer handoff from Samsung S-Boot.
5. eMMC controller initialization and boot-media access.
6. Exact SM-T510 board-specific GPIO, I²C, and panel configuration.

## Safety / status

This file is research only. It is not a firmware configuration, boot image, or flashing guide. The M20 image and memory addresses must not be used on the SM-T510. No bootable HakiOS image exists yet.
