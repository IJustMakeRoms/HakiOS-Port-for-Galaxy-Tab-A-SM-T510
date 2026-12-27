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


## I2C4 clock-gate register reference

The Exynos7885 CMUCAL SFR table defines the PERI SFR block at
`0x10010000`. Its `QCH_CON_LBLK_PERIC_QCH_I2C4` register is at
offset `0x3028`, giving physical address `0x10013028`. The matching
SFR access definitions place `ENABLE` at bit 0 and `CLOCK_REQ` at
bit 1. The clock-framework declaration connects `GATE_I2C4` to this
QCH and names `UMUX_CLKCMU_PERI_BUS` as its parent. The I2C4 device
tree also requests `clk_peric_i2c4` as its rate clock.

These values identify the register, but do not establish a safe standalone
write sequence. The Samsung clock framework handles the QCH handshake and
parent/rate configuration. HakiOS must implement or reuse a proper clock
controller backend before touching this register. The new
`drivers/scsc/exynos7904_i2c4_clock_map.h` is a read-only reference map,
not an enabled clock driver.


### QCH expiry field correction

Samsung's Exynos7885 SFR access table shows the I2C4 QCH register also
has an expiry-value field at bits 16..25 (10 bits). The earlier short map
listed only ENABLE and CLOCK_REQ; that was incomplete. The map header now
includes the expiry field and a pure value-builder for host-side
verification. It does not perform MMIO writes or implement the complete
Samsung clock-framework handshake.


## Exynos TOP GPIO map for touchscreen I2C4

The board DTS places the TOP pin controller at `0x139B0000`. The
Exynos7885 pinctrl driver maps GPP4 as a six-pin bank at offset `0x0a0`.
The I2C4 pinctrl group selects GPP4-1 and GPP4-0, alternate function 2,
pull setting 3 (pull-up), drive setting 0. The bank's standard register
layout is CON/DAT/PUD/DRV at offsets 0x0/0x4/0x8/0xc from its bank base.

The new `drivers/scsc/exynos7904_i2c4_gpio_map.h` records those addresses
and field positions for review and host tests. It deliberately does not
write the registers. The remaining integration must preserve unrelated
pins in each shared register and use verified MMIO mapping, locking and
read-modify-write semantics before any hardware configuration.


## Touchscreen interrupt GPIO (ALIVE GPA0-0)

The touchscreen DTS node assigns `stm,irq_gpio = <&gpa0 0 0>` and
configures the pin with `attn_irq`: GPA0-0, function 0xf (external
interrupt), no pull. The ALIVE pin controller is at `0x11CB0000`.
The Exynos7885 pin-bank table places GPA0 at offset `0x40`, so its
GPIO bank registers follow the same CON/DAT/PUD/DRV layout at
`0x11CB0040` through `0x11CB004c`.

The GPA0 node is an interrupt controller with an 8-pin linear domain.
The Samsung driver creates a GPIO-to-virtual-IRQ mapping for GPA0-0;
therefore the touchscreen IRQ is **not** a fixed GIC IRQ number to
hardcode. HakiOS must implement the ALIVE EINT parent handling, pin
mapping, trigger configuration and interrupt acknowledge path before
the ST FTS driver can receive events. The DTS `stm,irq_type = <8200>`
is retained as vendor metadata and is not translated here into a
hardware trigger value.

This map is descriptive only. It performs no MMIO writes and does not
claim that touchscreen interrupts work.



## ALIVE wakeup external interrupt controller

Correction: GPA0 is declared as an EINTW (wakeup) bank in the Exynos7885 pinctrl source. It uses the Exynos7 wakeup-EINT offsets: CON 0x700, MASK 0x900, and PEND 0xA00. With ALIVE base 0x11CB0000, the addresses are 0x11CB0700, 0x11CB0900, and 0x11CB0A00. The 0xB08 service register belongs to the separate GPIO-EINT demultiplexing path and is not part of this GPA0 wakeup register map.

GPA0 has eight interrupt pins. Each trigger field is four bits; the Samsung driver encodes low/high level as 0/1 and falling/rising/both edges as 2/3/4. MASK uses one bit per pin. PEND is write-one-to-clear, so acknowledgement writes only the selected pin bit; it must not use read/modify/write.

The board DTS gives GPA0 individual interrupt specifiers and separately declares GIC SPI 16 as the parent for muxed wakeup banks. Samsung's driver maps GPA0 individual lines through its interrupt domain and installs a chained handler. HakiOS still needs a compatible interrupt domain/parent-IRQ implementation before the touchscreen line can be enabled. The vendor irq_type value remains unconverted.

The header now contains pure register-transform helpers for trigger fields, mask/unmask, and W1C acknowledgement. They do not access hardware and are not an installed interrupt handler.

## PERI parent-clock register trace

The Samsung Exynos7885 CMUCAL source resolves the parent path one level
further. The CMU SFR block is based at `0x12060000`; the PERI bus
mux, divider and gate are listed at offsets `0x1058`, `0x1874`
and `0x207c`, respectively. Their physical addresses are therefore:

- PERI bus mux: `0x12061058`
- PERI bus divider: `0x12061874`
- PERI bus gate: `0x1206207c`

The separate PERI user-mux SFR block is based at `0x10010000`.
Its CON0 and CON2 registers are at offsets `0x0100` and `0x0108`,
giving `0x10010100` and `0x10010108`.

CMUCAL describes the PERI bus user mux parents as `OSCCLK_PERI` and
`CLKCMU_PERI_BUS`. The bus mux is separately represented by
`MUX_CLKCMU_PERI_BUS`, with a divider and gate represented by
`CLKCMU_PERI_BUS`. This confirms that the I2C4 rate path depends on
both a user mux and the CMU PERI bus clock tree, not just the I2C4 QCH.

Important limitation: the source metadata identifies the SFR addresses,
clock graph and named control fields, but this map does not yet establish
the live parent selection, actual oscillator/PLL rate, divider field
encoding, or a safe programming sequence for HakiOS. Those values must
come from the matching CMUCAL field definitions and the device's live
clock state. Do not write these registers based on addresses alone.
No clock driver or touchscreen hardware support is enabled by this map.
