// Unit 0x00CFD888-0x00CFD894 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010964EC[];

extern "C" void* fn_00CFD888() {
    return lbl_010964EC;
}
