// Unit 0x005E8CC4-0x005E8FF0 (.text): fn_005E8CC4, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 87.62 % (colour building, loop compare order and the stack temporary in a saved register).

// Unit 0x005E8CC4-0x005E8FF0 (.text): fn_005E8CC4, written from the original
// assembly (region batch, 2026-12-18). Names are not proven. NonMatching (87.62 %).

#include "types.h"
#include <string.h>

struct UnkColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

struct UnkEntry {
    u8 unk0;
    u8 unk1;
    s8 unk2;
    u8 pad3[0xC - 0x3];
    UnkColor unkC;
    UnkColor unk10;
    u8 pad14[0x18 - 0x14];
};

struct UnkSub {
    u8 pad0[2];
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
};

struct UnkInner {
    u8 pad0[3];
    u8 unk3;
};

struct UnkOwner {
    u8 padE30[0xE30];
    UnkInner* unkE30;
};

struct UnkSelf {
    u8 pad0[0xA0];
    UnkEntry entries[8];
    u8 pad[0x1D0 - 0xA0 - 8 * 0x18];
    UnkOwner* unk1D0;
    u8 pad1D4[0x1EC - 0x1D4];
    UnkSub sub;
};

extern u8 lbl_00EECD50[];
extern u8 lbl_00EECD6F[];
extern void* lbl_00FB6B7C;

extern "C" u8 fn_002B2968(void*, u8, u32);
extern "C" void fn_0060B56C(UnkSelf*, u8, u8, const UnkColor&);
extern "C" void fn_0060D0E4(UnkSelf*, u8, u8, u8, const UnkColor&);

static inline void setColor(UnkColor* d, UnkColor c) {
    *d = c;
}

extern "C" void fn_005E8CC4(UnkSelf* self) {
    // The 32-byte table lives in the function's literal pool (0x005E8FC4): a string
    // literal shorter than 64 characters, copied to the stack.
    s8 table[32];
    memcpy(table, "\1\1\1\1\1\1\1\1\1\1\1\1\1\1\1\1\1\1\1\1\1\1\1\1\1\0\0\0\0\0\0", sizeof(table));
    UnkSub* sub = &self->sub;
    UnkEntry* e = self->entries;
    s16 k = sub->unk2 * sub->unk4;
    int i;
    for (i = 0; i < sub->unk5; i++, e++) {
        s8 v = table[i + sub->unk4 * 8];
        e->unk2 = v;
        e->unk0 = k;
        e->unk1 = (sub->unk3 == i);
        if (v == 0) {
            {
                UnkColor c;
                c.r = 0x8C; c.g = 0x8C; c.b = 0x8C; c.a = 0xFF;
                setColor(&e->unkC, c);
            }
            {
                UnkColor c;
                c.r = 0x64; c.g = 0x64; c.b = 0x64; c.a = 0xFF;
                setColor(&e->unk10, c);
            }
        } else {
            UnkColor c;
            if (e->unk1 == 1) {
                c.r = 0x7D; c.g = 0xE6; c.b = 0xBE; c.a = 0xFF;
            } else {
                c.r = 0x6E; c.g = 0x8C; c.b = 0x7E; c.a = 0xFF;
            }
            setColor(&e->unkC, c);
            if (e->unk1 == 1) {
                c.r = 0xF0; c.g = 0xF0; c.b = 0xF0; c.a = 0xFF;
            } else {
                c.r = 0xC3; c.g = 0xC3; c.b = 0xC3; c.a = 0xFF;
            }
            e->unk10 = c;
        }
        UnkInner* in = self->unk1D0->unkE30;
        u8 n = fn_002B2968(lbl_00FB6B7C, in->unk3, lbl_00EECD50[k]);
        if (lbl_00EECD6F[k] <= n) {
            n = lbl_00EECD6F[k] - 1;
        }
        fn_0060B56C(self, sub->unk4, i, UnkColor(e->unk10));
        fn_0060D0E4(self, sub->unk4, i, n, UnkColor(e->unkC));
        k++;
    }
    for (; i < 8; i++) {
        UnkColor tmp;
        tmp.r = 0xFF;
        tmp.g = 0xFF;
        tmp.b = 0xFF;
        tmp.a = 0xFF;
        fn_0060B56C(self, sub->unk4, i, tmp);
        tmp.r = 0xFF;
        tmp.g = 0xFF;
        tmp.b = 0xFF;
        tmp.a = 0xFF;
        fn_0060D0E4(self, sub->unk4, i, 0xFF, tmp);
    }
}
