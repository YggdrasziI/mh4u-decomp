// Unit 0x00CCFAEC-0x00CCFAF8 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010A0050[];

extern "C" void* fn_00CCFAEC() {
    return lbl_010A0050;
}
