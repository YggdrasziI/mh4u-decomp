// Unit 0x005E9A44-0x005E9B08 (.text): fn_005E9A44, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E9A44-0x005E9B08 (.text): fn_005E9A44, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

extern void* lbl_00FCF7EC;

extern "C" int fn_00C1B63C(void* a, void* b, int c);

extern "C" bool fn_005E9A44(void** self, int a, int b) {
    if ((u32)(a - 1) < 0x37 && b > 0 && b < 0x38) {
        void* p = self[a];
        void* q = self[b];
        bool same = a == b;
        bool empty = ((u32)p | (u32)q) == 0;
        bool low = a < 6 || b < 6;
        bool used;
        if (q != 0 && fn_00C1B63C(lbl_00FCF7EC, q, 8) != 0) {
            used = true;
        } else if (p != 0 && fn_00C1B63C(lbl_00FCF7EC, p, 8) != 0) {
            used = true;
        } else {
            used = false;
        }
        return !((used & low) | (same | empty));
    }
    return false;
}
