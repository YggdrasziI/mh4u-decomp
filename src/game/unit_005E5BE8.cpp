// Unit 0x005E5BE8-0x005E5CB8 (.text): fn_005E5BE8, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E5BE8-0x005E5CB8 (.text): fn_005E5BE8, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

struct UnkEntry {
    s16 unk0;
    s16 unk2;
};

struct UnkDesc {
    u16 unk00;
    u16 unk02;
    u32 unk04;
    u32 unk08;
    u32 unk0C;
    u16 unk10;
};

struct UnkSub {
    u8 unk00[2];
    u8 unk02;
    u8 unk03[0x1C - 0x3];
    s32 unk1C;           // 0x1C
    u8 unk20[0x24 - 0x20];
    UnkEntry* unk24;     // 0x24
    u32 unk28;           // 0x28
    s16 unk2C;           // 0x2C
    u8 unk2E[0x38 - 0x2E];
    u32 unk38;           // 0x38
    u32 unk3C;           // 0x3C
    u32 unk40;           // 0x40
    u32 unk44;           // 0x44
    u16 unk48;           // 0x48
};

struct UnkObj {
    u8 unk00[0x5C];
    UnkSub unk5C;
};

extern "C" void __aeabi_memclr4(void* arg0, u32 arg1);

extern "C" void fn_005E5BE8(UnkObj* self, UnkEntry* entries, u32 arg2, UnkDesc* desc) {
    UnkSub* sub = &self->unk5C;
    __aeabi_memclr4(&self->unk5C, sizeof(UnkSub));
    sub->unk38 = *(u32*)&desc->unk00;
    sub->unk3C = desc->unk04;
    sub->unk40 = desc->unk08;
    sub->unk44 = desc->unk0C;
    sub->unk48 = desc->unk10;
    sub->unk24 = entries;
    sub->unk28 = arg2;
    int i;
    s32 sum;
    // The two halves read into s16 locals and the loop bound read back from the field:
    // with a count local or a cast product the count lands in r5 instead of r7.
    s16 w = desc->unk00;
    s16 h = desc->unk02;
    sub->unk2C = w * h;
    sum = 0;
    for (i = 0; i < sub->unk2C; i++) {
        sum += entries[i].unk2;
    }
    sub->unk1C = sum;
    if (sum == 0) {
        sub->unk02 = 2;
    }
}
