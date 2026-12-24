#!/usr/bin/env python3
"""Create Profile.h (encoded channel only — no plaintext in the header).

Plaintext UEFI variable name goes only to --meta (gitignored).
GUID is the standard EFI_GLOBAL_VARIABLE.
"""
import argparse
import os
import secrets
import sys

# {8be4df61-93ca-11d2-aa0d-00e098032b8c} in UEFI byte order
CANONICAL_GUID_RAW = bytes([
    0x61, 0xDF, 0xE4, 0x8B,
    0xCA, 0x93,
    0xD2, 0x11,
    0xAA, 0x0D,
    0x00, 0xE0, 0x98, 0x03, 0x2B, 0x8C,
])
CANONICAL_GUID_TEXT = "{8be4df61-93ca-11d2-aa0d-00e098032b8c}"

NAME_PREFIXES = (
    "PlatformCfg", "SetupData", "OemFwPolicy", "DiagPlatform",
    "FwConfigData", "SystemSetupCfg", "PlatformPolicy", "OemCfgState",
)


def XorEncode(data: bytes, key: int, step: int):
    return [b ^ ((key + i * step) & 0xFF) for i, b in enumerate(data)]


def HexArray(values):
    return "{ " + ", ".join("0x%02X" % v for v in values) + " }"


def Main():
    parser = argparse.ArgumentParser(description="Generate Profile.h for RuntimeDriver.c")
    parser.add_argument("--out", default="Profile.h", help="Header path (default: Profile.h)")
    parser.add_argument(
        "--meta",
        default="out/profile.meta.txt",
        help="Optional local plaintext notes (default: out/profile.meta.txt; do not share)",
    )
    parser.add_argument("--no-meta", action="store_true", help="Do not write plaintext meta file")
    parser.add_argument("--force", action="store_true", help="Overwrite existing --out")
    args = parser.parse_args()

    if os.path.exists(args.out) and not args.force:
        print(f"{args.out} exists (use --force to replace)", file=sys.stderr)
        return 0

    prefix = secrets.choice(NAME_PREFIXES)
    suffix = "".join(secrets.choice("ABCDEFGHJKLMNPQRSTUVWXYZ0123456789") for _ in range(4))
    name = prefix + suffix
    low = name.lower()
    if "zeroefi" in low or low == "sysconfig":
        name = "PlatformCfg" + suffix

    name_bytes = (name + "\0").encode("utf-16-le")
    name_key = secrets.randbelow(254) + 1
    guid_key = secrets.randbelow(254) + 1
    name_step = secrets.choice([0x1B, 0x27, 0x3B, 0x4D, 0x5E])
    guid_step = secrets.choice([0x1D, 0x2F, 0x43, 0x57, 0x69])

    name_xor = XorEncode(name_bytes, name_key, name_step)
    guid_xor = XorEncode(CANONICAL_GUID_RAW, guid_key, guid_step)
    wire_key = list(secrets.token_bytes(8))
    build_id = secrets.randbits(32)
    tag = secrets.randbits(64)
    tag_key = secrets.randbits(64)
    tag_masked = tag ^ tag_key

    out_dir = os.path.dirname(os.path.abspath(args.out))
    if out_dir:
        os.makedirs(out_dir, exist_ok=True)

    lines = [
        "/* Generated - encoding only; regenerate with GenerateProfile.py */",
        "#ifndef ZEFI_PROFILE_H",
        "#define ZEFI_PROFILE_H",
        f"#define ZEFI_PROFILE_BUILD_ID 0x{build_id:08X}u",
        f"#define ZEFI_PROFILE_NAME_LEN {len(name_bytes)}u",
        f"#define ZEFI_PROFILE_NAME_KEY 0x{name_key:02X}u",
        f"#define ZEFI_PROFILE_NAME_STEP 0x{name_step:02X}u",
        f"#define ZEFI_PROFILE_NAME_XOR {HexArray(name_xor)}",
        f"#define ZEFI_PROFILE_GUID_KEY 0x{guid_key:02X}u",
        f"#define ZEFI_PROFILE_GUID_STEP 0x{guid_step:02X}u",
        f"#define ZEFI_PROFILE_GUID_XOR {HexArray(guid_xor)}",
        f"#define ZEFI_PROFILE_TAG_MASKED 0x{tag_masked:016X}ULL",
        f"#define ZEFI_PROFILE_TAG_KEY 0x{tag_key:016X}ULL",
        f"#define ZEFI_PROFILE_WIRE_XOR {HexArray(wire_key)}",
        "#endif",
        "",
    ]
    with open(args.out, "w", encoding="ascii") as header:
        header.write("\n".join(lines))

    if not args.no_meta and args.meta:
        meta_dir = os.path.dirname(os.path.abspath(args.meta))
        if meta_dir:
            os.makedirs(meta_dir, exist_ok=True)
        with open(args.meta, "w", encoding="ascii") as meta:
            meta.write(
                f"variable_name={name}\n"
                f"guid={CANONICAL_GUID_TEXT}\n"
                f"command_tag=0x{tag:016X}\n"
                f"build_id=0x{build_id:08X}\n"
                f"note=meta is local only; match your Windows client to this profile\n"
            )

    print(f"Wrote {args.out}", file=sys.stderr)
    if not args.no_meta and args.meta:
        print(f"Wrote {args.meta} (keep private)", file=sys.stderr)
    return 0


if __name__ == "__main__":
    raise SystemExit(Main())