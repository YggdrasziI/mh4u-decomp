// Unit 0x005A3740-0x005A3804 (.text): fn_005A3740, a leaf function with a loop or a
// switch, written from the original assembly (2026-12-18). Names are not proven.
// NonMatching: 99.59 % (needs #pragma O2; 4 lines of register allocation in the 2- and 3-byte branches).

#include "types.h"

// The loop keeps one post-incremented store per branch only at -O2 (-O3 merges the
// last dst++ of the branches).
#pragma O2

// Converts the 0-terminated UTF-16 string src to UTF-8 in dst, a buffer of size
// bytes, stopping at a code unit it cannot encode; terminates dst and returns the
// number of bytes written before the terminator.
extern "C" int fn_005A3740(const u16* src, u8* dst, int size) {
    int count = 0;
    int error = 0;
    int left = size - 1;
    for (; *src != 0 && left != 0 && !error; src++) {
        int c = *src;
        if (c >= 0 && c < 0x80) {
            *dst++ = c;
            left -= 1;
            count += 1;
        } else if (c < 0x800) {
            *dst++ = 0xC0 | (c >> 6);
            *dst++ = 0x80 | (c & 0x3F);
            left -= 2;
            count += 2;
        } else if (c < 0x10000) {
            u8 b0 = 0xE0 | (c >> 12);
            u8 b1 = 0x80 | ((c >> 6) & 0x3F);
            u8 b2 = 0x80 | (c & 0x3F);
            *dst++ = b0;
            *dst++ = b1;
            *dst++ = b2;
            left -= 3;
            count += 3;
        } else {
            error = 1;
        }
    }
    *dst = 0;
    return count;
}
