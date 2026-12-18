// Unit 0x005E7004-0x005E7038 (.text): fn_005E7004, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E7004-0x005E7038 (.text): fn_005E7004, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

extern "C" void __aeabi_memclr4(void* arg0, u32 arg1);

// Read-only object at 0x00E64E24 (0x20 bytes), stored at offset 0 (a vtable, hypothesis).
extern const u32 lbl_00E64E24[];

struct UnkObj {
    const u32* unk00;  // 0x00
    u8 unk04[0x58];    // 0x04
    u8 unk5C[0x4C];    // 0x5C
};

extern "C" UnkObj* fn_005E7004(UnkObj* self) {
    self->unk00 = lbl_00E64E24;
    __aeabi_memclr4(self->unk04, sizeof(self->unk04));
    __aeabi_memclr4(self->unk5C, sizeof(self->unk5C));
    return self;
}
