// Unit 0x005E3730-0x005E3834 (.text): fn_005E3730, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 72.58 % (plane loads shared differently in the loop, and the prologue loads).

// Unit 0x005E3730-0x005E3834 (.text): fn_005E3730, a box tested against six planes
// (frustum-style culling: -1 when outside one plane, else a bit per plane that holds
// the whole box), written from the original assembly (region batch, 2026-12-18).
// Names are not proven. NonMatching (72.58 %): register allocation and load sharing of
// the plane fields differ.

#include "types.h"

struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};
static inline Vec3 operator+(const Vec3& a, const Vec3& o) { return Vec3(a.x + o.x, a.y + o.y, a.z + o.z); }
static inline Vec3 operator-(const Vec3& a, const Vec3& o) { return Vec3(a.x - o.x, a.y - o.y, a.z - o.z); }
static inline Vec3 operator*(const Vec3& a, float f) { return Vec3(a.x * f, a.y * f, a.z * f); }

struct Vec4 {
    float x;
    float y;
    float z;
    float w;
    Vec4() {}
    Vec4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw) {}
};

static inline Vec3 xyz(const Vec4& v) { return Vec3(v.x, v.y, v.z); }

// Read at 0x0 and 0x10 of the second argument.
struct Box {
    Vec4 min; // 0x00
    Vec4 max; // 0x10
};

struct Plane {
    Vec3 n;  // 0x0
    float d; // 0xC
};

struct Unk005E3730 {
    u8 unk000[0xE0];
    Vec3 unkE0;   // 0xE0
    u8 unkEC[0x428 - 0xEC];
    u32 unk428;   // 0x428, address of six planes (aligned down to 16)
};

static inline float dot3(const Vec3& a, const Vec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
static inline float dot4v(Vec4 a, Vec4 b) { return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w; }
static inline Vec3 abs3nv(Vec3 v) { return Vec3(__fabsf(v.x), __fabsf(v.y), __fabsf(v.z)); }

extern "C" int fn_005E3730(Unk005E3730* self, Box* box) {
    // A local constant: it puts 0.0f first in the literal pool, as in the original.
    const float zero = 0.0f;
    Vec3 c = (xyz(box->min) + xyz(box->max)) * 0.5f;
    Vec3 e = xyz(box->max) - c;
    Vec4 pos(c.x + self->unkE0.x, c.y + self->unkE0.y, c.z + self->unkE0.z, 1.0f);
    Plane* planes = (Plane*)(self->unk428 & ~0xF);
    int result = 0;
    for (u32 i = 0; i < 6; i++) {
        float r = dot3(e, abs3nv(planes[i].n));
        float d = dot4v(pos, *(Vec4*)&planes[i]);
        if (d + r < zero) {
            return -1;
        }
        if (d - r > zero) {
            result |= 1 << i;
        }
    }
    return result;
}
