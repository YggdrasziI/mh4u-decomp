// Unit 0x00CD0ED8-0x00CD0EE4 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010E8B58[];

extern "C" void* fn_00CD0ED8() {
    return lbl_010E8B58;
}
