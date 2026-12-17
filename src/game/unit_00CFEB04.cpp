// Unit 0x00CFEB04-0x00CFEB10 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_01119A04[];

extern "C" void* fn_00CFEB04() {
    return lbl_01119A04;
}
