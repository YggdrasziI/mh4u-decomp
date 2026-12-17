// Unit 0x005DDB58-0x005DDB78 (.text): fn_005DDB58, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// The slots before 0x2C are not known.
struct UnkTarget {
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
    virtual void unk2C(void* arg0);
};

// A pointer to an object (.data, 4 bytes).
extern UnkTarget* lbl_01057298;
// A .bss object of 0x20 bytes.
extern u8 lbl_01082260[];

// Calls slot 0x2C of the object lbl_01057298 points to with lbl_01082260.
extern "C" void fn_005DDB58() {
    lbl_01057298->unk2C(lbl_01082260);
}
