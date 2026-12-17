// Unit 0x001B75D4-0x001B760C (.text). Draft from src/game/unit_00106518.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010B5808[];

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

extern "C" void* fn_001B75D4(u32 arg0, u32 arg1) {
    return fn_001076CC(lbl_010B5808)->unk24(arg0, arg1, *(u32*)(lbl_010B5808 + 0x1C));
}
