/*
 * Host tests for the Exynos 7904 SCSC MIF mailbox value helpers.
 * Build: cc -std=c11 -Wall -Wextra -Werror -I. tests/exynos7904_mif_protocol_test.c -o /tmp/mif-test
 */
#include <assert.h>
#include <stdint.h>
#include "drivers/scsc/exynos7904_mif_protocol.h"

int main(void)
{
    uint32_t value = 0;
    uint32_t current;

    assert(hakios_scsc_fw_pending(0xA55A1234u) == 0xA55Au);
    assert(hakios_scsc_fw_pending(0x00001234u) == 0u);

    assert(hakios_scsc_fw_clear_value(0u, &value));
    assert(value == 0x00010000u);
    assert(hakios_scsc_fw_clear_value(15u, &value));
    assert(value == 0x80000000u);
    assert(!hakios_scsc_fw_clear_value(16u, &value));
    assert(!hakios_scsc_fw_clear_value(0u, 0));

    current = 0x12345678u;
    assert(hakios_scsc_fw_mask_update(current, 3u, true, &value));
    assert(value == (current | 0x00080000u));
    assert(hakios_scsc_fw_mask_update(value, 3u, false, &current));
    assert(current == 0x12345678u);
    assert(!hakios_scsc_fw_mask_update(0u, 16u, true, &value));

    assert(hakios_scsc_ap_doorbell_value(0u, &value));
    assert(value == 0x00000001u);
    assert(hakios_scsc_ap_doorbell_value(15u, &value));
    assert(value == 0x00008000u);
    assert(!hakios_scsc_ap_doorbell_value(16u, &value));

    assert(hakios_scsc_ap_unmask_update(0xFFFFu, 7u, &value));
    assert(value == 0xFF7Fu);
    assert(!hakios_scsc_ap_unmask_update(0u, 16u, &value));
    assert(!hakios_scsc_ap_unmask_update(0u, 1u, 0));

    return 0;
}
