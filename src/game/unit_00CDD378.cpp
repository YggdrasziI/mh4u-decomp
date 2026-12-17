// Unit 0x00CDD378-0x00CDD384 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010E7A90[];

extern "C" void* fn_00CDD378() {
    return lbl_010E7A90;
}
