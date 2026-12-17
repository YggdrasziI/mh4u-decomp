// Unit 0x003C3728-0x003C37F8 (.text): fn_003C3728, a leaf function with a loop or a
// switch, written from the original assembly (2026-12-18). Names are not proven.

#include "types.h"

// Searches an ascending table of count floats from index start for the first entry
// above value; returns the fractional index of value between the previous entry and
// that one, or count when there is none (hypothesis on the purpose). The first
// argument is not used (probably this, hypothesis).
extern "C" float fn_003C3728(void* self, const float* table, u32 count, float value,
                             float start) {
    u32 i = (u32)start;
    float prev = i != 0 ? table[i - 1] : 0.0f;
    while (i < count) {
        if (table[i] > value) return (value - prev) / (table[i] - prev) + (float)i;
        prev = table[i];
        i++;
    }
    return (float)count;
}
