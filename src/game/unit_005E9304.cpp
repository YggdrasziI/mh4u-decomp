// Unit 0x005E9304-0x005E9678 (.text): fn_005E9304, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E9304-0x005E9678 (.text): fn_005E9304, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"
#include <string.h>

// A 0xE8-byte record. Its copies by assignment and the memset of it compile to the
// calls of fn_0010ED68 and fn_002FF080: these are __aeabi_memcpy4 and
// __aeabi_memclr4 (the relocation names match only once config/eur/symbols.txt
// names them so).
struct UnkEntry {
    u32 data[0x3A];
};

struct UnkSlots {
    UnkEntry* unk00;
    UnkEntry* unk04[5];
    UnkEntry* unk18[50];
    u32 unkE0;
    u8 unkE4;
};

extern u8* lbl_00FCF7EC;

extern "C" void fn_00D11F84(u8* arg0, u8* arg1);
extern "C" UnkEntry* fn_00C21EE0(u8* arg0, u8 arg1);
extern "C" void fn_00C24988(u8* arg0, u8* arg1);
extern "C" int fn_00C1B1F8(u8* arg0);
extern "C" void fn_00C218E4(u8* arg0, u16 arg1, int arg2);
extern "C" void fn_00C1FB88(u8* arg0, u8 arg1, u16 arg2);

// Packs the non-null slots of unk04 and unk18 to the front, remaps the order list of
// the global through fn_00C21EE0, then moves the records (copied to the stack, slots
// cleared) into the global's array at 0xF394, unk04's first.
extern "C" void fn_005E9304(UnkSlots* self) {
    UnkEntry copies[56];
    u8 order[5];
    int i;
    int j;

    if (self->unkE4 == 0) {
        return;
    }
    self->unkE4 = 0;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4 - i; j++) {
            if (self->unk04[j] == 0 && self->unk04[j + 1] != 0) {
                self->unk04[j] = self->unk04[j + 1];
                self->unk04[j + 1] = 0;
            }
        }
    }
    for (i = 0; i < 49; i++) {
        for (j = 0; j < 49 - i; j++) {
            if (self->unk18[j] == 0 && self->unk18[j + 1] != 0) {
                self->unk18[j] = self->unk18[j + 1];
                self->unk18[j + 1] = 0;
            }
        }
    }

    int count04 = 0;
    for (i = 0; i < 5; i++) {
        if (self->unk04[i] == 0) {
            break;
        }
        count04++;
    }
    int count18 = 0;
    for (i = 0; i < 50; i++) {
        if (self->unk18[i] == 0) {
            break;
        }
        count18++;
    }

    fn_00D11F84(lbl_00FCF7EC, order);
    for (i = 0; i < 5; i++) {
        UnkEntry* e = fn_00C21EE0(lbl_00FCF7EC, order[i]);
        if (e != 0) {
            for (j = 0; j < count18; j++) {
                if (self->unk18[j] == e) {
                    order[i] = count04 + j;
                    break;
                }
            }
        }
    }
    fn_00C24988(lbl_00FCF7EC, order);

    for (i = 0; i < 56; i++) {
        memset(&copies[i], 0, sizeof(UnkEntry));
        if ((&self->unk00)[i] != 0) {
            copies[i] = *(&self->unk00)[i];
            (&self->unk00)[i] = 0;
        }
    }

    for (i = 0; i < fn_00C1B1F8(lbl_00FCF7EC); i++) {
        fn_00C218E4(lbl_00FCF7EC, i, 0);
    }

    UnkEntry* dst = (UnkEntry*)(lbl_00FCF7EC + 0xF394);
    for (i = 0; i < count04; i++) {
        *dst++ = copies[1 + i];
    }
    UnkEntry* dst2 = dst;
    for (i = 0; i < count18; i++) {
        *dst2++ = copies[6 + i];
    }

    for (i = 0; i < count04; i++) {
        fn_00C1FB88(lbl_00FCF7EC, i, i);
    }
}
