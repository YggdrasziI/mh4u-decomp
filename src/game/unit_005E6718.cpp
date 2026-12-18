// Unit 0x005E6718-0x005E69F8 (.text): fn_005E6718, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E6718-0x005E69F8 (.text): fn_005E6718, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

extern void* lbl_00EDBE90;
extern u8* lbl_00FCF7EC;

struct UnkEntry {
    u16 unk0;
    u16 unk2;
};

struct UnkState {
    u8 state;
    u8 unk1;
    s16 unk2;
    s16 unk4;
    u8 pad6[2];
    int unk8;
    s16 unkC;
    s16 unkE;
    int unk10;
    UnkEntry unk14[10];
    int unk3C;
    u8 pad40[0x48 - 0x40];
    s16 unk48;
    u8 pad4A[0x54 - 0x4A];
    u8 unk54;
};

struct UnkObj {
    u32 unk0;
    UnkState st;
};

extern "C" int fn_009AC3A4(void*, int);
extern "C" int fn_009DB370(void*, int);
extern "C" int fn_009B3830(void*);
extern "C" int fn_00AA6480(void*);
extern "C" int fn_00AAB3B8(void*, s16*, s16, int, int, void*);
extern "C" int fn_00C245F8(u8*, int, u8*);
extern "C" int fn_00A02C60(void*, int, int);
extern "C" void fn_005E6BC0(UnkObj*, UnkState*, s16);
extern "C" int fn_005E6D08(UnkObj*, int, int, int, int, int, int);
extern "C" int fn_005E91AC(int, int, int, int, int, int);
extern "C" int fn_005EE9A0(int, int, int, int, int, int, void*);

// The u8 at 0x4 is a state (0 or 1). Returns 1 or 2 when an input was taken, else 0.
extern "C" int fn_005E6718(UnkObj* self, u32 flags, int arg2) {
    UnkState* st = &self->st;
    int result = 0;
    int b10 = (fn_009AC3A4(lbl_00EDBE90, 0x10) | (flags & 0x10)) ? 1 : 0;
    int b20 = (fn_009AC3A4(lbl_00EDBE90, 0x20) | (flags & 0x20)) ? 1 : 0;
    int b3 = (fn_009DB370(lbl_00EDBE90, 3) | (flags & 3)) ? 1 : 0;
    int bC = (fn_009DB370(lbl_00EDBE90, 0xC) | (flags & 0xC)) ? 1 : 0;
    st->unk8 = 0;
    switch (st->state) {
    case 0:
        if (st->unkC != 0 && b10) {
            if (st->unk54 == 2) {
                if ((s16)fn_00A02C60(lbl_00EDBE90, st->unk14[st->unk1].unk0, 1) > 0) {
                    result = 1;
                    st->unkE = 1;
                }
            } else {
                st->unkE = 1;
                if (st->unk3C == 0) {
                    result = 1;
                    break;
                }
                st->state = 1;
                int r = fn_00C245F8(lbl_00FCF7EC, st->unk14[st->unk1].unk0, lbl_00FCF7EC + 0x5C);
                if (r <= st->unk3C) {
                    st->unk10 = r;
                } else {
                    st->unk10 = st->unk3C;
                }
            }
        } else if (b20) {
            result = 2;
        } else if (arg2 == 0) {
            if (b3) {
                st->unk1 = fn_005E91AC(st->unk1, st->unkC, fn_009B3830(lbl_00EDBE90), 1, 2, -1);
            } else if (bC) {
                s16 row = fn_005EE9A0(st->unk2, st->unk4, fn_009B3830(lbl_00EDBE90), 4, 8, -1, &st->unk8);
                st->unk2 = row;
                fn_005E6BC0(self, st, row);
            }
        } else {
            UnkState* s = &self->st;
            s16 row = s->unk2;
            int idx = s->unk1 + row * 8;
            int r = fn_005E6D08(self, idx, s->unk48, 2, 4, 1, 1);
            int rem = r % 8;
            int q = r / 8;
            if (q != row) {
                s->unk2 = q;
                fn_005E6BC0(self, s, q);
                s->unk1 = rem;
            } else if (r != idx) {
                s->unk1 = rem;
            }
        }
        break;
    case 1: {
        int a = fn_009B3830(lbl_00EDBE90);
        int b = fn_00AA6480(lbl_00EDBE90);
        int r = fn_00AAB3B8(lbl_00EDBE90, &st->unkE, (s16)st->unk10, b, a, &st->unk8);
        if (r == 1) {
            result = 1;
        } else if (r == 2) {
            st->state = 0;
        }
        break;
    }
    }
    return result;
}
