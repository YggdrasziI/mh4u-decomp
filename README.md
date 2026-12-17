Monster Hunter 4 Ultimate (Nintendo 3DS)
========================================

A work-in-progress matching decompilation of Monster Hunter 4 Ultimate for the Nintendo
3DS: C/C++ source that the original compiler turns back into the game's own bytes. The
build system comes from [BigRed](https://github.com/T3CHNOLOG1C/BigRed) (New Super Mario
Bros. 2), see `notes/BUILD_SYSTEM.md`.

This repository does **not** contain any game assets, code or assembly. An existing copy
of the game is required. It is not a port.

Supported versions (the decompressed `code.bin` is the only input; the build rebuilds it):

Version | Release | SHA-1 of the decompressed `code.bin`
------- | ------- | ------------------------------------
eur | Monster Hunter 4 Ultimate (Europe), update v1.1, `CTR-U-BFGP` | `0a927cb1a59d90c8c806fed091b3755cd518b3f8`
usa | Monster Hunter 4 Ultimate (USA), cartridge v1.0, `CTR-P-BFGE` | `6fac6b17f64e453a1c70b5727787fd1618119917`
jpn | Monster Hunter 4G (Japan), cartridge Rev 1, `CTR-P-BFGJ` | `9730afa14c1ebeb70d3321241d2f59454dc25eda`
kor | Monster Hunter 4G (Korea), cartridge, `CTR-P-BFGK` | `b1ea23e6b2a7c1bb5b26fe1f7d42eff187490260`
twn | Monster Hunter 4G (Taiwan), cartridge, `CTR-P-BFGZ` | `60b5f64d29f7f1a2dad97741a45912b587adb282`

The decompilation works on `eur`. The other versions are paused: each builds from its
own split, with no source yet (`SPEC.md`).

Progress
========

| Release | Product code | Progress |
|---|---|---|
| Monster Hunter 4 Ultimate (Europe), update v1.1 | `CTR-U-BFGP` | [![Fuzzy](progress/eur/fuzzy.svg)](notes/PROGRESS.md) [![Perfect](progress/eur/perfect.svg)](notes/PROGRESS.md) [![Linked](progress/eur/linked.svg)](notes/PROGRESS.md) |
| Monster Hunter 4 Ultimate (USA), cartridge v1.0 | `CTR-P-BFGE` | paused, builds from its split |
| Monster Hunter 4G (Japan), cartridge Rev 1 | `CTR-P-BFGJ` | paused, builds from its split |
| Monster Hunter 4G (Korea) | `CTR-P-BFGK` | paused, builds from its split |
| Monster Hunter 4G (Taiwan) | `CTR-P-BFGZ` | paused, builds from its split |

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

   The other versions come from a decrypted cartridge dump (`.3ds`):

   ```
   ctrtool --exefsdir=extract/<version>/exefs --decompresscode <game>.3ds
   ```

   and `extract/<version>/exefs/code.bin` goes to `orig/<version>/code.bin`.
3. Run:

   ```
   python configure.py [--version <version>]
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
