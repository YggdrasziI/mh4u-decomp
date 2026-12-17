// Unit 0x00CFD5EC-0x00CFD5F8 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010824EC[];

extern "C" void* fn_00CFD5EC() {
    return lbl_010824EC;
}
