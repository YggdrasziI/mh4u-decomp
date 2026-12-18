// Unit 0x005E76A0-0x005E7A24 and 0x005EA5F8-0x005EA924 (.text), and
// 0x01090A34-0x01090F88 (.bss): fn_005E76A0 and fn_005EA5F8, written from the
// original assembly (region batch, 2026-12-18). Names are not proven.
//
// Both functions address one .bss object from another (one base and an
// offset, for example sub r0, r1, #0x3b4 for 0x01090F18 - 0x01090B64), which
// armcc does only for objects defined in the same file: the two functions and
// the block belong to one source file. armcc (--split_sections) puts the
// zero-initialised objects the file uses in one section, in declaration order,
// and an unused one in a section of its own, so each object is padded up to
// the next used one: the sizes here are the distances of the original, not
// the symbol sizes of config/eur/symbols.txt. Each function reads the objects
// through its own view of them.
//
// NonMatching: fn_005E76A0 99.55 % (registers swapped in two inlined list
// loops and at one store); fn_005EA5F8 99.29 % (registers swapped in the
// bit-clear loop and the first list loop).

#include "types.h"

struct UnkList {
    void* unk00[10];
    u32 unk28[1];

    void* get(u32 i) { return unk00[i]; }
    void clear(u32 i) {
        if (i < 10) {
            u32 w = i >> 5; unk28[w] &= ~(1 << (i - w * 32));
        }
    }
    void reset(u32 i) {
        if (i < 10) {
            unk28[i >> 5] &= ~(1 << (i - 32 * (i >> 5)));
        }
    }
};

struct UnkMgr {
    u32 unk00;
    UnkList unk04;
};

struct UnkState {
    u8 unk00;
    u8 unk01;
    u8 unk02;
    u8 unk03;
    u8 unk04;
    u8 pad05[0x10 - 0x05];
    u32 unk10;
    u32 unk14;
};

extern UnkState lbl_00EED198;
extern u32 lbl_00EED228[4];
extern UnkMgr lbl_0108FCC0;
extern u8* lbl_00FCF7EC;

u32 lbl_01090A34[0x60 / 4];
u32 lbl_01090A94[0x40 / 4];
u32 lbl_01090AD4[0x30 / 4];
u32 lbl_01090B04[0x1C / 4];
u32 lbl_01090B20[0x1C / 4];
u32 lbl_01090B3C[0x28 / 4];
u32 lbl_01090B64[0x10 / 4];
u32 lbl_01090B74[0x10 / 4];
u32 lbl_01090B84[0x10 / 4];
u32 lbl_01090B94[0x148 / 4];
u32 lbl_01090CDC[0xA0 / 4];
u32 lbl_01090D7C[0x88 / 4];
u32 lbl_01090E04[0xBC / 4];
u32 lbl_01090EC0[0x58 / 4];
u32 lbl_01090F18[0x18 / 4];
u32 lbl_01090F30[0x18 / 4];
u32 lbl_01090F48[0x40 / 4];

extern "C" void fn_005A0FB4(void*);
extern "C" void fn_00600AE8(void);
extern "C" void fn_005A0CD4(void*);
extern "C" void fn_00AE53E0(void*, int);
extern "C" void fn_00AE63C8(void*, int, int);
extern "C" void fn_00593B70(void*);
extern "C" void fn_0029B088(void);
extern "C" void fn_0029E5BC(int, int);
// fn_005E76A0 passes two more arguments than the callee reads (they give the
// original's r1/r2); fn_005EA5F8 passes one.
extern "C" void fn_00BD96CC(void*, ...);
extern "C" void fn_00DE4298(void*, void*, void*);
extern "C" void fn_00DE4810(void*, void*, void*);
extern "C" void fn_00DE46CC(void*, void*, void*);
extern "C" void fn_00D94860(void*, u32, int);
extern "C" void fn_002ED908(void*, void*, void*);
extern "C" void fn_00289708(void);
extern "C" void fn_005EDE18(void);
extern "C" void fn_00619C94(int);
extern "C" void fn_006101A8(void);
extern "C" void fn_00595DA8(void*);
extern "C" void fn_002ED7E8(void*, void*);

