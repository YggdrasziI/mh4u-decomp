// Unit 0x00CDFB68-0x00CDFB74 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010E90D8[];

extern "C" void* fn_00CDFB68() {
    return lbl_010E90D8;
}
