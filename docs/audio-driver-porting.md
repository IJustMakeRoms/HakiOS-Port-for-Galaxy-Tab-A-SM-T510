# SM-T510 built-in speaker audio port

## Target

Samsung Galaxy Tab A 10.1 (2019), SM-T510 / gta3xlwifi, Exynos 7904. Current requested scope: built-in left/right speakers only. Bluetooth and wired-headphone output are outside this task.

## Correct speaker hardware path

The device-specific board overlay is `arch/arm64/boot/dts/exynos/dtbo/exynos7904-gta3xlwifi_common.dtsi` in the SM-T510 kernel repository, audited at commit `18ac31143afefd3225e46410179091c01ce29d0f`.

It identifies the physical speaker path as:

```
HakiOS PCM sink
    -> Exynos ABOX RDMA playback
    -> ABOX UAIF3 (DAI index 16)
    -> left/right NXP TFA98xx speaker amplifiers
    -> built-in speakers
```

Board-overlay facts:
- `sound-dai = <&abox 16>` is the CPU DAI for `uaif@3`.
- The codec side of UAIF3 is `<&tfa98xx_r 0 &tfa98xx_l 0>`.
- Right amplifier: `nxp,tfa98xx`, I2C3 address `0x34`.
- Left amplifier: `nxp,tfa98xx`, I2C3 address `0x35`.
- DAPM routes connect both amplifier playback widgets to `ABOX UAIF3 Playback` and the `SPK` endpoint.
- The same overlay defines a separate COD3035X codec under the Exynos SPEEDY controller at address `0x03`; it is not the pair of speaker power amplifiers.

The SoC device tree describes the Exynos 7885-family ABOX SFR window at `0x14A50000`, with RDMA windows beginning at `0x14A51000). This is a source-tree reference, not yet a verified HakiOS MMIO mapping for the tablet. The board overlay and live DT still need to be reconciled before any register writes.

## HakiOS interfaces and reference

HakiOS exposes `hakios_audio_sink_t` through `hakios_audio_set_sink()`. The sink receives interleaved stereo signed 16-bit PCM at 48 kHz and must not block. The driver must therefore feed a DMA ring asynchronously and report only frames it can accept.

The closest existing HakiOS implementation is the Exynos ABOX driver for Galaxy S9 in:
https://github.com/Scion-Project/scion-kernel/blob/main/drivers/audio/abox/hakios.exynos_abox.c

That file is an Exynos 9810 / Galaxy S9 implementation and is not safe to copy as a working SM-T510 driver. Its S9 clock, power-domain, pin, routing, DMA and amplifier setup must not be assumed to match Exynos 7904.

## Required port layers

1. **SM-T510 ABOX platform:** map and validate the correct SFR/RDMA windows, power domain, clocks, pinctrl, interrupt path and SysMMU/IOMMU mode from the SM-T510 device tree and kernel source.
2. **RDMA playback:** implement the ring buffer, DMA addressability/cache rules, descriptor/register programming, start/stop order, pointer accounting and underrun handling in XNU.
3. **UAIF3 serial link:** configure the board's actual UAIF3 format, sample width, channel count, bit clock and master/slave relationship. Do not copy S9 UAIF1 values.
4. **Two TFA98xx amplifiers:** implement I2C3 access for addresses 0x34 and 0x35, identify each chip, load the correct board/container profile and apply safe power, mute, fault-monitor and volume sequencing. The generic `nxp,tfa98xx` compatible does not establish the exact silicon revision or provide the required firmware/profile data by itself.
5. **HakiOS sink:** connect the verified DMA engine to `hakios_audio_sink_t`, with a bounded ring and non-blocking producer.
6. **Validation:** read-only identity/fault checks first, then muted link validation, then low-level test audio, followed by sustained playback and thermal/fault monitoring.

## Separate COD3035X path

The overlay also declares `codec,cod3035x` under `speedy@11CE0000`, with `reg = <0x03>`. The Linux codec driver accesses it through Samsung ACPM's CODECA endpoint (`ACPM_ADDR_CODECA = 0x07`), not generic I2C. This codec is relevant to the wider audio system, but it is not the pair of UAIF3 speaker amplifiers. Do not substitute COD3035X register writes for TFA98xx speaker control.

## Current implementation status

- [x] Identified the actual SM-T510 speaker path: ABOX UAIF3 -> two NXP TFA98xx amplifiers.
- [x] Identified amplifier bus and addresses: I2C3 0x34 (right), 0x35 (left).
- [x] Identified UAIF3 DAI index 16 and speaker DAPM routes.
- [x] Separated the COD3035X SPEEDY codec from the speaker-amplifier path.
- [x] Located HakiOS's S9 ABOX implementation as an architectural reference only.
- [ ] Verify live SM-T510 ABOX/UAIF3 MMIO, clocks, pins and DMA/IOMMU behaviour for HakiOS.
- [ ] Implement and build the Exynos 7904 ABOX/RDMA/UAIF3 driver.
- [ ] Implement I2C3 TFA98xx control and obtain/validate the correct left/right amplifier profiles.
- [ ] Connect the driver to HakiOS audio sink.
- [ ] Test playback on the actual SM-T510.

**This is a hardware-specific port map, not a completed driver. No working HakiOS speaker output is claimed and no untested driver should be enabled or flashed.**
