// Unit 0x005ED674-0x005ED704 (.text): fn_005ED674, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005ED674-0x005ED704 (.text): fn_005ED674, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

extern void* lbl_00FCCD6C;

extern "C" void fn_0031294C(void*, int);

// Steps a cursor index backwards or forwards on two input masks, wrapping in [0, count).
extern "C" int fn_005ED674(int idx, int count, u32 input, u32 prevMask, u32 nextMask,
                           int sound, u32* outKey) {
    u16 key = 0;
    if (count > 1) {
        void* obj = lbl_00FCCD6C;
        if (input & prevMask) {
            if (sound != -1) {
                fn_0031294C(obj, sound);
            }
            idx--;
            key = prevMask;
            if (idx < 0) {
                idx = count - 1;
            }
        } else if (input & nextMask) {
            if (sound != -1) {
                fn_0031294C(obj, sound);
            }
            idx++;
            key = nextMask;
            if (idx >= count) {
                idx = 0;
            }
        }
    }
    if (outKey != 0) {
        *outKey = key;
    }
    return idx;
}
