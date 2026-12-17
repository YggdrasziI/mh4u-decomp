// Unit 0x00CE6F74-0x00CE6F80 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_01115FD8[];

extern "C" void* fn_00CE6F74() {
    return lbl_01115FD8;
}
