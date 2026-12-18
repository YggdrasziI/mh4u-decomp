// Unit 0x005E2234-0x005E2288 (.text): fn_005E2234, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E2234-0x005E2288 (.text): fn_005E2234, written from the original assembly
// (region batch, 2026-12-18). Names are not proven.

#include "types.h"

extern "C" void fn_005E26F0(u8* self, u32 arg1);

// An entry of the 8-byte table at 0x66C0, indexed by the word at 0x66E8.
struct UnkEntry {
    u32 unk0;
    u32 unk4;
};

extern "C" void fn_005E2234(u8* self, u16 arg1, u32 arg2, u32 arg3) {
    UnkEntry* e = (UnkEntry*)(self + *(u32*)(self + 0x66E8) * 8 + 0x66C0);
    e->unk0 = arg2;
    e->unk4 = *(u32*)(self + 0x38);
    fn_005E26F0(self, arg3);
    *(u16*)(self + 0x1BE) = arg1;
    *(u32*)(self + 0x1E4) = 0;
}
