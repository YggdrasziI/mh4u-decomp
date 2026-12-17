# Compiler, SDK and runtime

What is known about how `code.bin` was built, with the evidence. Anything without
evidence is marked as a hypothesis. Sweeps of 2026-12-17 with `tools/compiler_sweep.py`:
reference sources are compiled with the builds of decomp.me's `armcc.zip` (RVCT 4.0 b771,
b821, b865, b902; 4.1 b561, b713, b791, b844, b894, b921, b1049, b1440, b1454; ARM Compiler
5.04 b82), relocated words are masked, and a function counts when it is found at exactly
one address of `.text`.

## Summary

| Code | Compiler | Status |
|---|---|---|
| zlib 1.2.5 | 4.1 b1049, b1440 or b1454, `--c90 --cpu=MPCore -O3 -Otime` | proven, linked; the three builds are not told apart |
| zlib 1.2.1 (second copy) | the same | proven, linked (28 functions and the tables) |
| Game | 4.1 b791, b844, b921, b1049, b1440 or b1454; not 4.0, 4.1 b561, b713, b894 or 5.04 b82 | 13 functions (sweeps of 2026-12-18 below) |
| `sead`, SDK parts shared with New Super Mario Bros. 2 | 4.1, b713 or later | proven for the functions found |

Sweep of the game sources (2026-12-18, the 6 distinct sources: the two written by hand
and the 4 templates of `clone_units.py`): the two written by hand are found with every
4.1 build from b713 on (`fn_00140050` not with 5.04 b82); the templates are left out by the
sweep's rule, since each is found at hundreds of addresses (their clones). Nothing tells
b713 to b1454 apart yet: in zlib only large functions did (`build_tree`, `deflate_slow`,
2 KB with loops). A game function of that kind, once matched, is to be swept.

Section names (2026-12-18, b1049 `--split_sections`): an out-of-line function goes in
`i.<mangled name>`, a template instantiation in `t.<mangled name>`; the order this gives
in the image is in `notes/SPLITS.md`.

Sweep of 11 leaf functions with loops or switches matched on 2026-12-18 (the first
region batch, `game/unit_00133FC0.cpp` and others): 9 are found with every 4.1 build from
b713 on; `fn_003C3728` (a float search loop, 208 bytes) not with b713, `fn_00CBFE48`
(nested sparse switches, 192 bytes) not with b894. So the game is built with b791, b844,
b921, b1049, b1440 or b1454: b1049, the build of zlib, is consistent. The 7 functions
left unfinished in that batch (86-99.6 %) score the same with every build from b791 on,
and lower with the others: their gaps are in the source, not the compiler.

`configure.py` uses b1049 everywhere. A build that is not in the archive can not be ruled
out.

## zlib 1.2.5

Unaltered public source, functions found out of 51 compiled:

| Build | `--cpu=MPCore` | `--cpu=MPCoreNoVFP` |
|---|---|---|
| 4.0 (all), 4.1 b561 | 0 | 0 |
| 4.1 b713 | 14 | 10 |
| 4.1 b791, b844, b894 | 21 | 10 |
| 4.1 b921 | 22 | 10 |
| **4.1 b1049, b1440, b1454** | **24** | 10 |
| 5.04 b82 | 3 | 3 |

`deflate` (0x00D84570) and `inflate_table` (0x00D87DD4) match with b1049, b1440 and b1454
only. zlib 1.2.7 finds 10: the copy is 1.2.5, the version of the string at 0x00E3F078. The
8 units are linked, code and tables (46,514 bytes).

`deflateInit_` was also found, at 0x00D64708: it belongs to the other copy (below).

## zlib 1.2.1 (second copy)

The image has a second zlib, interleaved with 1.2.5 by the name sort, with its own error
strings (0x00D6D18C-0x00D6E8D4) and version string `1.2.1` (0x00E31BC0). Lead from coddog:
its functions have the opcodes of the CTR-SDK zlib 1.2.7 of Dragon Quest Monsters: Joker 3
(`notes/REFERENCES.md`); coddog compares opcodes only, and the `1.2.7` string is absent.
Sweep of the public zlib 1.2.1 (tag `v1.2.1`, 2026-12-17), 48 functions compiled:

| Build | `--cpu=MPCore` | `--cpu=MPCoreNoVFP` |
|---|---|---|
| 4.1 b921 | 20 | 9 |
| **4.1 b1049** | **22** | 9 |

