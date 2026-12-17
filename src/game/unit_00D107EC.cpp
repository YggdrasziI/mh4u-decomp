// Unit 0x00D107EC-0x00D107F8 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010BC5F8[];

extern "C" void* fn_00D107EC() {
    return lbl_010BC5F8;
}
