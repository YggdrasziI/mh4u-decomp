// Unit 0x005E9B08-0x005E9B90 (.text): fn_005E9B08, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E9B08-0x005E9B90 (.text): fn_005E9B08, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

extern void* lbl_00FCF7EC;

extern "C" void* fn_00C21EE0(void* a, u16 index);
extern "C" void fn_00C218E4(void* a, u16 index, int c);

struct UnkTable {
    void* entries[0x38];
    int count;
};

static inline void* getEntry(UnkTable* self, u32 i) {
    if (i < 0x38) {
        return self->entries[i];
    }
    return 0;
}

static inline int findIndex(void* p) {
    for (int j = 0; j < 50; j++) {
        if (fn_00C21EE0(lbl_00FCF7EC, j) == p) {
            return j;
        }
    }
    return -1;
}

// Clears entry i (1..0x37) and releases its index.
extern "C" void fn_005E9B08(UnkTable* self, u32 i) {
    if (i - 1 < 0x37 && self->entries[i] != 0) {
        void* p = getEntry(self, i);
        int j = findIndex(p);
        fn_00C218E4(lbl_00FCF7EC, j, 0);
        self->entries[i] = 0;
        self->count--;
    }
}