namespace a76 {

struct UnkNode {
    u8 pad00[0x10];
    u32 type;
    UnkNode* next;
    u8 pad18[0x20 - 0x18];
    UnkNode* child;
};

struct UnkRoot {
    u8 pad00[0x8];
    UnkNode* first;
};

struct UnkEntry {
    UnkRoot* root;
    UnkNode* node;
};

// The byte "state" is a bitfield: with a plain u8 armcc keeps the constant 2
// (stored to two lists) in a saved register; the original rematerializes it.
struct UnkList10 {
    UnkEntry entries[10];
    u32 count;
    u32 unk54;
    u16 unk58;
    u8 state : 8;
    u8 unk5B;
    u8 unk5C;
};

struct UnkList6 {
    UnkEntry entries[6];
    u32 count;
    u32 unk34;
    u16 unk38;
    u8 state : 8;
    u8 unk3B;
    u8 unk3C;
};

struct UnkList4 {
    UnkEntry entries[4];
    u32 count;
    u32 unk24;
    u16 unk28;
    u8 state : 8;
    u8 unk2B;
    u8 unk2C;
};

struct UnkSub {
    u8 pad00[0x1C];
    UnkRoot* roots[3];
    u8 pad28[0x1E8 - 0x28];
};

struct UnkCounter {
    u32 unk00;
    u32 unk04;
    u32 unk08;
    u32 unk0C;
    u32 unk10;
    u32 unk14;
    u8* unk18;
};

struct UnkPair {
    u32 unk00;
    u32 unk04;
    u32 unk08;
    u8 pad0C[0x1C - 0xC];
};

struct UnkCounterPad {
    UnkCounter c;
    u8 pad1C[0x58 - 0x1C];
};

struct UnkTail {
    u32 unk00;
    u8 pad04[0x88 - 0x4];
};

// Store order found by a permutation search (armcc merges 0xC/0x10 into an
// stmia otherwise).
static inline void initCounter(UnkCounter* c, u8* buf, u32 n) {
    c->unk00 = 0;
    c->unk04 = 0;
    c->unk10 = 0;
    c->unk14 = 0;
    c->unk18 = buf;
    c->unk0C = n;
    c->unk08 = 0;
    fn_00BD96CC(c, buf, n);
}

static inline void add10(UnkList10* l, UnkNode* n, UnkRoot* root) {
    while (n != 0) {
        if (l->count >= 10) {
            return;
        }
        if ((u8)n->type == 3) {
            UnkEntry* e = &l->entries[l->count++];
            e->node = n;
            e->root = root;
        }
        if (n->child != 0) {
            fn_00DE4298(l, n->child, root);
        }
        n = n->next;
    }
}

static inline void build10(UnkList10* l, UnkSub* sub, int k) {
    l->unk54 = 0;
    l->unk5C = 0;
    l->unk58 = 0;
    l->unk5B = 0;
    l->state = 0;
    l->count = 0;
    UnkRoot* root = sub->roots[k];
    add10(l, root->first, root);
}

static inline void add6(UnkList6* l, UnkNode* n, UnkRoot* root) {
    while (n != 0) {
        if (l->count >= 6) {
            return;
        }
        if ((u8)n->type == 3) {
            UnkEntry* e = &l->entries[l->count++];
            e->node = n;
            e->root = root;
        }
        if (n->child != 0) {
            fn_00DE4810(l, n->child, root);
        }
        n = n->next;
    }
}

static inline void build6(UnkList6* l, UnkSub* sub, int k) {
    l->unk34 = 0;
    l->unk3C = 0;
    l->unk38 = 0;
    l->unk3B = 0;
    l->state = 0;
    l->count = 0;
    UnkRoot* root = sub->roots[k];
    add6(l, root->first, root);
}

static inline void add4(UnkList4* l, UnkNode* n, UnkRoot* root) {
    while (n != 0) {
        if (l->count >= 4) {
            return;
        }
        if ((u8)n->type == 3) {
            UnkEntry* e = &l->entries[l->count++];
            e->node = n;
            e->root = root;
        }
        if (n->child != 0) {
            fn_00DE46CC(l, n->child, root);
        }
        n = n->next;
    }
}

static inline void build4(UnkList4* l, UnkSub* sub, int k) {
    l->unk24 = 0;
    l->unk2C = 0;
    l->unk28 = 0;
    l->unk2B = 0;
    l->state = 0;
    l->count = 0;
    UnkRoot* root = sub->roots[k];
    add4(l, root->first, root);
}

template <class T> static inline void setState(T* l, u8 s) {
    l->state = s;
}

} // namespace a76

