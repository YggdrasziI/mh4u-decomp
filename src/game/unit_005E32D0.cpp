// Unit 0x005E32D0-0x005E3390 (.text): fn_005E32D0, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E32D0-0x005E3390 (.text): fn_005E32D0, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// The pointer at this global is the allocator passed to fn_00BF8914.
extern void* lbl_010572CC;

// Reserves size bytes, writes the size reserved to *out and returns the start (0 if none).
extern "C" u8* fn_00BF8914(void* heap, u32 size, u32* out);

// A 0x90-byte record taken from the block [0x14, 0x18).
struct UnkRecord {
    u32 unk0_0 : 24;
    u32 type : 4;
    u32 unk0_28 : 4;
    u32 unk4;
    u32 unk8;
};

// An entry of the array at 0x34: a 27-bit value, a 5-bit tag and the record.
struct UnkEntry {
    u32 value : 27;
    u32 tag : 5;
    UnkRecord* record;
};

struct UnkObj {
    u8 pad0[0x14];
    u8* cur;
    u8* end;
    u8 pad1C[0x34 - 0x1C];
    UnkEntry* entries;
    u32 count;
    u8 pad3C[0x1B8 - 0x3C];
    u32 unk1B8;
    u8 pad1BC[0x1C8 - 0x1BC];
    u32 unk1C8;
    u8 pad1CC[0x410 - 0x1CC];
    u32 unk410;
};

static inline void* alloc(UnkObj* self, u32 size) {
    if (self->cur + size > self->end) {
        u32 got = 0x1000;
        u8* p = fn_00BF8914(lbl_010572CC, got, &got);
        self->cur = p;
        if (p != 0) {
            p += got;
        }
        self->end = p;
    }
    void* r = self->cur;
    self->cur += size;
    return r;
}

extern "C" void fn_005E32D0(UnkObj* self) {
    UnkRecord* rec = (UnkRecord*)alloc(self, 0x90);
    rec->type = 0xB;
    rec->unk4 = 5;
    rec->unk8 = self->unk410;
    UnkEntry* e = &self->entries[self->count++];
    e->tag = self->unk1B8;
    e->value = self->unk1C8 + (self->unk1B8 >> 5);
    e->record = rec;
}
