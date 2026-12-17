// Unit 0x00CFCD9C-0x00CFCDA8 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_01081B84[];

extern "C" void* fn_00CFCD9C() {
    return lbl_01081B84;
}
