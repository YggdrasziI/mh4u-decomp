// Unit 0x005EDCBC-0x005EDCF4 (.text): fn_005EDCBC, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005EDCBC-0x005EDCF4 (.text): fn_005EDCBC, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

struct UnkPair {
    void* unk0;
    void* unk4;
};

extern UnkPair lbl_0108F9F0;

extern "C" void fn_00AE53E0(void*, int);

// Calls fn_00AE53E0(p, 0) on each of the two non-null pointers of lbl_0108F9F0.
extern "C" void fn_005EDCBC(void) {
    if (lbl_0108F9F0.unk0 != 0) {
        fn_00AE53E0(lbl_0108F9F0.unk0, 0);
    }
    if (lbl_0108F9F0.unk4 != 0) {
        fn_00AE53E0(lbl_0108F9F0.unk4, 0);
    }
}
