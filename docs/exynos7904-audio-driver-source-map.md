# SM-T510 Exynos 7904 audio source map

## Device-specific source

Kernel repository:
- https://github.com/gta3xlwifi-dev/android_kernel_gta3xlwifi
- Audited commit: `18ac31143afefd3225e46410179091c01ce29d0f`
- Device defconfig: `arch/arm64/configs/exynos7885-gta3xlwifi_defconfig`

The device defconfig selects:
```
CONFIG_SND_SOC_SAMSUNG_EXYNOS7885=y
CONFIG_SND_SOC_SAMSUNG_EXYNOS7885_COD3035_MULTI=y
CONFIG_SND_SOC_SAMSUNG_ABOX=y
CONFIG_SND_SOC_COD3035X=y
CONFIG_SND_SOC_SMA1301=y
CONFIG_SND_SOC_SMA1301_DUAL=y
```

## Actual built-in speaker chain

The board-specific overlay `arch/arm64/boot/dts/exynos/dtbo/exynos7904-gta3xlwifi_eur_open_03.dts` overrides the common TFA98xx setup. It deletes `tfa98xx@34` and `tfa98xx@35`, then defines:
- Right `siliconmitus,sma1301` at I2C3 address `0x1e`.
- Left `siliconmitus,sma1301` at I2C3 address `0x3e`.
- Both with `stereo-two-chip`; `init-vol = <0x32>`.
- UAIF3 CPU DAI index 16, codec endpoints `sma1301_amp_r` and `sma1301_amp_l`.
- DAPM playback routes connect both amplifiers to ABOX UAIF3 and the SPK endpoint.

Thus the target speaker chain is:
`ABOX RDMA -> UAIF3 -> dual SMA1301 -> built-in speakers`.

The overlay filename says EUR OPEN 03, while its model string says EUR OPEN 02. The device previously reported EUR OPEN 03 boot properties. The board-specific overlay contents and defconfig support SMA1301 dual; live overlay selection remains to be verified.

## Separate codec path

COD3035X is separately declared under SPEEDY at address 0x03. Its Linux driver uses Samsung ACPM CODECA endpoint 0x07. It is not the pair of speaker amplifiers. The common DTS TFA98xx nodes are overridden by the board-specific EUR OPEN 03 overlay and must not be treated as the active speaker path.

## Relevant Linux references

- ABOX controller and RDMA: `sound/soc/samsung/abox/`
- Exynos 7885 machine driver: `sound/soc/samsung/exynos7885_cod3035_multi.c`
- SMA1301 codec: `sound/soc/codecs/sma1301.c` and `sma1301.h`
- COD3035X codec: `sound/soc/codecs/cod3035x.c`
- Board overlay: `arch/arm64/boot/dts/exynos/dtbo/exynos7904-gta3xlwifi_eur_open_03.dts`

The generic SoC DTS contains an Exynos 7885-family ABOX SFR window at 0x14A50000 and RDMA windows starting at 0x14A51000. Treat these as source-tree references until confirmed against the SM-T510's live device tree and hardware.

## HakiOS porting boundary

HakiOS's audio sink accepts non-blocking 48 kHz stereo signed 16-bit PCM. A native port needs XNU-side ABOX power/clock/pinctrl/MMIO and DMA support, UAIF3 configuration, I2C3 support for the dual SMA1301 amplifiers, and a bounded audio ring. Linux ALSA/ASoC drivers are hardware references, not HakiOS drivers.

The HakiOS Galaxy S9 Exynos ABOX driver is useful as an architectural reference only. Its SoC and board route differ, so it must not be enabled unchanged.

## Status

- [x] Device-specific Linux audio configuration located.
- [x] Actual board-overlay speaker route and dual SMA1301 addresses identified.
- [x] COD3035X role separated from the speaker amplifier route.
- [x] HakiOS audio sink contract identified.
- [ ] Confirm live overlay selection and SM-T510 ABOX/UAIF3 register/clock/pin/DMA details.
- [ ] Port Exynos 7904 ABOX/RDMA/UAIF3 to XNU.
- [ ] Port I2C3 and dual SMA1301 control.
- [ ] Build and test speaker playback on SM-T510.

**No working HakiOS speaker driver is claimed yet.**
