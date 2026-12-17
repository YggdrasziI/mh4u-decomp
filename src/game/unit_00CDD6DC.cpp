// Unit 0x00CDD6DC-0x00CDD6E8 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010E8090[];

extern "C" void* fn_00CDD6DC() {
    return lbl_010E8090;
}
