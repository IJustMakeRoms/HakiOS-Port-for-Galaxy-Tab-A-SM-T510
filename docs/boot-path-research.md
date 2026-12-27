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
## Stronger uniLoader finding: an existing GTA3XL board target

Further inspection of uniLoader's current source found a dedicated Samsung Galaxy Tab A 10.1 (2019) target:

- `board/samsung/board-gta3xl.c`
- `configs/gta3xl_defconfig`
- `CONFIG_EXYNOS_7885=y` and `CONFIG_SAMSUNG_GTA3XL=y`

The board implementation names itself `samsung-gta3xl`, registers a simple framebuffer, and uses 1200 × 1920 ARGB8888 at `0xec000000`. Its early initialization writes the Exynos display-controller software-trigger register so the framebuffer can refresh. The board configuration also supplies separate loader, payload, and ramdisk placement settings.

References:
- https://github.com/ivoszbg/uniLoader/blob/master/board/samsung/board-gta3xl.c
- https://github.com/ivoszbg/uniLoader/blob/master/configs/gta3xl_defconfig
- https://github.com/ivoszbg/uniLoader/blob/master/board/Kconfig

This materially improves the research position: the prior statement that uniLoader did not contain a GTA3XL-family board target was too broad. It does contain a `gta3xl` target. The target is identified as Galaxy Tab A 10.1 (2019), and its SoC dependency is Exynos 7885-family support, which is the same platform family used by Exynos 7904.

Important identity caveat: the uniLoader target is named `gta3xl`, whereas this project is `gta3xlwifi` (SM-T510). The existing target is a close family reference, but its source does not by itself prove that it was validated on the Wi-Fi SM-T510 rather than the cellular sibling or another board variant. Its framebuffer address happens to match the T510 Linux device-tree reserved framebuffer at `0xec000000`, and its dimensions match the T510 panel, but those matches still need confirmation against the exact SM-T510 display controller state and boot handoff.

Engineering decision:
- Reuse the GTA3XL target as a source of implementation patterns for a future T510-specific shim investigation, not as a ready-made flash image or configuration.
- Compare its DECON trigger register and initialization sequence with the exact SM-T510 device tree and kernel driver before porting anything.
- Keep the distinction between uniLoader's Linux payload handoff and HakiOS's current EFI/GOP loader interface explicit. A separate adaptation or alternate HakiOS entry path may be required.
- Do not copy its payload/ramdisk addresses or use its defconfig as a T510 flashing recipe.

## Revised status

uniLoader is no longer merely a generic lead: it has an existing Galaxy Tab A 10.1 (2019) board target with a matching panel resolution and framebuffer reservation address. This is a concrete source-level reference for the T510 display/boot investigation. Actual SM-T510 compatibility, bootloader handoff, and runtime display refresh remain unverified.

## uniLoader GTA3XL display-register cross-check

The uniLoader target's display-controller write resolves to a concrete address:

- `include/soc/exynos7885.h` defines `DECON_F_BASE = 0x14860000`.
- The same header defines `HW_SW_TRIG_CONTROL = 0x70`.
- `board/samsung/board-gta3xl.c` writes `0x1281` to `DECON_F_BASE + HW_SW_TRIG_CONTROL`, i.e. register address `0x14860070`.
- The same board file describes a 1200 × 1920 ARGB8888 simple framebuffer at `0xec000000`.

Reference source:
- https://github.com/ivoszbg/uniLoader/blob/master/include/soc/exynos7885.h
- https://github.com/ivoszbg/uniLoader/blob/master/board/samsung/board-gta3xl.c

This makes the proposed display workaround more specific: it is a DECON software-trigger register write, not a generic framebuffer setting. The shared Exynos7885 DTS provides the display/audio CMU region beginning at `0x14800000`, but that alone does not prove the exact T510 DECON register mapping or that the controller is in the same state when HakiOS starts.

