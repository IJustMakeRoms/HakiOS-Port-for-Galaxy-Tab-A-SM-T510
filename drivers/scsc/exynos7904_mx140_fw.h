/* SPDX-License-Identifier: MIT
 * Portable MX140 firmware request policy for the Exynos 7904 SCSC port.
 * OS-specific file access and memory ownership are supplied by callbacks.
 * No image authentication, WLBT allocation, cache maintenance, or boot.
 */
#ifndef HAKIOS_EXYNOS7904_MX140_FW_H
#define HAKIOS_EXYNOS7904_MX140_FW_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define HAKIOS_MX140_FW_DEFAULT_VARIANT "mx140"
#define HAKIOS_MX140_FW_DEFAULT_BASE "/system/etc/wifi"
#define HAKIOS_MX140_FW_DEFAULT_PLATFORM "lassen_univ"
#define HAKIOS_MX140_FW_SUFFIX_COUNT 3u
#define HAKIOS_MX140_FW_PATH_CAPACITY 512u
#define HAKIOS_MX140_FW_NOT_FOUND (-2)

struct hakios_mx140_fw_suffix { const char *suffix; uint32_t rf_hw_id; };
struct hakios_mx140_fw_blob { const void *data; size_t size; void *cookie; };
struct hakios_mx140_fw_io {
    int (*request)(void *context, const char *path,
                   struct hakios_mx140_fw_blob *blob);
    void (*release)(void *context, struct hakios_mx140_fw_blob *blob);
    void *context;
};

static const struct hakios_mx140_fw_suffix hakios_mx140_fw_suffixes
    [HAKIOS_MX140_FW_SUFFIX_COUNT] = {
        { "", 0xffu }, { "_s612", 0xb1u }, { "_s611", 0xb0u }
    };

static inline const struct hakios_mx140_fw_suffix *
hakios_mx140_fw_suffix_at(size_t index)
{
    return index < HAKIOS_MX140_FW_SUFFIX_COUNT
        ? &hakios_mx140_fw_suffixes[index] : NULL;
}

static inline bool
hakios_mx140_fw_segment_valid(const char *segment, bool allow_empty)
{
    size_t i;
    if (segment == NULL) return false;
    if (segment[0] == '\0') return allow_empty;
    for (i = 0u; segment[i] != '\0'; ++i) {
        const char c = segment[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
              (c >= '0' && c <= '9') || c == '_' || c == '-'))
            return false;
    }
    return true;
}

static inline bool
hakios_mx140_fw_build_path(const char *base, const char *variant,
                           size_t suffix_index, char *output,
                           size_t output_capacity)
{
    const struct hakios_mx140_fw_suffix *entry;
    size_t base_len = 0u, variant_len = 0u, suffix_len = 0u;
    size_t separator, needed, pos = 0u, i;

    if (base == NULL || base[0] == '\0' || output == NULL ||
        output_capacity == 0u ||
        !hakios_mx140_fw_segment_valid(variant, false))
        return false;
    entry = hakios_mx140_fw_suffix_at(suffix_index);
    if (entry == NULL || !hakios_mx140_fw_segment_valid(entry->suffix, true))
        return false;
    while (base[base_len] != '\0') {
        const unsigned char c = (unsigned char)base[base_len];
        if (c < 0x20u || c == 0x7fu || c == '\\\\') return false;
        ++base_len;
    }
    while (variant[variant_len] != '\0') ++variant_len;
    while (entry->suffix[suffix_len] != '\0') ++suffix_len;
    separator = base[base_len - 1u] == '/' ? 0u : 1u;
    needed = base_len + separator + variant_len + suffix_len + 5u;
    if (needed > output_capacity) return false;
    for (i = 0u; i < base_len; ++i) output[pos++] = base[i];
    if (separator != 0u) output[pos++] = '/';
    for (i = 0u; i < variant_len; ++i) output[pos++] = variant[i];
    for (i = 0u; i < suffix_len; ++i) output[pos++] = entry->suffix[i];
    output[pos++] = '.';
    output[pos++] = 'b'; output[pos++] = 'i'; output[pos++] = 'n';
    output[pos] = '\0';
    return true;
}

/* Only NOT_FOUND advances to the next candidate. Success transfers blob
 * ownership to the caller, who must invoke io->release exactly once. */
static inline int
hakios_mx140_fw_request(const struct hakios_mx140_fw_io *io,
                        const char *base, const char *variant,
                        struct hakios_mx140_fw_blob *blob,
                        size_t *selected_suffix)
{
    char path[HAKIOS_MX140_FW_PATH_CAPACITY];
    size_t i;
    int result;

    if (io == NULL || io->request == NULL || io->release == NULL ||
        blob == NULL || selected_suffix == NULL)
        return -1;
    blob->data = NULL; blob->size = 0u; blob->cookie = NULL;
    for (i = 0u; i < HAKIOS_MX140_FW_SUFFIX_COUNT; ++i) {
        if (!hakios_mx140_fw_build_path(base, variant, i, path, sizeof(path)))
            return -1;
        result = io->request(io->context, path, blob);
        if (result == 0) {
            if (blob->data == NULL || blob->size == 0u) {
                io->release(io->context, blob);
                blob->data = NULL; blob->size = 0u; blob->cookie = NULL;
                return -1;
            }
            *selected_suffix = i;
            return 0;
        }
        blob->data = NULL; blob->size = 0u; blob->cookie = NULL;
        if (result != HAKIOS_MX140_FW_NOT_FOUND) return result;
    }
    return HAKIOS_MX140_FW_NOT_FOUND;
}

/* Copies a validated-by-caller image into caller-provided destination memory. */
static inline bool
hakios_mx140_fw_stage(const void *image, size_t image_size,
                      void *destination, size_t destination_capacity,
                      uint32_t *staged_size)
{
    if (image == NULL || image_size == 0u || destination == NULL ||
        staged_size == NULL || image_size > destination_capacity ||
        image_size > UINT32_MAX)
        return false;
    memcpy(destination, image, image_size);
    *staged_size = (uint32_t)image_size;
    return true;
}
#endif
