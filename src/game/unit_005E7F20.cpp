// Unit 0x005E7F20-0x005E800C (.text): fn_005E7F20, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E7F20-0x005E800C (.text): fn_005E7F20, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"
#include <string.h>

// 0x238-byte work record filled by fn_005EA1B4.
struct UnkWork {
    u8 unk000[0x14A];
    u8 unk14A[20];
    u8 pad15E[0x172 - 0x15E];
    u8 unk172[0x236 - 0x172];
    u8 unk236;
    u8 pad237;
};

extern "C" void fn_00B09C38(void* obj, void* out);
extern "C" void fn_005EA1B4(UnkWork* work, void* obj, int arg, int zero);

// Clears the record and fills it from obj. A plain (non-static) inline helper: the
// constant flag stays in a saved register (mov r8, #0) as in the original.
inline void UnkWork_init(UnkWork* work, void* obj, int arg, int flag) {
    memset(work, 0, sizeof(*work));
    if (obj != 0) {
        fn_00B09C38(obj, work->unk172);
        fn_005EA1B4(work, obj, arg, flag);
    }
}

// Counts the set flags among 10 entries of the record, starting from an index
// derived from page and the flags set in unk14A.
extern "C" int fn_005E7F20(void* obj, int arg, int page) {
    UnkWork work;
    int i;
    UnkWork_init(&work, obj, arg, 0);
    if (!work.unk236) {
        return 0;
    }
    int count = 0;
    int total = 0;
    for (i = 0; i < 20; i++) {
        if (work.unk14A[i]) {
            total++;
            if (page == 0) {
                count++;
            }
        }
    }
    i = count;
    int start = page * 10 - total;
    if (start < 0) {
        start = 0;
    }
    for (; i < 10; i++) {
        if (work.unk000[start++]) {
            count++;
        }
    }
    return count;
}
