# References

Projects and tools used, and what may be taken from each. Reusing code needs a known
license; every reuse is logged in `notes/PROVENANCE.md`.

## This game

- [mhvuze/mh4u-decomp](https://github.com/mhvuze/mh4u-decomp): progress report of another
  matching decompilation of the same version (EU v1.1), 44.7 % of the code on 2026-11-14.
  No source published, **no license**: read only, used to cross-check function bounds.
- [svanheulen/mhff](https://github.com/svanheulen/mhff) (**GPL-3.0**): file formats of the
  3DS Monster Hunter games. Read only.

## 3DS decompilations

- [T3CHNOLOG1C/BigRed](https://github.com/T3CHNOLOG1C/BigRed) (New Super Mario Bros. 2,
  **CC0**): origin of the build system; sources of `sead` and `nn` parts this game has too.
- YggdrasziI/dqmj3-decomp (Dragon Quest Monsters: Joker 3, **CC0**): BigRed's build system
  with fixes, the model of this project.
- [zeldaret/oot3d](https://github.com/zeldaret/oot3d) (Ocarina of Time 3D, **CC0**): armcc
  4.0 b821 with the real armlink and a scatter file. Its compiler is ruled out here
  (`notes/COMPILER.md`) and armlink is not available, so its build was not reused; it has
  `ctrtool`.
- [zeldaret/3ds_sdk](https://github.com/zeldaret/3ds_sdk) (**CC0**): CTR-SDK headers and
  sources.
- [7akeem0/albw-decomp-ai](https://github.com/7akeem0/albw-decomp-ai) (A Link Between
  Worlds, **MIT**): 73 % of functions, armcc 4.1 b1049. `docs/LESSONS.md`; some functions
  there need `-O2` or `--apcs=/fpic`.
- [lovinitvernon/oras-decomp](https://github.com/lovinitvernon/oras-decomp) (Pokémon Omega
  Ruby and Alpha Sapphire, **CC0**): armcc 4.1; `docs/tricks.md`.
- [RedShyGuy/acnl-decomp](https://github.com/RedShyGuy/acnl-decomp): GCC build, not
  byte-matching. Names only, never evidence.

## Tools

- [ctrtool](https://github.com/3DSGuy/Project_CTR): extraction.
- [decompme/compilers](https://github.com/decompme/compilers) `armcc.zip`,
  [objdiff](https://github.com/encounter/objdiff) v3.8.2,
  [wibo](https://github.com/decompals/wibo): downloaded by the build.
- [matching-decomp-tools](https://github.com/ShiromiyaG/matching-decomp-tools) (**MIT**):
  tools for armcc games: honesty check, twins, small functions written from their
  instructions, vtable-driven headers. Not used yet; its class tools read C++ RTTI, which
  this game does not have.
- [coddog](https://github.com/ethteck/coddog) (**Apache-2.0 / MIT**): similar functions,
  in one game or between two. Release 0.6.3 (checked by its SHA-256), run on the ELF that
  `tools/ctr/coddog_elf.py` writes (`notes/BUILD_SYSTEM.md`). It compares opcodes, not
  registers or constants: a match is a lead. First run (2026-12-17): 2,711 functions of this
  game have a match of at least 98 % in Dragon Quest Monsters: Joker 3 (469 at 100 %),
  mostly SDK code; it led to the second zlib (`notes/COMPILER.md`).
- [ghidra-ctr-loader](https://github.com/Raikaru/ghidra-ctr-loader) (**BSD-3-Clause**): not
  needed, the image is loaded as an ELF (`tools/ghidra_elf.py`).
- [3DS-Decomp-Pipeline](https://github.com/AlgebraManiacABC/3DS-Decomp-Pipeline): splitter
  for `code.bin` and `.cro`, **no license**: read only.
- Ghidra 12.2. Azahar (**GPL-2.0**): GDB stub for dynamic analysis, no code taken.
