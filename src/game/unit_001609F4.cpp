#include "types.h"

struct UnkEntry {
    u16 unk0;
    u16 unk2;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    u16 unk8;
};

struct Unk001609F4 {
    u8 unk00[0xC4];
    UnkEntry* mEntries;  // 0xC4
};

// Copies one entry of another object.
extern "C" void fn_001609F4(Unk001609F4* self, Unk001609F4* other, s32 index) {
    UnkEntry* src = &other->mEntries[index];
    UnkEntry* dst = &self->mEntries[index];
    dst->unk0 = src->unk0;
    dst->unk4 = src->unk4;
    dst->unk6 = src->unk6;
    dst->unk2 = src->unk2;
    dst->unk5 = src->unk5;
    dst->unk7 = src->unk7;
    dst->unk8 = src->unk8;
}
