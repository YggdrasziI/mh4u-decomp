// Unit 0x00CFF668-0x00CFF674 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_011073E0[];

extern "C" void* fn_00CFF668() {
    return lbl_011073E0;
}