Porting gate: before adding this write to the T510 board package or any HakiOS loader path, confirm `0x14860070` against the exact SM-T510 vendor device tree and DECON driver, including register access width, required clocks/power domain, and whether the write is safe after Samsung's bootloader handoff. The uniLoader source is a strong implementation reference, not proof that this write is safe or sufficient on SM-T510.

Also confirmed from uniLoader's build integration: `CONFIG_SAMSUNG_GTA3XL` is selected under the `EXYNOS_7885` dependency and linked as `board/samsung/board-gta3xl.o`. Its defconfig enables position-independent code and sets distinct text, payload, and ramdisk addresses. These values are loader build parameters, not verified T510 memory reservations, and must not be copied into the HakiOS board profile.

## DECON register-map warning from Linux cross-check

A shared Exynos7885 Linux DTS confirms a DPU node at `0x14860000` with a `0x10000` DECON register window, plus IDMA windows at `0x148b1000`, `0x148b2000`, and `0x148b3000`. It also associates the DPU with the `pd_dispaud` power domain and frame-start interrupt SPI 114:

- https://github.com/Mollomm1/linux-exynos7885/blob/gta3xl/arch/arm64/boot/dts/exynos/exynos7885.dtsi#L535-L550

However, the Linux `regs-decon7.h` register map defines `WINCON(_win)` as `0x50 + (_win * 4)`. Under that map, offset `0x70` is `WINCON8`, not a named software-trigger register:

- https://github.com/Mollomm1/linux-exynos7885/blob/gta3xl/drivers/gpu/drm/exynos/regs-decon7.h#L48-L55

This creates an important unresolved register-generation mismatch with uniLoader's `include/soc/exynos7885.h`, which labels offset `0x70` `HW_SW_TRIG_CONTROL` and writes `0x1281` there. The Linux file is a shared Exynos7885 reference and may use a different DECON generation/register layout, so it does not prove uniLoader is wrong; equally, the matching base address does not prove the offset has the same meaning on SM-T510.

Engineering decision: do not port the `0x14860070 = 0x1281` write yet. The next required source is the exact SM-T510 vendor DECON/DPU implementation or register header, to establish the DECON generation and confirm the register semantics, access width, and power/clock sequencing. The shared DTS only supports the controller base/window and broad power-domain association; it is not sufficient to approve the write.

## Revised display handoff assessment

Confirmed at shared-SoC-source level: DPU base `0x14860000`, DECON window size `0x10000`, separate IDMA windows, `pd_dispaud`, and frame-start SPI 114. Not confirmed for exact SM-T510 runtime: register map revision, display controller state at handoff, panel/DSI timing, and whether the framebuffer remains scanout-active when HakiOS starts. Keep the framebuffer reuse path as the preferred low-risk investigation; avoid reinitializing DECON until the exact vendor register map is recovered.


## Exact SM-T510 vendor-kernel DECON source recovered

The SM-T510-specific kernel repository is publicly available at:
- https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi

Its default branch is `deprecated/android-4.4-p`. The repository tree contains a dedicated Exynos 7885 display implementation:
- `drivers/video/fbdev/exynos/dpu_7885/decon_reg.c`
- `drivers/video/fbdev/exynos/dpu_7885/regs-decon.h`
- `drivers/video/fbdev/exynos/dpu_7885/decon.h`
- `arch/arm64/boot/dts/exynos/dtbo/display-lcd_gta3xl_common.dtsi`
- `arch/arm64/boot/dts/exynos/dtbo/exynos7904-gta3xlwifi_common.dtsi`

Important correction to the preceding warning: the shared Linux `regs-decon7.h` excerpt that labels offset `0x70` as `WINCON8` is not the exact T510 DPU register header and must not be used to interpret the T510 DECON_F block. The T510 vendor header `drivers/video/fbdev/exynos/dpu_7885/regs-decon.h` explicitly defines:
- `HW_SW_TRIG_CONTROL = 0x0070`
- `SW_TRIG_EN = (1 << 8)`
- `HW_SW_TRIG_TIMER_CLEAR = (1 << 3)`
- `HW_SW_TRIG_TIMER_EN = (1 << 2)`
- `HW_TRIG_EN = (1 << 0)`

