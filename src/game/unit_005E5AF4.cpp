// Unit 0x005E5AF4-0x005E5B14 (.text): fn_005E5AF4, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E5AF4-0x005E5B14 (.text): fn_005E5AF4, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// A 0x14-byte record of the table at lbl_00F029E4.
struct UnkTableEntry {
    u8 unk0;
    u8 unk1;
    u8 flags;
    u8 pad3[0x14 - 0x3];
};

extern UnkTableEntry lbl_00F029E4[];

// Returns whether bit 0x40 of the flags of entry index is set (self is unused).
extern "C" int fn_005E5AF4(void* self, int index) {
    if (lbl_00F029E4[index].flags & 0x40) {
        return 1;
    }
    return 0;
}
