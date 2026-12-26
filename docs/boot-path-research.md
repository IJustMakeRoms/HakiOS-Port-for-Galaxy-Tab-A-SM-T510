# SM-T510 boot-path research

## Finding

A public experimental project exists for the Samsung Galaxy M20 (SM-M205 series), which uses the same Exynos 7904 / S5E7904 SoC family as the SM-T510:

- Main project: https://github.com/txorav/m20lte-y2sios
- Mu-Silicium UEFI platform package: https://github.com/txorav/mu-silicium-m20lte/tree/main/Platforms/Samsung/m20ltePkg

The project README describes a boot chain using Samsung's existing S-Boot, a boot shim, Project Mu / EDK2 UEFI, and an EFI loader. Its platform README describes support for the Exynos 7904 CPU architecture, GICv2, a generic timer, framebuffer display, and USB on the Galaxy M20.

This is a useful research lead because the Galaxy M20 and SM-T510 share the Exynos 7904 SoC. It is not evidence that the M20 firmware image can boot on the SM-T510.

## What cannot be copied directly

The M20 is a different device and board. Its memory map, DRAM configuration, display controller/panel setup, GPIOs, USB wiring, storage layout, device tree, boot image packaging, and Samsung bootloader expectations must not be assumed to match the SM-T510.

In particular, do not copy the M20 firmware binary, BootShim, memory addresses, partition layout, or flashing procedure to this tablet.

## SM-T510-specific evidence still required

Before an SM-T510 UEFI platform can be implemented, this project needs verified information from the tablet's own stock firmware, device tree, and kernel sources:

1. Exact SM-T510 boot image and bootloader handoff requirements.
2. DRAM map and reserved-memory regions for this board.
3. Interrupt controller and timer description from the SM-T510 device tree.
4. Display controller and framebuffer handoff details.
5. Storage and USB controller details needed by a safe diagnostic loader.

## Current decision

Treat the M20 Mu-Silicium port as a **reference to study**, not a compatible firmware port. The next engineering task is to compare its platform implementation against the SM-T510's own device tree and boot configuration. No SM-T510 UEFI firmware or flashable image has been produced.

## Device-specific source repositories

- SM-T510 Android device tree: https://github.com/gta3xlwifi-dev/device_samsung_gta3xlwifi
- SM-T510 kernel source: https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi
- Exynos 7904 SM-T510/SM-T515 kernel source: https://github.com/samsung-exynos7904-devs/android_kernel_samsung_gta3xl