namespace aEA {

struct UnkDesc {
    u32 unk00;
    u32 unk04;
    u32 unk08;
    u32 unk0C;
    u32 unk10;
    u32 unk14;
    u32 unk18;
};

struct UnkNode {
    u8 pad00[0x10];
    u32 unk10;
    UnkNode* unk14;
    u8 pad18[0x20 - 0x18];
    void* unk20;
};

struct UnkRoot {
    u8 pad00[8];
    UnkNode* unk08;
};

struct UnkTree {
    u8 pad00[0x1C];
    UnkRoot* roots[2];
};

struct UnkPair {
    UnkRoot* root;
    UnkNode* node;
};

template <int N> struct UnkCollector;


template <int N> struct UnkCollector {
    UnkPair entries[N];
    u32 count;
    u32 unk04;
    u16 unk08;
    u8 unk0A;
    u8 unk0B;
    u8 unk0C;

    void reset() {
        unk04 = 0;
        unk0C = 0;
        unk08 = 0;
        unk0B = 0;
        unk0A = 0;
        count = 0;
    }
    void sub(void* child, UnkRoot* root);
    void collect(UnkTree* tree, int k) {
        reset();
        UnkRoot* root = tree->roots[k];
        UnkNode* node = root->unk08;
        while (node != 0) {
            u32 n = count;
            if (n >= N) {
                break;
            }
            if ((u8)node->unk10 == 3) {
                count = n + 1;
                entries[n].node = node;
                entries[n].root = root;
            }
            if (node->unk20 != 0) {
                sub(node->unk20, root);
            }
            node = node->unk14;
        }
    }
};

template <> inline void UnkCollector<10>::sub(void* child, UnkRoot* root) { fn_00DE4298(this, child, root); }
template <> inline void UnkCollector<6>::sub(void* child, UnkRoot* root) { fn_00DE4810(this, child, root); }

static inline void initDesc(UnkDesc* d, u32 count, u32 ptr) {
    d->unk00 = 0;
    d->unk04 = 0;
    d->unk10 = 0;
    d->unk14 = 0;
    d->unk18 = ptr;
    d->unk0C = count;
    d->unk08 = 0;
}

} // namespace aEA

using namespace a76;

