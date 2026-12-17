// Unit 0x00CFBFAC-0x00CFBFB8 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_01107520[];

extern "C" void* fn_00CFBFAC() {
    return lbl_01107520;
}
