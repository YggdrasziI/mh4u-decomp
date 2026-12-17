// Unit 0x005DDAF0-0x005DDB28 (.text): fn_005DDAF0, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// Read-only table of 0x38 bytes stored at offset 0x0 of the object (a vtable by its use;
// its class is not established).
extern u8 lbl_00E64D5C[];
// The MtDTI object of aDemo (notes/CLASSES.md).
extern u8 lbl_01081BC4[];

// The slots before 0x38, other than 0x24, are not known.
struct UnkDtiTarget {
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void* unk24(u32 arg0, u32 arg1, u32 id);
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38(void* arg0);
};

// Returns the object of a table indexed by the 6-bit field of [dti, #0x18].
extern "C" UnkDtiTarget* fn_001076CC(void* dti);
// Stores its own table at offset 0x0 and -1 at offset 0x10; returns its argument.
extern "C" void* fn_005DDEA8(void* self);

// Stores lbl_00E64D5C at offset 0x0, calls fn_005DDEA8, then passes its result to
// slot 0x38 of the object fn_001076CC gives for lbl_01081BC4
// (destructor-like shape; not established).
extern "C" void fn_005DDAF0(void* self) {
    *(void**)self = lbl_00E64D5C;
    void* r = fn_005DDEA8(self);
    fn_001076CC(lbl_01081BC4)->unk38(r);
}
