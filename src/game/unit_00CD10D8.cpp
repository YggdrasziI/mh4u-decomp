// Unit 0x00CD10D8-0x00CD10E4 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010E8B78[];

extern "C" void* fn_00CD10D8() {
    return lbl_010E8B78;
}
