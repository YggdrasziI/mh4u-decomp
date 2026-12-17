// Unit 0x00C0B64C-0x00C0B714 (.text): fn_00C0B64C, a leaf function with a loop or a
// switch, written from the original assembly (2026-12-18). Names are not proven.

#include "types.h"

struct UnkStep {
    u8 unk00[0x5C];
    float unk5C;  // 0x5C
};

// Object whose float at 0x5C is read as a step.
extern UnkStep* lbl_01057194;

struct Unk00C0B64C {
    u8 unk0000[0x1DE1];
    u8 unk1DE1;     // 0x1DE1
    u8 unk1DE2[2];
    float unk1DE4;  // 0x1DE4
};

static inline void Decrease(float* timer, float step) {
    if (*timer > 0.0f) {
        *timer -= step;
        if (!(*timer > 0.0f)) {
            *timer = 0.0f;
        }
    } else {
        *timer = 0.0f;
    }
}

// Decreases the float at 0x1DE4 by the step at [lbl_01057194, #0x5C], scaled by
// the mode byte at 0x1DE1, and clamps it at zero.
extern "C" void fn_00C0B64C(Unk00C0B64C* self) {
    switch (self->unk1DE1) {
    default:
        Decrease(&self->unk1DE4, lbl_01057194->unk5C);
        break;
    case 1:
        Decrease(&self->unk1DE4, lbl_01057194->unk5C * 2.5f);
        break;
    case 2:
        Decrease(&self->unk1DE4, lbl_01057194->unk5C * 0.85f);
        break;
    }
}
