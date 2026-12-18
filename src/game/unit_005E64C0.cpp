// Unit 0x005E64C0-0x005E651C (.text): fn_005E64C0, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 99.09 % (needs #pragma O2; table base and the constant 2 in swapped registers).

// Unit 0x005E64C0-0x005E651C (.text): fn_005E64C0, a leaf function, written from the
// original assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 99.09 % (needs #pragma O2; the table base and the constant 2 swap r4/r5).

#include "types.h"
#pragma O2

// One 20-byte record per id (same table as fn_005E59A4).
struct UnkRecord {
    u8 unk0[0xC];
    s32 unkC;  // 0xC
    u8 unk10[0x4];
};

extern UnkRecord lbl_00F029E4[];

// One 4-byte entry: an id and a count.
struct UnkEntry {
    u16 unk0;
    s16 unk2;
};

struct UnkList {
    u8 unk00[0x24];
    UnkEntry* unk24;  // 0x24
    u8 unk28[0x2C - 0x28];
    s16 unk2C;        // 0x2C
};

// Sum over the entries of the record value of each id times its count.
extern "C" int fn_005E64C0(void* self, void* arg) {
    int sum = 0;
    UnkList* l = (UnkList*)arg;  // a local copy gives n in r12 (98.41 % without)
    for (int i = 0; i < l->unk2C; i++) {
        sum += lbl_00F029E4[l->unk24[i].unk0].unkC * l->unk24[i].unk2;
    }
    return sum;
}
