# UEFI compatibility audit: SM-T510

## Confirmed from the SM-T510 Android device tree

Source: https://github.com/gta3xlwifi-dev/device_samsung_gta3xlwifi/blob/lineage-19.1/BoardConfig.mk

The board configuration identifies:
- `TARGET_BOARD_PLATFORM := universal7904`
- `TARGET_SOC := exynos7904`
- `TARGET_ARCH_VARIANT := armv8-a`
- A 32-bit primary Android userspace ABI with a 64-bit secondary architecture.

This confirms the SoC/platform naming and ARMv8-A target. It does not itself provide a UEFI implementation.

## Correction: the M20 silicon package does include an Exynos 7904 variant

The M20 platform DSC includes `S5E7885Pkg/S5E7885Pkg.dsc.inc`. The package name initially looked like a mismatch, but inspection of that file shows conditional support for both SoCs:

- `SOC_TYPE == 0`: Exynos 7885 / S5E7885
- `SOC_TYPE == 1`: Exynos 7904 / S5E7904

The Exynos 7904 branch sets the processor identity to S5E7904 and 7904 ACPI identifiers. The package also defines shared low-level resources such as an 8-core, 2-cluster layout and GICv2 register bases. Therefore, the package name alone is not evidence of an incorrect SoC target.

Reference:
https://github.com/Project-Silicium/Mu-Silicium/blob/afbb34fc538b63ded6b767e644f800c55313e854/Silicon/Samsung/S5E7885Pkg/S5E7885Pkg.dsc.inc

## What remains M20-specific

The Galaxy M20 platform DSC and README contain board-specific settings, including:
- M20 memory map and UEFI firmware placement.
- M20 framebuffer dimensions and address.
- M20-specific boot shim, memory map library, and peripheral setup.
- M20 device identity and packaging.

These values must not be copied to the SM-T510 without independent verification against the tablet's own boot chain, device tree, RAM layout, display handoff, and peripherals.

## Current decision

- Confirmed: SM-T510 is an ARMv8-A device using Exynos 7904 / universal7904.
- Confirmed: the referenced Mu-Silicium silicon package has an explicit Exynos 7904 variant.
- Not confirmed: that the M20's complete UEFI platform package is compatible with the SM-T510.
- Not created: an SM-T510 EDK2 platform package or firmware image.

The next engineering task is a board-level comparison using the SM-T510's own device tree and boot handoff information. Do not flash M20 firmware or an untested image to the tablet.
