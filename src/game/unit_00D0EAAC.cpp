// Unit 0x00D0EAAC-0x00D0EAB8 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010BB3C0[];

extern "C" void* fn_00D0EAAC() {
    return lbl_010BB3C0;
}
