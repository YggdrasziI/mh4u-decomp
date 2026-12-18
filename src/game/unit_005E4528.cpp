// Unit 0x005E4528-0x005E4580 (.text): fn_005E4528, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E4528-0x005E4580 (.text): fn_005E4528, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

extern "C" void* fn_0062CD68(u32 size, u32 align);
extern "C" void* fn_0062CC4C(void* obj, void* entries, u32 count, void* arg);

struct UnkEntry {
    u32 unk0;
    u32 unk4;
};

struct UnkObj {
    u8 pad0[0x34];
    UnkEntry* entries;
    u32 count;
    u8 pad3C[0xF0 - 0x3C];
    u32 start;
};

extern "C" void* fn_005E4528(UnkObj* self, void* arg) {
    u32 n = self->count - self->start;
    self->count = self->start;
    if (n == 0) {
        return 0;
    }
    void* p = fn_0062CD68(0x1AC, 0x10);
    if (p == 0) {
        return 0;
    }
    return fn_0062CC4C(p, &self->entries[self->start], n, arg);
}
