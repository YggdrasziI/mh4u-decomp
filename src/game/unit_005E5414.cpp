// Unit 0x005E5414-0x005E57F4 (.text): fn_005E5414, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 99.76 % (two registers swapped in the unrolled body of the last loop).

// Unit 0x005E5414-0x005E57F4 (.text): fn_005E5414, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 99.76 % (r1/r12 swapped in the unrolled body of the last loop).

#include "types.h"

// The pointer at this global is the allocator passed to fn_00BF8914.
extern void* lbl_010572CC;

// Reserves size bytes, writes the size reserved to *out and returns the start (0 if none).
extern "C" u8* fn_00BF8914(void* heap, u32 size, u32* out);

// A 0x1C-byte element of the array passed as arg1.
struct UnkElem {
    u32 unk00;
    u32 unk04;
    u32 unk08;
    u32 idx1 : 10;
    u32 idx2 : 10;
    u32 idx0 : 12;
    u32 unk10;
    u32 unk14;
    u32 unk18;
};

struct UnkDesc {
    u8 unk00[0x14];
    u16 unk14;
    u8 unk16[0x40 - 0x16];
    u32* unk40;
    u32 unk44;
};

struct UnkBlockFC { void* unk00; void* unk04; void* unk08; void* unk0C; void* unk10; void* unk14; u32 unk18; };
struct UnkBlock120 { u32 unk00[2]; u32 unk08; u32 unk0C[11]; };
struct UnkBlock158 {
    u32 unk00;
    u32 unk04_0 : 30;
    u32 unk04_30 : 2;
    void* unk08;
    void* unk0C;
    void* unk10;
};
struct UnkBlock16C { u32 unk00; u32 unk04; u32 unk08; u32 unk0C; u32 unk10; u32 unk14; u32 unk18; };
struct UnkBlock188 { u32 unk00; u32 unk04[5]; };

struct UnkIdx { u32 idx : 12; u32 rest : 20; };
struct UnkRecord {
    UnkBlock188 head;
    UnkDesc* desc;
    void* values[1];
};

struct UnkObj {
    u8 unk00[0x14];
    u8* unk14;          // 0x14
    u8* unk18;          // 0x18
    u8 unk1C[0xFC - 0x1C];
    UnkBlockFC unkFC;   // 0xFC
    u32 unk118;         // 0x118
    void* unk11C;       // 0x11C
    UnkBlock120 unk120; // 0x120
    UnkBlock158 unk158; // 0x158
    UnkBlock16C unk16C; // 0x16C
    UnkBlock188 unk188; // 0x188
    UnkDesc* unk1A0;    // 0x1A0
    u8 unk1A4[0x1CC - 0x1A4];
    void* unk1CC;       // 0x1CC
    void* unk1D0;       // 0x1D0
    void* unk1D4;       // 0x1D4
    void* unk1D8;       // 0x1D8
    u8 unk1DC[0x210 - 0x1DC];
    void* unk210[0x400]; // 0x210
};

extern "C" void fn_005DEBD8(UnkObj* self, UnkRecord* rec, UnkDesc* desc);

// Reserves a new block of size bytes as [0x14, 0x18) (the body of fn_005DEB90).
static inline void reserve(UnkObj* self, u32 size) {
    u32 got = size;
    u8* p = fn_00BF8914(lbl_010572CC, got, &got);
    self->unk14 = p;
    if (p == 0) {
        self->unk18 = 0;
    } else {
        self->unk18 = p + got;
    }
}

// Takes size bytes from the block, reserving a new 0x1000-byte block when it is full.
static inline u8* alloc(UnkObj* self, u32 size) {
    if (self->unk14 + size > self->unk18) {
        reserve(self, 0x1000);
    }
    u8* p = self->unk14;
    self->unk14 = p + size;
    return p;
}

// Same with the size rounded up to 16 and the new block rounded up to 0x1000; the
// rounding in the inline keeps `0x1C + n * 4` and `+ 0xF` apart as in the original.
static inline u8* allocN(UnkObj* self, u32 size) {
    size = (size + 0xF) & ~0xF;
    if (self->unk14 + size > self->unk18) {
        reserve(self, ((size + 0xFFF) >> 12) << 12);
    }
    u8* p = self->unk14;
    self->unk14 = p + size;
    return p;
}

// Not matched (99.76 %). Copies each dirty block of the object to a new record taken
// from the block [0x14, 0x18) and keeps the records at 0x1CC-0x1D8; the element arg2 of
// the array at arg1 + 0x1C selects three values of the table at 0x210.
extern "C" int fn_005E5414(UnkObj* self, u32 arg1, u32 arg2) {
    UnkElem* elem = &((UnkElem*)(arg1 + 0x1C))[arg2];
    if (self->unk16C.unk14 != 0) {
        self->unk16C.unk14 = 0;
        UnkBlock16C* p = (UnkBlock16C*)alloc(self, 0x20);
        self->unk1D4 = p;
        *p = self->unk16C;
    }
    if (self->unkFC.unk18 != self->unk16C.unk18) {
        self->unkFC.unk18 = self->unk16C.unk18;
        UnkBlockFC* p = (UnkBlockFC*)alloc(self, 0x20);
        *p = self->unkFC;
        self->unk11C = p;
    }
    if (*((u32*)elem + 3) != 0) {
        if (elem->idx0 != 0) {
            void* v = self->unk210[elem->idx0];
            if (self->unk158.unk0C != v) {
                self->unk158.unk0C = v;
                self->unk158.unk04_30 = 1;
            }
        }
        if (elem->idx1 != 0) {
            void* v = self->unk210[elem->idx1];
            if (self->unk158.unk08 != v) {
                self->unk158.unk08 = v;
                self->unk158.unk04_30 = 1;
            }
        }
        if (elem->idx2 != 0) {
            void* v = self->unk210[elem->idx2];
            if (self->unk158.unk10 != v) {
                self->unk158.unk10 = v;
                self->unk158.unk04_30 = 1;
            }
        }
    }
    if (self->unk158.unk04_30 != 0) {
        self->unk158.unk04_30 = 0;
        UnkBlock158* p = (UnkBlock158*)alloc(self, 0x20);
        self->unk1CC = p;
        *p = self->unk158;
    }
    if (self->unk120.unk08 & 8) {
        self->unk120.unk08 &= ~8;
        UnkBlock120* p = (UnkBlock120*)alloc(self, 0x40);
        self->unk1D8 = p;
        *p = self->unk120;
    }
    if (self->unk188.unk00 & 1) {
        self->unk188.unk00 &= ~1;
        UnkDesc* desc = self->unk1A0;
        u32 n = desc->unk44;
        u32 size = 0x1C + n * 4;
        UnkRecord* rec = (UnkRecord*)allocN(self, size);
        rec->head = self->unk188;
        rec->desc = desc;
        UnkIdx* src = (UnkIdx*)rec->desc->unk40;
        for (u32 i = 0; i < n; i++) {
            rec->values[i] = self->unk210[src[i].idx];
        }
        if (desc->unk14 != 0) {
            fn_005DEBD8(self, rec, desc);
        }
        self->unk1D0 = rec;
    }
    return 1;
}
