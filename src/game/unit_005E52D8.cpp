// Unit 0x005E52D8-0x005E5414 (.text): fn_005E52D8, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E52D8-0x005E5414 (.text): fn_005E52D8, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// The pointer at this global is the allocator passed to fn_00BF8914.
extern void* lbl_010572CC;

// Reserves size bytes, writes the size reserved to *out and returns the start (0 if none).
extern "C" u8* fn_00BF8914(void* heap, u32 size, u32* out);
extern "C" void __aeabi_memcpy4(void* dst, void* src, u32 size);
extern "C" void fn_005E023C(void* self, int full);

struct UnkRecord {
    u32 unk0_0 : 24;
    u32 type : 4;
    u32 unk0_28 : 4;
    u32 unk4;
    void* unk8;
    u32 unkC;
};

struct UnkEntry {
    u32 value : 27;
    u32 tag : 5;
    UnkRecord* record;
};

struct UnkMark {
    u32 unk0;
    u32 unk4;
};

struct UnkObj {
    u8 pad0[0x14];
    u8* cur;
    u8* end;
    u8 pad1C[0x34 - 0x1C];
    UnkEntry* entries;
    u32 count;
    u32 unk3C;
    u8 pad40[0x1B8 - 0x40];
    u32 unk1B8;
    u8 pad1BC[0x1C8 - 0x1BC];
    u32 unk1C8;
    u8 pad1CC[0x66C0 - 0x1CC];
    UnkMark marks[5];
    u32 depth;
    UnkRecord* records[0x100];
    u32 nrecords;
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

static inline void push(UnkObj* self, UnkRecord* rec) {
    self->records[self->nrecords++] = rec;
}

extern "C" void fn_005E52D8(UnkObj* self, int full) {
    fn_005E023C(self, full);
    UnkEntry* entries = self->entries;
    UnkMark* m = &self->marks[self->depth];
    u32 n = self->count - m->unk4;
    self->unk3C -= n;
    UnkEntry* dst = &entries[self->unk3C];
    __aeabi_memcpy4(dst, &entries[m->unk4], n * 8);
    self->count = m->unk4;
    UnkRecord* rec = (UnkRecord*)alloc(self, 0x10);
    rec->type = 6;
    rec->unk4 = m->unk0;
    rec->unkC = n;
    rec->unk8 = dst;
    UnkEntry* e = &self->entries[self->count++];
    e->tag = self->unk1B8;
    e->value = self->unk1C8 + (self->unk1B8 >> 5);
    e->record = rec;
    push(self, rec);
}
