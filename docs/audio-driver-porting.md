# SM-T510 audio driver porting status

## Scope

The audio target for this device is:
- Built-in tablet speakers
- Wired headphone output, if the hardware exposes a supported analogue or digital audio path

Bluetooth and other wireless audio are out of scope.

## Confirmed device evidence

The live SM-T510 device tree contains an Exynos audio reserved-memory node:

- Node: `abox_rmem@0xE9400000`
- Compatible: `exynos,abox_rmem`
- Base: `0xE9400000`
- Size: `0x00400000` (4 MiB)

This confirms an Exynos audio-related reserved-memory region. It does **not** identify the audio codec, amplifier, bus topology, clocks, pin configuration, DSP firmware interface, or speaker routing.

The Android kernel and device tree are the next source of evidence for those details. The reserved-memory node alone is not a usable audio driver.

## HakiOS driver compatibility audit

HakiOS currently has audio driver sources under `drivers/audio/`, including:
- `hakios.audio.c`
- `hakios.adsp.c`
- `hakios.speaker.c`
- `hakios.sound.c`
- `hakios.guard.c`
- `hakios.mic.c`
- `hakios.virtio_sound.c`

The current `hakios.adsp.c` and `hakios.speaker.c` source comments identify their implementation as specific to the Qualcomm-based POCO X5 Pro (redwood). They rely on that phone's Qualcomm audio DSP/LPASS, TrustZone firmware-loading path, I2C topology, and Awinic AW88261 speaker amplifiers.

Those assumptions have not been shown to match the Samsung SM-T510 / Exynos 7904. These files must **not** be enabled or copied as an SM-T510 driver without a separate hardware port and verification. The VirtIO audio driver is for QEMU, not the tablet's physical speakers.

Reference HakiOS sources:
- https://github.com/wintrymichi/hackios/tree/main/drivers/audio
- https://github.com/wintrymichi/hackios/blob/main/drivers/audio/conf
- https://github.com/wintrymichi/hackios/blob/main/drivers/audio/hakios.adsp.c
- https://github.com/wintrymichi/hackios/blob/main/drivers/audio/hakios.speaker.c

## Implementation status

**Status: not implemented; hardware research only.**

No SM-T510-compatible HakiOS audio driver is included by this document. No audio config option is enabled for this device.

Before writing a native driver, identify from the SM-T510's own kernel source and device tree:
1. Exynos ABOX/audio-DSP integration and its supported firmware/boot protocol.
2. Audio codec and speaker amplifier part numbers.
3. I2S/TDM interface, clocks, GPIO/pinctrl, regulators, and I2C addresses.
4. Speaker and wired-headphone routing, including required amplifier/codec initialization.
5. Any required calibration or firmware, and its redistribution/licensing constraints.

Then implement the HakiOS/XNU-side driver against those verified details and test it without risking the device's boot partitions.

**Do not treat Linux Kconfig symbols or Linux ASoC drivers as drop-in HakiOS drivers.** They are useful hardware references, but HakiOS needs its own compatible driver implementation.