The same header's block map identifies DECON0 at `0x1286_0000` and describes a distinct DECON_F register section. This is consistent with uniLoader's use of a separate `DECON_F_BASE` at `0x14860000`, but the exact SM-T510 device-tree mapping of `decon_f` still needs to be followed through its included SoC DTS before approving a physical-address write.

The T510 panel overlay `display-lcd_gta3xl_common.dtsi` identifies the panel as HX8279D, 1200 × 1920 at 60 Hz, four DSI data lanes, and sets `&decon_f { trig_mode = <1>; }`, explicitly commenting that mode 1 is software trigger and mode 0 is hardware trigger. This directly confirms that the T510 vendor display configuration uses DECON_F software-trigger mode.

The T510 `dpu_7885` register header therefore resolves the earlier semantic ambiguity: offset `0x70` is explicitly named `HW_SW_TRIG_CONTROL` in this exact vendor driver generation, not WINCON8. The previous cross-check against the unrelated shared `regs-decon7.h` map was a false mismatch and is superseded by this exact-device source.

What this proves:
- The exact T510 vendor kernel has a DPU 7885 DECON implementation and a dedicated DECON_F software-trigger register definition.
- The T510 panel overlay selects software-trigger mode.
- The panel resolution and mode match the previously recorded 1200 × 1920 display target.

What it does not yet prove:
- That the physical DECON_F base on the T510 is exactly `0x14860000` in the active device tree (this must be confirmed from the resolved `decon_f` node and its included SoC DTS).
- That the uniLoader value `0x1281` is the correct full register value for the T510's active controller state.
- That clocks and power domains are enabled when the shim runs, or that the write is safe at the HakiOS handoff point.

Engineering decision: the register *meaning* and software-trigger mode are now source-confirmed for the T510. Keep the physical base, register value, and boot-time sequencing as separate validation gates. Do not add a raw MMIO write to HakiOS until those are resolved.

Exact source references:
- https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/deprecated/android-4.4-p/drivers/video/fbdev/exynos/dpu_7885/regs-decon.h
- https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/deprecated/android-4.4-p/arch/arm64/boot/dts/exynos/dtbo/display-lcd_gta3xl_common.dtsi
- https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/tree/deprecated/android-4.4-p/drivers/video/fbdev/exynos/dpu_7885


## Exact SM-T510 DECON_F base and dependencies confirmed

The exact SM-T510 vendor kernel's compiled-source device-tree base file `arch/arm64/boot/dts/exynos/dtbo/exynos7885.dts` defines the `decon_f` node:

- Node: `decon_f@0x14860000`
- Compatible: `samsung,exynos7885-decon`
- Register range: `0x14860000`, size `0x10000`
- Interrupts: under-run SPI 115, frame-start SPI 114, frame-done SPI 113, extra SPI 112
- Clock: `GATE_DPU_DECON0`
- Power domain: `pd_dispaud`
- The panel overlay's `&decon_f` reference resolves to this exact node.

This closes the physical-base question at source level: uniLoader's `DECON_F_BASE = 0x14860000` matches the exact SM-T510 vendor DTS node, and offset `0x70` is inside its declared register window.

The exact T510 vendor implementation also shows how the trigger register is actually manipulated. In `drivers/video/fbdev/exynos/dpu_7885/decon_reg.c`:
- `decon_reg_configure_trigger()` changes only the `HW_TRIG_EN` bit (mask `HW_TRIG_EN`); software-trigger mode clears that bit.
- `decon_reg_set_trigger()` returns immediately when `psr_mode == DECON_VIDEO_MODE`.
- For non-video software-trigger mode, it toggles `SW_TRIG_EN` using a masked write over `HW_TRIG_EN | SW_TRIG_EN`.
- The driver separately sets hardware-trigger source and skip fields through masked writes.

