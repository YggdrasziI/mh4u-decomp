// Unit 0x005EA064-0x005EA1B4 (.text): fn_005EA064, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005EA064-0x005EA1B4 (.text): fn_005EA064, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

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
};

struct UnkMgr {
    u32 unk00;
    UnkList unk04;
};

extern u8 lbl_00EED198[8];
extern u8 lbl_01090B04;
extern u8 lbl_01090B64;
extern u8 lbl_01090B74;
extern u8 lbl_01090B84;
extern void* lbl_01090EC0[2];
extern UnkMgr lbl_0108FCC0;
extern void* lbl_01090E04[7];
extern u8 lbl_01090B94;

extern "C" void fn_00289544(void);
extern "C" void fn_005EDC88(void);
extern "C" void fn_002ED8C4(void*);
extern "C" void fn_0028E560(void);
extern "C" void fn_002ED7A4(void*);
extern "C" void fn_00AE63C8(void*, int, int);
extern "C" void fn_00AE53E0(void*, int);
extern "C" void fn_00595E1C(void*);
extern "C" void fn_00593C10(void*);
extern "C" void fn_005A0D64(void*);
extern "C" void fn_00600AE8(void);
extern "C" void fn_005A1028(void*);

extern "C" void fn_005EA064(void) {
    lbl_00EED198[1] = 0;
    fn_00289544();
    fn_005EDC88();
    fn_002ED8C4(&lbl_01090B04);
    fn_0028E560();
    fn_002ED7A4(&lbl_01090B64);
    fn_002ED7A4(&lbl_01090B74);
    fn_002ED7A4(&lbl_01090B84);
    for (int i = 0; i < 2; i++) {
        void* p = lbl_01090EC0[i];
        fn_00AE53E0(p, 0);
        fn_00AE63C8(p, 1, 0x22);
    }
    fn_00595E1C(lbl_01090EC0);
    for (u32 i = 0; i < 10; i++) {
        UnkMgr* mgr = &lbl_0108FCC0;
        void* p = mgr->unk04.get(i);
        lbl_0108FCC0.unk04.clear(i);
        fn_00AE63C8(p, 1, 0x22);
    }
    fn_00593C10(&lbl_0108FCC0);
    for (int i = 0; i < 7; i++) {
        void* p = lbl_01090E04[i];
        fn_00AE53E0(p, 0);
        fn_00AE63C8(p, 1, 0x22);
    }
    fn_005A0D64(lbl_01090E04);
    fn_00600AE8();
    fn_005A1028(&lbl_01090B94);
}
