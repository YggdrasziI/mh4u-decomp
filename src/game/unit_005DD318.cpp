// Unit 0x005DD318-0x005DD674 (.text): fn_005DD318, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 97.20 % (register choices in the prologue, the tick helper and three compares).

// Unit 0x005DD318-0x005DD674 (.text): fn_005DD318, written from the original assembly
// (2026-12-18). Not matching (97.20 %): register choices differ in the prologue, around
// the float step and in three compares of the selection. Names are not proven.

#include "types.h"

struct UnkGlobal34C {
    u8 pad0[0x34C];
    float unk34C;
};

struct UnkGlobal50 {
    u8 pad0[0x50];
    s32 unk50;
};

extern UnkGlobal34C* lbl_01057194;
extern void* lbl_00FCCD6C;
extern UnkGlobal50* lbl_00FCF7EC;

extern "C" void fn_002FA38C(void* arg0, u32 arg1);
extern "C" void fn_00303ACC(void* arg0, u32 arg1);
extern "C" void fn_0029E780();
extern "C" void fn_002A0778();

// A float that moves by the step its pointer gives each frame, with its previous value.
struct UnkFloat {
    float unk0;
    float unk4;
    float* unk8;

    void Update() {
        float v = unk0;
        float d = *unk8;
        unk4 = v;
        unk0 = v + d;
    }

    void Reset() {
        unk4 = 0.0f;
        unk0 = 0.0f;
    }
};

struct UnkSub {
    u8 pad0[0xAC];
    s32 unkAC;
    s32 unkB0;
    s32 unkB4;
    u8 padB8[0xC3 - 0xB8];
    u8 unkC3;
};

struct Unk005DD318 {
    u8 pad0[4];
    u32 unk4 : 8;
    u32 unk5 : 8;
    u8 pad8[0x42C50 - 0x8];
    UnkFloat unk42C50;
    s32 unk42C5C;
    u8 pad42C60[4];
    s32 unk42C64;
    s32 unk42C68;
    u8 pad42C6C[0x42C78 - 0x42C6C];
    s32 unk42C78;
    s32 unk42C7C;
    u8 pad42C80[4];
    float unk42C84;
    s32 unk42C88;
    u8 pad42C8C[0x42CA8 - 0x42C8C];
    u8 unk42CA8;
    u8 pad42CA9[0x92FAC - 0x42CA9];
    UnkSub unk92FAC;
};

// The counter is reached through a pointer: the float is reloaded after its store, as in
// the original, and its address is materialised before the step is read.
static inline void Tick(Unk005DD318* self, s32* n, float step) {
    self->unk42C84 += step;
    if (self->unk42C84 >= 1.0f) {
        if (*n > 0) {
            (*n)--;
        }
        self->unk42C84 -= 1.0f;
    }
}

static inline void SetState(Unk005DD318* self, s32 state) {
    self->unk42C78 = state;
    self->unk42C5C = 20;
    self->unk42C50.Reset();
    self->unk5 = 0;
}

// Steps a two-state sequence (3 and 4) and, in state 4, a 5-entry cursor moved by the
// direction bits of flags or picked directly by [0x93058 + 4].
extern "C" void fn_005DD318(Unk005DD318* self, u32 flags) {
    UnkSub* g = &self->unk92FAC;
    if (self->unk42C78 == 3) {
        self->unk42C7C = 3;
        self->unk42C50.Update();
        if (self->unk42C5C != 0) {
            self->unk42C5C--;
            return;
        }
        Tick(self, &self->unk42C88, lbl_01057194->unk34C);
        if (self->unk42C88 <= 0) {
            self->unk4--;
            self->unk5 = 0;
            self->unk42C78 = 2;
            self->unk42C7C = 2;
            return;
        }
        if (self->unk92FAC.unkAC != 0) {
            flags = 0;
        }
        if ((flags & 0x10) || self->unk92FAC.unkB4 != 0) {
            fn_002FA38C(lbl_00FCCD6C, 9);
            SetState(self, 4);
            if (lbl_00FCF7EC->unk50 == -1) {
                self->unk42C64 = 0;
            } else {
                self->unk42C64 = 1;
            }
            return;
        }
        fn_00303ACC(lbl_00FCCD6C, 2);
    } else if (self->unk42C78 == 4) {
        self->unk42C7C = 4;
        if (self->unk42C5C != 0) {
            self->unk42C5C--;
            return;
        }
        if (self->unk92FAC.unkAC != 0) {
            flags = 0;
        }
        if ((u32)(self->unk92FAC.unkB4 - 1) < 5 || (flags & 0x10)) {
            fn_002FA38C(lbl_00FCCD6C, 9);
            SetState(self, 5);
            g->unkC3 = 0;
            self->unk42C68 = 0;
            self->unk4++;
            self->unk5 = 0;
            self->unk42CA8 = 0;
            return;
        }
        if (flags & 0x20) {
            fn_002FA38C(lbl_00FCCD6C, 0xB);
            SetState(self, 3);
            self->unk42C7C = 3;
            fn_0029E780();
            fn_002A0778();
            self->unk42C64 = 0;
            return;
        }
        s32 cur = self->unk42C64;
        s32 sel = cur;
        s32 t = self->unk92FAC.unkB0 - 1;
        if ((u32)t < 5) {
            if (t != sel) {
                sel = t;
            }
        } else if (flags & 0xC) {
            if (sel != 4) {
                sel = cur ^ 1;
            }
        } else if (flags & 3) {
            if (sel & 1) {
                sel = cur ^ 2;
            } else if (flags & 1) {
                if (sel == 0) {
                    sel = 4;
                } else {
                    sel = cur - 2;
                }
            } else if (flags & 2) {
                if (sel == 4) {
                    sel = 0;
                } else {
                    sel = cur + 2;
                }
            }
        }
        if (cur != sel) {
            fn_002FA38C(lbl_00FCCD6C, 1);
            self->unk42C64 = sel;
        }
        fn_00303ACC(lbl_00FCCD6C, 1);
    }
}
