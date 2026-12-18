// Unit 0x005E33F4-0x005E35CC (.text): fn_005E33F4, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 75.58 % (register allocation and scheduling of the point add, matrix product and rectangle loads).

// Unit 0x005E33F4-0x005E35CC (.text): fn_005E33F4, a point transform by a 4x4 matrix
// then a mapping to a viewport rectangle, written from the original assembly
// (region batch, 2026-12-18). Names are not proven.
// NonMatching (75.58 %): same instructions in both branches, register allocation and
// scheduling of the transform differ (the original loads only 0x138 early, then the
// three other rectangle words with one ldmia; the point lands in s0-s2).

#include "types.h"

extern u8* lbl_010572CC;

struct Vec3 {
    float x, y, z;
};

struct V4 {
    float x, y, z, w;
    V4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
};

struct UnkRect {
    s32 l, t, r, b;
    s32 width() const { return r - l; }
    s32 height() const { return b - t; }
};

struct UnkSelf {
    u8 pad0[0xE0];
    Vec3 unkE0;
    u8 padEC[0x12C - 0xEC];
    UnkRect unk12C;
    u8 pad13C[0x410 - 0x13C];
    u32 unk410;
};

static inline Vec3 operator+(const Vec3& a, const Vec3& b) {
    Vec3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

// The early return gives the original `and #8; movs lsr #3` test (a single && gives tst).
static inline bool isRotated() {
    u8* g = lbl_010572CC;
    if (*(u32*)(g + 0x6C28) == 0) {
        return false;
    }
    return (*(u32*)(g + 0x6BA4) & 8) >> 3;
}

extern "C" void fn_005E33F4(UnkSelf* self, V4* out, const Vec3* in) {
    Vec3 p = *in + self->unkE0;
    const float* m = (const float*)(self->unk410 & ~0xF);
    float rx = m[0] * p.x + m[4] * p.y + m[8] * p.z + m[12];
    float ry = m[1] * p.x + m[5] * p.y + m[9] * p.z + m[13];
    float rz = m[2] * p.x + m[6] * p.y + m[10] * p.z + m[14];
    float rw = m[3] * p.x + m[7] * p.y + m[11] * p.z + m[15];
    float inv = 1.0f / rw;
    s32 iw = self->unk12C.r - self->unk12C.l;
    s32 ih = self->unk12C.b - self->unk12C.t;
    float h = (float)ih;
    float w = (float)iw;
    if (isRotated()) {
        // Copied through a local so that the stores overwritten below are kept.
        V4 v(ry * inv, rx * inv, rz * inv, rw);
        *out = v;
        out->x = (1.0f - v.x) * h * 0.5f;
        out->y = w - (v.y + 1.0f) * w * 0.5f;
    } else {
        float nx = rx * inv;
        float ny = ry * inv;
        *out = V4(nx, ny, rz * inv, rw);
        out->x = (float)self->unk12C.width() * (nx + 1.0f) * 0.5f;
        out->y = (float)self->unk12C.height() * (1.0f - ny) * 0.5f;
    }
}
