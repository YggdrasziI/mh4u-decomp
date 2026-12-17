// Unit 0x00CFC0A4-0x00CFC0B0 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_011074C0[];

extern "C" void* fn_00CFC0A4() {
    return lbl_011074C0;
}
