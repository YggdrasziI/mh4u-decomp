// Unit 0x00CD9388-0x00CD9394 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010DDC40[];

extern "C" void* fn_00CD9388() {
    return lbl_010DDC40;
}
