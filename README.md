Monster Hunter 4 Ultimate (Nintendo 3DS)
========================================

A work-in-progress matching decompilation of Monster Hunter 4 Ultimate for the Nintendo
3DS: C/C++ source that the original compiler turns back into the game's own bytes. The
build system comes from [BigRed](https://github.com/T3CHNOLOG1C/BigRed) (New Super Mario
Bros. 2), see `notes/BUILD_SYSTEM.md`.

This repository does **not** contain any game assets, code or assembly. An existing copy
of the game is required. It is not a port.

It builds the following version:

Name | Description | SHA-1 of the decompressed `code.bin`
---- | ----------- | ------------------------------------
eur  | Europe, update v1.1, `CTR-U-BFGP` | `0a927cb1a59d90c8c806fed091b3755cd518b3f8`

Progress
========

| Release | Product code | Progress |
|---|---|---|
| Monster Hunter 4 Ultimate (Europe), update v1.1 | `CTR-U-BFGP` | [![Fuzzy](progress/eur/fuzzy.svg)](notes/PROGRESS.md) [![Perfect](progress/eur/perfect.svg)](notes/PROGRESS.md) [![Linked](progress/eur/linked.svg)](notes/PROGRESS.md) |

[![Progress map](progress/eur/map.svg)](notes/PROGRESS.md)

- **Fuzzy**: objdiff fuzzy match score over all code.
- **Perfect**: code that matches byte for byte.
- **Linked**: code built from source and linked into the matching `code.bin`.

On the map, each block is sized by its bytes of code in `code.bin`, by progress
category: the game, the C library and start-up code, the other libraries (zlib), and
the code not attributed yet. `.text` is sorted by function name, so game and library
code alternate: a function is attributed when its unit is, not by address
(`notes/SPLITS.md`). The card in [`notes/PROGRESS.md`](notes/PROGRESS.md) gives the same
counts as bars, with data and functions. Both are drawn from the objdiff report by
`tools/common/progress_badges.py` (submodule
[decomp-tools](https://github.com/YggdrasziI/decomp-tools)). After a build,
`python tools/common/progress_badges.py --record` redraws `progress/eur/` and adds the
current commit to `progress/eur/history.csv`; commit the `progress/` folder with it.

Dependencies
============

- [Python](https://www.python.org/downloads/) 3.11 or newer in `%PATH%`. No additional
  packages are needed.
- [ninja](https://github.com/ninja-build/ninja/releases) in `%PATH%`.
- [ctrtool](https://github.com/3DSGuy/Project_CTR) to extract the code from your dump.
- On Windows use native tooling; WSL or msys2 are not required. On Linux and macOS,
  [wibo](https://github.com/decompals/wibo) is downloaded to run the compiler.

The compiler (RVCT `armcc`) and objdiff-cli are downloaded by the first build.

Building
========

1. Clone with submodules (`git clone --recurse-submodules`).
2. Extract the decompressed code of the update from a decrypted `.cia`:

   ```
   ctrtool --contents=extract/eur/contents <update>.cia
   ctrtool --exefsdir=extract/eur/exefs --decompresscode extract/eur/contents.0000.00000000
   ```

   and copy `extract/eur/exefs/code.bin` to `orig/eur/code.bin` (16,261,120 bytes, SHA-1
   above). The code on the cartridge is version 1.0, a different build.
3. Run:

   ```
   python configure.py
   ninja
   ```

   A build ends by checking that the rebuilt `build/eur/code.bin` is identical to the
   original (`build\eur\code.bin: OK`) and printing the progress.

Diffing
=======

`python configure.py` writes `objdiff.json`; open the repository folder in
[objdiff](https://github.com/encounter/objdiff).

Documentation
=============

- `SPEC.md`: target image, toolchain, acceptance criteria, naming.
- `notes/BUILD_SYSTEM.md`: how the image is split, compiled, linked and checked.
- `notes/`: compiler evidence, region map, class registry, references and provenance of
  reused code, progress log.
