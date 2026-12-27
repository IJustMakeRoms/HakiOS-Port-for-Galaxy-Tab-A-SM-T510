# SM-T510 boot-path research

## Finding

A public experimental project exists for the Samsung Galaxy M20 (SM-M205 series), which uses the same Exynos 7904 / S5E7904 SoC family as the SM-T510:

- Main project: https://github.com/txorav/m20lte-y2sios
- Mu-Silicium UEFI platform package: https://github.com/txorav/mu-silicium-m20lte/tree/main/Platforms/Samsung/m20ltePkg

The project README describes a boot chain using Samsung's existing S-Boot, a boot shim, Project Mu / EDK2 UEFI, and an EFI loader. Its platform README describes support for the Exynos 7904 CPU architecture, GICv2, a generic timer, framebuffer display, and USB on the Galaxy M20.

This is a useful research lead because the Galaxy M20 and SM-T510 share the Exynos 7904 SoC. It is not evidence that the M20 firmware image can boot on the SM-T510.

## New related-device lead: uniLoader and SM-T515

A November 2026 upstream Linux patch series adds initial mainline device-tree support for the Galaxy Tab A 10.1 (2019) 4G, model SM-T515 (gta3xllte). The series identifies pinctrl, internal eMMC, GPIO keys, and simple-framebuffer as the initial bring-up scope. Its cover letter recommends a shim bootloader named uniLoader to work around stock Samsung bootloader behavior, especially a display-controller trigger quirk that can prevent the framebuffer from refreshing.

References:
- Patch-series cover letter: https://kernelthread.org/series/20261109-gta3xllte-support-f64df476d3c6?v=2
- uniLoader source: https://github.com/ivoszbg/uniLoader

This is a much closer board-family reference than the Galaxy M20 because SM-T515 is the cellular sibling of the SM-T510 and uses the Exynos 7904 family. However:
- SM-T515 is not SM-T510. Board wiring, memory, display, partitioning, and firmware details still need to be checked independently.
- The patch series is for Linux kernel bring-up, not a demonstrated HakiOS boot.
- uniLoader is a secondary loader for Linux kernels. It is not itself evidence that the tablet exposes UEFI, EFI applications, or GOP.
- The public uniLoader supported-device list inspected for this research does not list gta3xlwifi or gta3xllte as an already supported board. The patch's recommendation is a research lead, not proof of an existing ready-made T510 configuration.

Engineering implication: study uniLoader's Samsung S-Boot handoff and the T515 board work for a possible non-UEFI shim strategy, while keeping the separate HakiOS EFI/GOP requirement unresolved. Do not transplant a T515 or other board's memory addresses, framebuffer settings, or boot configuration.

## What cannot be copied directly

The M20 is a different device and board. Its memory map, DRAM configuration, display controller/panel setup, GPIOs, USB wiring, storage layout, device tree, boot image packaging, and Samsung bootloader expectations must not be assumed to match the SM-T510.

Likewise, the SM-T515 is a related cellular model, not the Wi-Fi SM-T510. Do not copy its board-specific memory, framebuffer, peripheral, partition, or flashing settings without validating them against the SM-T510.

Do not copy another device's firmware binary, BootShim, memory addresses, partition layout, or flashing procedure to this tablet.

## SM-T510-specific evidence still required

Before an SM-T510 boot path can be implemented, this project needs verified information from the tablet's own stock firmware, device tree, and kernel sources:

1. Exact SM-T510 boot image and bootloader handoff requirements.
2. DRAM map and reserved-memory regions for this board.
3. Interrupt controller and timer description from the SM-T510 device tree.
4. Display controller and framebuffer handoff details.
5. Storage and USB controller details needed by a safe diagnostic loader.
6. Whether the intended HakiOS loader can run through an EFI environment, or whether a separate shim/loader integration is required.

## Current decision

- Treat the M20 Mu-Silicium port as a reference to study, not a compatible firmware port.
- Treat uniLoader and the SM-T515 Linux bring-up as a promising, closely related boot-chain reference, not a ready-made SM-T510 port.
- Keep the HakiOS UEFI/GOP path unconfirmed. uniLoader's Linux-kernel loading model does not automatically satisfy HakiOS's current EFI loader interface.
- Compare the related-device boot handoff and display quirk against SM-T510-specific sources before changing the board package.

No SM-T510 UEFI firmware, uniLoader board port, or flashable HakiOS image has been produced.
No flashing procedure is recommended by this research note.

## Device-specific source repositories

- SM-T510 Android device tree: https://github.com/gta3xlwifi-dev/device_samsung_gta3xlwifi
- SM-T510 kernel source: https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi
- Exynos 7904 SM-T510/SM-T515 kernel source: https://github.com/samsung-exynos7904-devs/android_kernel_samsung_gta3xl