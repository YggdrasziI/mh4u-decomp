// Unit 0x00CE183C-0x00CE1848 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_01107BF0[];

extern "C" void* fn_00CE183C() {
    return lbl_01107BF0;
}
