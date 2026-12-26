# SM-T510 Exynos 7904 audio source map

## Device-specific source

Kernel repository:
- https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi
- Audited commit: `18ac31143afefd3225e46410179091c01ce29d0f`
- Defconfig: `arch/arm64/configs/exynos7885-gta3xlwifi_defconfig`

The device defconfig selects:
```
CONFIG_SND_SOC_SAMSUNG_EXYNOS7885=y
CONFIG_SND_SOC_SAMSUNG_EXYNOS7885_COD3035_MULTI=y
CONFIG_SND_SOC_SAMSUNG_ABOX=y
CONFIG_SND_SOC_COD3035X=y
```

## Actual built-in speaker chain

The board overlay `arch/arm64/boot/dts/exynos/dtbo/exynos7904-gta3xlwifi_common.dtsi` identifies:
- ABOX UAIF3 CPU DAI index 16.
- Right NXP TFA98xx speaker amplifier at I2C3 address 0x34.
- Left NXP TFA98xx speaker amplifier at I2C3 address 0x35.
- Both amplifier DAI endpoints are routed to ABOX UAIF3 playback and the SPK endpoint.

The resulting speaker chain is:
`ABOX RDMA -> UAIF3 -> TFA98xx right/left -> built-in speakers`.

The same overlay separately defines COD3035X under SPEEDY at address 0x03. Its Linux register transport uses Samsung ACPM CODECA endpoint 0x07. COD3035X is not the pair of speaker amplifiers.

## Relevant Linux references

- ABOX controller and RDMA: `sound/soc/samsung/abox/`
- Exynos 7885 machine driver: `sound/soc/samsung/exynos7885_cod3035_multi.c`
- COD3035X codec: `sound/soc/codecs/cod3035x.c`
- ACPM MFD transport: `drivers/soc/samsung/acpm/acpm_mfd.c`
- NXP amplifier implementation: `sound/soc/codecs/tfa9872/` and `sound/soc/codecs/tfa9896/`
- Board audio overlay: `arch/arm64/boot/dts/exynos/dtbo/exynos7904-gta3xlwifi_common.dtsi`

The generic SoC DTS contains an Exynos 7885-family ABOX SFR window at 0x14A50000 and RDMA windows starting at 0x14A51000. Treat these as source-tree reference addresses until confirmed against the SM-T510's live device tree and hardware.

## Porting boundary

These Linux ALSA/ASoC drivers are references, not HakiOS/XNU drivers. The HakiOS sink accepts non-blocking 48 kHz stereo signed 16-bit PCM. A native port needs XNU-side ABOX power/clock/pinctrl/MMIO and DMA support, UAIF3 configuration, I2C3 TFA98xx access, correct amplifier firmware/container profiles, and a bounded audio ring.

The HakiOS Galaxy S9 Exynos ABOX driver is useful as an architectural reference only. It uses a different SoC and board route and must not be enabled unchanged.

## Status

- [x] Device-specific Linux audio configuration located.
- [x] Actual SM-T510 speaker route and two amplifier addresses identified.
- [x] COD3035X role separated from the speaker amplifier route.
- [x] HakiOS audio sink contract identified.
- [ ] Port Exynos 7904 ABOX/RDMA/UAIF3 to XNU.
- [ ] Port I2C3 TFA98xx access and correct amp profile loading.
- [ ] Build and test speaker playback on SM-T510.

**No working HakiOS speaker driver is claimed yet.**
