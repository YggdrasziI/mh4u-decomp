// Unit 0x005E5964-0x005E5980 (.text): fn_005E5964, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E5964-0x005E5980 (.text): fn_005E5964, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// One 20-byte record per id (same table as fn_005E59F4).
struct UnkRecord {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4[0x10];
};

extern UnkRecord lbl_00F029E4[];

// Returns the flag byte 0x2 of record id masked with mask.
extern "C" u8 fn_005E5964(void* self, int id, u8 mask) {
    return lbl_00F029E4[id].unk2 & mask;
}
