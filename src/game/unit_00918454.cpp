// Unit 0x00918454-0x009185D8 (.text): fn_00918454, a leaf function with a loop or a
// switch, written from the original assembly (2026-12-18). Names are not proven.

#include "types.h"

struct UnkEntryB60 {
    u8 unk0;
    u8 unk1;
    u32 unk4;
};

struct UnkState {
    u8 unk000[0xB08];
    u32 unkB08;               // 0xB08
    u8 unkB0C;                // 0xB0C
    u8 unkB0D;                // 0xB0D
    u8 unkB0E[0xB17 - 0xB0E];
    u8 unkB17;                // 0xB17
    u8 unkB18[0xB24 - 0xB18]; // 0xB18
    u32 unkB24[(0xB50 - 0xB24) / 4]; // 0xB24
    u8 unkB50;                // 0xB50
    u8 unkB51;                // 0xB51
    u32 unkB54;               // 0xB54
    u8 unkB58[0xB5C - 0xB58];
    u8 unkB5C;                // 0xB5C
    UnkEntryB60 unkB60[(0xB90 - 0xB60) / 8]; // 0xB60
    u8 unkB90[0xB94 - 0xB90];
    u8 unkB94;                // 0xB94
    u8 unkB95;                // 0xB95
    u32 unkB98;               // 0xB98
    u8 unkB9C[0xBA0 - 0xB9C];
    u8 unkBA0;                // 0xBA0
    u8 unkBA1;                // 0xBA1
    u32 unkBA4;               // 0xBA4
};

struct Unk00918454 {
    u8 unk000[0xE28];
    UnkState* mState; // 0xE28
};

// Steps the state at 0xE28 back according to its kind at 0xB0C; 0 when nothing to do.
extern "C" s32 fn_00918454(Unk00918454* self) {
    switch (self->mState->unkB0C) {
    case 0:
        if (self->mState->unkB17 == 0) {
            return 0;
        }
        self->mState->unkB17--;
        self->mState->unkB0D = self->mState->unkB18[self->mState->unkB17];
        self->mState->unkB08 = self->mState->unkB24[self->mState->unkB17];
        break;
    case 2:
    case 18:
        self->mState->unkB0C = self->mState->unkB50;
        self->mState->unkB0D = self->mState->unkB51;
        self->mState->unkB08 = self->mState->unkB54;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 11:
    case 17:
        self->mState->unkB0C = self->mState->unkB94;
        self->mState->unkB0D = self->mState->unkB95;
        self->mState->unkB08 = self->mState->unkB98;
        break;
    case 1:
        self->mState->unkB5C--;
        self->mState->unkB0C = self->mState->unkB60[self->mState->unkB5C].unk0;
        self->mState->unkB0D = self->mState->unkB60[self->mState->unkB5C].unk1;
        self->mState->unkB08 = self->mState->unkB60[self->mState->unkB5C].unk4;
        break;
    case 10:
        self->mState->unkB0C = self->mState->unkBA0;
        self->mState->unkB0D = self->mState->unkBA1;
        self->mState->unkB08 = self->mState->unkBA4;
        break;
    default:
        return 0;
    }
    return 1;
}
