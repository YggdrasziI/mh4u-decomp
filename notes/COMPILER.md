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
| Game | 4.1, b713 or later; not 4.0, 4.1 b561 or 5.04 b82 | two functions only |
| `sead`, SDK parts shared with New Super Mario Bros. 2 | 4.1, b713 or later | proven for the functions found |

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

`deflateInit_` was also found, at 0x00D64708 in the other copy (below): its call goes to
another `deflateInit2_`, so the name was not applied.

**Second copy.** Functions interleaved with this copy's by the name sort, with the same
error strings (0x00D6D18C-0x00D6E8D4) and another `flush_pending` (0x00D672EC), are not
found with zlib 1.2.5 or 1.2.7, `MPCore` or `MPCoreNoVFP`. In Dragon Quest Monsters: Joker
3 the SDK's own zlib is 1.2.7 built with `MPCoreNoVFP`; here the string `1.2.7` is absent
and there is a `1.2.1` at 0x00E31BC0. Open.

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
- The second deflate / inflate.
- NEX, PIA, Mobiclip and iWnn: prebuilt, each may have its own build and `--cpu`.
- Thumb code (327 functions, all in the C library): which flags.

## Reproducing

```
python tools/compiler_sweep.py --flags "--c90 --arm --cpu=MPCore --apcs=/interwork --split_sections -O3 -Otime" -I libs/zlib/stub -I libs/zlib libs/zlib/{adler32,crc32,deflate,inflate,inffast,inftrees,trees,zutil}.c
python tools/compiler_sweep.py --project <BigRed clone>
```

Under Git Bash, set `MSYS_NO_PATHCONV=1` so that `/interwork` is not turned into a path.
