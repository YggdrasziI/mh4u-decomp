// Unit 0x005E3834-0x005E3948 (.text): fn_005E3834, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 74.28 % (plane loads shared differently in the loop, and register of the result).

// Unit 0x005E3834-0x005E3948 (.text): fn_005E3834, a box tested against six planes
// (-1 when the box is outside one plane, else the input mask with a bit set for each
// plane that holds the whole box; planes whose bit is already set are skipped), written
// from the original assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching (74.28 %): register allocation differs (the original reloads max.y and
// max.z, reloads the plane with fldmias, and loads 1.0f after the planes pointer).

#include "types.h"

struct UnkVec3 {
    float x; // 0x0
    float y; // 0x4
    float z; // 0x8
    // Zeroing default constructor: its dead 0.0f stores put 0.0f first in the literal
    // pool, as in the original.
    UnkVec3() : x(0.0f), y(0.0f), z(0.0f) {}
    UnkVec3& operator+=(const UnkVec3& v) { x += v.x; y += v.y; z += v.z; return *this; }
};

struct UnkVec4 {
    float x; // 0x0
    float y; // 0x4
    float z; // 0x8
    float w; // 0xC
};

struct UnkBox {
    UnkVec3 min; // 0x00
    float pad0C;
    UnkVec3 max; // 0x10
    float pad1C;
};

struct Unk005E3834 {
    u8 unk000[0xE0];
    UnkVec3 unkE0; // 0xE0
    u8 unkEC[0x428 - 0xEC];
    u32 unk428;    // 0x428, address of the six planes (aligned down to 16)
};

extern "C" int fn_005E3834(Unk005E3834* self, UnkBox* box, u32 mask) {
    UnkVec3 c;
    c.x = (box->min.x + box->max.x) * 0.5f;
    c.y = (box->min.y + box->max.y) * 0.5f;
    c.z = (box->min.z + box->max.z) * 0.5f;
    UnkVec3 e;
    e.x = box->max.x - c.x;
    e.y = box->max.y - c.y;
    e.z = box->max.z - c.z;
    c += self->unkE0;
    float one = 1.0f;
    UnkVec4* planes = (UnkVec4*)(self->unk428 & ~0xF);
    int result = mask;
    for (u32 i = 0; i < 6; i++) {
        u32 bit = 1 << i;
        if (bit & mask) {
            continue;
        }
        const UnkVec4& p = planes[i];
        float r = __fabsf(p.x) * e.x + __fabsf(p.y) * e.y + __fabsf(p.z) * e.z;
        float d = c.x * p.x + c.y * p.y + c.z * p.z + one * p.w;
        if (d + r < 0.0f) {
            return -1;
        }
        if (d - r > 0.0f) {
            result |= bit;
        }
    }
    return result;
}
