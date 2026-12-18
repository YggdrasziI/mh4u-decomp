// Unit 0x005E6BC0-0x005E6D08 (.text): fn_005E6BC0, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 98.75 % (list and loop index in swapped registers).

// Unit 0x005E6BC0-0x005E6D08 (.text): fn_005E6BC0, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

struct UnkEntry {
    u16 unk0;
    s16 unk2;
};

struct UnkList {
    u8 unk00;
    u8 unk01;
    s16 unk02;
    s16 unk04;
    u8 unk06[0xC - 0x6];
    s16 unk0C;
    u8 unk0E[0x14 - 0xE];
    union {
        UnkEntry unk14[8];
        u32 unk14_w[8];
    };
    u8 unk34[0x48 - 0x34];
    s16 unk48;
    u8 unk4A[0x50 - 0x4A];
    u16* unk50;
    u8 unk54;
};

extern u8* lbl_00FCF7EC;
extern void* lbl_00EDBE90;

extern "C" int fn_00C245F8(void* a, u32 id, void* b);
extern "C" s16 fn_009AC374(void* a, int count, int size);

extern "C" void fn_005E6BC0(void* self, UnkList* list, s16 page) {
    int i;
    int count = 0;
    int first = page * 8;
    int last = first + 7;
    list->unk02 = page;
    s16 num = list->unk48;
    list->unk0C = 0;
    list->unk14_w[0] = 0;
    list->unk14_w[1] = 0;
    list->unk14_w[2] = 0;
    list->unk14_w[3] = 0;
    list->unk14_w[4] = 0;
    list->unk14_w[5] = 0;
    list->unk14_w[6] = 0;
    list->unk14_w[7] = 0;
    for (i = 0; i < num; i++) {
        u16 id = list->unk50[i];
        int value;
        if (list->unk54 == 2) {
            if (id != 0) {
                value = 1;
            } else {
                continue;
            }
        } else {
            value = fn_00C245F8(lbl_00FCF7EC, id, lbl_00FCF7EC + 0x5C);
            if (id == 0) {
                continue;
            }
        }
        if (count < first || last < count || num <= count) {
        } else {
            list->unk14[list->unk0C].unk0 = id;
            switch (list->unk54) {
            case 0:
                list->unk14[list->unk0C].unk2 = value;
                break;
            case 1:
                break;
            case 2:
                list->unk14[list->unk0C].unk2 = value;
                break;
            }
            list->unk0C++;
        }
        count++;
    }
    int n = list->unk0C;
    if (n <= list->unk01) {
        if (n != 0) {
            n--;
        }
        list->unk01 = n;
    }
    list->unk04 = fn_009AC374(lbl_00EDBE90, (s16)count, 8);
    if (list->unk04 == 0) {
        list->unk04 = 1;
    }
}
