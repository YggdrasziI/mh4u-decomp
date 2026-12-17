// Unit 0x00CD5DFC-0x00CD5E08 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010B9120[];

extern "C" void* fn_00CD5DFC() {
    return lbl_010B9120;
}
