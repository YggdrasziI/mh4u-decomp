// Unit 0x00D0F528-0x00D0F534 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010BBC00[];

extern "C" void* fn_00D0F528() {
    return lbl_010BBC00;
}
