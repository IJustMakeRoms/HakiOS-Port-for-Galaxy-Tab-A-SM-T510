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

## HakiOS GOP matching requirement (loader source audit)

The HakiOS loader's `arch/arm64/boot/loader.c` obtains the framebuffer from
UEFI Graphics Output Protocol (`GOP->mode->fb_base`). It compares that exact
base against each generated board profile's `fb_base` and selects the board
only on an exact match. Its startup log prints:

`display WIDTH x HEIGHT at ADDRESS`

The corresponding board configuration is `loader { fb-base = <ADDRESS>; }`.
The value must be the GOP-reported framebuffer base, not merely a reserved
memory address found in Linux's device tree.

The SM-T510 live device tree has a fixed framebuffer handover reservation at
`0xEC000000` (`exynos,dpu_fb_handover`). This is a useful lead, but it does
**not** prove that a UEFI GOP implementation exists or that GOP reports
`0xEC000000`. The initial `devices/gta3xlwifi/board.dts` therefore
intentionally has no `loader { fb-base = ...; }` entry. Adding the reserved
address as a guess could cause incorrect board matching.

### Evidence needed to close this gap

- Establish that the SM-T510 boot chain can launch an EFI application.
- Establish that it exposes UEFI GOP.
- Obtain the loader's `display WIDTH x HEIGHT at ADDRESS` line from the
  actual device, then use that exact address in `loader { fb-base = <...>; }`.
- Verify pixel format, stride, and handover lifetime before relying on the
  framebuffer for display output.

Status: source-level loader behavior confirmed; SM-T510 GOP availability and
reported framebuffer base remain unverified.


## Closest existing Samsung tablet UEFI platform found

A repository-tree audit of Project-Silicium/Mu-Silicium at
`afbb34fc538b63ded6b767e644f800c55313e854` found an important match that
was missed in the earlier audit:

`Platforms/Samsung/gta3xlltePkg/gta3xllte.dsc` identifies its product as
**Galaxy Tab A 10.1 (2019)**, sets `SOC_TYPE = 1` (Exynos 7904), and uses
the shared `S5E7885Pkg.dsc.inc` silicon package. It configures a
1200×1920, 32-bit simple framebuffer.

Its `MemoryMapLib.c` also lists:
- Display reservation: `0xEC000000`, size `0x01400000`.
- PMU: `0x11C80000`.
- Clock controller: `0x12060000`.
- GICv2 distributor/interface: `0x12301000` / `0x12302000`.
- DECON: `0x14860000`.

This is a substantially closer UEFI starting point than the Galaxy M20
package. The product name and memory-map entries strongly indicate the
Galaxy Tab A 10.1 (2019) family, but the package is named `gta3xllte`,
whereas this port targets Wi-Fi `gta3xlwifi` / SM-T510. It is not yet
proof that the board-specific power, storage, USB, GPIO, or boot-chain
details are identical.

### Engineering decision

- Reuse candidate: the `gta3xlltePkg` platform structure and shared
  S5E7904 silicon package as the primary porting base.
- Do not copy blindly: its memory map, peripheral setup, boot shim,
  flash layout, or board-specific ACPI tables.
- Required before creating the SM-T510 platform package: compare the
  gta3xllte device-tree/hardware assumptions against the SM-T510's own
  bootloader and vendor DT, especially DRAM layout, UEFI FD placement,
  stack/heap reservations, PMIC/GPIO wiring, and storage boot path.
- No SM-T510 UEFI package or firmware image has been built or tested yet.

Primary source files:
- https://github.com/Project-Silicium/Mu-Silicium/blob/afbb34fc538b63ded6b767e644f800c55313e854/Platforms/Samsung/gta3xlltePkg/gta3xllte.dsc
- https://github.com/Project-Silicium/Mu-Silicium/blob/afbb34fc538b63ded6b767e644f800c55313e854/Platforms/Samsung/gta3xlltePkg/Library/MemoryMapLib/MemoryMapLib.c
- https://github.com/Project-Silicium/Mu-Silicium/blob/afbb34fc538b63ded6b767e644f800c55313e854/Platforms/Samsung/gta3xlltePkg/DeviceBuild.py


## SM-T510 vendor display and board wiring confirmed

The vendor kernel tree at
`gta3xlwifi-dev/android_kernel_gta3xlwifi`, commit
`18ac31143afefd3225e46410179091c01ce29d0f`, contains the Wi-Fi
model's own Exynos 7904 DT overlay:
`arch/arm64/boot/dts/exynos/dtbo/exynos7904-gta3xlwifi_eur_open_03.dts`.
It includes `exynos7904-gta3xlwifi_common.dtsi` and the matching
Wi-Fi GPIO overlay. The common overlay includes
`display-lcd_gta3xl_common.dtsi`.

That shared display description confirms the SM-T510 panel configuration:
- Panel: HX8279D.
- Resolution: 1200 × 1920.
- Four MIPI-DSI data lanes, video mode, single DSI.
- DECON framebuffer path uses software trigger.
- Panel power GPIOs: LDO enable GPG2.6, buck enable GPG2.7,
  reset GPG1.7.
- Power-up delays: 10 ms after LDO enable and 15 ms after buck enable.
- Reset sequence: high 10 ms, low 10 ms, high 10 ms.

The vendor reserved-memory description also confirms the DPU framebuffer
handover region at `0xEC000000`, size `0x01400000` (20 MiB), with
compatible `exynos,dpu_fb_handover`.

### What this changes in the port

The LTE UEFI package's 1200×1920 framebuffer geometry and the Wi-Fi
vendor DT's 1200×1920 HX8279D panel geometry agree. The vendor Wi-Fi
DT also independently confirms the panel power GPIO identities and
framebuffer handover reservation. This makes the LTE platform a stronger
source for the common display/SoC path, while leaving Wi-Fi board-specific
power, storage, USB and boot configuration to be verified separately.

Do not toggle those GPIOs or reinitialize DSI/DECON from HakiOS yet.
The vendor DT gives wiring and timing, but safe activation still depends
on establishing pinctrl ownership, regulator state, clock/power-domain
state, IOMMU mappings, and whether the bootloader has already initialized
the display. Preserve the existing framebuffer handover until a replacement
frame has been submitted and confirmed.

Primary vendor sources:
- https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/18ac31143afefd3225e46410179091c01ce29d0f/arch/arm64/boot/dts/exynos/dtbo/exynos7904-gta3xlwifi_common.dtsi
- https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/18ac31143afefd3225e46410179091c01ce29d0f/arch/arm64/boot/dts/exynos/dtbo/display-lcd_gta3xl_common.dtsi
- https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/18ac31143afefd3225e46410179091c01ce29d0f/arch/arm64/boot/dts/exynos/dtbo/exynos7885-rmem.dtsi

Status: vendor source configuration confirmed. No HakiOS display driver,
UEFI GOP, or physical display output has been tested.
