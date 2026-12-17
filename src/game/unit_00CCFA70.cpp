// Unit 0x00CCFA70-0x00CCFA7C (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010E7610[];

extern "C" void* fn_00CCFA70() {
    return lbl_010E7610;
}
