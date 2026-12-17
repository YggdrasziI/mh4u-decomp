#include "types.h"

// The MtDTI object of MtPhysicalAllocator (notes/CLASSES.md).
extern u8 lbl_010BD1F0[];

// The slots before 0x24 are not known.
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
};

// Returns the object of a table indexed by the 6-bit field of [dti, #0x18].
extern "C" UnkDtiTarget* fn_001076CC(void* dti);

// Calls slot 0x24 of the object fn_001076CC gives for the class, with the class id
// ([dti, #0x1C]). The roles of the arguments are not known.
extern "C" void* fn_00106518(u32 arg0, u32 arg1) {
    return fn_001076CC(lbl_010BD1F0)->unk24(arg0, arg1, *(u32*)(lbl_010BD1F0 + 0x1C));
}
