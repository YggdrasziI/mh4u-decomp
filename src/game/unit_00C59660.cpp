// Unit 0x00C59660-0x00C59698 (.text). Draft from src/game/unit_00106518.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010BB350[];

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

extern "C" UnkDtiTarget* fn_001076CC(void* dti);

extern "C" void* fn_00C59660(u32 arg0, u32 arg1) {
    return fn_001076CC(lbl_010BB350)->unk24(arg0, arg1, *(u32*)(lbl_010BB350 + 0x1C));
}
