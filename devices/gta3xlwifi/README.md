# Samsung Galaxy Tab A 10.1 (2019) — gta3xlwifi

## Hardware
- Model: Samsung SM-T510 (Wi-Fi)
- SoC: Samsung Exynos 7904
- CPU: ARM Cortex-A73 and Cortex-A53 cores
- GPU: ARM Mali-G71 MP2
- Display: 1200 × 1920
- Touchscreen: Samsung `sec_touchscreen`, I²C device `9-0049`
- Touchscreen driver reported by the running device: `fts_touch`

## Port status
This is a hardware research and porting project. It is not a bootable HakiOS image.

| Component | Status |
|---|---|
| UEFI / boot chain | Not ported |
| XNU platform support | Not ported |
| Display | Not ported |
| Touchscreen | Hardware identified; HakiOS driver not ported |
| CPU / clocks | Hardware identified; HakiOS support unverified |
| Mali GPU | No compatible HakiOS driver identified |
| Storage | Not ported |
| Wi-Fi / Bluetooth | Not ported |
| Audio | Not ported |

## Important compatibility note
The existing HakiOS reference drivers inspected so far do not establish support for this Exynos 7904 device. Qualcomm-specific drivers cannot be enabled as substitutes for Exynos or Mali hardware.

Do not treat configuration entries as driver implementations. A component should only be marked supported after its driver is ported, built, and tested on this device.

## Next engineering milestones
1. Identify a viable ARM64 UEFI boot path for the SM-T510.
2. Establish the exact Exynos 7904 device-tree and interrupt, clock, and memory requirements.
3. Port the minimum platform support needed to reach an early diagnostic boot.
4. Port and test display, input, storage, networking, audio, and Mali support individually.

No flashable image is provided by this repository at this stage.

## HakiOS native board package

The initial HakiOS-native package is now present beside the device research:

- `board.dts`: identifies `gta3xlwifi` and leaves all hardware features
  disabled for a conservative first boot.
- `soc.dtsi`: records the Exynos 7904 platform window, GICv2 register
  addresses, eight-core MPIDR table, small-core mask, and SMC PSCI method.

These are source-derived candidate platform values, not a claim that the
tablet has booted HakiOS. The board file intentionally does not set
`loader { fb-base = ...; }`: the Linux reserved framebuffer at
`0xEC000000` is not proof of the address UEFI GOP would report. See
`docs/uefi-compatibility-audit.md` for the exact matching requirement.

The package still needs validation with the HakiOS board checker and a
verified boot/firmware handoff before it can be considered boot-ready.

