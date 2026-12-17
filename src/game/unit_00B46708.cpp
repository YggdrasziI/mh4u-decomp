// Unit 0x00B46708-0x00B46854 (.text): fn_00B46708, a leaf function with a loop or a
// switch, written from the original assembly (2026-12-18). Names are not proven.
// NonMatching: 99.34 % (obj, flags and type in a permutation of r3, r4, r12).

#include "types.h"

// Reads slot i (0 or 1) of the object at 0xA29C: false if its flag bit is clear.
// Written as an inline helper: inline, the test on i does not thread the
// skipped first slot straight back to the loop head (moveq r2, #1), as the
// plain if/continue form does.
static inline bool getSlot(u8* self, u32 i, u32& type, u32& level) {
    u8* obj = *(u8**)(self + 0xA29C);
    if (i == 0) {
        if (!(*(u32*)(obj + 0x1F8) & 0x100000)) {
            return false;
        }
        type = *(u16*)(obj + 0x2C0);
        level = *(u16*)(obj + 0x2C4);
    } else {
        if (!(*(u32*)(obj + 0x1F8) & 0x200000)) {
            return false;
        }
        type = *(u16*)(obj + 0x2C2);
        level = *(u16*)(obj + 0x2C6);
    }
    return true;
}

// Returns the argument scaled by the largest factor of the two slots, or 0 for
// the kinds 0x19 to 0x1D.
extern "C" float fn_00B46708(u8* self, int kind, float value) {
    float factor = 0.0f;
    float max = 0.0f;
    u32 i = 0;
    do {
        u32 type;
        u32 level;
        if (!getSlot(self, i, type, level)) {
            continue;
        }
        switch (type) {
        case 1:
            switch (level) {
            default:
                factor = 0.0f;
                break;
            case 1:
                factor = 0.16f;
                break;
            case 2:
                factor = 0.28f;
                break;
            }
            break;
        case 2:
            switch (level) {
            default:
                factor = 0.0f;
                break;
            case 1:
                factor = 0.16f;
                break;
            case 2:
                factor = 0.28f;
                break;
            }
            break;
        case 3:
            switch (level) {
            default:
                factor = 0.0f;
                break;
            case 1:
                factor = 0.16f;
                break;
            case 2:
                factor = 0.28f;
                break;
            }
            break;
        case 4:
            switch (level) {
            default:
                factor = 0.0f;
                break;
            case 1:
                factor = 0.16f;
                break;
            case 2:
                factor = 0.28f;
                break;
            }
            break;
        case 5:
            if (level == 1 || level == 2) {
                factor = 0.36f;
            } else {
                factor = 0.0f;
            }
            break;
        }
        if (max < factor) {
            max = factor;
        }
    } while (++i < 2);
    value *= max;
    if (kind == 0x1D || kind == 0x19) {
        value = 0.0f;
    } else if (kind == 0x1A || kind == 0x1B || kind == 0x1C) {
        value = 0.0f;
    }
    return value;
}
