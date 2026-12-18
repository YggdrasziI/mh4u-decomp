// Unit 0x005E47B4-0x005E4984 (.text): fn_005E47B4, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 97.69 % (the record pointer kept in r1 where the original copies it from r0).

// Unit 0x005E47B4-0x005E4984 (.text): fn_005E47B4, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching (97.69 %): the block pointer read after the allocation lands in r1 where the
// original reads it into r0 and copies it to r1 (`mov r1, r0`), then copies it back to r0
// for the entry (`mov r0, r1`); the rest is the same.

#include "types.h"

// The pointer at this global is the allocator passed to fn_00BF8914.
extern void* lbl_010572CC;

// Reserves size bytes, writes the size reserved to *out and returns the start (0 if none).
extern "C" u8* fn_00BF8914(void* heap, u32 size, u32* out);

// A row of four words, copied member by member.
struct UnkVec4 {
    u32 x, y, z, w;
    UnkVec4& operator=(const UnkVec4& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }
};

struct UnkMtx44 {
    UnkVec4 r0, r1, r2, r3;
    UnkMtx44& operator=(const UnkMtx44& o) {
        r0 = o.r0;
        r1 = o.r1;
        r2 = o.r2;
        r3 = o.r3;
        return *this;
    }
};

struct UnkMtx43 {
    UnkVec4 r0, r1, r2;
    UnkMtx43& operator=(const UnkMtx43& o) {
        r0 = o.r0;
        r1 = o.r1;
        r2 = o.r2;
        return *this;
    }
};

struct UnkObj;

// A 0x90-byte record taken from the block [0x14, 0x18), built with a class operator new
// (a global placement new or a plain alloc keeps the pointer in r0 throughout, 96.25 %).
struct UnkRecord {
    u32 unk0_0 : 24;
    u32 type : 4;
    u32 unk0_28 : 4;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    UnkMtx44 unk10;
    UnkMtx43 unk50;
    UnkVec4 unk80;
    UnkRecord(const UnkObj* self);
    static void* operator new(unsigned int size, UnkObj* self);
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
    u8 pad3C[0x60 - 0x3C];
    UnkMtx44 unk60;
    UnkMtx43 unkA0;
    UnkVec4 unkD0;
    u8 padE0[0x1B8 - 0xE0];
    u32 unk1B8;
    u8 pad1BC[0x1C8 - 0x1BC];
    u32 unk1C8;
    u8 pad1CC[0x410 - 0x1CC];
    u32 unk410;
};

inline UnkRecord::UnkRecord(const UnkObj* self) {
    type = 0xB;
    unk4 = 3;
    unk10 = self->unk60;
    unk50 = self->unkA0;
    unk80 = self->unkD0;
    unk8 = self->unk410;
}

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

inline void* UnkRecord::operator new(unsigned int size, UnkObj* self) {
    return alloc(self, size);
}

static inline void push(UnkObj* self, UnkRecord* rec) {
    UnkEntry* e = &self->entries[self->count++];
    e->tag = self->unk1B8;
    e->value = self->unk1C8 + (self->unk1B8 >> 5);
    e->record = rec;
}

extern "C" void fn_005E47B4(UnkObj* self) {
    UnkRecord* rec = new (self) UnkRecord(self);
    push(self, rec);
}
