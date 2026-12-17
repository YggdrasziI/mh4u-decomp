// Unit 0x00356ED4-0x0035702C (.text): fn_00356ED4, a leaf function with a loop or a
// switch, written from the original assembly (2026-12-18). Names are not proven.
// NonMatching: 85.99 % (the original keeps the float max of limit as branches copied in both arms; ours is a conditional fcpys).

#include "types.h"

// Layout seen from the accesses of fn_00356ED4 only (29 entries per array).
struct Unk00356ED4 {
    u32 flags;        // 0x00
    u8 state[0x20];   // 0x04
    float cur[29];    // 0x24
    float max[29];    // 0x98
    u8 set[29];       // 0x10C
};

static inline const float& Min(const float& a, const float& b) {
    return a > b ? b : a;
}

static inline float MaxV(float x, float y) {
    if (x < y) {
        return y;
    }
    return x;
}

// NonMatching (85.99 %): the original keeps the max of max[idx] and the start value
// as branches duplicated into both arms of the flag test; this source gives fcpyslo.
extern "C" int fn_00356ED4(Unk00356ED4* self, s16* p, int flag, int n, u32 mask, int idx) {
    int pos = 0;
    float a;
    float b;
    float m = self->max[idx];
    if (flag) {
        a = p[2];
        b = p[3];
    } else {
        a = p[0];
        b = p[1];
    }
    float limit = MaxV(m, a);
    if (flag) {
        self->set[idx] = 1;
    }
    if (n == 0xd || n == 0x2a) {
        if (self->cur[idx] > 0.0f) {
            pos = 1;
        }
        if (n == 0x2a) {
            for (int i = 0; i < 29; i++) {
                if (self->cur[i] > 0.0f) {
                    self->cur[i] += b;
                    self->cur[i] = Min(self->cur[i], self->max[i]);
                }
            }
        }
    } else if (self->flags & mask) {
        pos = 1;
    }
    if (pos == 1) {
        self->state[idx] = 2;
        self->cur[idx] += b;
        self->cur[idx] = Min(self->cur[idx], limit);
        return 1;
    }
    self->state[idx] = 1;
    self->cur[idx] = a;
    self->max[idx] = limit;
    return 0;
}
