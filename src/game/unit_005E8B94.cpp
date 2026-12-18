// Unit 0x005E8B94-0x005E8CC4 (.text): fn_005E8B94, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E8B94-0x005E8CC4 (.text): fn_005E8B94, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

struct UnkState {
    u8 unk000[0x312];
    u8 unk312;
};

extern UnkState lbl_0108B9BC;
extern void* lbl_00FB6B7C;
extern void* lbl_00FCCD6C;

extern "C" u8 fn_002B02FC(void* obj, u32 id);
extern "C" void fn_002B1630(void* obj, u32 id, u32 value);
extern "C" void fn_0031294C(void* obj, u32 arg);

// Steps a cursor up (flag 0x8) or down (flag 0x4) among count entries, wrapping
// unless id is 1 or 2; returns the flag applied when the cursor moved, 0 otherwise.
extern "C" u32 fn_005E8B94(u32 flags, u32 id, u8 count) {
    u32 result = 0;
    UnkState* state = &lbl_0108B9BC;
    u8 cur = fn_002B02FC(lbl_00FB6B7C, id);
    bool wrap = true;
    if (id == 1 || id == 2) {
        wrap = false;
    }
    if (flags & 0x8) {
        if (wrap) {
            cur = cur + 1;
            if (cur > count - 1) {
                cur = 0;
            }
            result = 8;
            state->unk312 = 2;
        } else if (cur + 1 < count) {
            result = 8;
            state->unk312 = 2;
            cur = cur + 1;
        }
    } else if (flags & 0x4) {
        if (!wrap) {
            if (cur != 0) {
                result = 4;
                state->unk312 = 1;
                cur = cur - 1;
            }
        } else {
            cur = cur - 1;
            if (cur == 0xFF) {
                cur = count - 1;
            }
            result = 4;
            state->unk312 = 1;
        }
    }
    if (fn_002B02FC(lbl_00FB6B7C, id) == cur) {
        return 0;
    }
    fn_002B1630(lbl_00FB6B7C, id, cur);
    if (fn_002B02FC(lbl_00FB6B7C, id) == cur) {
        fn_0031294C(lbl_00FCCD6C, 4);
        return result;
    }
    return 0;
}
