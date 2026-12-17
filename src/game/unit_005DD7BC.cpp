// Unit 0x005DD7BC-0x005DDAF0 (.text): fn_005DD7BC, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005DD7BC-0x005DDAF0 (.text): fn_005DD7BC, a state machine with a switch,
// written from the original assembly (2026-12-18). Names are not proven.

#include "types.h"

struct UnkA {
    u8 unk00[0x20];
    u16 unk20;  // 0x20
    u16 unk22;  // 0x22
    u16 unk24;  // 0x24
    u16 unk26;  // 0x26
    u8 unk28[0x44 - 0x28];
    u32 unk44;  // 0x44
    u8 unk48[0xA4 - 0x48];
    u8 unkA4;   // 0xA4
    u8 unkA5[0x30E4 - 0xA5];
    u8 unk30E4; // 0x30E4
    u8 unk30E5; // 0x30E5
};

struct UnkB {
    u8 unk00[0x50];
    u32 unk50;  // 0x50
    u32 unk54;  // 0x54
    u8 unk58[0x94 - 0x58];
    u32 unk94;  // 0x94
    u8 unk98[0x16E - 0x98];
    u16 unk16E; // 0x16E
    u16 unk170; // 0x170
    u16 unk172; // 0x172
    u16 unk174; // 0x174
    u8 unk176[0xCBE9 - 0x176];
    u8 unkCBE9; // 0xCBE9
    u8 unkCBEA[0x12138 - 0xCBEA];
    u8 unk12138; // 0x12138
    u8 unk12139; // 0x12139
};

struct UnkStep {
    u8 unk000[0x34C];
    float unk34C; // 0x34C
};

extern UnkA* lbl_00FB6B7C;
extern UnkB* lbl_00FCF7EC;
extern void* lbl_00F31FC4;
extern UnkStep* lbl_01057194;

extern "C" int fn_002AF390(void* arg0, u32 arg1);
extern "C" int fn_002AF210(void* arg0, u32 arg1);
extern "C" int fn_002AE018(void* arg0);
extern "C" int fn_002ACA24(void* arg0);
extern "C" int fn_002AC728(void* arg0);
extern "C" int fn_002AD678(void* arg0);
extern "C" int fn_002ADB50(void* arg0, int arg1);
extern "C" void fn_002AF638(void* arg0);
extern "C" void fn_00C1ED40(UnkB* arg0);
extern "C" u32 fn_00C1E804(UnkB* arg0, void* arg1);
extern "C" int fn_00C203B8(UnkB* arg0, void* arg1, u16 arg2, u8 arg3);
extern "C" void fn_00C1CB34(UnkB* arg0, void* arg1, u8 arg2);
extern "C" void fn_00C1C2B0(UnkB* arg0, void* arg1);
extern "C" void fn_00C23930(UnkB* arg0, void* arg1);

// An empty function (`bx lr`): armlink replaced the call with `mov r0, r0`, so the
// callee is not known: a local empty function, named after the address of the call.
__declspec(noinline) static void fn_inline_005DD8E0(UnkB*) {
}

struct UnkSub {
    u8 unk00[0xC4];
    u32 unkC4; // 0xC4
};

struct UnkSub42C00 {
    u8 unk00[0x42];
    s8 unk42;    // 0x42
    u8 unk43;
    float unk44; // 0x44
    u8 unk48[0x64 - 0x48];
    u32 unk64;   // 0x64
    u8 unk68[0x82 - 0x68];
    u8 unk82;    // 0x82
};

struct Unk005DD7BC {
    u8 unk00000[0x42C00];
    UnkSub42C00 unk42C00; // 0x42C00
    u8 unk42C83[0x92FAC - 0x42C00 - sizeof(UnkSub42C00)];
    UnkSub unk92FAC; // 0x92FAC
};

extern "C" int fn_005DD7BC(Unk005DD7BC* self) {
    UnkSub* sub = &self->unk92FAC;
    UnkSub42C00* t = &self->unk42C00;

    switch (self->unk42C00.unk42) {
    case 0:
        lbl_00FB6B7C->unkA4 = sub->unkC4;
        lbl_00FCF7EC->unk50 = sub->unkC4;
        lbl_00FCF7EC->unkCBE9 = lbl_00FCF7EC->unk54 == 2;
        self->unk42C00.unk44 = 1.0f;
        if (t->unk82 == 0 && self->unk42C00.unk64 == 0) {
            if (!fn_002AF390(lbl_00F31FC4, sub->unkC4 + 4)) {
                self->unk42C00.unk42 = 2;
                break;
            }
            if (fn_002AF210(lbl_00F31FC4, sub->unkC4)) {
                self->unk42C00.unk42++;
                break;
            }
        }
        self->unk42C00.unk42 = 2;
        break;
    case 1:
        switch (fn_002AE018(lbl_00F31FC4)) {
        case 0:
            break;
        case 1:
            fn_inline_005DD8E0(lbl_00FCF7EC);
            self->unk42C00.unk42++;
            break;
        case -2:
        case -1:
            self->unk42C00.unk42 = -1;
            break;
        }
        break;
    case 2:
        lbl_00FB6B7C->unk44 = lbl_00FCF7EC->unk94;
        for (int i = 0; i < 4; i++) {
            (&lbl_00FB6B7C->unk20)[i] = (&lbl_00FCF7EC->unk16E)[i];
        }
        lbl_00FB6B7C->unk30E4 = lbl_00FCF7EC->unk12138;
        lbl_00FB6B7C->unk30E5 = lbl_00FCF7EC->unk12139;
        if (!fn_002ACA24(lbl_00F31FC4)) {
            self->unk42C00.unk42 = -1;
            goto fail;
        }
        self->unk42C00.unk42++;
        break;
    case 3:
        int r;
        r = fn_002AC728(lbl_00F31FC4);
        if (r == -2 || r == -1) {
            self->unk42C00.unk42 = -1;
            break;
        }
        if (r == 0) {
            break;
        }
        if (r != 1) {
            break;
        }
        {
            fn_00C1ED40(lbl_00FCF7EC);
            u8* p = (u8*)lbl_00FCF7EC + 0x5C;
            u32 n = fn_00C1E804(lbl_00FCF7EC, p);
            for (u16 i = 0; i < n; i++) {
                if (p[i * 28 + 0x173E] == 0) {
                    for (int j = 0; j < 40; j++) {
                        if (fn_00C203B8(lbl_00FCF7EC, p, i, j)) {
                            fn_00C1CB34(lbl_00FCF7EC, p, j);
                        }
                    }
                }
            }
            fn_00C1C2B0(lbl_00FCF7EC, p);
            fn_00C23930(lbl_00FCF7EC, p);
        }
        if (fn_002ADB50(lbl_00F31FC4, 0)) {
            self->unk42C00.unk42++;
            break;
        }
        self->unk42C00.unk42 = -1;
        // fall through
    case -1:
    fail:
        fn_002AF638(lbl_00F31FC4);
        return 1;
    case 4:
        switch (fn_002AD678(lbl_00F31FC4)) {
        case 0:
            break;
        case 1:
            self->unk42C00.unk42++;
            break;
        case -2:
        case -1:
            self->unk42C00.unk42 = -1;
            break;
        }
        break;
    case 5:
        if (!(self->unk42C00.unk44 > 0.0f)) {
            fn_002AF638(lbl_00F31FC4);
            return 1;
        }
        break;
    }
    self->unk42C00.unk44 -= lbl_01057194->unk34C;
    return 0;
}
