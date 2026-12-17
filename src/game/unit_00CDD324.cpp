// Unit 0x00CDD324-0x00CDD330 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010E7F90[];

extern "C" void* fn_00CDD324() {
    return lbl_010E7F90;
}
