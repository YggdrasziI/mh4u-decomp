// Unit 0x00328A90-0x00328AC8 (.text). Draft from src/game/unit_00106518.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010B9610[];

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

extern "C" void* fn_00328A90(u32 arg0, u32 arg1) {
    return fn_001076CC(lbl_010B9610)->unk24(arg0, arg1, *(u32*)(lbl_010B9610 + 0x1C));
}
