// Unit 0x00D03008-0x00D03014 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010BA3BC[];

extern "C" void* fn_00D03008() {
    return lbl_010BA3BC;
}
