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
#define EXYNOS7904_I2C4_PARENT_CLOCK_NAME    "UMUX_CLKCMU_PERI_BUS"
#define EXYNOS7904_I2C4_RATE_CLOCK_NAME      "clk_peric_i2c4"

_Static_assert(EXYNOS7904_I2C4_QCH_PHYS == 0x10013028u,
               "Exynos I2C4 QCH physical address");
_Static_assert((EXYNOS7904_I2C4_QCH_ENABLE | EXYNOS7904_I2C4_QCH_CLOCK_REQ) == 0x3u,
               "Exynos I2C4 QCH bit positions");

#endif
