# SM-T510 Exynos 7904 audio driver source map

## Device-specific Linux reference discovered

The kernel repository used for this audit is:

- Repository: https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi
- Audited commit: `18ac31143afefd3225e46410179091c01ce29d0f`
- Device defconfig: `arch/arm64/configs/exynos7885-gta3xlwifi_defconfig`

That defconfig selects the Samsung Exynos 7885-family audio stack:

```
CONFIG_SND_SOC_SAMSUNG_EXYNOS7885=y
CONFIG_SND_SOC_SAMSUNG_EXYNOS7885_COD3035_MULTI=y
CONFIG_SND_SOC_SAMSUNG_ABOX=y
CONFIG_SND_SOC_COD3035X=y
```

This is much stronger evidence than the ABOX reserved-memory node alone. It identifies the Linux machine-driver path and codec family used by this device kernel configuration.

## Relevant Linux source files

- ABOX controller: `sound/soc/samsung/abox/`
- Exynos 7885 machine driver: `sound/soc/samsung/exynos7885_cod3035_multi.c`
- COD3035X codec driver: `sound/soc/codecs/cod3035x.c`
- COD3035X codec definitions: `sound/soc/codecs/cod3035x.h`
- Samsung ASoC configuration: `sound/soc/samsung/Kconfig`
- Samsung ASoC build rules: `sound/soc/samsung/Makefile`
- ABOX configuration and build rules: `sound/soc/samsung/abox/Kconfig` and `sound/soc/samsung/abox/Makefile`

Pinned source links:

- [Device defconfig](https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/18ac31143afefd3225e46410179091c01ce29d0f/arch/arm64/configs/exynos7885-gta3xlwifi_defconfig)
- [Exynos 7885 COD3035 multi-codec machine driver](https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/18ac31143afefd3225e46410179091c01ce29d0f/sound/soc/samsung/exynos7885_cod3035_multi.c)
- [COD3035X codec driver](https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/18ac31143afefd3225e46410179091c01ce29d0f/sound/soc/codecs/cod3035x.c)
- [COD3035X codec header](https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/blob/18ac31143afefd3225e46410179091c01ce29d0f/sound/soc/codecs/cod3035x.h)
- [Samsung ABOX driver directory](https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi/tree/18ac31143afefd3225e46410179091c01ce29d0f/sound/soc/samsung/abox)

## What this means for HakiOS

The likely hardware audio chain to port is:

1. Exynos ABOX audio controller and its DMA / interrupt / shared-memory interfaces.
2. Exynos 7885 machine routing and clock configuration.
3. Samsung COD3035X codec control and audio paths.
4. HakiOS/XNU audio output integration for the tablet speakers and wired headset path.

The exact board routing, codec instance count, regulator and GPIO settings, and wired-headphone routing still need verification against the SM-T510's own device tree and running system. The `_MULTI` config name alone does not prove how many physical codecs are fitted.

## Porting boundary

These are Linux ALSA/ASoC drivers. They are **hardware references**, not HakiOS drivers and cannot be compiled unchanged into HakiOS/XNU. HakiOS needs a native implementation of the required hardware access, DMA, interrupts, clocks, power sequencing, codec register interface, and audio data path.

Do not enable the Qualcomm POCO X5 Pro HakiOS ADSP or AW88261 speaker drivers for this Samsung device. Do not enable QEMU VirtIO audio as a physical tablet driver.

## Current status

- [x] Device-specific Linux audio configuration located.
- [x] Exynos ABOX driver family located.
- [x] Exynos 7885 COD3035 multi-codec machine driver located.
- [x] COD3035X codec driver located.
- [ ] Confirm exact SM-T510 device-tree audio nodes and board wiring.
- [ ] Port ABOX access and data transport to HakiOS/XNU.
- [ ] Port COD3035X codec control.
- [ ] Implement tablet speaker and wired headset routing.
- [ ] Build, boot, and test on SM-T510.

**No working HakiOS audio driver is claimed by this source map.** A driver is only working once it builds against HakiOS, binds to the correct SM-T510 hardware, and successfully plays audio on the actual tablet.
