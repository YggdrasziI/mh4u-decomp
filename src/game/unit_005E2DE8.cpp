// Unit 0x005E2DE8-0x005E2EA0 (.text): fn_005E2DE8, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E2DE8-0x005E2EA0 (.text): fn_005E2DE8, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// The pointer at this global is the allocator passed to fn_00BF8914.
extern void* lbl_010572CC;

// Reserves size bytes, writes the size reserved to *out and returns the start (0 if none).
extern "C" u8* fn_00BF8914(void* heap, u32 size, u32* out);

// A 0x90-byte block taken from the buffer at [this+0x14].
struct UnkNode {
    u32 unk00_0 : 24;
    u32 unk00_24 : 4;
    u32 unk00_28 : 4;
    u32 unk04; // 0x04
};

// An 8-byte entry: a word of two bit fields, then a pointer to the block.
struct UnkEntry {
    u32 unk00_0 : 27;
    u32 unk00_27 : 5;
    UnkNode* unk04; // 0x04
};

struct Unk005E2DE8 {
    u8 unk00[0x14];
    u8* unk14;         // 0x14
    u8* unk18;         // 0x18
    u8 unk1C[0x34 - 0x1C];
    UnkEntry* unk34;   // 0x34
    u32 unk38;         // 0x38
    u8 unk3C[0x1B8 - 0x3C];
    u32 unk1B8;        // 0x1B8
    u8 unk1BC[0x1C8 - 0x1BC];
    u32 unk1C8;        // 0x1C8
};

// Inline helper: without it the constant 1 is materialized before the add.
static inline UnkNode* initNode(UnkNode* n) {
    n->unk00_24 = 0xB;
    n->unk04 = 1;
    return n;
}

extern "C" void fn_005E2DE8(Unk005E2DE8* self) {
    if (self->unk14 + 0x90 > self->unk18) {
        u32 got = 0x1000;
        u8* p = fn_00BF8914(lbl_010572CC, got, &got);
        self->unk14 = p;
        if (p != 0) {
            p += got;
        }
        self->unk18 = p;
    }
    UnkNode* node = (UnkNode*)self->unk14;
    self->unk14 += 0x90;
    initNode(node);
    UnkEntry* e = &self->unk34[self->unk38++];
    e->unk00_27 = self->unk1B8;
    e->unk00_0 = self->unk1C8 + (self->unk1B8 >> 5);
    e->unk04 = node;
}
