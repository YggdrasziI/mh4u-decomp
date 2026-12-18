// Unit 0x005E5B14-0x005E5BE8 (.text): fn_005E5B14, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E5B14-0x005E5BE8 (.text): fn_005E5B14, written from the original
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

inline s32 sumEntries(const UnkEntry* e, int n) {
    s32 sum = 0;
    for (int i = 0; i < n; i++) {
        sum += e[i].unk2;
    }
    return sum;
}

inline void setup(UnkObj* self, UnkEntry* entries, u32 arg2, UnkDesc* desc) {
    UnkSub* sub = &self->unk5C;
    __aeabi_memclr4(&self->unk5C, sizeof(UnkSub));
    sub->unk38 = *(u32*)&desc->unk00;
    sub->unk3C = desc->unk04;
    sub->unk40 = desc->unk08;
    sub->unk44 = desc->unk0C;
    sub->unk48 = desc->unk10;
    sub->unk24 = entries;
    sub->unk28 = arg2;
    s16 count = (s16)desc->unk00 * (s16)desc->unk02;
    sub->unk2C = count;
    sub->unk1C = sumEntries(entries, count);
    if (sub->unk1C == 0) {
        sub->unk02 = 2;
    }
}

extern "C" void fn_005E5B14(UnkObj* self, UnkEntry* entries, UnkDesc* desc) {
    setup(self, entries, 0, desc);
}
