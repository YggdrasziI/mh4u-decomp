// Unit 0x005DDBD4-0x005DDDCC (.text): fn_005DDBD4, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 95.98 % (register order of the record arguments in records 1, 2 and 5).

// Unit 0x005DDBD4-0x005DDDCC (.text): fn_005DDBD4, written from the original assembly
// (2026-12-18). Not matched (95.98 %): register allocation differs in the first and
// second records. Names are not proven: the record looks like an MT Framework property
// (name, type, attribute, owner, address, null getter/setter pointers to members) added
// to a list for cArea (notes/CLASSES.md); cArea's getDTI is the function before.

#include "types.h"

struct UnkObj;
typedef void (UnkObj::*UnkGet_a)();
typedef void (UnkObj::*UnkSet_a)(int);
typedef bool (UnkObj::*UnkGet_b)();
typedef void (UnkObj::*UnkSet_b)(bool);
typedef u32 (UnkObj::*UnkGet_c)();
typedef void (UnkObj::*UnkSet_c)(u32);
typedef s32 (UnkObj::*UnkGet_d)();
typedef void (UnkObj::*UnkSet_d)(s32);

struct UnkA;
struct UnkB;

union UnkAcc {
    struct { UnkGet_b get; UnkSet_b set; } b;
    struct { UnkGet_c get; UnkSet_c set; } c;
    struct { UnkGet_d get; UnkSet_d set; } d;
    struct { UnkGet_a get; UnkSet_a set; } a;
};

// Null accessors, one pair per accessor type (0x40 bytes of zeros).
extern const UnkAcc lbl_00E3124C[4];

// A 0x38-byte record; fn_00342A14 copies its first 0x30 bytes into a new node and
// links the node through the two words after them.
struct UnkProp {
    const char* name;  // 0x0
    u16 type;          // 0x4
    u16 attr;          // 0x6
    void* owner;       // 0x8
    void* addr;        // 0xC
    u32 unk10;         // 0x10
    u32 unk14;         // 0x14
    u32 unk18;         // 0x18
    UnkAcc acc;        // 0x1C
    u32 unk2C;         // 0x2C
    u32 unk30;         // 0x30
    u32 unk34;         // 0x34

    UnkProp(bool* ad, u16 at, const char* n, void* o) {
        name = n; type = 3; attr = at; owner = o; addr = ad; unk14 = 0;
        acc.b.get = lbl_00E3124C[0].b.get; acc.b.set = lbl_00E3124C[0].b.set; unk2C = 0; unk30 = 0; unk34 = 0;
    }
    UnkProp(u32* ad, u16 at, const char* n, void* o) {
        name = n; type = 6; attr = at; owner = o; addr = ad; unk14 = 0;
        acc.c.get = lbl_00E3124C[1].c.get; acc.c.set = lbl_00E3124C[1].c.set; unk2C = 0; unk30 = 0; unk34 = 0;
    }
    UnkProp(s32* ad, u16 at, const char* n, void* o) {
        name = n; type = 10; attr = at; owner = o; addr = ad; unk14 = 0;
        acc.d.get = lbl_00E3124C[2].d.get; acc.d.set = lbl_00E3124C[2].d.set; unk2C = 0; unk30 = 0; unk34 = 0;
    }
    UnkProp(const char* n, void* o, UnkA*) {
        type = 0x19; name = n; attr = 6; addr = 0; owner = o;
        acc.a.get = lbl_00E3124C[3].a.get; acc.a.set = lbl_00E3124C[3].a.set; unk2C = 0; unk30 = 0; unk34 = 0;
    }
    UnkProp(const char* n, void* o, UnkB*) {
        type = 0x1F; name = n; attr = 2; addr = 0; owner = o;
        acc.a.get = lbl_00E3124C[3].a.get; acc.a.set = lbl_00E3124C[3].a.set; unk2C = 0; unk30 = 0; unk34 = 0;
    }
};

extern "C" void fn_00342A14(void* list, const UnkProp& prop);

extern "C" void fn_005DDBD4(u8* self, void* list) {
    fn_00342A14(list, UnkProp("Area", self, (UnkA*)0));
    fn_00342A14(list, UnkProp((bool*)(self + 0x14), 1, "mInit", self));
    fn_00342A14(list, UnkProp((u32*)(self + 0x4), 1, "mRno", self));
    fn_00342A14(list, UnkProp((s32*)(self + 0x18), 1, "mAreaPt", self));
    fn_00342A14(list, UnkProp("", self, (UnkB*)0));
}
