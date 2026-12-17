// Unit 0x006429A4-0x00642A7C (.text): fn_006429A4, a leaf function with a loop or a
// switch, written from the original assembly (2026-12-18). Names are not proven.

#include "types.h"

// A 0x1C-byte record keyed by the word at 0x8.
struct Entry006429A4 {
    u32 unk00;
    u32 unk04;
    u32 key;
    u8 unk0C[0x10];
};

// 512 records at 0x14, their count at 0x3814.
struct Table006429A4 {
    u8 unk00[0x14];
    Entry006429A4 entries[512];
    u32 count;
};

// Returns the record with the key, appending a new one if none has it.
extern "C" Entry006429A4* fn_006429A4(Table006429A4* self, u32 key) {
    u32 i;
    for (i = 0; i < self->count; i++) {
        if (self->entries[i].key == key) {
            return &self->entries[i];
        }
    }
    Entry006429A4* e = &self->entries[self->count++];
    e->key = key;
    return e;
}
