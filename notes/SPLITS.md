# Splits and region map

How the image divides into libraries and units, with the evidence. A boundary is a
hypothesis until a unit on each side matches.

## `.text` is sorted by mangled name (2026-12-17)

armlink sorted the functions by section name (`i.<mangled name>`), as in New Super Mario
Bros. 2. Evidence:

- the 30 functions of zlib 1.2.5 are in two alphabetical runs: `build_tree`,
  `compress_block`, `crc32_big`, `deflate_fast`, ... (static functions, 0x00D61C5C up) and
  `_tr_align`, `_tr_flush_block`, ..., `adler32`, `crc32`, `deflate`, ..., `zcfree`
  (0x00D82FB4 up);
- for the 576 classes with at least 3 functions found only in their own vtables
  (`notes/CLASSES.md`), taken in the order of `_ZN<length><name>`, the median address goes up
  in 527 of the 575 steps;
- `sead` methods are at 0x005AFE80 (`_ZN4sead...`) and its const ones at 0x00CF89C0
  (`_ZNK4sead...`).

So an address bounds the class name. Approximate start of each block (median of the first
classes of that name length):

| Prefix | Address | Prefix | Address |
|---|---|---|---|
| `_ZN10` | 0x0014D000 | `_ZN2x` | 0x003E6000 |
| `_ZN11` | 0x0020D000 | `_ZN3x` | 0x00579000 |
| `_ZN12` | 0x00263000 | `_ZN4` | 0x005B0000 |
| `_ZN13` | 0x002D8000 | `_ZN5` | 0x005DD000 |
| `_ZN14` | 0x00342000 | `_ZN6` | 0x00625000 |
| `_ZN15` | 0x0038C000 | `_ZN7` | 0x00AED000 |
| `_ZN16` | 0x0039D000 | `_ZN8` | 0x00B72000 |
| `_ZN17` | 0x003A8000 | `_ZN9` | 0x00BDE000 |
| `_ZN18`, `_ZN19` | 0x003B5000 | `_ZNK` | before 0x00CF89C0 |

Consequences: neighbours in the image belong to the same class, not to the same file; one
source file has many ranges. A unit takes the functions of one class, or one function.

### Templates and inline functions at the end (2026-12-18)

armcc 4.1 b1049 (`--split_sections`) puts a template instantiation in a section named
`t.<mangled name>`, next to an empty one of the bare name, instead of `i.<mangled name>`
(test compile of a class template and an out-of-line function). Sorted by section name,
all `t.` sections come after all `i.` ones. In the image the last `i.` names are zlib
1.2.1's `zcalloc` and `zcfree` (0x00D8C304-0x00D8C31C), and what follows, up to the end
of `.text` (0x00DEC784), matches template and inline code:

- 36-38 % of its functions of 16 bytes or more have an identical copy (`tools/ctr/clone_units.py`),
  against 11 % before 0x00D8C000;
- the functions found only in one class's vtables are inline virtual functions of
  `MtObject` (0x00D8C778) and `MtArray` (0x00D91CEC-0x00D92744, ten);
- the largest family there (35 functions of 60 bytes, 0x00DC39F4 up) is a recursive walk
  of a binary tree that puts each node on a free list, the shape of a container template.

So 0x00D8C31C-0x00DEC784 is hypothesis: template instantiations and inline functions of
the game and of its libraries, sorted by mangled name again. Not a library region; the
functions of DQMJ3 that coddog pairs with it lie after DQMJ3's zlib too
(0x006B0000-0x00710000), so DQMJ3 has the same layout.

## Function bounds

- 40,034 functions from `tools/ctr/analyze.py` with proven entries
  (`notes/BUILD_SYSTEM.md`), then the fixes below. Every slot of the 1,094 vtables points to a function start.
- Cross-check with the function list of mhvuze's progress report for the same version
  (`notes/REFERENCES.md`): 39,448 starts in common, 189 only there, 598 only here. Most
  differences are in 0x00100000-0x00104604 and other C library code. Not settled one by
  one: each needs evidence from the image.
- Fixed by hand (2026-12-17), each bound proven by a walk of its control flow (no branch
  leaves the function; only `nop` fill that is branched over is not reached): the Thumb
  functions 0x00102C04 (size 0xC8), 0x00102CCC, 0x00102CE4, 0x00102D18, 0x00102D3A,
  0x002FCD84, 0x002FCE80 and 0x002FE43C had wrong bounds (15 false starts
  removed); five pieces were marked ARM with a size or address that is not a multiple of 4. `tools/ctr/relink_check.py` now reports that.
- `__aeabi_memclr` (0x0010B91C) is one instruction that falls into `fn_0010B920`.

## Regions (`[[regions]]` of `config.toml`)

