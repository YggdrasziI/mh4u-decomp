// Unit 0x005E30AC-0x005E3228 (.text): fn_005E30AC, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 59.01 % (the global vector and the plane are reloaded inside the loop in the original).

// Unit 0x005E30AC-0x005E3228 (.text): fn_005E30AC, a test of a box against the six planes
// of a table, written from the original assembly (region batch, 2026-12-18). Names are
// not proven.
// NonMatching (59.01 %): the original reloads lbl_010E62F8 and the plane (fldmias) inside
// the loop; armcc here hoists the global and reuses the first plane load.

#include "types.h"

typedef float f32;

struct Vec3 {
    f32 x, y, z;
};

struct Vec4 {
    f32 x, y, z, w;
};

// The 4x4 matrix at the start of the argument, then three extents at 0x40.
struct UnkBox {
    f32 m[4][4];
    f32 ext[3];
};

extern Vec4 lbl_010E62F8;

extern "C" u32 fn_005E30AC(u8* self, UnkBox* box, u32 mask) {
    f32 m30, m31, m32;
    m31 = box->m[3][1] + *(f32*)(self + 0xE4);
    m30 = box->m[3][0] + *(f32*)(self + 0xE0);
    m32 = box->m[3][2] + *(f32*)(self + 0xE8);
    Vec4* planes = (Vec4*)(*(u32*)(self + 0x428) & ~0xF);
    f32 m00 = box->m[0][0];
    f32 m01 = box->m[0][1];
    f32 m02 = box->m[0][2];
    f32 m03 = box->m[0][3];
    f32 m10 = box->m[1][0];
    f32 m11 = box->m[1][1];
    f32 m12 = box->m[1][2];
    f32 m13 = box->m[1][3];
    f32 m20 = box->m[2][0];
    f32 m21 = box->m[2][1];
    f32 m22 = box->m[2][2];
    f32 m23 = box->m[2][3];
    f32 m33 = box->m[3][3];
    f32 ex = box->ext[0];
    f32 ey = box->ext[1];
    f32 ez = box->ext[2];
    u32 result = mask;
    u32 i;
    for (i = 0; i < 6; i++) {
        u32 bit = 1 << i;
        if (bit & mask) {
            continue;
        }
        Vec4 c = lbl_010E62F8;
        Vec4 q = planes[i];
        Vec4 l;
        l.x = m00 * q.x + m01 * q.y + m02 * q.z + m03 * q.w;
        l.y = m10 * q.x + m11 * q.y + m12 * q.z + m13 * q.w;
        l.z = m20 * q.x + m21 * q.y + m22 * q.z + m23 * q.w;
        l.w = m30 * q.x + m31 * q.y + m32 * q.z + m33 * q.w;
        Vec3 n = *(Vec3*)&planes[i];
        f32 len = __sqrtf(n.x * n.x + n.y * n.y + n.z * n.z);
        l.x *= len;
        l.y *= len;
        l.z *= len;
        l.w *= len;
        f32 r = __fabsf(l.x) * ex + __fabsf(l.y) * ey + __fabsf(l.z) * ez;
        f32 dist = c.x * l.x + c.y * l.y + c.z * l.z + c.w * l.w;
        if (dist + r < 0.0f) {
            return (u32)-1;
        }
        if (dist - r > 0.0f) {
            result |= bit;
        }
    }
    return result;
}
