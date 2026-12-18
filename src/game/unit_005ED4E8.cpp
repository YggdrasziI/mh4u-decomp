// Unit 0x005ED4E8-0x005ED650 (.text): fn_005ED4E8, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005ED4E8-0x005ED650 (.text): fn_005ED4E8, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

struct UnkCtx {
    u8 unk00[5];
    u8 unk05;
    u8 unk06[0x1E - 0x6];
    u16 unk1E;
};

struct UnkSub {
    u8 unk00[0x16];
    u8 unk16;
    u8 unk17;
};

struct UnkGlobal {
    u8 unk00[0x9788];
    UnkSub unk9788;
    u8 unk97A0[0x97AC - 0x97A0];
    u8 unk97AC;
};

extern UnkGlobal* lbl_00EDBE90;
extern u8* lbl_00FB5EDC;
extern void* lbl_00FB6B7C;

extern "C" u8* fn_0013F230();
extern "C" int fn_00A40520(void*);
extern "C" int fn_00D05774(void*);
extern "C" int fn_00B40A48(void*);
extern "C" int fn_0019FBF0(void*);
extern "C" int fn_002A3DE0();
extern "C" int fn_00296A28();
extern "C" int fn_002A4A68();
extern "C" int fn_00B8AFB4();

extern "C" int fn_005ED4E8(UnkCtx* self) {
    if (self->unk05 == 2) {
        if (lbl_00EDBE90->unk97AC == 1) {
            return 1;
        }
        if (fn_00A40520(lbl_00EDBE90) == 0) {
            return 1;
        }
        UnkSub* sub = &lbl_00EDBE90->unk9788;
        if (sub->unk16 != 0) {
            return 1;
        }
    } else {
        u8* p = fn_0013F230();
        if (p[0x1BE] != 0) {
            return 1;
        }
        if (p[0x1C5] == 1) {
            return 1;
        }
        void* q = *(void**)p;
        if (q != 0) {
            if (fn_00D05774(q) != 0) {
                return 1;
            }
            if (fn_00B40A48(q) != 0) {
                return 1;
            }
        }
    }
    if (fn_0019FBF0(lbl_00FB5EDC) != 0) {
        return 1;
    }
    u8* g = (u8*)lbl_00FB6B7C;
    if (g[0x2F7C] != 0) {
        return 6;
    }
    if (g[0x2FB1] == 0) {
        return 1;
    }
    if (fn_002A3DE0() != 0) {
        return 1;
    }
    if (fn_00296A28() != 0) {
        return 1;
    }
    if (fn_002A4A68() == 0) {
        if (fn_00B8AFB4() == 0) {
            return 0;
        }
        self->unk1E |= 0x2000;
    }
    return 5;
}
