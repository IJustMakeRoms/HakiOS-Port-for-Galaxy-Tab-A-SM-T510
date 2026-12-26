# UEFI compatibility audit: SM-T510

## Confirmed from the SM-T510 Android device tree

Source: https://github.com/gta3xlwifi-dev/device_samsung_gta3xlwifi/blob/lineage-19.1/BoardConfig.mk

The board configuration identifies:
- `TARGET_BOARD_PLATFORM := universal7904`
- `TARGET_SOC := exynos7904`
- `TARGET_ARCH_VARIANT := armv8-a`
- A 32-bit primary Android userspace ABI with a 64-bit secondary architecture.

This confirms the SoC/platform naming and ARMv8-A target. It does not itself provide a UEFI implementation.

## Audit of the Galaxy M20 UEFI reference

Reference project:
- https://github.com/txorav/mu-silicium-m20lte
- Platform DSC: https://github.com/txorav/mu-silicium-m20lte/blob/main/Platforms/Samsung/m20ltePkg/m20lte.dsc
- Build description: https://github.com/txorav/mu-silicium-m20lte/blob/main/Platforms/Samsung/m20ltePkg/DeviceBuild.py

The M20 README describes an Exynos 7904 target. However, the platform DSC includes:

```
!include S5E7885Pkg/S5E7885Pkg.dsc.inc
```

This is a significant unresolved mismatch between the stated Exynos 7904 target and the silicon package selected by the build description. The platform package also contains M20-specific memory, display, and board settings.

Therefore, the M20 project is **not yet a verified reusable UEFI base** for the SM-T510. Its README claims must not be treated as proof that its firmware builds correctly for Exynos 7904 or that it can boot this tablet.

## Decision for this port

- Confirmed: SM-T510 is an ARMv8-A device using the Exynos 7904 / universal7904 platform.
- Not confirmed: a working Exynos 7904 UEFI silicon package in the M20 reference.
- Not transferable: M20 board memory map, framebuffer addresses, display dimensions, boot image layout, or firmware binary.
- Not created: an SM-T510 EDK2 platform package or firmware image.

## Next required engineering work

Find a trustworthy Exynos 7904 silicon implementation and verify it against the SM-T510's own boot handoff, device tree, memory map, interrupt controller, and display initialization. Until that exists, do not build or flash a purported SM-T510 UEFI image.
