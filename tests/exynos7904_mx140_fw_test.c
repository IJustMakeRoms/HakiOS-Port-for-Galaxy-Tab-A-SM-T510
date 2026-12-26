/* SPDX-License-Identifier: MIT */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../drivers/scsc/exynos7904_mx140_fw.h"

struct fake_store { const char *found; int error; unsigned calls; };
static int fake_request(void *ctx, const char *path,
                        struct hakios_mx140_fw_blob *blob)
{
    struct fake_store *store = (struct fake_store *)ctx;
    static const unsigned char bytes[] = { 0x4du, 0x58u, 0x31u, 0x34u };
    ++store->calls;
    if (store->error != 0) return store->error;
    if (store->found == NULL || strcmp(path, store->found) != 0)
        return HAKIOS_MX140_FW_NOT_FOUND;
    blob->data = bytes; blob->size = sizeof(bytes); blob->cookie = NULL;
    return 0;
}
static void fake_release(void *ctx, struct hakios_mx140_fw_blob *blob)
{
    (void)ctx;
    blob->data = NULL; blob->size = 0u; blob->cookie = NULL;
}
int main(void)
{
    char path[128];
    struct fake_store store = { "/system/etc/wifi/mx140_s612.bin", 0, 0u };
    struct hakios_mx140_fw_io io = { fake_request, fake_release, &store };
    struct hakios_mx140_fw_blob blob;
    size_t selected = 99u;
    const unsigned char image[] = { 1u, 2u, 3u, 4u };
    unsigned char destination[8] = { 0u };
    uint32_t staged = 0u;

    assert(hakios_mx140_fw_build_path("/system/etc/wifi", "mx140", 0u,
                                     path, sizeof(path)));
    assert(strcmp(path, "/system/etc/wifi/mx140.bin") == 0);
    assert(hakios_mx140_fw_build_path("/system/etc/wifi/", "mx140", 1u,
                                     path, sizeof(path)));
    assert(strcmp(path, "/system/etc/wifi/mx140_s612.bin") == 0);
    assert(!hakios_mx140_fw_build_path("/system/etc/wifi", "../mx140", 0u,
                                      path, sizeof(path)));
    assert(!hakios_mx140_fw_build_path("/system/etc/wifi", "mx140", 8u,
                                      path, sizeof(path)));
    assert(!hakios_mx140_fw_build_path("/system/etc/wifi", "mx140", 0u,
                                      path, 4u));
    assert(hakios_mx140_fw_request(&io, "/system/etc/wifi", "mx140",
                                   &blob, &selected) == 0);
    assert(selected == 1u && store.calls == 2u && blob.size == 4u);
    assert(memcmp(blob.data, "MX14", 4u) == 0);
    io.release(io.context, &blob);
    store.calls = 0u; store.error = -5;
    assert(hakios_mx140_fw_request(&io, "/system/etc/wifi", "mx140",
                                   &blob, &selected) == -5);
    assert(store.calls == 1u);
    assert(hakios_mx140_fw_stage(image, sizeof(image), destination,
                                 sizeof(destination), &staged));
    assert(staged == sizeof(image));
    assert(memcmp(image, destination, sizeof(image)) == 0);
    staged = 77u;
    assert(!hakios_mx140_fw_stage(image, sizeof(image), destination, 2u,
                                  &staged));
    assert(staged == 77u);
    puts("MX140 firmware request/staging helper tests passed.");
    return 0;
}
