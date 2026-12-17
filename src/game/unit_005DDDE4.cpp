// Unit 0x005DDDE4-0x005DDDFC (.text): fn_005DDDE4, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// The record slot 0x14 returns; the field at 0x4 is read.
struct UnkRecord {
    u32 unk00;
    u32 unk04;
};

// The slots before 0x14 are not known.
struct UnkObject {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual UnkRecord* vf14();
};

// Returns the field at 0x4 of the record slot 0x14 of the object gives.
extern "C" u32 fn_005DDDE4(UnkObject* obj) {
    return obj->vf14()->unk04;
}
