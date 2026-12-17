// Unit 0x00CD5220-0x00CD522C (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010B5640[];

extern "C" void* fn_00CD5220() {
    return lbl_010B5640;
}
