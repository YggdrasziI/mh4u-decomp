// Unit 0x00CCF1E4-0x00CCF1F0 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010E70B0[];

extern "C" void* fn_00CCF1E4() {
    return lbl_010E70B0;
}