The SM-T510 panel overlay `display-lcd_gta3xl_common.dtsi` configures `psr_mode = <0>` (video mode) and `trig_mode = <1>` (software trigger). Because the vendor driver's `decon_reg_set_trigger()` explicitly no-ops in video mode, the panel's software-trigger property alone does not establish that a standalone write of uniLoader's full value `0x1281` is equivalent to the vendor driver's normal runtime sequence.

The DTS confirms the clock gate and power domain needed for DECON_F, but not whether they are enabled at the moment a secondary loader receives control. Do not toggle the power domain or clock from HakiOS without understanding the Samsung handoff state and clock-controller ownership.

Engineering decision:
- Confirmed: exact SM-T510 DECON_F physical base `0x14860000`, size `0x10000`, offset `0x70` register identity, clock gate, power domain, and interrupt assignments.
- Confirmed: vendor panel uses video mode with software-trigger mode property.
- Still unverified: whether uniLoader's `0x1281` write is required and safe in the T510 handoff state, and whether HakiOS should write it at all.
- Keep the framebuffer handoff path as the first choice. Do not add a raw DECON write until the complete uniLoader initialization sequence is compared with the T510 vendor driver's mode-specific sequence and clock/power state.

Exact SM-T510 source references:
- https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/deprecated/android-4.4-p/arch/arm64/boot/dts/exynos/dtbo/exynos7885.dts
- https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/deprecated/android-4.4-p/arch/arm64/boot/dts/exynos/dtbo/display-lcd_gta3xl_common.dtsi
- https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/deprecated/android-4.4-p/drivers/video/fbdev/exynos/dpu_7885/decon_reg.c
- https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/deprecated/android-4.4-p/drivers/video/fbdev/exynos/dpu_7885/regs-decon.h


## Exact SM-T510 DECON_F physical mapping confirmed

The SM-T510 vendor kernel's own SoC DTS resolves the display-controller node:
- File: `arch/arm64/boot/dts/exynos/dtbo/exynos7885.dts`
- Label/node: `decon_f: decon_f@0x14860000`
- Compatible: `samsung,exynos7885-decon`
- Register range: `reg = <0x0 0x14860000 0x10000>`
- Interrupts: under-run SPI 115, frame-start SPI 114, frame-done SPI 113, extra SPI 112
- Clock: `GATE_DPU_DECON0`
- Power domain: `pd_dispaud`
- TE pinctrl states: `hw_te_on` and `hw_te_off`

The T510 common board overlay includes `display-lcd_gta3xl_common.dtsi`, which sets `&decon_f { trig_mode = <1>; }` and documents mode 1 as software trigger. Together with the exact T510 `dpu_7885/regs-decon.h` definition of `HW_SW_TRIG_CONTROL = 0x70`, the physical register address is now source-confirmed as:

`0x14860000 + 0x70 = 0x14860070`

This resolves the physical-base uncertainty from the previous section. It also confirms the matching DECON clock gate and display/audio power domain that must be considered before any register access.

The source-level match is strong: uniLoader's `DECON_F_BASE` and `HW_SW_TRIG_CONTROL` resolve to the same address, and the exact T510 vendor DTS independently identifies the same DECON_F base and software-trigger mode.

Remaining safety/implementation gate:
- The T510 kernel's runtime initialisation sequence must still be examined to establish the correct trigger-control value and whether its write is performed only after clock and power-domain activation.
- Do not assume uniLoader's literal value `0x1281` can be written safely at arbitrary boot time.
- Do not add an unconditional MMIO write to HakiOS yet. Prefer preserving the bootloader's active display and only applying a narrowly validated refresh action if the screen is known to need it.

Exact source:
- https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/deprecated/android-4.4-p/arch/arm64/boot/dts/exynos/dtbo/exynos7885.dts#L1365-L1385
- https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/deprecated/android-4.4-p/arch/arm64/boot/dts/exynos/dtbo/display-lcd_gta3xl_common.dtsi#L75-L83
- https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/deprecated/android-4.4-p/drivers/video/fbdev/exynos/dpu_7885/regs-decon.h#L194-L209
