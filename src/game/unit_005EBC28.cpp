// Unit 0x005EBC28-0x005EBC7C (.text): fn_005EBC28, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005EBC28-0x005EBC7C (.text): fn_005EBC28, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

struct UnkSub {
    u32 unk0;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
};

static inline void initSub(UnkSub* sub) {
    sub->unk6 = 0;
    sub->unk4 = 0;
    sub->unkA = 0xFFFF;
    sub->unk8 = 0xFFFF;
}

struct UnkObj {
    u8 unk0[0x288];
    UnkSub unk288;
    u8 unk294[2];
    u8 unk296;
    u8 unk297[4];
    u8 unk29B;
    u8 unk29C[0xC];
    UnkObj* unk2A8;
};

extern "C" void fn_005EECB4(UnkObj* self);
extern "C" void fn_0060F370(UnkObj* self);
extern "C" void fn_005EE078(UnkSub* sub);

extern "C" void fn_005EBC28(UnkObj* self) {
    fn_005EECB4(self);
    ((u8*)self)[0xA] = 1;
    fn_0060F370(self);
    UnkSub* sub = &self->unk288;
    initSub(sub);
    self->unk29B = 0;
    self->unk288.unk0 = 0;
    self->unk296 = 0;
    self->unk2A8 = self;
    fn_005EE078(sub);
}