| Range | Content | Evidence |
|---|---|---|
| 0x00100000-0x00104604 | C library and start-up | `__ctr_start`; 198 of the 327 Thumb functions; ends after the last of them |
| 0x002FCD84-0x003038D0 | C library, second part | the other 129 Thumb functions; `malloc` 0x002FD638, `free` 0x002FF1D4, `__aeabi_memcpy` 0x002FF22C, named by zlib's calls; `__aeabi_idivmod` 0x002FE210, named by the call armcc emits for `a / b` with `a % b` (`fn_005E70E0`, `fn_005E6D08` match only with it); `__aeabi_memclr4` 0x002FF080 and `__aeabi_memcpy4` 0x0010ED68 (outside this region), named by the calls armcc emits for `memset` and for the assignment of a word-aligned struct at the original call sites of `fn_005E9304` |
| 0x00486160-0x0055E8C8 | Network libraries (NEX, PIA), 3,784 functions | below |

### Network libraries (2026-12-18)

Calls are counted from the image (`BL`/`BLX`). Of the calls made by groups of 200
functions, those that leave 0x00470000-0x00572000 and do not go to the C library are
10-22 % over 0x00483000-0x00558000, 34-35 % for the two groups next to it and 64-86 %
beyond (the
density of 0x10000-byte windows, `tools/link_density.py`, does not show it as well: NEX
calls across windows, 0.05-0.61). Scoring each function by its links into
0x00488000-0x00550000 (`link_density.py --core`) gives two edges within a few functions: 0.00 up to `fn_004860C4`, 0.70 from `fn_00486160`; 0.25 at `fn_0055E670`, then
0.00 from `fn_0055E8C8` (3 to 12 links each). The block holds NEX's UTF-16 strings
(`prudp:/` 0x004883CC-0x0050EBE0, `Transport Buffer Thread`, `ConnectionManager`
0x004D714C) and PIA's (`pia`, 0x0052EF24-0x0054C3B0). coddog pairs 1,554 of its functions
with DQMJ3's network region (NEX 3.9.1, PIA, CTR-SDK clients): 1,152 of them fall in this
block.

Around it, the calls of 0x004748CC-0x00486160 and 0x0055E8C8-0x00571A00 mostly stay in
0x00470000-0x00572000 too (by groups of 12 functions, 0-35 % leave it, a few groups up to
65 %; 95-97 % just before 0x00473CAC), without a sharp edge: likely the CTR-SDK
network clients of DQMJ3's region and their neighbours in the name sort. Not a region.
In the name order the block lies among the `_ZN2` names (`_ZN2x` 0x003E6000, `_ZN3x`
0x00579000), where `nn::nex` and `nn::pia` (`_ZN2nn3nex`, `_ZN2nn3pia`) would be:
hypothesis, the namespaces are not in the image.

`game/unit_005245E8.cpp` (one of the getDTI-shaped functions whose global is not a
registered DTI, `notes/CLASSES.md`) is inside the block: likely library code; its unit
keeps the `game` category until that is settled.

Not regions, but located: class static initializers 0x00D1D964-0x00D5B2xx; `sead`
0x005AFE80-0x005B2A00; `nn::camera` error strings 0x006936CC-0x00694310; template
instantiations and inline functions 0x00D8C31C-0x00DEC784 (above).

## Data

| Item | Range | Evidence |
|---|---|---|
| `.conststring` pool | 0x00E8079C-0x00EBC37B | 10,294 strings (ASCII, UTF-8, Shift-JIS), no duplicate, 0xFF fill after; 13,093 of the 13,145 words of data that point into it are where armlink's rule puts them. Exceptions: short strings such as `0` to `9`, `LOW`, `10_jpn` |
| Wide pool | from 0x00EBC37C (hypothesis) | UTF-16 text follows the narrow pool |
| `.init_array` | 0x00EBEEA8-0x00EBFD90 | 954 words, each the offset to a function start (+1 for the last three, Thumb) |

## Units

