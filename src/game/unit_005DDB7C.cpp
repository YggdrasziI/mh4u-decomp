// Unit 0x005DDB7C-0x005DDB98 (.text): fn_005DDB7C, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

extern void* lbl_010572F8;

extern "C" void fn_00645920(void* arg0);

// An empty function with no address in the image: armlink inlined its only call
// (the mov r0, r0 of the original) and removed the body. The linker inlines it
// again because the body is in this object (notes/BUILD_SYSTEM.md).
__declspec(noinline) static void fn_inline_005DDB80(void) {
}

// Calls fn_00645920 with the pointer held in lbl_010572F8.
extern "C" void fn_005DDB7C(void) {
    fn_inline_005DDB80();
    fn_00645920(lbl_010572F8);
}
