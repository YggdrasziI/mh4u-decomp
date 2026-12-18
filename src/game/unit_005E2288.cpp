// Unit 0x005E2288-0x005E258C (.text): fn_005E2288, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 97.49 % (frame size, switch dispatch order and scheduling at the start of the 0x80 branch).

// Unit 0x005E2288-0x005E258C (.text): fn_005E2288, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// The pointer at this global is the allocator passed to fn_00BF8914.
extern void* lbl_010572CC;

// Reserves size bytes, writes the size reserved to *out and returns the start (0 if none).
extern "C" u8* fn_00BF8914(void* heap, u32 size, u32* out);

struct UnkSrc {
    u32 unk00_0 : 24;
    u32 kind : 4;
    u32 unk00_28 : 4;
};

struct UnkCopy7 { float v[7]; };
struct UnkCopy8 { float v[8]; };
struct UnkCopy9 { UnkCopy8 a; u32 b; };
struct UnkCopy10 { UnkCopy8 a; u32 b; u32 c; };

struct UnkDst {
    u32 unk00;
    u32 unk04;
    u32 unk08;
    u32 unk0C;
};

struct UnkEntry {
    u32 low : 27;
    u32 high : 5;
    void* data;
};

struct UnkObj;

struct UnkHandler {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual int vf34(UnkObj* obj, u32 index);
    virtual void vf38(UnkObj* obj, u32 index);
};

struct UnkObj {
    u8 unk00[0x10];
    u32* unk10;      // 0x10
    u8* unk14;       // 0x14
    u8* unk18;       // 0x18
    u8 unk1C[0x34 - 0x1C];
    UnkEntry* unk34; // 0x34
    s32 unk38;       // 0x38
    u8 unk3C[0x4C - 0x3C];
    u32 unk4C;       // 0x4C
    u8 unk50[0x54 - 0x50];
    s32 unk54;       // 0x54
    u32 unk58;       // 0x58
    u8 unk5C[0xF8 - 0x5C];
    UnkHandler* unkF8; // 0xF8
    u8 unkFC[0x1B8 - 0xFC];
    u32 unk1B8;      // 0x1B8
    u32 unk1BC_0 : 8;
    u32 unk1BC_8 : 8;
    u32 unk1BC_16 : 16;
    u8 unk1C0[0x1CC - 0x1C0];
    u32 unk1CC;      // 0x1CC
    u32 unk1D0;      // 0x1D0
    u8 unk1D4[0x1D8 - 0x1D4];
    u32 unk1D8;      // 0x1D8
    u8 unk1DC[0x1E0 - 0x1DC];
    u32 unk1E0 : 12;
    u32 unk1E0_12 : 20;
};

extern "C" int fn_005E5414(UnkObj* self, u32 arg1, u32 arg2);

// Takes size bytes from the block [0x14, 0x18), first reserving a new 0x1000-byte block
// when it is too small (the body of fn_005DEB90 with a constant size). The size
// reserved goes to the caller's single `got`: one local in fn_005E2288 gives the
// original's one stack slot at sp+0 below the spills; a local per inline copy gives
// one slot per copy, or (in a switch) one slot above the spills.
static inline u8* Alloc(UnkObj* self, u32 size, u32& got) {
    if (self->unk14 + size > self->unk18) {
        got = 0x1000;
        u8* p = fn_00BF8914(lbl_010572CC, got, &got);
        self->unk14 = p;
        if (p != 0) {
            p += got;
        }
        self->unk18 = p;
    }
    u8* p = self->unk14;
    self->unk14 = p + size;
    return p;
}

// Not matched (97.49 %): see the report. For each pass i below unk58 - 1 that the
// handler at 0xF8 accepts, copies the entries [unk54, unk38) of the table at 0x34 to the
// end of the table, cloning the record each one points to.
extern "C" void fn_005E2288(UnkObj* self) {
    u32 got;
    u32 flags = self->unk4C;
    if (flags & 0x40) {
        self->unk4C = flags & ~0x40;
        return;
    }
    if (flags & 0x80) {
        flags &= ~0x80;
        u32 n = self->unk58 - 1;
        self->unk4C = flags;
        s32 base = self->unk54;
        s32 count = self->unk38 - self->unk54;
        for (u32 i = 0; i < n; i++) {
            UnkHandler* h = self->unkF8;
            if (h->vf34(self, i) == 0) {
                continue;
            }
            u32 key = self->unk10[self->unk1E0 * 2];
            for (s32 j = count - 1; j >= 0; j--) {
                UnkEntry* entry = &self->unk34[base + j];
                UnkSrc* src = (UnkSrc*)entry->data;
                UnkDst* dst = 0;
                if (fn_005E5414(self, key, self->unk1BC_8) == 0) {
                    continue;
                }
                // An if chain: a switch on the same values gives other registers (91 %).
                u32 kind = src->kind;
                if (kind == 0) {
                    dst = (UnkDst*)Alloc(self, 0x20, got);
                    *(UnkCopy7*)dst = *(UnkCopy7*)src;
                } else if (kind == 1) {
                    dst = (UnkDst*)Alloc(self, 0x20, got);
                    *(UnkCopy8*)dst = *(UnkCopy8*)src;
                } else if (kind == 2) {
                    dst = (UnkDst*)Alloc(self, 0x30, got);
                    *(UnkCopy9*)dst = *(UnkCopy9*)src;
                } else if (kind == 3) {
                    dst = (UnkDst*)Alloc(self, 0x30, got);
                    *(UnkCopy10*)dst = *(UnkCopy10*)src;
                }
                dst->unk0C = self->unk1D0;
                dst->unk08 = self->unk1CC;
                dst->unk04 = self->unk1D8;
                s32 idx = self->unk38 + j;
                UnkEntry* out = &self->unk34[idx];
                u32 high = self->unk1B8;
                out->high = high;
                out->low = entry->low;
                out->data = dst;
            }
            self->unk38 += count;
            self->unkF8->vf38(self, i);
        }
    }
    self->unkF8 = 0;
    self->unk4C &= ~0xE0;
}