`deflate_slow` (0x00D65598) excludes b894 and b921, `build_tree` (0x00D61404) the builds
before b921: b1049, b1440 or b1454 with `MPCore`, as zlib 1.2.5. So this is plain zlib
1.2.1, not the SDK's 1.2.7. Found: `adler32` 0x00D6122C, `deflate` 0x00D63DB0,
`deflateEnd` 0x00D643C4, `deflateInit2_` 0x00D6448C, `deflateInit_` 0x00D64708,
`deflateReset` 0x00D64734, `deflate_fast` 0x00D6486C, `deflate_slow` 0x00D65598,
`deflate_stored` 0x00D66554, `fill_window` 0x00D66D08, `inflateEnd` 0x00D6E2A8,
`inflateInit2_` 0x00D6E304, `inflate_table` 0x00D6E908, `_tr_align` 0x00D604B8,
`_tr_flush_block` 0x00D607B8, `_tr_init` 0x00D60F0C, `_tr_stored_block` 0x00D61058,
`build_tree` 0x00D61404, `compress_block` 0x00D624B0, and the functions both versions
share, which the sweep finds at two addresses (`crc32` 0x00D62D68, `crc32_big` 0x00D63240,
`flush_pending` 0x00D672EC, `zcalloc` 0x00D8C304, `zcfree` 0x00D8C30C).

Linked from the unaltered source (2026-12-17, `libs/zlib-1.2.1/`): 7 units, 29 functions
and every table, all at 100 %. coddog placed the functions the exact sweep does not tell
apart (`inflate` 0x00D6CC08, `scan_tree` 0x00D88400, `send_tree` 0x00D88620,
`updatewindow` 0x00D8B864: each next to its 1.2.5 namesake, the name sort puts them side
by side); the allocators come from the literal pools of `deflateInit2_` and
`inflateInit2_`. Both copies define the same names, so this one is compiled under the
analysis names (`--preinclude` of `libs/zlib-1.2.1/stub/names.h`). `inflateInit_` 0x00D6E2F4 was found
later by `tools/ctr/clone_units.py` (the same bytes as 1.2.5's). Not in this copy:
`inflateReset` (inlined in `inflateInit2_`), and `inflate_fast`: `inflate` calls `fn_00D6E448` (0x4C0 bytes), which
is not the 1.2.1 `inflate_fast` (0x750 bytes); open.

## Game code

Drafts compiled with every build (2026-12-17), flags of `configure.py`:

- `fn_00140050`: 4.1 b713 to b1454; not 4.0, 4.1 b561 or 5.04 b82;
- `fn_001609F4`: the same builds and 5.04 b82.

So at least part of the game is 4.1. The builds from b713 on are not told apart on game
code: larger functions are needed. Flags are not tested one by one.

## Libraries of New Super Mario Bros. 2

The objects of BigRed with their own flags, functions found (names of the project's
analysis included): 4.0 b821 499, 4.1 b713 1133, 4.1 b894 to b1454 1135, 5.04 b82 538. No
function is found with 5.04 only. Named ones include the `sead::Heap` constructor
(0x005B098C, 332 bytes), `sead::ListImpl::sort`, `sead::ExpHeap`, `sead::ThreadMgr`,
`sead::Random`, `nn::os::CriticalSection`: `sead` is in this image (0x005AFE80-0x005B2A00;
its const methods at 0x00CF89C0-0x00CF8E70). The names are not applied to `symbols.txt` yet:
small functions can be identical by chance, each one needs a check.

## Open questions

- Which of b921, b1049, b1440, b1454 built the game; whether one build made all of it
  (Joker 3 mixes 4.1 and 5.04).
- NEX, PIA, Mobiclip and iWnn: prebuilt, each may have its own build and `--cpu`.
- Thumb code (327 functions, all in the C library): which flags.

## Reproducing

```
python tools/compiler_sweep.py --flags "--c90 --arm --cpu=MPCore --apcs=/interwork --split_sections -O3 -Otime" -I libs/zlib/stub -I libs/zlib libs/zlib/{adler32,crc32,deflate,inflate,inffast,inftrees,trees,zutil}.c
python tools/compiler_sweep.py --flags "<same>" -I libs/zlib/stub -I <zlib 1.2.1> <zlib 1.2.1>/{adler32,compress,crc32,deflate,infback,inffast,inflate,inftrees,trees,uncompr,zutil}.c
python tools/compiler_sweep.py --project <BigRed clone>
```

Under Git Bash, set `MSYS_NO_PATHCONV=1` so that `/interwork` is not turned into a path.
