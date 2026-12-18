// Unit 0x005E5980-0x005E59A4 (.text): fn_005E5980, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E5980-0x005E59A4 (.text): fn_005E5980, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// A 0x14-byte entry of the table lbl_00F029E4; the byte at 0x5 indexes lbl_0108A1B4.
struct UnkEntry {
    u8 unk00[0x5];
    u8 unk05;
    u8 unk06[0x14 - 0x6];
};

extern UnkEntry lbl_00F029E4[];
extern u32 lbl_0108A1B4[];

// Returns the word of lbl_0108A1B4 selected by entry i of lbl_00F029E4.
extern "C" u32 fn_005E5980(void* self, int i) {
    return lbl_0108A1B4[lbl_00F029E4[i].unk05];
}
