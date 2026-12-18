// Unit 0x005E7108-0x005E716C (.text): fn_005E7108, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 82.17 % (the global's address kept in a scratch register, not r4).

// Unit 0x005E7108-0x005E716C (.text): fn_005E7108, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

struct UnkState {
    u8 unk00[0x4];
    u8 unk04;      // 0x04
    u8 unk05[0x1E - 0x5];
    u16 unk1E;     // 0x1E
};

struct UnkMode {
    u8 unk00[0x2B];
    u8 unk2B;      // 0x2B
};

extern UnkState lbl_0108B9BC;
extern UnkMode* lbl_00FB6B7C;

extern "C" int fn_00B892D8(void);

extern "C" int fn_005E7108(int check) {
    UnkState* state = &lbl_0108B9BC;
    if (check != 0) {
        u8 mode = lbl_00FB6B7C->unk2B;
        if (mode != 1 && mode != 2) {
            return 0;
        }
    }
    if (state->unk04 != 0 || (state->unk1E & 0xF) != 0) {
        return 1;
    }
    if (fn_00B892D8() != 0) {
        return 1;
    }
    return 0;
}
