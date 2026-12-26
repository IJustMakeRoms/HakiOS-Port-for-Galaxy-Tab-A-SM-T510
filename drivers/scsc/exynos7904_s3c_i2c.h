#ifndef HAKIOS_EXYNOS7904_S3C_I2C_H
#define HAKIOS_EXYNOS7904_S3C_I2C_H
#include <stdint.h>

/* Samsung S3C2440-compatible I2C controller register map.
 * SM-T510 I2C4 physical base: 0x13870000, size: 0x100.
 * Offsets and bit definitions match Samsung's i2c-s3c2410 driver.
 */
#define EXYNOS7904_I2C_REG_CON       0x00u
#define EXYNOS7904_I2C_REG_STAT      0x04u
#define EXYNOS7904_I2C_REG_ADD       0x08u
#define EXYNOS7904_I2C_REG_DS        0x0cu
#define EXYNOS7904_I2C_REG_LC        0x10u

#define EXYNOS7904_I2C_CON_ACKEN     (1u << 7)
#define EXYNOS7904_I2C_CON_TXDIV_512 (1u << 6)
#define EXYNOS7904_I2C_CON_IRQEN     (1u << 5)
#define EXYNOS7904_I2C_CON_IRQPEND   (1u << 4)
#define EXYNOS7904_I2C_CON_SCALE(v)  ((uint32_t)(v) & 0x0fu)

#define EXYNOS7904_I2C_STAT_MASTER_RX (2u << 6)
#define EXYNOS7904_I2C_STAT_MASTER_TX (3u << 6)
#define EXYNOS7904_I2C_STAT_START     (1u << 5)
#define EXYNOS7904_I2C_STAT_TXRXEN    (1u << 4)
#define EXYNOS7904_I2C_STAT_ARBITR    (1u << 3)
#define EXYNOS7904_I2C_STAT_LASTBIT   (1u << 0)

#define EXYNOS7904_I2C_LC_SDA_DELAY(v) ((uint32_t)(v) & 0x03u)
#define EXYNOS7904_I2C_LC_FILTER_ON    (1u << 2)

/* Board facts verified from the SM-T510 device tree. */
#define EXYNOS7904_TOUCH_I2C4_BASE    0x13870000u
#define EXYNOS7904_TOUCH_I2C4_SIZE    0x100u
#define EXYNOS7904_TOUCH_I2C4_IRQ     252u
#define EXYNOS7904_TOUCH_I2C4_ADDR    0x49u

_Static_assert(EXYNOS7904_I2C_REG_CON == 0x00u, "I2C CON offset");
_Static_assert(EXYNOS7904_I2C_REG_STAT == 0x04u, "I2C STAT offset");
_Static_assert(EXYNOS7904_I2C_REG_ADD == 0x08u, "I2C ADD offset");
_Static_assert(EXYNOS7904_I2C_REG_DS == 0x0cu, "I2C DS offset");
_Static_assert(EXYNOS7904_I2C_REG_LC == 0x10u, "I2C LC offset");
#endif
