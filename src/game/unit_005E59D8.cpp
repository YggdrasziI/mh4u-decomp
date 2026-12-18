// Unit 0x005E59D8-0x005E59F4 (.text): fn_005E59D8, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E59D8-0x005E59F4 (.text): fn_005E59D8, tests whether the first byte of entry
// `index` (20-byte entries) of the table lbl_00F029E4 equals 1, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// A 20-byte table entry; only its first byte is read here.
struct UnkEntry {
    u8 unk0;
    u8 pad1[0x13];
};

extern UnkEntry lbl_00F029E4[];

extern "C" bool fn_005E59D8(void* self, int index) {
    return lbl_00F029E4[index].unk0 == 1;
}
