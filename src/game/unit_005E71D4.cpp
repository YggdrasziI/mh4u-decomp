// Unit 0x005E71D4-0x005E7204 (.text): fn_005E71D4, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E71D4-0x005E7204 (.text): fn_005E71D4, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

struct UnkState {
    u8 unk0;  // 0x0
    u8 unk1;  // 0x1
    u8 unk2[2];
    u8 unk4;  // 0x4
};

extern UnkState lbl_0108B9BC;

extern "C" void fn_005EBB24(UnkState* state, int arg1);
extern "C" void fn_00624DDC(void);

extern "C" void fn_005E71D4(void) {
    UnkState* state = &lbl_0108B9BC;
    fn_005EBB24(state, 1);
    state->unk4 = 0;
    state->unk0 = 0;
    state->unk1 = 0;
    fn_00624DDC();
}
