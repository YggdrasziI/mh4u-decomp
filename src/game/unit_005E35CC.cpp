// Unit 0x005E35CC-0x005E3730 (.text): fn_005E35CC, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 80.27 % (registers of the matrix product accumulators, and the bit test written and plus lsr).

// Unit 0x005E35CC-0x005E3730 (.text): fn_005E35CC, projects a point (plus the offset at
// 0xE0) through the 4x4 matrix pointed to by 0x410 and maps it to the viewport at 0x12C,
// written from the original assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching (80.27 %): the VFP accumulators of the matrix product get other registers
// (m[5..7], m[12..15]), so the last two stores merge into fstmias; and the bit test at
// 0x6BA4 gives tst instead of and #8 / movs lsr #3.

#include "types.h"

struct Vec3 { float x, y, z; };
struct Vec4 { float x, y, z, w; };
struct Rect { s32 l, t, r, b; };
struct Mat44 { Vec4 r[4]; };
static inline Vec4 makeV4(float x, float y, float z, float w) { Vec4 r; r.x = x; r.y = y; r.z = z; r.w = w; return r; }

extern u8* lbl_010572CC;

static inline Vec3 add3(const Vec3& a, const Vec3& b) {
    Vec3 v;
    v.x = a.x + b.x;
    v.y = a.y + b.y;
    v.z = a.z + b.z;
    return v;
}

static inline Vec4 transform(Vec3 v, const Mat44* m) {
    return makeV4(
        m->r[0].x * v.x + m->r[1].x * v.y + m->r[2].x * v.z + m->r[3].x,
        m->r[0].y * v.x + m->r[1].y * v.y + m->r[2].y * v.z + m->r[3].y,
        m->r[0].z * v.x + m->r[1].z * v.y + m->r[2].z * v.z + m->r[3].z,
        m->r[0].w * v.x + m->r[1].w * v.y + m->r[2].w * v.z + m->r[3].w);
}

extern "C" void fn_005E35CC(Vec4* out, u8* self, const Vec3* in) {
    Vec3 v = add3(*in, *(Vec3*)(self + 0xE0));
    const Mat44* m = (const Mat44*)(*(u32*)(self + 0x410) & ~0xF);
    Vec4 r = transform(v, m);
    Rect rc = *(Rect*)(self + 0x12C);
    float width = (float)(rc.r - rc.l);
    float height = (float)(rc.b - rc.t);
    float inv = 1.0f / r.w;
    Vec4 p;
    p.x = r.x * inv;
    p.y = r.y * inv;
    p.z = r.z * inv;
    p.w = r.w;
    *out = p;
    out->x = (p.x + 1.0f) * width * 0.5f;
    out->y = (1.0f - p.y) * height * 0.5f;
    u8* g = lbl_010572CC;
    if (*(u32*)(g + 0x6C28) != 0 && ((*(u32*)(g + 0x6BA4) & 8) >> 3) != 0) {
        out->x = width - out->x;
    }
}
