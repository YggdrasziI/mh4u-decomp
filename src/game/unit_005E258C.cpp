// Unit 0x005E258C-0x005E25CC (.text): fn_005E258C, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E258C-0x005E25CC (.text): fn_005E258C, written from the original assembly
// (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// An 8-byte entry of the buffer; its fields are not used here.
struct Entry {
    u32 unk0;
    u32 unk4;
};

struct Obj {
    u8 pad0[0x34];
    Entry* unk34; // buffer start
    u32 unk38;
    u32 unk3C;
    u32 unk40;    // entry count
    Entry* unk44; // buffer end
};

extern "C" void fn_005E49C0(Obj* self);
extern "C" void fn_005E25CC(Obj* self);

// The count is stored at 0x40 first and read back for 0x44 and 0x3C: storing the shift
// result in each field gives the stores in another order.
extern "C" void fn_005E258C(Obj* self, Entry* buf, u32 size) {
    fn_005E49C0(self);
    self->unk38 = 0;
    self->unk40 = size >> 1;
    self->unk44 = buf + self->unk40;
    self->unk3C = self->unk40;
    self->unk34 = buf;
    fn_005E25CC(self);
}
