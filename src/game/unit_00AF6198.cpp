// Unit 0x00AF6198-0x00AF6268 (.text): fn_00AF6198, a leaf function with a loop or a
// switch, written from the original assembly (2026-12-18). Names are not proven.

#include "types.h"

struct UnkDti {
    u32 unk00;
    u32 unk04;
    u8 unk08[0x8];
    UnkDti* unk10;
};

extern UnkDti lbl_010B94B0;

struct UnkObj {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual UnkDti* vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    u8 unk04[0x8];
    UnkObj* unk0C;
};

struct UnkList {
    UnkObj* unk00;
    u8 unk04[0x14];
};

struct Unk00AF6198 {
    u8 unk00[0x20];
    UnkList unk20[8];
};

static inline bool fn_is(UnkDti* dti) {
    u32 id = lbl_010B94B0.unk04;
    if (dti->unk04 == id) return true;
    for (UnkDti* p = dti->unk10; p != 0; p = p->unk10) {
        if (p->unk04 == id) return true;
    }
    return false;
}
static inline UnkObj* fn_cast(UnkObj* obj) {
    bool r = fn_is(obj->vf14());
    if (r) return obj;
    return 0;
}
extern "C" void fn_00AF6198(Unk00AF6198* self) {
    const u32 ids[4] = {2, 3, 6, 7};
    for (u32 i = 0; i < 4; i++) {
        for (UnkObj* obj = self->unk20[(u8)ids[i]].unk00; obj != 0; obj = obj->unk0C) {
            UnkObj* found = fn_cast(obj);
            if (found != 0) {
                found->vf78();
            }
        }
    }
}
