// Unit 0x005DDE28-0x005DDE6C (.text): fn_005DDE28, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005DDE28-0x005DDE6C (.text): fn_005DDE28, the inlined constructor of an
// object with a vtable (lbl_00E64DCC), written from the original assembly
// (2026-12-18). Names are not proven.

#include "types.h"

// The vtable the constructor stores at offset 0.
extern u8 lbl_00E64DCC[];

// Sets the word at offset 0 of its argument with ldrex/strex (fn_0010C008), then
// clears the words at 0x4 and 0x8.
extern "C" void fn_0010C040(void* arg0);

inline void* operator new(unsigned int, void* p) { return p; }

struct Unk08 {
    u32 unk00;
    u32 unk04;
    s32 unk08;
};

// The vtable store as a base-class constructor: it then comes before the member
// stores and the call argument is computed early (a store in the derived
// constructor body comes after them).
struct VtblBase {
    void* vtbl;
    VtblBase() { vtbl = lbl_00E64DCC; }
};

struct Unk005DDE28 : VtblBase {
    u32 unk04;
    Unk08 unk08;
    u8 unk14;
    u32 unk18;

    Unk005DDE28() {
        Unk08* p = &unk08;
        p->unk00 = 0;
        // Keeps the 0x10 and 0xC stores (and the mvn) after the 0x8 store.
        __memory_changed();
        unk08.unk08 = -1;
        unk08.unk04 = 0;
        fn_0010C040(p);
        unk14 = 0;
        unk04 = 0;
        unk18 = 0;
    }
};

extern "C" Unk005DDE28* fn_005DDE28(Unk005DDE28* self) {
    return new (self) Unk005DDE28;
}
