# Exynos 7904 S3C-compatible I2C4 register map

The SM-T510 touchscreen is attached to standard I2C4, not HSI2C4.
The Exynos7885-compatible base DTS describes I2C4 at 0x13870000,
with a 0x100-byte register window and SPI interrupt 252. The board
DTS enables it and configures up to 400 kHz.

The Samsung kernel's i2c-s3c2410 driver defines the register offsets:
CON 0x00, STAT 0x04, ADD 0x08, DS 0x0c and LC 0x10. This port records
those offsets and the relevant control/status bits in
drivers/scsc/exynos7904_s3c_i2c.h.

Important: these definitions are not yet a complete controller driver.
The clock framework's GATE_I2C4 identifier is a clock-framework ID,
not a physical MMIO address. The HakiOS port still needs the correct
Exynos clock-controller mapping and rate, Exynos pinctrl/GPIO register
mapping for GPP4, a bounded polling or interrupt path, and a tested
transaction sequence before any controller writes are enabled.

Do not substitute the Qualcomm TLMM helper or the Exynos HSI2C4 block.
Do not assume the order of GPP4-1 and GPP4-0 means SDA/SCL without
checking the Samsung pinctrl/controller binding.
