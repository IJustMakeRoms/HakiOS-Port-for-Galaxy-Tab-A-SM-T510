#ifndef HAKIOS_EXYNOS7904_I2C4_GPIO_MAP_H
#define HAKIOS_EXYNOS7904_I2C4_GPIO_MAP_H
#include <stdint.h>

/*
 * Exynos7885 TOP pin-controller map used by the SM-T510 board DTS.
 * GPP4 has six pins and its bank register base offset is 0x0a0.
 * Samsung's generic GPIO bank layout: CON, DAT, PUD, DRV at +0x0/+4/+8/+c.
 * This is a reference map only: no MMIO access or pinmux writes.
 */
#define EXYNOS7904_TOP_GPIO_BASE       0x139B0000u
#define EXYNOS7904_GPP4_BANK_OFFSET    0x00A0u
#define EXYNOS7904_GPP4_CON            (EXYNOS7904_TOP_GPIO_BASE + EXYNOS7904_GPP4_BANK_OFFSET + 0x0u)
#define EXYNOS7904_GPP4_DAT            (EXYNOS7904_TOP_GPIO_BASE + EXYNOS7904_GPP4_BANK_OFFSET + 0x4u)
#define EXYNOS7904_GPP4_PUD            (EXYNOS7904_TOP_GPIO_BASE + EXYNOS7904_GPP4_BANK_OFFSET + 0x8u)
#define EXYNOS7904_GPP4_DRV            (EXYNOS7904_TOP_GPIO_BASE + EXYNOS7904_GPP4_BANK_OFFSET + 0xcu)
#define EXYNOS7904_GPP4_PIN_COUNT      6u
#define EXYNOS7904_GPP4_I2C_SDA_PIN    0u
#define EXYNOS7904_GPP4_I2C_SCL_PIN    1u
#define EXYNOS7904_GPP4_I2C_FUNCTION   2u
#define EXYNOS7904_GPP4_I2C_PULL       3u

#define EXYNOS7904_GPIO_CON_SHIFT(pin) ((uint32_t)(pin) * 4u)
#define EXYNOS7904_GPIO_CON_MASK(pin)  (0xfu << EXYNOS7904_GPIO_CON_SHIFT(pin))
#define EXYNOS7904_GPIO_PUD_SHIFT(pin) ((uint32_t)(pin) * 2u)
#define EXYNOS7904_GPIO_PUD_MASK(pin)  (0x3u << EXYNOS7904_GPIO_PUD_SHIFT(pin))

_Static_assert(EXYNOS7904_GPP4_CON == 0x139B00A0u, "GPP4 CON address");
_Static_assert(EXYNOS7904_GPP4_PUD == 0x139B00A8u, "GPP4 PUD address");
_Static_assert(EXYNOS7904_GPP4_PIN_COUNT == 6u, "GPP4 pin count");
#endif
