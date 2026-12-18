// Unit 0x005ED650-0x005ED674 (.text): fn_005ED650, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005ED650-0x005ED674 (.text): fn_005ED650, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// fn_005ED650 returns an 8-byte struct by value (hidden result pointer in r0):
// a 32-bit hash of the string (fn_005BF8B0, a CRC-32-style table loop) and the
// string pointer.

#include "types.h"

extern "C" u32 fn_005BF8B0(const char*, int);

struct UnkHashedName {
    u32 unk00;
    const char* unk04;
    UnkHashedName(u32 hash, const char* name) : unk00(hash), unk04(name) {}
};

extern "C" UnkHashedName fn_005ED650(const char* name) {
    return UnkHashedName(fn_005BF8B0(name, -1), name);
}
