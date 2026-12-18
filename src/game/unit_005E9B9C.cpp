// Unit 0x005E9B9C-0x005E9D24 (.text): fn_005E9B9C, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.
// NonMatching: 98.95 % (id, vec and the zero constant in other saved registers).

// Unit 0x005E9B9C-0x005E9D24 (.text): fn_005E9B9C, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"
#include <string.h>
#include <new>

struct UnkVec6 {
    u32 a, b, c, d, e, f;
    UnkVec6(const UnkVec6& o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f) {}
};

struct UnkEntry {
    u8 unk00[0x52];
    u8 unk52;
    u8 unk53;
    u8 unk54;
    u8 unk55;
    u8 unk56[0x70 - 0x56];
    u32 unk70;
};

struct UnkLog {
    u8 unk00[2];
    u8 unk02;
    u8 unk03;
    u8 unk04;
    u8 unk05;
    u8 unk06[2];
    u8 unk08;
    u8 unk09;
    u8 unk0A[2];
    UnkEntry entries[96];
};

extern void* lbl_00FB6B7C;
extern UnkLog lbl_0108BFB4;

extern "C" int fn_002B5AC8(void*);
extern "C" int fn_002B1040(void*);
extern "C" void fn_005E9200(UnkLog*, int);
extern "C" u32 fn_00B916C0(u8);

extern "C" void fn_005E9B9C(u8 kind, int id, u32 value, UnkVec6* vec, int unused, u16* src) {
    void* p = lbl_00FB6B7C;
    if (!fn_002B5AC8(p)) {
        return;
    }
    if (!fn_002B1040(p)) {
        return;
    }
    UnkLog* log = &lbl_0108BFB4;
    if (src == 0 || *src == 0) {
        return;
    }
    u8 idx = log->unk04;
    u8 next = idx + 1;
    UnkEntry* e = &log->entries[idx];
    log->unk04 = next % 96;
    log->unk05++;
    if (log->unk05 > 0x60) {
        log->unk05 = 0x60;
    }
    if (log->unk09 != 0) {
        if (log->unk05 - log->unk08 > log->unk09) {
            log->unk09++;
        }
    }
    fn_005E9200(log, 1);
    e->unk55 = kind;
    e->unk54 = id;
    if (kind == 0) {
        value = fn_00B916C0(id);
    }
    e->unk70 = value;
    UnkVec6* v = vec;
    if (v != 0) {
        new ((UnkVec6*)e->unk56) UnkVec6(*v);
    } else {
        ((UnkVec6*)e->unk56)->a = 0;
        ((UnkVec6*)e->unk56)->b = 0;
        ((UnkVec6*)e->unk56)->c = 0;
        ((UnkVec6*)e->unk56)->d = 0;
        ((UnkVec6*)e->unk56)->e = 0;
        ((UnkVec6*)e->unk56)->f = 0;
    }
    memcpy(e, src, 0x54);
    e->unk52 = 0;
    e->unk53 = 0;
    log->unk02 = 1;
    log->unk03 = 1;
}
