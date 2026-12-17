// Unit 0x00CFF70C-0x00CFF718 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_011074A0[];

extern "C" void* fn_00CFF70C() {
    return lbl_011074A0;
}
