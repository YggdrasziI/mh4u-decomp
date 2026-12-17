# Monster Hunter 4 Ultimate (3DS) decompilation — specification

## Goal

Rebuild the program of Monster Hunter 4 Ultimate (Nintendo 3DS, Europe, update v1.1) from
C/C++ source written from scratch so that, compiled with the original compiler and flags,
it produces a `code.bin` (the decompressed ExeFS `.code`) identical byte for byte to the
original.

Out of scope: a port, game assets (RomFS), any redistribution of game files, rebuilding
the `.cia` or `.cci` itself.

## Target image

| Item | Value | Evidence |
|---|---|---|
| Product code | `CTR-U-BFGP` (update), `CTR-P-BFGP` (cartridge) | NCCH headers |
| Title ID | `0004000E00126100` (update), `0004000000126100` (cartridge) | NCCH headers |
| Internal name | `redgiant` | exheader |
| Version | title version 1040 (1.1.0), remaster version 1 | update's TMD and exheader |
| exheader SHA-1 | `c5147370ba64a1e85c14491090e42203b98102be` | `extract/eur/exheader.bin` |
| `code.bin` SHA-1 | `0a927cb1a59d90c8c806fed091b3755cd518b3f8` (16,261,120 bytes) | `config/eur/config.toml` |
| `.text` | 0x00100000, 0xCEC784 bytes | exheader |
| `.rodata` | 0x00DED000, 0xD2D90 bytes | exheader |
| `.data` | 0x00EC0000, 0x1C1B84 bytes | exheader |
| `.bss` | 0x01081B84, 0x9B5A4 bytes | exheader |
| Stack | 0x40000 bytes | exheader |
| Code modules | none: no `.cro` or `.crs` in either RomFS, all the code is in `code.bin` | RomFS file tables |
| Functions | 40,034 (327 Thumb); about 114 with control flow the analysis could not follow | `config/eur/symbols.txt` |
| Code size | 13,406,532 bytes measured by objdiff | `build/eur/tracker/report.json` |

### Libraries

The update's plain region lists what was linked: `CTR_SDK-9_11_0_200_none`,
`Mobiclip` (Moflex demuxer, decoders, 2.0.0), `NEX_3_6_1`, `NEX_MM_3_6_1`, `PIA_3_9_1`,
`Ir`, `iWnn_OM_1_6_0` (Omron's text input). Also in the image: zlib 1.2.5, a second
deflate / inflate not identified yet, and Nintendo's `sead` (`notes/COMPILER.md`). The
game's engine is Capcom's MT Framework: 993 classes register themselves by name
(`notes/CLASSES.md`).

## Other versions

| Release | `code.bin` SHA-1 | Status |
|---|---|---|
| Europe, cartridge v1.0 | `af19fba3a7e5150b55edfd2e2675dc24bfcabc06` (same size, other contents) | not set up |

## Toolchain

Evidence in `notes/COMPILER.md`; how the build works in `notes/BUILD_SYSTEM.md`.

- **Compiler:** RVCT 4.1 (`armcc`). Build 1049 is used; 1440 and 1454 are not told apart
  from it. Game flags (provisional): `--cpp --arm --cpu=MPCore --fpmode=fast
  --apcs=/interwork --split_sections -O3 -Otime --no_rtti --no_rtti_data --signed_chars`.
- **No armlink:** the original linker is not available. `tools/ctr/` splits the original
  image into one relocatable object per unit and links compiled objects back at the
  addresses of `symbols.txt`.
- **objdiff-cli v3.8.2**, **Python 3.11+**, **ninja**. Optional: Ghidra 12.2.

## Acceptance criteria

- Every build ends with `build\eur\code.bin: OK`, and `python tools/ctr/relink_check.py` with
  `split objects: OK`.
- A unit is `Matching` in `configure.py` only when objdiff reports 100 % for all its
  functions and data and the build still matches. Anything else stays `NonMatching`, with
  the remaining gap written above each unfinished function.
- A split that builds proves the bytes, not the translation unit.
- Every name, compiler fact or structure layout rests on evidence (a string with its
  address, a library signature, the class registry, an objdiff diff, a build result).
  Without evidence it is labelled a hypothesis. A name given in Ghidra or found in another
  project is not evidence by itself.
- Reused code is logged with its commit and license in `notes/PROVENANCE.md`.

## Naming conventions

- Analysis names stay until proven: `fn_<addr>`, `lbl_<addr>`, `__ctr_start`.
- Classes: the name the game registers. Unknown ones `Unk<Name>` or `Unk<address>`;
  unknown fields `unk<offset>`.
- Game units: `src/game/unit_<start address>.cpp` while real file names are unknown (no
  source file name is in the image).
- Library code under `libs/<lib>`, with the library's real names once identified.
- Code, comments, notes and commit messages are in English.

## Layout

```
configure.py              project description, generates build.ninja
decomp.toml               settings of the shared tools
config/eur/               config.toml, symbols.txt, splits.txt
orig/eur/code.bin         decompressed .code of the user's dump (git-ignored)
src/  include/  libs/     sources and headers
tools/                    tools/ctr/ (split, link, check, analysis), scripts
tools/common/             shared tools (submodule)
notes/                    reference documentation
```
