# SM-T510 built-in speaker audio port

## Target

Samsung Galaxy Tab A 10.1 (2019), SM-T510 / gta3xlwifi, Exynos 7904. Current requested scope: built-in left/right speakers only. Bluetooth and wired-headphone output are outside this task.

## Correct board-specific speaker path

The key source is the board overlay:
`arch/arm64/boot/dts/exynos/dtbo/exynos7904-gta3xlwifi_eur_open_03.dts`
in `gta3xlwifi-dev/android_kernel_gta3xlwifi`, audited at commit `18ac31143afefd3225e46410179091c01ce29d0f`.

That overlay overrides the common DTS speaker-amplifier choice. It deletes the common overlay's TFA98xx nodes and defines two Silicon Mitus SMA1301 amplifiers on I2C3:

- Right amp: `siliconmitus,sma1301`, address `0x1e`.
- Left amp: `siliconmitus,sma1301`, address `0x3e`.
- Both nodes specify `stereo-two-chip`; the overlay sets `init-vol = <0x32>`.
- The UAIF3 codec endpoints are `<&sma1301_amp_r 0 &sma1301_amp_l 0>`.
- UAIF3 CPU DAI is `<&abox 16>`.
- DAPM routes connect both amp playback widgets to `ABOX UAIF3 Playback` and the `SPK` endpoint.

The correct target speaker chain is therefore:

```
HakiOS PCM sink
    -> Exynos ABOX RDMA playback
    -> ABOX UAIF3 (DAI index 16)
    -> I2C3 dual SMA1301 amplifiers (0x1e right, 0x3e left)
    -> built-in speakers
```

Important source inconsistency: although the overlay filename is `eur_open_03`, its `model` property string says `EUR OPEN 02`. The device's previously reported boot properties identify EUR OPEN 03. The actual overlay contents explicitly replace TFA98xx with SMA1301, and the device defconfig enables `CONFIG_SND_SOC_SMA1301=y` and `CONFIG_SND_SOC_SMA1301_DUAL=y`. This is the best board-specific source match, but the live DT overlay selection should still be confirmed before enabling hardware writes.

The common `exynos7904-gta3xlwifi_common.dtsi` contains generic TFA98xx nodes, but the EUR OPEN 03 overlay deletes those nodes and supplies the SMA1301 pair. Do not port the generic common TFA route as the target's active speaker route.

## Separate COD3035X codec

The board overlay also defines COD3035X under the Exynos SPEEDY controller at address `0x03`. Its Linux driver uses Samsung ACPM CODECA endpoint `0x07`, not generic I2C. This is a separate codec path and is not the pair of speaker power amplifiers.

## HakiOS interface and reference

HakiOS exposes `hakios_audio_sink_t` through `hakios_audio_set_sink()`. The sink receives interleaved stereo signed 16-bit PCM at 48 kHz and must not block. The driver must feed a DMA ring asynchronously.

The closest existing HakiOS implementation is the Exynos ABOX driver for Galaxy S9:
https://github.com/Scion-Project/scion-kernel/blob/main/drivers/audio/abox/hakios.exynos_abox.c

That file is an Exynos 9810 / Galaxy S9 implementation and is not safe to copy as a working SM-T510 driver. Its clock, power-domain, pin, routing, DMA and amplifier setup must not be assumed to match Exynos 7904.

## Required port layers

1. **SM-T510 ABOX platform:** verify SFR/RDMA windows, power domain, clocks, pinctrl, interrupt path and SysMMU/IOMMU mode against the SM-T510 live device tree and kernel source.
2. **RDMA playback:** implement the ring buffer, DMA addressability/cache rules, descriptor/register programming, start/stop order, pointer accounting and underrun handling in XNU.
3. **UAIF3 serial link:** configure the board's actual UAIF3 format, sample width, channel count, bit clock and master/slave relationship. Do not copy S9 UAIF1 values.
4. **Dual SMA1301:** implement I2C3 access to addresses 0x1e and 0x3e, chip identification, reset/power sequencing, stereo-two-chip synchronization, register initialization, mute/volume and fault handling. Follow the target Linux driver's sequence and the board's init-vol property; do not guess register writes.
5. **HakiOS sink:** connect the verified DMA engine to `hakios_audio_sink_t`, with a bounded ring and non-blocking producer.
6. **Validation:** read-only identity/fault checks first, then muted link validation, then low-level test audio, followed by sustained playback and thermal/fault monitoring.

## Relevant Linux references

- ABOX controller and RDMA: `sound/soc/samsung/abox/`
- Exynos 7885 machine driver: `sound/soc/samsung/exynos7885_cod3035_multi.c`
- SMA1301 codec: `sound/soc/codecs/sma1301.c` and `sma1301.h`
- COD3035X separate codec: `sound/soc/codecs/cod3035x.c`
- Board-specific audio overlay: `arch/arm64/boot/dts/exynos/dtbo/exynos7904-gta3xlwifi_eur_open_03.dts`

## Current implementation status

- [x] Identified the board-specific speaker path: ABOX UAIF3 -> dual SMA1301.
- [x] Identified I2C3 addresses 0x1e (right) and 0x3e (left).
- [x] Identified UAIF3 DAI index 16 and speaker DAPM routes.
- [x] Confirmed the board overlay replaces the common TFA98xx nodes with SMA1301 nodes.
- [x] Separated the COD3035X SPEEDY codec from the speaker-amplifier path.
- [x] Located HakiOS's S9 ABOX implementation as an architectural reference only.
- [ ] Confirm live overlay selection and verify SM-T510 ABOX/UAIF3 MMIO, clocks, pins and DMA/IOMMU behaviour for HakiOS.
- [ ] Implement and build the Exynos 7904 ABOX/RDMA/UAIF3 driver.
- [ ] Implement dual SMA1301 I2C control and safe power/volume/fault handling.
- [ ] Connect the driver to HakiOS audio sink.
- [ ] Test playback on the actual SM-T510.

**This is a hardware-specific port map, not a completed driver. No working HakiOS speaker output is claimed and no untested driver should be enabled or flashed.**
