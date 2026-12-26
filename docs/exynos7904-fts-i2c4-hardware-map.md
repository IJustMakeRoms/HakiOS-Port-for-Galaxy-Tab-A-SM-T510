# SM-T510 touchscreen I2C4 hardware mapping

Source: Samsung device kernel commit
18ac31143afefd3225e46410179091c01ce29d0f.

The touchscreen node in
arch/arm64/boot/dts/exynos/dtbo/exynos7904-gta3xlwifi_common.dtsi
is a child of &i2c_4, at 7-bit address 0x49. The Exynos7885 base
description resolves &i2c_4 to the standard Samsung S3C2440-compatible
controller at physical base 0x13870000, register window 0x100, IRQ
specifier <0 252 0>, clock gate GATE_I2C4. The tablet common DTSI enables
this controller and sets its maximum bus frequency to 400 kHz.

The corresponding pinctrl group is i2c4_bus in
arch/arm64/boot/dts/exynos/dtbo/exynos7885-pinctrl.dtsi:
- GPP4-1
- GPP4-0
- alternate function 2
- pull-up configuration

The pinctrl source lists the pair but does not explicitly label which
member is SDA versus SCL. Preserve that distinction as unresolved until
the controller/pinctrl binding or board measurements confirm it.

Touch interrupt is separately described as GPA0-0 with pin function 0xf
and IRQ type 8200 in the tablet common DTSI. The touchscreen rails are
tsp_dvdd and tsp_avdd, controlled by GPG3-3 and GPG3-2 respectively in
the same board description.

## Port implications

This is not the HSI2C4 block at 0x13920000. The touchscreen uses the
standard I2C4 controller at 0x13870000. Do not use HSI2C4 register
definitions or the unrelated GPC2 pins.

HakiOS's existing board/i2c_gpio.h is a Qualcomm-oriented GPIO bit-bang
helper and cannot be used as-is for Exynos GPP4. A real port needs:
1. Exynos pinmux/GPIO control for GPP4 and GPA0.
2. GATE_I2C4 clock setup and the S3C2440-compatible controller backend.
3. Controller interrupt or bounded polling, with bounded timeout and
   cleanup on every error.
4. GPIO/pinctrl setup for the FTS attention line and safe regulator
   sequencing for tsp_dvdd/tsp_avdd.

No MMIO has been written and no bus transaction has been attempted by
this documentation change. Addresses and signal mapping must be checked
against the final merged DTB and board revision before enabling writes.
