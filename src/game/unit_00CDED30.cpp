// Unit 0x00CDED30-0x00CDED3C (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010DE054[];

extern "C" void* fn_00CDED30() {
    return lbl_010DE054;
}
