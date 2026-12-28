#!/usr/bin/env python3
"""Validate the basic structure of an EDK2 UEFI firmware-volume image.

This checks container structure only. It does not establish device compatibility,
boot-chain compatibility, secure-boot acceptance, or flash safety.
"""
from __future__ import annotations

import argparse
import hashlib
import struct
import sys
import uuid
from pathlib import Path

FV_SIGNATURE = b"_FVH"
FV_SIGNATURE_VALUE = 0x4856465F


def validate(path: Path) -> None:
    data = path.read_bytes()
    if len(data) < 64:
        raise ValueError(f"{path}: file is too small to contain an EFI firmware volume header")

    offsets = []
    start = 0
    while True:
        found = data.find(FV_SIGNATURE, start)
        if found < 0:
            break
        offsets.append(found)
        start = found + 1

    if not offsets or offsets[0] != 0x28:
        raise ValueError(f"{path}: expected an EFI firmware-volume header at file offset 0")

    header_offset = offsets[0] - 0x28
    fs_guid = uuid.UUID(bytes_le=data[header_offset + 16:header_offset + 32])
    fv_length = struct.unpack_from("<Q", data, header_offset + 32)[0]
    signature = struct.unpack_from("<I", data, header_offset + 40)[0]
    header_length = struct.unpack_from("<H", data, header_offset + 48)[0]
    revision = data[header_offset + 55]

    if signature != FV_SIGNATURE_VALUE:
        raise ValueError(f"{path}: invalid firmware-volume signature")
    if fv_length != len(data):
        raise ValueError(f"{path}: FV length {fv_length} does not match file size {len(data)}")
    if header_length < 64 or header_length > len(data) or header_length % 2:
        raise ValueError(f"{path}: invalid firmware-volume header length {header_length}")
    if revision not in (1, 2):
        raise ValueError(f"{path}: unsupported firmware-volume revision {revision}")

    words = struct.unpack_from(f"<{header_length // 2}H", data, header_offset)
    if sum(words) & 0xFFFF:
        raise ValueError(f"{path}: firmware-volume header checksum is not zero")

    block_map_offset = header_offset + 56
    mapped_size = 0
    terminated = False
    while block_map_offset + 8 <= header_offset + header_length:
        block_count, block_size = struct.unpack_from("<II", data, block_map_offset)
        block_map_offset += 8
        if block_count == 0 and block_size == 0:
            terminated = True
            break
        if block_count == 0 or block_size == 0:
            raise ValueError(f"{path}: malformed firmware-volume block map")
        mapped_size += block_count * block_size

    if not terminated:
        raise ValueError(f"{path}: unterminated firmware-volume block map")
    if mapped_size != fv_length:
        raise ValueError(f"{path}: block map covers {mapped_size} bytes, expected {fv_length}")

    print(
        f"PASS {path}: size={len(data)} bytes, FV={fv_length} bytes, "
        f"filesystem={fs_guid}, revision={revision}, "
        f"sha256={hashlib.sha256(data).hexdigest()}"
    )


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("images", nargs="+", type=Path)
    args = parser.parse_args()
    try:
        for image in args.images:
            validate(image)
    except (OSError, ValueError, struct.error) as exc:
        print(f"FAIL: {exc}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
