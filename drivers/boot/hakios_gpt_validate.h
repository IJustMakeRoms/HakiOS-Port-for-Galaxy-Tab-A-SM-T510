#ifndef HAKIOS_GPT_VALIDATE_H
#define HAKIOS_GPT_VALIDATE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define HAKIOS_GPT_SECTOR_SIZE 512u
#define HAKIOS_GPT_HEADER_MIN_SIZE 92u
#define HAKIOS_GPT_MAX_ENTRIES 4096u
#define HAKIOS_GPT_ENTRY_MIN_SIZE 128u

typedef struct {
    uint64_t first_lba;
    uint64_t last_lba;
    uint32_t entry_count;
    uint32_t entry_size;
} HAKIOS_GPT_LAYOUT;

static inline uint32_t
hakios_gpt_le32(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static inline uint64_t
hakios_gpt_le64(const uint8_t *p)
{
    return (uint64_t)hakios_gpt_le32(p) |
           ((uint64_t)hakios_gpt_le32(p + 4) << 32);
}

static inline uint32_t
hakios_gpt_crc32(const uint8_t *data, size_t length)
{
    uint32_t crc = 0xffffffffu;
    size_t i;
    unsigned bit;

    for (i = 0; i < length; ++i) {
        crc ^= data[i];
        for (bit = 0; bit < 8; ++bit)
            crc = (crc >> 1) ^ (0xedb88320u & (0u - (crc & 1u)));
    }
    return ~crc;
}

/*
 * Validate GPT metadata already read from storage. This routine is strictly
 * read-only: it does not issue block I/O or authorize any partition writes.
 * Caller must provide the complete entry array and device sector count.
 */
static inline bool
hakios_gpt_validate(const uint8_t *sector,
                    size_t sector_length,
                    const uint8_t *entries,
                    size_t entries_length,
                    uint64_t device_sector_count,
                    HAKIOS_GPT_LAYOUT *layout)
{
    uint8_t header[HAKIOS_GPT_SECTOR_SIZE];
    uint32_t header_size, count, entry_size, entries_crc;
    uint64_t current_lba, backup_lba, first_usable, last_usable;
    uint64_t entries_lba, required_bytes;
    uint32_t expected_header_crc;
    size_t i, j;

    if (!sector || !entries || !layout ||
        sector_length < HAKIOS_GPT_SECTOR_SIZE ||
        device_sector_count < 3)
        return false;

    if (sector[0] != 'E' || sector[1] != 'F' ||
        sector[2] != 'I' || sector[3] != ' ' ||
        sector[4] != 'P' || sector[5] != 'A' ||
        sector[6] != 'R' || sector[7] != 'T')
        return false;

    header_size = hakios_gpt_le32(sector + 12);
    if (header_size < HAKIOS_GPT_HEADER_MIN_SIZE ||
        header_size > HAKIOS_GPT_SECTOR_SIZE)
        return false;

    current_lba = hakios_gpt_le64(sector + 24);
    backup_lba = hakios_gpt_le64(sector + 32);
    first_usable = hakios_gpt_le64(sector + 40);
    last_usable = hakios_gpt_le64(sector + 48);
    entries_lba = hakios_gpt_le64(sector + 72);
    count = hakios_gpt_le32(sector + 80);
    entry_size = hakios_gpt_le32(sector + 84);
    entries_crc = hakios_gpt_le32(sector + 88);

    if (current_lba != 1 || backup_lba >= device_sector_count ||
        backup_lba == current_lba || first_usable > last_usable ||
        last_usable >= device_sector_count || entries_lba < 2 ||
        count == 0 || count > HAKIOS_GPT_MAX_ENTRIES ||
        entry_size < HAKIOS_GPT_ENTRY_MIN_SIZE ||
        (entry_size & 7u) != 0)
        return false;

    required_bytes = (uint64_t)count * entry_size;
    if (required_bytes > SIZE_MAX ||
        required_bytes > entries_length ||
        entries_lba > device_sector_count ||
        (required_bytes + HAKIOS_GPT_SECTOR_SIZE - 1u) /
            HAKIOS_GPT_SECTOR_SIZE > device_sector_count - entries_lba)
        return false;

    for (i = (size_t)header_size; i < sizeof(header); ++i)
        header[i] = 0;
    for (i = 0; i < header_size; ++i)
        header[i] = sector[i];
    expected_header_crc = hakios_gpt_le32(header + 16);
    header[16] = header[17] = header[18] = header[19] = 0;

    if (hakios_gpt_crc32(header, header_size) != expected_header_crc ||
        hakios_gpt_crc32(entries, (size_t)required_bytes) != entries_crc)
        return false;

    for (i = 0; i < count; ++i) {
        const uint8_t *a = entries + i * entry_size;
        uint64_t a_first, a_last;
        bool a_used = false;

        for (j = 0; j < 16; ++j)
            a_used = a_used || a[j] != 0;
        if (!a_used)
            continue;

        a_first = hakios_gpt_le64(a + 32);
        a_last = hakios_gpt_le64(a + 40);
        if (a_first < first_usable || a_last > last_usable ||
            a_first > a_last)
            return false;

        for (j = i + 1; j < count; ++j) {
            const uint8_t *b = entries + j * entry_size;
            uint64_t b_first, b_last;
            bool b_used = false;
            size_t k;

            for (k = 0; k < 16; ++k)
                b_used = b_used || b[k] != 0;
            if (!b_used)
                continue;

            b_first = hakios_gpt_le64(b + 32);
            b_last = hakios_gpt_le64(b + 40);
            if (a_first <= b_last && b_first <= a_last)
                return false;
        }
    }

    layout->first_lba = first_usable;
    layout->last_lba = last_usable;
    layout->entry_count = count;
    layout->entry_size = entry_size;
    return true;
}

#endif
