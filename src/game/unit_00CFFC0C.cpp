// Unit 0x00CFFC0C-0x00CFFC18 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_01119850[];

extern "C" void* fn_00CFFC0C() {
    return lbl_01119850;
}
