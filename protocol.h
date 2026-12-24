/* Command layout: Windows NtSetSystemEnvironmentValueEx -> hooked SetVariable. */
#ifndef PROTOCOL_H
#define PROTOCOL_H

#ifdef ZEROEFI_EFI
typedef unsigned long long zefi_u64;
typedef unsigned int       zefi_u32;
#else
#include <stdint.h>
typedef uint64_t zefi_u64;
typedef uint32_t zefi_u32;
#endif

#include "Profile.h"

#define ZEROEFI_VAR_ATTRIBUTES 0x00000003u
#define ZEROEFI_WIRE_HDR_SIZE  72u
#define ZEROEFI_BATCH_MAX      576u

typedef struct {
    zefi_u64 Tag;
    zefi_u32 Command;
    zefi_u32 Status;
    zefi_u64 ProcessId;
    zefi_u64 Address;
    zefi_u64 Buffer;
    zefi_u64 Size;
    zefi_u64 Result;
    zefi_u64 Extra[2];
} ZEROEFI_CMD;

#define ZEROEFI_CMD_SIZE 72u

enum {
    ZEROEFI_CMD_PING       = 0x01,
    ZEROEFI_CMD_READ_PROC  = 0x10,
    ZEROEFI_CMD_WRITE_PROC = 0x11,
};

#define ZEROEFI_FLAG_RUNTIME  (1u << 0)
#define ZEROEFI_FLAG_VIRTUAL  (1u << 1)
#define ZEROEFI_FLAG_KERNEL   (1u << 2)
#define ZEROEFI_FLAG_APIS     (1u << 3)

static __inline void zefi_wire_xform(unsigned char *p, unsigned int n,
                                     const unsigned char *k)
{
    unsigned int i;
    for (i = 0; i < n && i < ZEROEFI_WIRE_HDR_SIZE; i++) {
        p[i] ^= (unsigned char)(k[i & 7u] + (unsigned char)(i * 29u));
    }
}

static __inline void zefi_wire_xform_batch(unsigned char *base, unsigned int bytes,
                                           const unsigned char *k)
{
    unsigned int off;
    if (bytes == 0 || (bytes % ZEROEFI_WIRE_HDR_SIZE) != 0) {
        return;
    }
    for (off = 0; off < bytes; off += ZEROEFI_WIRE_HDR_SIZE) {
        zefi_wire_xform(base + off, ZEROEFI_WIRE_HDR_SIZE, k);
    }
}

#endif