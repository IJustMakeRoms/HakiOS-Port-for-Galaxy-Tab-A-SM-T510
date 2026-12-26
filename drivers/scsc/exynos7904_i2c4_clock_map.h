#ifndef HAKIOS_EXYNOS7904_I2C4_CLOCK_MAP_H
#define HAKIOS_EXYNOS7904_I2C4_CLOCK_MAP_H
#include <stdint.h>

/*
 * Read-only reference map for the SM-T510 I2C4 clock gate.
 * Samsung Exynos7885 CMUCAL source identifies PERI at 0x10010000,
 * QCH_CON_LBLK_PERIC_QCH_I2C4 at PERI+0x3028, with ENABLE at bit 0
 * and CLOCK_REQ at bit 1.
 *
 * These constants are NOT permission to write the QCH register directly.
 * Samsung's clock framework coordinates QCH handshakes and the parent
 * UMUX_CLKCMU_PERI_BUS rate. HakiOS still needs a safe clock backend.
 */
#define EXYNOS7904_PERI_SFR_BASE             0x10010000u
#define EXYNOS7904_I2C4_QCH_OFFSET           0x3028u
#define EXYNOS7904_I2C4_QCH_PHYS             (EXYNOS7904_PERI_SFR_BASE + EXYNOS7904_I2C4_QCH_OFFSET)
#define EXYNOS7904_I2C4_QCH_ENABLE           (1u << 0)
#define EXYNOS7904_I2C4_QCH_CLOCK_REQ        (1u << 1)
#define EXYNOS7904_I2C4_QCH_EXPIRE_SHIFT     16u
#define EXYNOS7904_I2C4_QCH_EXPIRE_WIDTH     10u
#define EXYNOS7904_I2C4_QCH_EXPIRE_MASK      (0x3ffu << EXYNOS7904_I2C4_QCH_EXPIRE_SHIFT)
#define EXYNOS7904_I2C4_QCH_EXPIRE(v) \
    ((((uint32_t)(v)) & 0x3ffu) << EXYNOS7904_I2C4_QCH_EXPIRE_SHIFT)

/* Pure value builder. This does not access hardware. */
static inline uint32_t exynos7904_i2c4_qch_value(uint32_t enable,
                                                 uint32_t clock_req,
                                                 uint32_t expire)
{
    return (enable ? EXYNOS7904_I2C4_QCH_ENABLE : 0u) |
           (clock_req ? EXYNOS7904_I2C4_QCH_CLOCK_REQ : 0u) |
           EXYNOS7904_I2C4_QCH_EXPIRE(expire);
}
#define EXYNOS7904_I2C4_PARENT_CLOCK_NAME    "UMUX_CLKCMU_PERI_BUS"
#define EXYNOS7904_I2C4_RATE_CLOCK_NAME      "clk_peric_i2c4"

_Static_assert(EXYNOS7904_I2C4_QCH_PHYS == 0x10013028u,
               "Exynos I2C4 QCH physical address");
_Static_assert((EXYNOS7904_I2C4_QCH_ENABLE | EXYNOS7904_I2C4_QCH_CLOCK_REQ) == 0x3u,
               "Exynos I2C4 QCH bit positions");

_Static_assert(EXYNOS7904_I2C4_QCH_EXPIRE_MASK == 0x03ff0000u,
               "Exynos I2C4 QCH expiry field");
#endif
