// Unit 0x005DDE6C-0x005DDEA8 (.text): fn_005DDE6C, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// The vtable of cArea (slot 0 is fn_005DDEA8, slot 1 this function) and the MtDTI
// object of cArea (notes/CLASSES.md).
extern u8 lbl_00E64DCC[];
extern u8 lbl_010E691C[];

// The slots before 0x38 are not known.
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
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38(void* arg0);
};

// Returns the object of a table indexed by the 6-bit field of [dti, #0x18].
extern "C" UnkDtiTarget* fn_001076CC(void* dti);

// The field at 0x10 is reset to -1 by a destructor of its own: written as a member
// with a destructor, the store of -1 is scheduled after the vtable store as in the
// original (a plain assignment puts it first).
struct Unk005DDE6C_10 {
    s32 unk00;
    ~Unk005DDE6C_10() { unk00 = -1; }
};

struct Unk005DDE6C {
    void* vtbl;
    u32 unk04;
    u32 unk08;
    u32 unk0C;
    Unk005DDE6C_10 unk10;
    ~Unk005DDE6C() { vtbl = lbl_00E64DCC; }
};

// Destroys the object and returns it (like fn_005DDEA8).
static inline Unk005DDE6C* destroy(Unk005DDE6C* self) {
    self->~Unk005DDE6C();
    return self;
}

// Resets the object, then calls slot 0x38 of the object fn_001076CC gives for cArea
// with it.
extern "C" void fn_005DDE6C(Unk005DDE6C* self) {
    Unk005DDE6C* p = destroy(self);
    fn_001076CC(lbl_010E691C)->unk38(p);
}
