// Unit 0x00CCF9B0-0x00CCF9BC (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_0110CAB0[];

extern "C" void* fn_00CCF9B0() {
    return lbl_0110CAB0;
}
