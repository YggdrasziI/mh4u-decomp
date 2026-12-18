// Unit 0x005E2EA0-0x005E2F58 (.text): fn_005E2EA0, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E2EA0-0x005E2F58 (.text): fn_005E2EA0, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// The pointer at this global is the allocator passed to fn_00BF8914.
extern void* lbl_010572CC;

// Reserves size bytes, writes the size reserved to *out and returns the start (0 if none).
extern "C" u8* fn_00BF8914(void* heap, u32 size, u32* out);

struct UnkCmd {
    u32 unk00_0 : 24;
    u32 unk00_24 : 4;
    u32 unk00_28 : 4;
    u32 unk04;
};

struct UnkEntry {
    u32 unk00_0 : 27;
    u32 unk00_27 : 5;
    UnkCmd* unk04;
};

struct Unk005E2EA0 {
    u8 unk00[0x14];
    u8* unk14;      // 0x14 block start
    u8* unk18;      // 0x18 block end
    u8 unk1C[0x34 - 0x1C];
    UnkEntry* unk34; // 0x34
    u32 unk38;      // 0x38
    u8 unk3C[0x1B8 - 0x3C];
    u32 unk1B8;     // 0x1B8
    u8 unk1BC[0x1C8 - 0x1BC];
    u32 unk1C8;     // 0x1C8
};

// Same body as fn_005DEB90.
static inline void reserve(Unk005E2EA0* self, u32 size) {
    u32 got = ((size + 0xFFF) >> 12) << 12;
    u8* p = fn_00BF8914(lbl_010572CC, got, &got);
    self->unk14 = p;
    if (p != 0) {
        p += got;
    }
    self->unk18 = p;
}

// Takes size bytes from the block, reserving a new 0x1000-byte block when it is full;
// the inline form puts the load of [cmd] before `mov r1, #2` as in the original.
static inline UnkCmd* alloc(Unk005E2EA0* self, u32 size) {
    if (self->unk14 + size > self->unk18) {
        reserve(self, 0x1000);
    }
    UnkCmd* cmd = (UnkCmd*)self->unk14;
    self->unk14 += size;
    return cmd;
}

// Appends a 0x90-byte record of kind 0xB to the block and an entry pointing to it.
extern "C" void fn_005E2EA0(Unk005E2EA0* self) {
    UnkCmd* cmd = alloc(self, 0x90);
    cmd->unk00_24 = 0xB;
    cmd->unk04 = 2;
    UnkEntry* e = &self->unk34[self->unk38++];
    e->unk00_27 = self->unk1B8;
    e->unk00_0 = self->unk1C8 + (self->unk1B8 >> 5);
    e->unk04 = cmd;
}
