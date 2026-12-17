// Unit 0x00D08F40-0x00D08F4C (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_0110BD38[];

extern "C" void* fn_00D08F40() {
    return lbl_0110BD38;
}
