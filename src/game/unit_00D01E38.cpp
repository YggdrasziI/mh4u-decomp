// Unit 0x00D01E38-0x00D01E44 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010B7728[];

extern "C" void* fn_00D01E38() {
    return lbl_010B7728;
}
