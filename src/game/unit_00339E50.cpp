// Unit 0x00339E50-0x00339F20 (.text): fn_00339E50, a leaf function with a loop or a
// switch, written from the original assembly (2026-12-18). Names are not proven.
// NonMatching: 99.33 % (r3 and r12 swapped (flags>>16 and the hoisted zero)).

#include "types.h"

// Time keys of a fade (layout read from this function only; names are hypotheses).
struct UnkFadeKeys {
    u32 flags;     // 0x0: bits 30 and 31 turn the fade in and the fade out off
    u8 unk04[0xC];
    float start;     // 0x10
    float inEnd;     // 0x14
    float outStart;  // 0x18
    float end;       // 0x1C
};

// Copies the colour at [obj, #0x44] to out, then sets its alpha byte for the time t:
// 0 outside ]start, end[, a ramp up before inEnd, a ramp down after outStart.
extern "C" void fn_00339E50(u8* out, u8* obj, UnkFadeKeys* keys, float t) {
    u32 color = *(u32*)(obj + 0x44);
    u32 flags = keys->flags >> 16;
    *(u32*)out = color;
    if (keys->start >= t) {
        out[3] = 0;
    } else if (keys->end <= t) {
        out[3] = 0;
    } else if (t < keys->inEnd) {
        if (flags & 0x4000) {
            out[3] = 0;
        } else {
            out[3] = (u8)((t - keys->start) / (keys->inEnd - keys->start) * (float)(color >> 24));
        }
    } else if (t > keys->outStart) {
        if (flags & 0x8000) {
            out[3] = 0;
        } else {
            out[3] = (u8)((1.0f - (t - keys->outStart) / (keys->end - keys->outStart)) * (float)(color >> 24));
        }
    }
}
