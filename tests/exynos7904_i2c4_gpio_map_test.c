#include <assert.h>
#include <stdio.h>
#include "drivers/scsc/exynos7904_i2c4_gpio_map.h"

int main(void)
{
    assert(EXYNOS7904_GPA0_WKUP_EINT_CON == 0x11CB0700u);
    assert(EXYNOS7904_GPA0_WKUP_EINT_MASK == 0x11CB0900u);
    assert(EXYNOS7904_GPA0_WKUP_EINT_PEND == 0x11CB0A00u);
    assert(EXYNOS7904_ALIVE_GPA0_EINT_SVC == 0x11CB0B08u);
    assert(EXYNOS7904_EINT_PIN_SHIFT(0u) == 0u);
    assert(exynos7904_eint_valid_pin(0u));
    assert(exynos7904_eint_valid_pin(7u));
    assert(!exynos7904_eint_valid_pin(8u));
    uint32_t reg = 0;
    assert(exynos7904_eint_set_trigger(0xffffffffu, 0u, EXYNOS7904_EINT_TRIGGER_FALLING, &reg));
    assert(reg == 0xfffffff2u);
    assert(exynos7904_eint_mask_pin(0u, 0u, &reg) && reg == 1u);
    assert(exynos7904_eint_unmask_pin(0xffu, 0u, &reg) && reg == 0xfeu);
    assert(exynos7904_eint_ack_value(0u, &reg) && reg == 1u);
    assert(exynos7904_eint_ack_value(7u, &reg) && reg == 0x80u);
    assert(!exynos7904_eint_ack_value(8u, &reg));
    assert(!exynos7904_eint_set_trigger(0u, 8u, EXYNOS7904_EINT_TRIGGER_RISING, &reg));
    assert(EXYNOS7904_EINT_PIN_MASK(0u) == 0x0fu);
    assert(EXYNOS7904_EINT_TRIGGER_RISING == 3u);
    assert(EXYNOS7904_EINT_TRIGGER_FALLING == 2u);
    assert(EXYNOS7904_GPA0_CON == 0x11CB0040u);
    assert(EXYNOS7904_GPA0_DAT == 0x11CB0044u);
    assert(EXYNOS7904_GPA0_PUD == 0x11CB0048u);
    assert(EXYNOS7904_GPA0_DRV == 0x11CB004Cu);
    assert(EXYNOS7904_FTS_IRQ_GPIO_PIN == 0u);
    assert(EXYNOS7904_FTS_IRQ_GPIO_FUNC == 0xfu);
    assert(EXYNOS7904_FTS_IRQ_GPIO_PULL == 0u);
    assert(EXYNOS7904_GPP4_CON == 0x139B00A0u);
    assert(EXYNOS7904_GPP4_DAT == 0x139B00A4u);
    assert(EXYNOS7904_GPP4_PUD == 0x139B00A8u);
    assert(EXYNOS7904_GPP4_DRV == 0x139B00ACu);
    assert(EXYNOS7904_GPP4_PIN_COUNT == 6u);
    assert(EXYNOS7904_GPP4_I2C_SDA_PIN == 0u);
    assert(EXYNOS7904_GPP4_I2C_SCL_PIN == 1u);
    assert(EXYNOS7904_GPIO_CON_SHIFT(1u) == 4u);
    assert(EXYNOS7904_GPIO_PUD_SHIFT(1u) == 2u);
    puts("Exynos GPP4 GPIO map constants: OK");
    return 0;
}
