// Unit 0x00133FC0-0x00134128 (.text): fn_00133FC0, a leaf function with a loop or a
// switch, written from the original assembly (2026-12-18). Names are not proven.

#include "types.h"

// Raw field accesses: the layout of the object is not known.
#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define U16(p, off) (*(u16*)((u8*)(p) + (off)))

// True when the state is at most max, is not 1, and the flag bits of mask are clear.
// The helper keeps armcc from threading the state == 1 test to the final store.
static inline bool canGo(u32 state, u32 max, u8* s, u32 mask) {
    return state <= max && state != 1 && !(U16(s, 0x938) & mask);
}

// Advances the state halfword at 0x2D0FE (0x932 of the sub-object at 0x2C7CC),
// values 0 to 7. Returns -30332 for a null object, 1 otherwise.
extern "C" s32 fn_00133FC0(u8* self) {
    u16 state = U16(self, 0x2D0FE);
    u8* s = self + 0x2C7CC;
    if (self == 0) {
        return -30332;
    }
    if (state == 7) {
        return 1;
    }
    if (state == 0) {
        if (U8(s, 0x354) == 2 && U16(s, 0x1CE4) == 0) {
            U16(s, 0x932) = 1;
            return 1;
        }
        U16(s, 0x932) = (U16(s, 0x938) & 0x100) ? 3 : 2;
    } else if (U8(s, 0x940) > U16(s, 0x37E) || U16(s, 0x37E) > U8(s, 0x941)) {
        U16(s, 0x932) = 7;
        return 1;
    } else if (U16(s, 0x932) <= 3 && U16(s, 0x932) != 1 && !(U16(s, 0x938) & 1) &&
               U16(s, 0x1CE4) != 0 && U16(self, 0x2E4D0) >= U16(s, 0x936)) {
        U16(s, 0x932) = 4;
        return 1;
    } else if (canGo(U16(s, 0x932), 4, s, 2) && U16(s, 0x1CE4) != 0) {
        U16(s, 0x932) = 5;
        return 1;
    } else if (canGo(U16(s, 0x932), 5, s, 0x20) && U16(s, 0x1CE4) != 0) {
        U16(s, 0x932) = 6;
    } else {
        U16(s, 0x932) = 7;
    }
    return 1;
}
