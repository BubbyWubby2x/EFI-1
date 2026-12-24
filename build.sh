#!/usr/bin/env bash
set -euo pipefail
DIR="$(cd "$(dirname "$0")" && pwd)"
TC="${LLVM_MINGW:?set LLVM_MINGW to llvm-mingw prefix (clang + lld-link)}"
CC="$TC/bin/clang"
LD="$TC/bin/lld-link"
mkdir -p "$DIR/out"

if [[ ! -f "$DIR/Profile.h" ]]; then
  python3 "$DIR/GenerateProfile.py" --out "$DIR/Profile.h" --meta "$DIR/out/profile.meta.txt"
fi

"$CC" -target x86_64-unknown-windows \
  -ffreestanding -fno-builtin -fno-stack-protector -fno-stack-check \
  -mno-stack-arg-probe -mno-red-zone \
  -mno-sse -mno-sse2 -mno-mmx -mno-avx -mno-avx2 \
  -fshort-wchar -O2 -Wall -Wextra -Wno-unused-parameter \
  -DZEROEFI_EFI=1 -I"$DIR" \
  -c "$DIR/RuntimeDriver.c" -o "$DIR/out/RuntimeDriver.o"

"$LD" /subsystem:efi_runtime_driver /entry:SysCfgEntry /nodefaultlib \
  /timestamp:0 /out:"$DIR/out/RuntimeDriver.efi" "$DIR/out/RuntimeDriver.o"

ls -l "$DIR/out/RuntimeDriver.efi"