// Unit 0x005E9940-0x005E9A44 (.text): fn_005E9940, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E9940-0x005E9A44 (.text): fn_005E9940, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

extern void* lbl_00FCF7EC;

extern "C" int fn_00C26170(void* a);
extern "C" void fn_00C1DB2C(void* a, int b, int c);
extern "C" u8* fn_00C21EE0(void* a, int b);
extern "C" void fn_00C21834(void* a, void* b, int c);

static inline void* getEntry(void** self, u32 i) {
    return i < 0x38 ? self[i] : 0;
}

static inline void refresh(void** self) {
    for (int j = 0; j < 0x32; j++) {
        void* p = getEntry(self, j + 6);
        if (p != 0) {
            fn_00C21834(lbl_00FCF7EC, p, 0);
            fn_00C21834(lbl_00FCF7EC, p, 1);
            fn_00C21834(lbl_00FCF7EC, p, 2);
        }
    }
}

// Takes a free handle, stores its object in the first empty slot from 6 on,
// then refreshes every slot; returns 0 when there is no handle or no slot.
extern "C" int fn_005E9940(void** self, int a, u8 b) {
    int h = fn_00C26170(lbl_00FCF7EC);
    if (h == 0xFFFF) {
        return 0;
    }
    fn_00C1DB2C(lbl_00FCF7EC, a, h);
    if (b != 0) {
        fn_00C21EE0(lbl_00FCF7EC, h)[0x48] = b;
    }
    for (int i = 6; i < 0x38; i++) {
        if (self[i] == 0) {
            self[i] = fn_00C21EE0(lbl_00FCF7EC, h);
            ((int*)self)[0x38]++;
            refresh(self);
            return 1;
        }
    }
    return 0;
}
