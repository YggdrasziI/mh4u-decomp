// Unit 0x005DD1DC-0x005DD318 (.text): fn_005DD1DC, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005DD1DC-0x005DD318 (.text): fn_005DD1DC, written from the original
// assembly (2026-12-18). Names are not proven.

#include "types.h"

extern void* lbl_00FB6B7C;
extern void* lbl_01057534;
extern void* lbl_010572F8;
extern void* lbl_00FB7190;
extern void* lbl_00FCCD6C;

extern "C" void fn_002AF804(void*);
extern "C" void fn_00C0F078(void*, void*);
extern "C" void fn_0029E780();
extern "C" void fn_002A0778();
extern "C" void fn_00293848();
extern "C" void fn_005A8D34();
extern "C" void fn_005A9BC4();
extern "C" void fn_00C106E8(void*);
extern "C" void fn_00C0F0F4(void*);
extern "C" void fn_00645920(void*);
extern "C" void fn_00BC0664(void*);
extern "C" void fn_002FF920(void*);
extern "C" void fn_002B01AC(void*);
extern "C" void fn_002B1F20(void*);
extern "C" void fn_00BC4204(void*, int, int);

// The sub-object at 0x92FAC of the argument (its two pointer arrays at 0x93000 and
// 0x9300C): armcc loads -0x92FAC from the pool and subtracts it.
struct UnkSub {
    u8 pad0[0x54];
    void* unk54[3];
    void* unk60[2];
};

// An empty function called with the argument. armlink replaced the call with
// mov r0, r0 and removed the function, so its name is not known; defined here so
// that prelink.py and link.py take its body (bx lr) from this object.
__declspec(noinline) static void fn_inline_005DD2AC(void*) {
}

extern "C" void fn_005DD1DC(u8* self) {
    fn_002AF804(lbl_00FB6B7C);
    UnkSub* sub = (UnkSub*)(self + 0x92FAC);
    int i;
    for (i = 0; i < 3; i++) {
        if (sub->unk54[i] != 0) {
            fn_00C0F078(lbl_01057534, sub->unk54[i]);
            sub->unk54[i] = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        if (sub->unk60[i] != 0) {
            fn_00C0F078(lbl_01057534, sub->unk60[i]);
            sub->unk60[i] = 0;
        }
    }
    fn_0029E780();
    fn_002A0778();
    fn_00293848();
    fn_005A8D34();
    fn_005A9BC4();
    fn_00C106E8(lbl_01057534);
    fn_00C0F0F4(lbl_01057534);
    fn_inline_005DD2AC(self);
    fn_00645920(lbl_010572F8);
    fn_00BC0664(lbl_00FB7190);
    fn_002FF920(lbl_00FCCD6C);
    fn_002B01AC(lbl_00FB6B7C);
    fn_002B1F20(lbl_00FB6B7C);
    fn_00BC4204(lbl_00FB7190, 0, 0);
}
