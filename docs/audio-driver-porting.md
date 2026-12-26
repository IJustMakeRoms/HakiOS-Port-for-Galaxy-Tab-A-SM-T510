# SM-T510 built-in speaker audio port

## Selected scope

The current target is **built-in tablet speaker playback** on the Samsung Galaxy Tab A SM-T510 (gta3xlwifi, Exynos 7904). Bluetooth and wired-headphone output are not part of this task unless requested separately.

## Confirmed device-specific Linux reference

The SM-T510 kernel defconfig selects:

```
CONFIG_SND_SOC_SAMSUNG_EXYNOS7885=y
CONFIG_SND_SOC_SAMSUNG_EXYNOS7885_COD3035_MULTI=y
CONFIG_SND_SOC_SAMSUNG_ABOX=y
CONFIG_SND_SOC_COD3035X=y
```

Relevant source files in the SM-T510 kernel tree:

- `sound/soc/samsung/abox/` — Exynos ABOX controller and playback DMA.
- `sound/soc/samsung/exynos7885_cod3035_multi.c` — device-family machine/routing driver.
- `sound/soc/codecs/cod3035x.c` and `cod3035x.h` — COD3035X codec control.

These Linux ALSA/ASoC files are hardware references only. They cannot be compiled unchanged into HakiOS/XNU.

## HakiOS reference inspected

Scion's HakiOS source contains `drivers/audio/abox/hakios.exynos_abox.c`, an Exynos ABOX playback implementation for the Galaxy S9 (Exynos 9810).

It is **not a drop-in SM-T510 driver**. Its documented signal path is RDMA0 -> SPUS -> SIFS1 -> UAIF1 -> two MAX98512 amplifiers. Its register addresses, clocks, pin mux, power-domain sequence, memory assumptions, and amplifier hook are S9-specific. The SM-T510's configured codec is COD3035X, not MAX98512. Copying the S9 file or enabling its existing config would not establish SM-T510 speaker support and could access incorrect hardware.

Reference:
https://github.com/Scion-Project/scion-kernel/blob/main/drivers/audio/abox/hakios.exynos_abox.c

## Required native port

The SM-T510 implementation must be device-specific and split into verified layers:

1. **ABOX platform layer:** establish SM-T510 ABOX register base, power domain, ACPM/clock control, interrupt routing, pin mux, and DMA/IOMMU behaviour from the SM-T510 device tree and matching kernel source.
2. **Playback engine:** port the ABOX RDMA playback path, buffer ownership, cache maintenance, DMA addressing, start/stop sequencing, and completion handling to XNU.
3. **COD3035X codec:** implement its actual control transport, power supplies, reset/enable sequencing, register setup, and speaker DAPM/routing sequence. The Linux codec source uses Samsung-specific power/management interfaces; a generic I2C register writer is not enough.
4. **HakiOS audio sink:** connect the verified playback engine to HakiOS's `hakios_audio_sink_t` interface and its 48 kHz stereo signed 16-bit PCM stream.
5. **Hardware validation:** first perform a conservative codec identification/read-only probe, then a muted playback-path test, then low-level test tone and normal audio. Verify no underruns, overcurrent, thermal faults, or unexpected register readbacks.

## Current implementation status

- [x] Confirmed SM-T510 Exynos ABOX + COD3035X Linux configuration.
- [x] Located SM-T510 ABOX RDMA, machine-driver, and COD3035X source files.
- [x] Located an existing HakiOS Exynos ABOX implementation for Galaxy S9.
- [x] Audited why the S9 implementation is not directly compatible with SM-T510.
- [ ] Verify SM-T510 ABOX register map, clocks, interrupts, and power sequence for XNU.
- [ ] Implement SM-T510 ABOX playback engine.
- [ ] Implement COD3035X codec and speaker routing.
- [ ] Connect the sink to HakiOS audio.
- [ ] Build and test on the actual SM-T510.

**No SM-T510 HakiOS speaker driver has been implemented or tested yet. No working audio is claimed.** Do not flash or enable the S9 driver as a substitute.
