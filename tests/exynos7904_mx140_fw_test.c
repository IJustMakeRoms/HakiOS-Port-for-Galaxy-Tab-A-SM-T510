/* SPDX-License-Identifier: MIT */
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "../drivers/scsc/exynos7904_mx140_fw.h"

int main(void)
{
    char path[128];
    const struct hakios_mx140_fw_suffix *suffix;

    assert(strcmp(HAKIOS_MX140_FW_DEFAULT_VARIANT, "mx140") == 0);
    assert(HAKIOS_MX140_FW_SUFFIX_COUNT == 3u);

    suffix = hakios_mx140_fw_suffix_at(0u);
    assert(suffix != NULL && strcmp(suffix->suffix, "") == 0);
    assert(suffix->rf_hw_id == 0xffu);

    suffix = hakios_mx140_fw_suffix_at(1u);
    assert(suffix != NULL && strcmp(suffix->suffix, "_s612") == 0);
    assert(suffix->rf_hw_id == 0xb1u);

    suffix = hakios_mx140_fw_suffix_at(2u);
    assert(suffix != NULL && strcmp(suffix->suffix, "_s611") == 0);
    assert(suffix->rf_hw_id == 0xb0u);
    assert(hakios_mx140_fw_suffix_at(3u) == NULL);

    assert(hakios_mx140_fw_build_path("/system/etc/wifi", "mx140",
                                      0u, path, sizeof(path)));
    assert(strcmp(path, "/system/etc/wifi/mx140.bin") == 0);

    assert(hakios_mx140_fw_build_path("/vendor/etc/wifi/", "mx140",
                                      1u, path, sizeof(path)));
    assert(strcmp(path, "/vendor/etc/wifi/mx140_s612.bin") == 0);

    assert(hakios_mx140_fw_build_path("/system/etc/wifi", "mx140",
                                      2u, path, sizeof(path)));
    assert(strcmp(path, "/system/etc/wifi/mx140_s611.bin") == 0);

    assert(!hakios_mx140_fw_build_path("/system/etc/wifi", "mx/140",
                                       0u, path, sizeof(path)));
    assert(!hakios_mx140_fw_build_path("/system/etc/wifi", "mx140",
                                       3u, path, sizeof(path)));
    assert(!hakios_mx140_fw_build_path("/system/etc/wifi", "mx140",
                                       0u, path, 8u));
    assert(!hakios_mx140_fw_build_path("", "mx140", 0u,
                                       path, sizeof(path)));
    assert(!hakios_mx140_fw_build_path("/system\\etc", "mx140", 0u,
                                       path, sizeof(path)));

    puts("MX140 firmware lookup helper tests passed.");
    return 0;
}
