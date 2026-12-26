#include <assert.h>
#include <stdio.h>
#include "drivers/scsc/exynos7904_i2c4_clock_map.h"

int main(void)
{
    assert(EXYNOS7904_PERI_SFR_BASE == 0x10010000u);
    assert(EXYNOS7904_I2C4_QCH_OFFSET == 0x3028u);
    assert(EXYNOS7904_I2C4_QCH_PHYS == 0x10013028u);
    assert(EXYNOS7904_I2C4_QCH_ENABLE == (1u << 0));
    assert(EXYNOS7904_I2C4_QCH_CLOCK_REQ == (1u << 1));
    assert(EXYNOS7904_I2C4_QCH_EXPIRE_SHIFT == 16u);
    assert(EXYNOS7904_I2C4_QCH_EXPIRE_WIDTH == 10u);
    assert(exynos7904_i2c4_qch_value(1u, 1u, 0x155u) == 0x01550003u);
    assert(exynos7904_i2c4_qch_value(0u, 0u, 0x3ffu) == 0x03ff0000u);
    puts("Exynos I2C4 clock map constants: OK");
    return 0;
}
