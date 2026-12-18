// Unit 0x005E92C8-0x005E9304 (.text): fn_005E92C8, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E92C8-0x005E9304 (.text): fn_005E92C8, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

extern void* lbl_00FCF7EC;

extern "C" void fn_00C225AC(void* a, void* b);

static inline void* getEntry(void** self, u32 i) {
    if (i < 0x38) {
        return self[i];
    }
    return 0;
}

extern "C" void fn_005E92C8(void** self) {
    for (int i = 0; i < 6; i++) {
        void* p = getEntry(self, i);
        if (p != 0) {
            fn_00C225AC(lbl_00FCF7EC, p);
        }
    }
}
