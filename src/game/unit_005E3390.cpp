// Unit 0x005E3390-0x005E33F4 (.text): fn_005E3390, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E3390 (.text): fn_005E3390, written from the original assembly
// (region batch, 2026-12-18). Names are not proven.

#include "types.h"

struct UnkObj {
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
    virtual u32 vf30(void* dst, u32 size);
};

extern "C" void fn_005E3390(u8* self, UnkObj* obj) {
    u32 r = obj->vf30(self, 0x10);
    if (r != 0) {
        if (r > 1) {
            *(u32*)(self + 0x4C) |= 0x80;
        } else {
            *(u32*)(self + 0x4C) |= 0x20;
        }
    } else {
        *(u32*)(self + 0x4C) |= 0x40;
    }
    *(u32*)(self + 0x54) = *(u32*)(self + 0x38);
    *(u32*)(self + 0x58) = r;
    *(UnkObj**)(self + 0xF8) = obj;
}
