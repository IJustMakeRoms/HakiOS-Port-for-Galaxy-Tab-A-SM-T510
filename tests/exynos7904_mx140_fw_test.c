/* SPDX-License-Identifier: MIT */
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "../drivers/scsc/exynos7904_mx140_fw.h"

int main(void)
{
    char path[128];
    const unsigned char image[] = { 0x4du, 0x58u, 0x31u, 0x34u };
    unsigned char destination[8] = { 0u };
    uint32_t staged_size = 0u;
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

    assert(hakios_mx140_fw_stage(image, sizeof(image), destination,
                                 sizeof(destination), &staged_size));
    assert(staged_size == sizeof(image));
    assert(memcmp(image, destination, sizeof(image)) == 0);

    staged_size = 77u;
    assert(!hakios_mx140_fw_stage(image, sizeof(image), destination,
                                  2u, &staged_size));
    assert(staged_size == 77u);
    assert(!hakios_mx140_fw_stage(NULL, sizeof(image), destination,
                                  sizeof(destination), &staged_size));
    assert(!hakios_mx140_fw_stage(image, 0u, destination,
                                  sizeof(destination), &staged_size));
    assert(!hakios_mx140_fw_stage(image, sizeof(image), NULL,
                                  sizeof(destination), &staged_size));
    assert(!hakios_mx140_fw_stage(image, sizeof(image), destination,
                                  sizeof(destination), NULL));

    puts("MX140 firmware lookup/staging helper tests passed.");
    return 0;
}
