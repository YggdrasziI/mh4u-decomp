// Unit 0x006C15D0-0x006C16C8 (.text): fn_006C15D0, a leaf function with a loop or a
// switch, written from the original assembly (2026-12-18). Names are not proven.

#include "types.h"

struct UnkVec3 {
    float x;
    float y;
    float z;
};

struct UnkVec4 {
    float x;
    float y;
    float z;
    float w;
};

struct UnkEntry006C15D0 {
    u8 unk000[0x40];
    UnkVec3 unk040;  // 0x40
    u8 unk04C[0xC79 - 0x4C];
    u8 unkC79;       // 0xC79
    u8 unkC7A;
    u8 unkC7B;       // 0xC7B
    u8 unkC7C[0xCB0 - 0xC7C];
    UnkVec3 unkCB0;  // 0xCB0
};

struct Unk006C15D0 {
    u8 unk000[0x664];
    UnkEntry006C15D0* unk664[4];  // 0x664
};

extern UnkVec3 lbl_010E6378;

// Finds the b-th entry of kind a in state 2.
static inline bool findEntry(Unk006C15D0* self, u8 a, u8 state, u8 b, u32* index) {
    u8 count = 0;
    for (u32 i = 0; i < 4; i++) {
        UnkEntry006C15D0* e = self->unk664[i];
        if (e != 0 && e->unkC7B == a && e->unkC79 == state) {
            if (count == b) {
                *index = i;
                return true;
            }
            count++;
        }
    }
    return false;
}

// Gives the position of the b-th entry of kind a in state 2.
extern "C" s32 fn_006C15D0(Unk006C15D0* self, u8 a, u8 b, UnkVec4* out) {
    u32 index;
    if (findEntry(self, a, 2, b, &index)) {
        UnkEntry006C15D0* e = self->unk664[index];
        if (a == 3 && b == 2) {
            out->x = e->unkCB0.x;
            out->y = e->unkCB0.y;
            out->z = e->unkCB0.z;
            out->w = 0.0f;
            return 1;
        }
        out->x = e->unk040.x;
        out->y = e->unk040.y;
        out->z = e->unk040.z;
        out->w = 0.0f;
        return 1;
    }
    out->x = lbl_010E6378.x;
    out->y = lbl_010E6378.y;
    out->z = lbl_010E6378.z;
    out->w = 0.0f;
    return 0;
}
