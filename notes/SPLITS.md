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
| 0x002FCD84-0x003038D0 | C library, second part | the other 129 Thumb functions; `malloc` 0x002FD638, `free` 0x002FF1D4, `__aeabi_memcpy` 0x002FF22C, named by zlib's calls |

Not regions, but located: class static initializers 0x00D1D964-0x00D5B2xx; `sead`
0x005AFE80-0x005B2A00; `nn::camera` error strings 0x006936CC-0x00694310.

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
| `game/unit_0013FB74.cpp` and 171 clones | 0x28 bytes each | Matching; slot 0x38 of the object of the DTI's 6-bit field (`notes/CLASSES.md`) |
| `game/unit_0014EB1C.cpp` and 359 clones | 0x2C bytes each | Matching; a call that stores a vtable, then the same slot 0x38 (`notes/CLASSES.md`) |
| `game/unit_00106518.cpp` and 406 clones | 0x38 bytes each | Matching; one per class, the call through the 6-bit field of the DTI (`notes/CLASSES.md`) |
| 1,017 more `game/unit_<address>.cpp` | 12 bytes each | Matching; clones of `unit_005DDBC4` written by `clone_units.py`: the other 990 `getDTI` and 27 functions returning the address of another global |
| `zlib-1.2.1/*.c` (7 files) | 14 `.text` ranges in 0x00D604B8-0x00D8C31C, `.rodata` 0x00E31BC0-0x00E31BC6, 0x00E3B2F4-0x00E3BC12 and 0x00E41028-0x00E43B7C, `.data` 0x01058518-0x01058554 | Matching, all the functions armlink kept |
| `zlib/*.c` (8 files) | 18 `.text` ranges in 0x00D61C5C-0x00D8BAB4, `.rodata` 0x00E4B180-0x00E4BA9E and 0x00E520F0-0x00E54C44, `.data` 0x01081900-0x0108193C | Matching, all the functions armlink kept |
