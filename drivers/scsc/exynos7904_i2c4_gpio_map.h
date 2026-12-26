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
/* Touch interrupt: ALIVE GPA0 bank, pin 0. */
#define EXYNOS7904_ALIVE_GPIO_BASE     0x11CB0000u
#define EXYNOS7904_GPA0_BANK_OFFSET    0x0040u
#define EXYNOS7904_GPA0_CON            (EXYNOS7904_ALIVE_GPIO_BASE + EXYNOS7904_GPA0_BANK_OFFSET + 0x0u)
#define EXYNOS7904_GPA0_DAT            (EXYNOS7904_ALIVE_GPIO_BASE + EXYNOS7904_GPA0_BANK_OFFSET + 0x4u)
#define EXYNOS7904_GPA0_PUD            (EXYNOS7904_ALIVE_GPIO_BASE + EXYNOS7904_GPA0_BANK_OFFSET + 0x8u)
#define EXYNOS7904_GPA0_DRV            (EXYNOS7904_ALIVE_GPIO_BASE + EXYNOS7904_GPA0_BANK_OFFSET + 0xcu)
#define EXYNOS7904_FTS_IRQ_GPIO_PIN    0u
#define EXYNOS7904_FTS_IRQ_GPIO_FUNC   0xfu
/* Exynos7 ALIVE wakeup-EINT registers, GPA0 bank offset 0. */
#define EXYNOS7904_ALIVE_WKUP_EINT_CON 0x0700u
#define EXYNOS7904_ALIVE_WKUP_EINT_MASK 0x0900u
#define EXYNOS7904_ALIVE_WKUP_EINT_PEND 0x0A00u
#define EXYNOS7904_GPA0_WKUP_EINT_CON (EXYNOS7904_ALIVE_GPIO_BASE + EXYNOS7904_ALIVE_WKUP_EINT_CON)
#define EXYNOS7904_GPA0_WKUP_EINT_MASK (EXYNOS7904_ALIVE_GPIO_BASE + EXYNOS7904_ALIVE_WKUP_EINT_MASK)
#define EXYNOS7904_GPA0_WKUP_EINT_PEND (EXYNOS7904_ALIVE_GPIO_BASE + EXYNOS7904_ALIVE_WKUP_EINT_PEND)
#define EXYNOS7904_EINT_CON_WIDTH       4u
#define EXYNOS7904_EINT_TRIGGER_LOW     0u
#define EXYNOS7904_EINT_TRIGGER_HIGH    1u
#define EXYNOS7904_EINT_TRIGGER_FALLING 2u
#define EXYNOS7904_EINT_TRIGGER_RISING  3u
#define EXYNOS7904_EINT_TRIGGER_BOTH    4u
#define EXYNOS7904_EINT_PIN_SHIFT(pin)  ((uint32_t)(pin) * EXYNOS7904_EINT_CON_WIDTH)
#define EXYNOS7904_EINT_PIN_MASK(pin)   (0xfu << EXYNOS7904_EINT_PIN_SHIFT(pin))
#define EXYNOS7904_ALIVE_EINT_PIN_COUNT 8u
#define EXYNOS7904_EINT_BIT(pin) (1u << (uint32_t)(pin))
static inline int exynos7904_eint_valid_pin(uint32_t pin) { return pin < EXYNOS7904_ALIVE_EINT_PIN_COUNT; }
static inline int exynos7904_eint_set_trigger(uint32_t old_value, uint32_t pin, uint32_t trigger, uint32_t *result) {
    if (!exynos7904_eint_valid_pin(pin) || result == 0 || trigger > EXYNOS7904_EINT_TRIGGER_BOTH) return 0;
    uint32_t shift = EXYNOS7904_EINT_PIN_SHIFT(pin);
    *result = (old_value & ~(0xfu << shift)) | (trigger << shift);
    return 1;
}
static inline int exynos7904_eint_mask_pin(uint32_t old_value, uint32_t pin, uint32_t *result) {
    if (!exynos7904_eint_valid_pin(pin) || result == 0) return 0;
    *result = old_value | EXYNOS7904_EINT_BIT(pin); return 1;
}
static inline int exynos7904_eint_unmask_pin(uint32_t old_value, uint32_t pin, uint32_t *result) {
    if (!exynos7904_eint_valid_pin(pin) || result == 0) return 0;
    *result = old_value & ~EXYNOS7904_EINT_BIT(pin); return 1;
}
/* PEND is write-one-to-clear: write this bit directly, never RMW. */
static inline int exynos7904_eint_ack_value(uint32_t pin, uint32_t *result) {
    if (!exynos7904_eint_valid_pin(pin) || result == 0) return 0;
    *result = EXYNOS7904_EINT_BIT(pin); return 1;
}

#define EXYNOS7904_FTS_IRQ_GPIO_PULL   0u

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
