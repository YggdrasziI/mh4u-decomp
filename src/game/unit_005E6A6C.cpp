// Unit 0x005E6A6C-0x005E6B80 (.text): fn_005E6A6C, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E6A6C-0x005E6B80 (.text): fn_005E6A6C, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"
#include <string.h>

// A (kind, amount) pair; kind 0 is a free slot.
struct UnkStack {
    u16 kind;
    s16 amount;
};

struct UnkList {
    u8 pad0[0x24];
    UnkStack* src;
    UnkStack* dst;
    s16 count;
};

// Merges the stacks of src into dst (cleared first), at most 99 per slot: first tops
// up the slots of the same kind, then fills free slots.
extern "C" void fn_005E6A6C(void* self, UnkList* list) {
    memset(list->dst, 0, list->count * 4);
    for (s16 i = 0; i < list->count; i++) {
        UnkStack* s = &list->src[i];
        UnkStack* d = list->dst;
        s16 n = list->count;
        if (s->kind == 0) {
            continue;
        }
        u16 amount = s->amount;
        int j;
        UnkStack* p;
        UnkStack* q;
        for (j = 0, p = d; j < n; j++, p++) {
            if (p->kind == s->kind && p->amount < 99) {
                u32 room = 99 - p->amount;
                if (room >= amount) {
                    p->amount += amount;
                    goto next;
                }
                amount -= room;
                p->amount = 99;
            }
        }
        for (j = 0, q = d; j < n; j++, q++) {
            if (q->kind == 0) {
                q->kind = s->kind;
                if (amount <= 99) {
                    q->amount = amount;
                    goto next;
                }
                q->amount = 99;
                amount -= 99;
            }
        }
    next:;
    }
}
