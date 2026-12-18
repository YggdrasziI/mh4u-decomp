// Unit 0x005E7038-0x005E7084 (.text): fn_005E7038, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E7038-0x005E7084 (.text): fn_005E7038, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// A 0x20-byte table in .rodata stored at offset 0 of the object (a vtable, hypothesis).
extern u8 lbl_00E64E24[];
// A pointer-sized global cleared when not 0.
extern void* lbl_00ED2E40;
// A 0x20-byte .bss object passed to fn_001076CC (an MtDTI-like record, hypothesis).
extern u8 lbl_0108A1EC[];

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

extern "C" UnkDtiTarget* fn_001076CC(void* dti);

// Written like fn_005DDE6C: the vtable store and the clear of lbl_00ED2E40 in a
// destructor called through an inline helper that returns the object, so the store
// through r0 is scheduled before r0 is saved, as in the original (a plain function
// body gives 57.12 %). A plain static inline helper returning self matches too.
struct Unk005E7038 {
    void* vtbl;
    ~Unk005E7038() {
        vtbl = lbl_00E64E24;
        if (lbl_00ED2E40 != 0) {
            lbl_00ED2E40 = 0;
        }
    }
};

// Destroys the object and returns it.
static inline Unk005E7038* destroy(Unk005E7038* self) {
    self->~Unk005E7038();
    return self;
}

// Resets the object, then calls slot 0x38 of the object fn_001076CC gives for
// lbl_0108A1EC with it.
extern "C" void fn_005E7038(Unk005E7038* self) {
    Unk005E7038* p = destroy(self);
    fn_001076CC(lbl_0108A1EC)->unk38(p);
}
