// Unit 0x005DD674-0x005DD7BC (.text): fn_005DD674, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005DD674-0x005DD7BC (.text): fn_005DD674, a state machine on the signed byte at
// 0x42C42, written from the original assembly (2026-12-18). Names are not proven.

#include "types.h"

extern u8* lbl_00FCF7EC;
extern void* lbl_00F31FC4;
extern u8* lbl_00FB6B7C;

extern "C" void __aeabi_memcpy4(void* dst, void* src, u32 size);
extern "C" int fn_002AF390(void* arg0, void* arg1);
extern "C" int fn_002AF210(void* arg0, u32 arg1);
extern "C" int fn_002AE018(void* arg0);
extern "C" void fn_002AF638(void* arg0);

// The block at 0x92FAC of the object; only its index field is read here.
struct UnkSub {
    u8 pad0[0xC4];
    u32 unkC4;
};

// The block address is held in a local: written as one offset (0x93070), armcc splits it
// as add #0x93000 / [#0x70] instead of the original sub of -0x92FAC / [#0xC4].
extern "C" int fn_005DD674(u8* self) {
    UnkSub* sub = (UnkSub*)(self + 0x92FAC);
    switch (*(s8*)(self + 0x42C42)) {
    case 0:
        __aeabi_memcpy4(lbl_00FCF7EC + 0x5C, self + 0x30 + sub->unkC4 * 0x15204, 0x15204);
        *(s8*)(self + 0x42C42) += 1;
        break;
    case 1:
        if (fn_002AF390(lbl_00F31FC4, (void*)(sub->unkC4 + 4)) == 0) {
            *(s8*)(self + 0x42C42) = -2;
        } else {
            *(s8*)(self + 0x42C42) += 1;
        }
        break;
    case 2:
        if (fn_002AF210(lbl_00F31FC4, sub->unkC4) == 0) {
            *(s8*)(self + 0x42C42) = -2;
            break;
        }
        *(s8*)(self + 0x42C42) += 1;
        // fall through
    case 3:
        switch (fn_002AE018(lbl_00F31FC4)) {
        case -2:
        case -1:
            *(s8*)(self + 0x42C42) = -2;
            break;
        case 0:
            break;
        case 1:
            *(s8*)(self + 0x42C42) = -2;
            break;
        }
        break;
    case -2:
        lbl_00FB6B7C[0xA4] = sub->unkC4;
        *(u32*)(lbl_00FCF7EC + 0x50) = sub->unkC4;
        fn_002AF638(lbl_00F31FC4);
        return 1;
    case -1:
        break;
    }
    return 0;
}
