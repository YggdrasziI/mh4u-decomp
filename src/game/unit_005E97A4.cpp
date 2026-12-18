// Unit 0x005E97A4-0x005E9940 (.text): fn_005E97A4, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E97A4-0x005E9940 (.text): fn_005E97A4, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

extern void* lbl_00FCF7EC;

extern "C" int fn_00C1B63C(void* a, void* b, int c);
extern "C" void fn_00C1D4B4(void* a, void* b, int c);
extern "C" void fn_00C1EDAC(void* a, void* b, int c);
extern "C" void fn_00C21834(void* a, void* b, int c);

struct UnkTable {
    void* entries[0x38];

    void* get(u32 i) {
        return i < 0x38 ? entries[i] : 0;
    }

    void attach(int i) {
        void* p = entries[i];
        if (p != 0) {
            if (i < 6) {
                fn_00C1D4B4(lbl_00FCF7EC, p, 0x20);
            } else {
                fn_00C1EDAC(lbl_00FCF7EC, p, 0x20);
            }
        }
    }

    void refresh() {
        int i = 0;
        do {
            void* p = get(i + 6);
            if (p != 0) {
                fn_00C21834(lbl_00FCF7EC, p, 0);
                fn_00C21834(lbl_00FCF7EC, p, 1);
                fn_00C21834(lbl_00FCF7EC, p, 2);
            }
        } while (++i < 0x32);
    }
};

static inline bool check(bool same, bool empty, bool low, bool busy) {
    return ((busy & low) | (same | empty)) ^ 1;
}

// Swaps two of the 0x38 entries (1..0x37) unless the check refuses it, then
// notifies both entries and refreshes the entries 6..0x37.
extern "C" void fn_005E97A4(UnkTable* self, int a, int b) {
    if ((u32)(a - 1) >= 0x37 || b <= 0 || b >= 0x38) {
        return;
    }
    void* pa = self->entries[a];
    void* pb = self->entries[b];
    bool same = a == b;
    bool empty = ((u32)pa | (u32)pb) == 0;
    bool low = a < 6 || b < 6;
    bool busy = (pb != 0 && fn_00C1B63C(lbl_00FCF7EC, pb, 8) != 0) ||
                (pa != 0 && fn_00C1B63C(lbl_00FCF7EC, pa, 8) != 0);
    bool ok = check(same, empty, low, busy);
    if (!ok) {
        return;
    }
    void* u = self->entries[a];
    void* t = self->entries[b];
    self->entries[a] = t;
    self->entries[b] = u;
    self->attach(a);
    self->attach(b);
    self->refresh();
}
