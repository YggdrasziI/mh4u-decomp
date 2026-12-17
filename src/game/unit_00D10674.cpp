// Unit 0x00D10674-0x00D10680 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010BC4F8[];

extern "C" void* fn_00D10674() {
    return lbl_010BC4F8;
}
