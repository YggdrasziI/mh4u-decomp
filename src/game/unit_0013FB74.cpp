#include "types.h"

// The MtDTI object of MtGeomAABB (notes/CLASSES.md).
extern u8 lbl_01107580[];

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

// Calls slot 0x38 of the object fn_001076CC gives for the class with the argument.
extern "C" void fn_0013FB74(void* arg0) {
    fn_001076CC(lbl_01107580)->unk38(arg0);
}