extern "C" void fn_005E76A0(u8* self) {
    int i;
    u32 j;
    lbl_00EED198.unk00 = 1;
    fn_005A0FB4(&(*(UnkSub*)lbl_01090B94));
    fn_00600AE8();
    fn_005A0CD4(lbl_01090E04);
    for (i = 0; i < 7; i++) {
        void* p = ((void**)lbl_01090E04)[i];
        fn_00AE53E0(p, 0);
        fn_00AE63C8(p, 1, 0x22);
    }
    fn_00593B70(&lbl_0108FCC0);
    for (j = 0; j < 10; j++) {
        // A local pointer for the read only: the literal is reloaded each
        // iteration (same form as fn_005E759C).
        UnkMgr* mgr = &lbl_0108FCC0;
        void* p = mgr->unk04.get(j);
        lbl_0108FCC0.unk04.reset(j);
        fn_00AE63C8(p, 1, 0x22);
    }
    fn_0029B088();
    fn_0029E5BC(1, 0);
    lbl_00EED198.unk03 = 1;
    lbl_00EED198.unk04 = 1;
    initCounter(&(*(UnkCounter*)lbl_01090B20), lbl_00FCF7EC + 0xDD04, 10);
    initCounter(&(*(UnkCounterPad*)lbl_01090B3C).c, lbl_00FCF7EC + 0xCA2E8, 0x32);
    build10(&(*(UnkList10*)lbl_01090A34), &(*(UnkSub*)lbl_01090B94), 0);
    setState(&(*(UnkList10*)lbl_01090A34), 2);
    build6(&(*(UnkList6*)lbl_01090A94), &(*(UnkSub*)lbl_01090B94), 1);
    setState(&(*(UnkList6*)lbl_01090A94), 4);
    build4(&(*(UnkList4*)lbl_01090AD4), &(*(UnkSub*)lbl_01090B94), 2);
    setState(&(*(UnkList4*)lbl_01090AD4), 2);
    for (j = 0; j < 4; j++) {
        fn_00D94860(&(*(UnkSub*)lbl_01090B94), lbl_00EED228[j], 0);
    }
    fn_002ED908(&(*(UnkPair*)lbl_01090B04), (u8*)&(*(UnkTail*)lbl_01090D7C) - 8, &(*(UnkTail*)lbl_01090D7C));
    fn_00289708();
    fn_005EDE18();
    self[2] = 0;
    fn_00619C94(1);
    fn_006101A8();
}

using namespace aEA;

extern "C" void fn_005EA5F8(UnkState* self) {
    lbl_00EED198.unk01 = 1;
    fn_005A0FB4(&(*(UnkTree*)lbl_01090B94));
    fn_00600AE8();
    fn_005A0CD4(lbl_01090E04);
    for (int i = 0; i < 7; i++) {
        void* p = ((void**)lbl_01090E04)[i];
        fn_00AE53E0(p, 0);
        fn_00AE63C8(p, 1, 0x22);
    }
    fn_00593B70(&lbl_0108FCC0);
    for (u32 i = 0; i < 10; i++) {
        UnkMgr* mgr = &lbl_0108FCC0;
        void* p = mgr->unk04.get(i);
        lbl_0108FCC0.unk04.clear(i);
        fn_00AE63C8(p, 1, 0x22);
    }
    fn_00595DA8(lbl_01090EC0);
    for (int i = 0; i < 2; i++) {
        void* p = ((void**)lbl_01090EC0)[i];
        fn_00AE53E0(p, 0);
        fn_00AE63C8(p, 1, 0x22);
    }
    fn_002ED7E8(lbl_01090B64, lbl_01090F18);
    fn_002ED7E8(lbl_01090B74, lbl_01090F30);
    fn_002ED7E8(lbl_01090B84, lbl_01090F48);
    fn_0029B088();
    lbl_00EED198.unk03 = 0;
    lbl_00EED198.unk04 = 1;
    initDesc(&(*(UnkDesc*)lbl_01090B20), 10, (u32)lbl_00FCF7EC + 0xDD04);
    fn_00BD96CC(&(*(UnkDesc*)lbl_01090B20));
    initDesc(&(*(UnkDesc*)lbl_01090B3C), 0x32, (u32)lbl_00FCF7EC + 0xCA2E8);
    fn_00BD96CC(&(*(UnkDesc*)lbl_01090B3C));
    (*(UnkCollector<10>*)lbl_01090A34).collect(&(*(UnkTree*)lbl_01090B94), 0);
    (*(UnkCollector<10>*)lbl_01090A34).unk0A = 2;
    (*(UnkCollector<6>*)lbl_01090A94).collect(&(*(UnkTree*)lbl_01090B94), 1);
    (*(UnkCollector<6>*)lbl_01090A94).unk0A = 4;
    fn_002ED908(lbl_01090B04, lbl_01090CDC + 0x98 / 4, lbl_01090D7C);
    fn_00289708();
    fn_005EDE18();
    self->unk02 = 0;
    lbl_00EED198.unk10 = 0;
    lbl_00EED198.unk14 = 0;
}
