// Unit 0x00CE2A78-0x00CE2A84 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010A0170[];

extern "C" void* fn_00CE2A78() {
    return lbl_010A0170;
}
