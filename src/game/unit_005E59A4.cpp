// Unit 0x005E59A4-0x005E59D8 (.text): fn_005E59A4, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E59A4-0x005E59D8 (.text): fn_005E59A4, a leaf function, written from the
// original assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// One 20-byte record per id.
struct UnkRecord {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4[0x10];
};

extern UnkRecord lbl_00F029E4[];

// True when the record of id has type 4 and id is neither 0x7C nor 0x7D.
extern "C" int fn_005E59A4(void* self, int id) {
    if (lbl_00F029E4[id].unk0 == 4 && id != 0x7C && id != 0x7D) {
        return 1;
    }
    return 0;
}
