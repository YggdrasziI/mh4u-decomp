// Unit 0x005E716C-0x005E71D4 (.text): fn_005E716C, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E716C-0x005E71D4 (.text): fn_005E716C, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

struct UnkState {
    u8 unk00[4];
    u8 unk04;
    u8 unk05[0x1E - 0x05];
    u16 unk1E;
};

struct UnkObj {
    u8 unk00[0x2B];
    u8 unk2B;
};

extern UnkState lbl_0108B9BC;
extern UnkObj* lbl_00FB6B7C;

// Returns whether the byte at 0x4 of a global is non-zero.
extern "C" bool fn_00B892D8(void);

extern "C" bool fn_005E716C(void) {
    if (lbl_0108B9BC.unk04 != 0) {
        return true;
    }
    if (lbl_0108B9BC.unk1E & 0xF) {
        return true;
    }
    switch (lbl_00FB6B7C->unk2B) {
    case 1:
    case 2:
        if (fn_00B892D8()) {
            return true;
        }
        break;
    }
    return false;
}
