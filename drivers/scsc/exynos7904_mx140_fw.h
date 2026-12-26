/* SPDX-License-Identifier: MIT
 * Pure MX140 firmware lookup helpers for the Exynos 7904 SCSC port.
 *
 * This file selects candidate names only. It does not read files, verify a
 * firmware signature, allocate WLBT memory, copy an image, or start hardware.
 */
#ifndef HAKIOS_EXYNOS7904_MX140_FW_H
#define HAKIOS_EXYNOS7904_MX140_FW_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define HAKIOS_MX140_FW_DEFAULT_VARIANT "mx140"
#define HAKIOS_MX140_FW_SUFFIX_COUNT 3u

struct hakios_mx140_fw_suffix {
    const char *suffix;
    uint32_t rf_hw_id;
};

/*
 * Matches the SCSC_MULTI_RF_CHIP_ID table in the SM-T510 reference kernel.
 * The plain image is tried first and is the generic fallback.
 */
static const struct hakios_mx140_fw_suffix hakios_mx140_fw_suffixes
    [HAKIOS_MX140_FW_SUFFIX_COUNT] = {
        { "",       0xffu },
        { "_s612",  0xb1u },
        { "_s611",  0xb0u }
    };

static inline const struct hakios_mx140_fw_suffix *
hakios_mx140_fw_suffix_at(size_t index)
{
    if (index >= HAKIOS_MX140_FW_SUFFIX_COUNT)
        return NULL;
    return &hakios_mx140_fw_suffixes[index];
}

static inline bool
hakios_mx140_fw_segment_valid(const char *segment, bool allow_empty)
{
    size_t i;

    if (segment == NULL)
        return false;
    if (segment[0] == '\0')
        return allow_empty;

    for (i = 0u; segment[i] != '\0'; ++i) {
        const char c = segment[i];
        if (!((c >= 'a' && c <= 'z') ||
              (c >= 'A' && c <= 'Z') ||
              (c >= '0' && c <= '9') ||
              c == '_' || c == '-'))
            return false;
    }
    return true;
}

/*
 * Build: <base>/<variant><suffix>.bin
 * The caller tries candidates in table order, treating only "not found" as
 * permission to continue to the next suffix, as the reference loader does.
 */
static inline bool
hakios_mx140_fw_build_path(const char *base,
                           const char *variant,
                           size_t suffix_index,
                           char *output,
                           size_t output_capacity)
{
    const struct hakios_mx140_fw_suffix *entry;
    size_t base_len = 0u, variant_len = 0u, suffix_len = 0u;
    size_t separator, needed, pos = 0u, i;

    if (base == NULL || base[0] == '\0' ||
        output == NULL || output_capacity == 0u ||
        !hakios_mx140_fw_segment_valid(variant, false))
        return false;

    entry = hakios_mx140_fw_suffix_at(suffix_index);
    if (entry == NULL ||
        !hakios_mx140_fw_segment_valid(entry->suffix, true))
        return false;

    while (base[base_len] != '\0') {
        const unsigned char c = (unsigned char)base[base_len];
        if (c < 0x20u || c == 0x7fu || c == '\\')
            return false;
        ++base_len;
    }
    while (variant[variant_len] != '\0')
        ++variant_len;
    while (entry->suffix[suffix_len] != '\0')
        ++suffix_len;

    separator = base[base_len - 1u] == '/' ? 0u : 1u;
    needed = base_len + separator + variant_len + suffix_len + 4u + 1u;
    if (needed > output_capacity)
        return false;

    for (i = 0u; i < base_len; ++i)
        output[pos++] = base[i];
    if (separator != 0u)
        output[pos++] = '/';
    for (i = 0u; i < variant_len; ++i)
        output[pos++] = variant[i];
    for (i = 0u; i < suffix_len; ++i)
        output[pos++] = entry->suffix[i];
    output[pos++] = '.';
    output[pos++] = 'b';
    output[pos++] = 'i';
    output[pos++] = 'n';
    output[pos] = '\0';
    return true;
}

/*
 * Stage an already-read image into caller-provided destination memory.
 * This mirrors the bounded copy performed by Samsung's mx140_file loader.
 * The caller must still validate the image format/version and ensure the
 * destination is the correctly reserved, firmware-visible WLBT memory.
 */
static inline bool
hakios_mx140_fw_stage(const void *image,
                      size_t image_size,
                      void *destination,
                      size_t destination_capacity,
                      uint32_t *staged_size)
{
    if (image == NULL || image_size == 0u ||
        destination == NULL || staged_size == NULL ||
        image_size > destination_capacity || image_size > UINT32_MAX)
        return false;

    memcpy(destination, image, image_size);
    *staged_size = (uint32_t)image_size;
    return true;
}

#endif
