// Unit 0x00CD5CBC-0x00CD5CC8 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_01116118[];

extern "C" void* fn_00CD5CBC() {
    return lbl_01116118;
}
