// Unit 0x003EBC5C-0x003EBC88 (.text). Draft from src/game/unit_0014EB1C.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_0110C4D8[];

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

extern "C" void* fn_003CDF10(void* self);

extern "C" void fn_003EBC5C(void* self) {
    void* result = fn_003CDF10(self);
    fn_001076CC(lbl_0110C4D8)->unk38(result);
}