| Unit | Ranges | Status |
|---|---|---|
| `game/unit_00140050.cpp` | 0x00140050-0x001400A0 | Matching; class unknown, 17 callers |
| `game/unit_001609F4.cpp` | 0x001609F4-0x00160A44 | Matching; class unknown |
| `game/unit_005DDBC4.cpp` | 0x005DDBC4-0x005DDBD0 | Matching; `getDTI` of `cArea` (slot 4 of its vtables), the template of `tools/ctr/clone_units.py` |
| 20 units `game/unit_<address>.cpp` (2026-12-18): 0x00133FC0, 0x001BADF0, 0x00251EBC, 0x002B6638, 0x00339E50, 0x00356ED4, 0x003C3728, 0x005A3740, 0x005E59F4, 0x006429A4, 0x00688F20, 0x006C15D0, 0x00918454, 0x00ACC25C, 0x00AF6198 (and its local table 0x00E06728, 0x10 bytes), 0x00B46708, 0x00BB7A38, 0x00C0B64C, 0x00CBFE48, 0x00CF517C | one function each, 0xC0-0x1B8 bytes | leaf functions with loops picked across the game for the compiler sweep (`notes/COMPILER.md`); 13 Matching, 7 NonMatching (`TASKS.md`) |
| 19 units of region 0x005DD1DC-0x005E023C (2026-12-18, region batch 2) | one function each, 0x8-0x35C bytes | cArea and its neighbours (5-letter class names); 17 Matching, `fn_005DD318`, `fn_005DDBD4` and `fn_005E023C` NonMatching. Three of them call an empty function that armlink removed (`mov r0, r0`): a local `fn_inline_<address>` stands for it. `fn_005DDE28` matches with `__memory_changed()`, a scheduling barrier that may not be the original form |
| 20 units of region 0x005E2234-0x005E3948 (2026-12-18, region batch 3) | one function each, 0xC-0x304 bytes | 12 Matching, 8 NonMatching (`TASKS.md`). Several build 0x90-byte records with the allocator of `fn_005DEB90` inlined. Four are float code (VFP: a matrix product, box-against-planes tests): 59-80 %, the vector and matrix types of the engine are not known yet |
| 16 units of region 0x005E40CC-0x005E5B14 (2026-12-18, region batch 4) | one function each, 0x8-0x1D4 bytes | float code left out (functions with a VFP instruction); all 16 Matching. Accessors of the 0x14-byte table `lbl_00F029E4`; `fn_005E5218` matches only returning its two arguments (`__value_in_regs`), likely a callback. `fn_005E46C8` (99.82 %), `fn_005E5414` (99.76 %) and `fn_005E588C` (98.50 %) NonMatching after, register swaps only; `fn_005E47B4` (97.69 %) NonMatching too, record pointer in r1 instead of r0 |
| 20 units of region 0x005E5B14-0x005E7308 (2026-12-18, region batch 5) | one function each, 0xC-0x2E0 bytes | 16 Matching, 4 NonMatching (`TASKS.md`); `fn_005E64C0` needs `#pragma O2` like `fn_005A3740`. `fn_005E651C` owns its jump table (`__switch$$`, inline) |
| 18 units of region 0x005E7308-0x005E97A4 (2026-12-18, region batch 6) | one function each, 0xC-0x3B0 bytes | 14 Matching, 4 NonMatching (`TASKS.md`); `fn_005E84A0` needs `#pragma O2`; `fn_005E86B0` declares `fn_00D94358` `__weak` (hypothesis: no call to it is ever a tail call, and armcc makes none to a weak reference). The bytes 0x005E8FE4-0x005E8FF0 are the pool tail of `fn_005E8CC4`. `fn_005E76A0` is in the unit below |
| 19 units of region 0x005E97A4-0x005EE078 (2026-12-18, region batch 7) | one function each, 0xC-0x340 bytes | 15 Matching, 4 NonMatching (`TASKS.md`); `fn_005EDE18` needs `#pragma O2`. `fn_005EA5F8` is in the unit below |
| `game/unit_005E76A0.cpp` (2026-12-18, owner's decision) | `fn_005E76A0`, `fn_005EA5F8` and `.bss` 0x01090A34-0x01090F88 | NonMatching (99.55 %, 99.29 %). Both functions address one `.bss` object from another (one base and an offset), which armcc does only for objects defined in the same file, and they use the same objects: one source file. Its objects are padded up to the next used one, as armcc groups only the objects the file uses; the labels in between (0x01090B0C, 0x01090B58, 0x01090D84-0x01090DB4, 0x01090E90-0x01090EA8, 0x01090EC8-0x01090F10, 0x01090F28) are not defined by it |
| `game/unit_0013FB74.cpp` and 171 clones | 0x28 bytes each | Matching; slot 0x38 of the object of the DTI's 6-bit field (`notes/CLASSES.md`) |
| `game/unit_0014EB1C.cpp` and 359 clones | 0x2C bytes each | Matching; a call that stores a vtable, then the same slot 0x38 (`notes/CLASSES.md`) |
| `game/unit_00106518.cpp` and 406 clones | 0x38 bytes each | Matching; one per class, the call through the 6-bit field of the DTI (`notes/CLASSES.md`) |
| 1,017 more `game/unit_<address>.cpp` | 12 bytes each | Matching; clones of `unit_005DDBC4` written by `clone_units.py`: the other 990 `getDTI` and 27 functions returning the address of another global |
| `zlib-1.2.1/*.c` (7 files) | 14 `.text` ranges in 0x00D604B8-0x00D8C31C, `.rodata` 0x00E31BC0-0x00E31BC6, 0x00E3B2F4-0x00E3BC12 and 0x00E41028-0x00E43B7C, `.data` 0x01058518-0x01058554 | Matching, all the functions armlink kept |
| `zlib/*.c` (8 files) | 18 `.text` ranges in 0x00D61C5C-0x00D8BAB4, `.rodata` 0x00E4B180-0x00E4BA9E and 0x00E520F0-0x00E54C44, `.data` 0x01081900-0x0108193C | Matching, all the functions armlink kept |
