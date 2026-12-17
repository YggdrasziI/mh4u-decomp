// Unit 0x005DDEA8-0x005DDEC0 (.text): fn_005DDEA8, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// 0x38-byte read-only table, likely a vtable (not proven).
extern u8 lbl_00E64DCC[];

struct Unk005DDEA8 {
    void* unk00;  // 0x00, set to lbl_00E64DCC
    u8 unk04[0xC];
    s32 unk10;    // 0x10
};

// Stores the table pointer at 0x0 and -1 at 0x10, then returns the object
// (constructor-like: r0 stays live, which stops armcc's post-indexed str).
extern "C" Unk005DDEA8* fn_005DDEA8(Unk005DDEA8* self) {
    void* vt = lbl_00E64DCC;
    s32 m = -1;
    self->unk00 = vt;
    self->unk10 = m;
    return self;
}
