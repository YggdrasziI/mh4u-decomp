// Unit 0x005DDB2C-0x005DDB58 (.text): fn_005DDB2C, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// The fields before 0x2A are not known.
struct Unk005DDB2C_A {
    u8 unk00[0x2A];
    u8 unk2A;
};

// The slots before 0x18 are not known.
struct Unk005DDB2C_B {
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
};

extern Unk005DDB2C_A* lbl_00FB6B7C;
extern Unk005DDB2C_B* lbl_0105729C;

// Clears the byte at 0x2A of the first global object, then calls slot 0x18 of the second.
extern "C" void fn_005DDB2C() {
    Unk005DDB2C_A* a = lbl_00FB6B7C;
    a->unk2A = 0;
    lbl_0105729C->unk18();
}
