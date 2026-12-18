// Unit 0x005E9678-0x005E97A4 (.text): fn_005E9678, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 99.39 % (index and loop counter swapped in the unrolled clearing loop).

// Unit 0x005E9678-0x005E97A4 (.text): fn_005E9678, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

extern void* lbl_00FCF7EC;

extern "C" void* fn_00C2065C(void*);
extern "C" void* fn_00C1E484(void*, u8);
extern "C" void* fn_00C21D70(void*, u8, int);
extern "C" void fn_00C21834(void*, void*, int);

struct UnkObj {
    void* unk00[56];
    int unkE0;
    u8 unkE4;

    void clear() {
        int i = 0;
        for (; i < 56; i++) {
            unk00[i] = 0;
        }
    }
};

static inline void* get(UnkObj* self, int idx) {
    return (u32)idx < 56 ? self->unk00[idx] : 0;
}

// Fills a table of 56 pointers from a global, then calls fn_00C21834 three
// times on the last 50 non-null entries.
extern "C" void fn_005E9678(UnkObj* self) {
    self->clear();
    int i;
    self->unkE0 = 0;
    self->unk00[0] = fn_00C2065C(lbl_00FCF7EC);
    int n = 1;
    for (i = 0; i < 5; i++) {
        void* p = fn_00C1E484(lbl_00FCF7EC, (u8)i);
        self->unk00[n] = p;
        if (p != 0) {
            self->unkE0++;
        }
        n++;
    }
    for (i = 0; i < 50; i++) {
        void* p = fn_00C21D70(lbl_00FCF7EC, (u8)i, 0);
        self->unk00[n] = p;
        if (p != 0) {
            self->unkE0++;
        }
        n++;
    }
    for (i = 0; i < 50; i++) {
        void* p = get(self, i + 6);
        if (p != 0) {
            fn_00C21834(lbl_00FCF7EC, p, 0);
            fn_00C21834(lbl_00FCF7EC, p, 1);
            fn_00C21834(lbl_00FCF7EC, p, 2);
        }
    }
    self->unkE4 = 1;
}
