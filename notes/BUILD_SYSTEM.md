# Build system

Adapted from [BigRed](https://github.com/T3CHNOLOG1C/BigRed)'s `docs/build_system.md` (CC0), whose tools
this project uses, through the owner's dqmj3-decomp (`notes/PROVENANCE.md`). Statements about New Super Mario Bros. 2 are marked as such.

The layout of this project follows [decomp-toolkit](https://github.com/encounter/decomp-toolkit) projects:
`configure.py` describes the project and generates `build.ninja` and `objdiff.json`, `config/<version>/` holds
`symbols.txt` and `splits.txt`, and [objdiff](https://github.com/encounter/objdiff) compares objects and
measures progress.

decomp-toolkit itself does not support the 3DS, and neither the original linker (`armlink`) nor the rest of
the RVCT toolchain is available, only the compiler. The tools in [`tools/ctr/`](../tools/ctr) fill that gap.
They are plain Python without dependencies.

- [Stages of a build](#stages-of-a-build)
- [The original image](#the-original-image)
- [Compiler](#compiler)
- [Splitting](#splitting)
- [Linking](#linking)
- [What the linker did to the code](#what-the-linker-did-to-the-code)
- [String literals](#string-literals)
- [Bootstrapping symbols.txt](#bootstrapping-symbolstxt)
- [Checking the split](#checking-the-split)
- [Changes for this project](#changes-for-this-project)
- [Known gaps](#known-gaps)

## Stages of a build

| Stage   | Tool                   | Input                                | Output                         |
| ------- | ---------------------- | ------------------------------------ | ------------------------------ |
| compile | `armcc`                | `src/<unit>.cpp`                     | `build/eur/src/<unit>.o`       |
| prelink | `tools/ctr/prelink.py` | `build/eur/src/<unit>.o`             | `build/eur/diff/<unit>.o`      |
| split   | `tools/ctr/split.py`   | `orig/eur/code.bin`                  | `build/eur/delink/<unit>.o`    |
| link    | `tools/ctr/link.py`    | objects of all `Matching` units      | `build/eur/code.bin`           |
| check   | `tools/ctr/check.py`   | `build/eur/code.bin`                 | `build/eur/ok`                 |
| report  | `objdiff-cli`          | `build/eur/delink/`, `build/eur/diff/` | `build/eur/report.json`      |

objdiff compares `build/eur/delink/<unit>.o` (what the game contains) with `build/eur/diff/<unit>.o` (what
the source compiles to).

The README badges are drawn by `tools/common/progress_badges.py`.

Useful targets: `ninja` builds everything and prints progress, `ninja check` stops after verifying the image,
`ninja split` only splits the original image.

`python configure.py --non-matching` links units marked `NonMatching` as well, defines `NON_MATCHING` for
the compiler, and skips the verification. The result is not expected to be identical to the original.

## The original image

`code.bin` is a flat dump of three segments that are mapped one after another starting at `0x00100000`. Their
addresses and sizes come from the extended header of the game and are recorded in
[`config/eur/config.toml`](../config/eur/config.toml) (table in `SPEC.md`).

### Libraries

Progress is measured per category: game, runtime and SDK, NintendoWare, network libraries, other libraries,
unidentified. A unit listed in `configure.py` belongs to the library it is listed under. For everything else,
`config.toml` divides `.text` into `[[regions]]`, and the automatically generated units are named after the region
they are in. Only the C library has regions: most of the image is sorted by mangled name, so a library is not one
block (`notes/SPLITS.md`).

## Compiler

RVCT 4.1 build 1049 (`armcc`), not told apart from builds 1440 and 1454; the flags are BigRed's. What is proven and
what is not: `notes/COMPILER.md`.

## Splitting

`split.py` cuts the original image into one object per unit. Units are the source files listed in
`splits.txt`, plus automatically generated `auto/` units that cover whatever no source file claims yet in
64 KiB steps, so that progress is measured against the whole game.

The objects are shaped like the compiler's output:

- every function is in its own `i.<name>` section
- calls and tail calls become `R_ARM_CALL` and `R_ARM_JUMP24` relocations against the called function
- literal pool entries and words in data sections that hold the address of a symbol become `R_ARM_ABS32`
  relocations
- switch tables become relocations against a local `__switch$$` symbol, as the compiler emits them
- `$a`, `$t` and `$d` mark ARM code, Thumb code and data
- a vtable (a symbol named `_ZTV...`) is in a section of its own, `.constdata__ZTV...`
- a function symbol that has no size in `symbols.txt` becomes a second name for the function at its address

Which words of a function are instructions is determined by following its control flow
([`tools/ctr/arm.py`](../tools/ctr/arm.py)).

A word is taken to be an address if it has the value of an address inside the image at which a symbol exists.
An integer constant that happens to look like one becomes a relocation by mistake. That shows up as a
mismatch in objdiff on a line that otherwise looks identical.

## Linking

The split objects are only used for comparing. They are not linked.

`link.py` starts from the original image. For each `Matching` unit it clears the ranges the unit claims in
`splits.txt` and fills them from the compiled object. A section of the object goes to the address
`symbols.txt` gives the symbols defined in it, and every reference is resolved through `symbols.txt`. Ranges
that no unit claims keep the bytes of the original.

A section that defines no symbol at all goes to the lowest address in the unit's ranges that the sections
placed by symbol leave free, in the order the object lists them. Bytes of a range that nothing fills are set
to `0xFF`, which is what armlink padded the gaps between sections with.

This means that:

- The build can not shift anything. Code that is a different size than the original does not fit.
- A unit has to be complete. Every byte in the ranges it claims has to come out of its object.
- Every symbol a `Matching` unit defines or uses has to be in `symbols.txt` under the name the compiler gives
  it.

## What the linker did to the code

armlink changed the code in four ways. All of them have to be reproduced to get an identical image, and they
affect what the original looks like in objdiff.

**Unused functions were removed** (`armlink --remove`, and `--vfe` for virtual functions). A compiled object
routinely contains functions the game does not have: deleting destructors, inline functions that were inlined
everywhere, virtual functions nothing calls. `link.py` leaves out every section whose symbols are not in
`symbols.txt` and lists it as removed in `build/eur/code.map`. A vtable entry that points to such a function
is 0 in the original, so `link.py` writes 0, and `prelink.py` does the same to the object objdiff sees. A
reference to a removed function from anywhere else is an error.

**`bl` to a Thumb function became `blx`.** Split objects contain `bl` again.

**Calls to trivial functions were inlined** (`armlink --inline`). A `bl` to a function that consists of
nothing but `bx lr` was replaced by `mov r0, r0`. A `bl` to a function that consists of one instruction and
`bx lr` was replaced by that instruction. (Observed in New Super Mario Bros. 2 and Dragon
Quest Monsters: Joker 3; not checked on a matched function of this game yet.)

Nothing records which function was called, so this is not undone when splitting. Instead `prelink.py` applies
the same replacement to the compiled object before objdiff sees it, and `link.py` applies it when linking.

A trivial function that armlink inlined into every caller was then removed as unused, so the image has no
body to read the replacement from. When it is defined in the caller's own object, the body is taken from
there. Otherwise it is listed in `inlined_functions` of `config.toml` with its instruction (none in this game yet).
The linker then replaces calls to it with that instruction, refuses a name that `symbols.txt` gives an
address, and checks that any object defining the function compiles it to exactly that body. An instruction
of `bx lr` (0xE12FFF1E) means an empty function: its calls become `mov r0, r0`.

**Tail calls were turned into fallthrough** (`armlink --tailreorder` and `--branchnop`). Where it could, the
linker placed a function that is tail called directly behind its caller and replaced the `b` between them
with `mov r0, r0`. Split objects contain the `b` again, and `link.py` replaces any unconditional branch to the
following instruction.

`mov r0, r0` (`0xE1A00000`) is therefore always the linker's doing. The `nop` (`0xE320F000`) that is all over
the game is not: the compiler emits it where it inlined an empty function itself.

## String literals

Where the compiler puts a string literal depends on how it is used, and each case is linked differently.

| The literal is                                 | The compiler puts it in                   | It is linked by                          |
| ---------------------------------------------- | ----------------------------------------- | ---------------------------------------- |
| used by code, shorter than 64 characters       | the literal pool of the function          | being part of the function               |
| used by code, 64 characters or longer          | a `.constdata` section without a symbol   | taking free space in the unit's ranges   |
| used by data, such as a table of names         | `.conststring` (`.constwstring` if wide)  | looking it up in the string pool         |

**Long literals** need the unit to claim the address range of the string in `.rodata`. There must be no
symbol at that address in `symbols.txt`: the compiled object has none either, and objdiff compares data
symbol by symbol.

**String pools.** `.conststring` and `.constwstring` are mergeable sections, and armlink merged them across
the whole program into one pool each. Their location is recorded in `config.toml` (evidence in
`notes/SPLITS.md`). A pool is not always packed: the strings of input sections with 4-byte alignment keep
their zero padding, and armlink's 0xFF fill separates input sections. `strpool.py` skips both.

In a pool every string exists once, and a string that is the tail of another one does not exist on its own:
`"wait"` is the last four characters of `"bg_wait"`. If several strings end in the one being looked for, armlink
picked the one that comes last when comparing them character by character from the end. `tools/ctr/strpool.py`
follows the same rule, which reproduced every pointer into the two pools of New Super Mario Bros. 2.

A pool does not belong to any unit and can not be claimed in `splits.txt`. `link.py` gives a reference to a
pooled string the address that string has in the original, and fails if the original has no such string.
`split.py` does the reverse: for data that points into a pool it emits a `.conststring` section with just those
strings, so that it looks like the compiler's output (one per claimed data range, each string once, in the
order the data refers to them). A pointer that the rule does not reproduce stays an ordinary pointer.

`prelink.py` rewrites the addends of the compiled object's pointers to its string literals to that same
layout, per claimed data range: the compiler's own order of the literals never reaches the image (the linker
looks them up by contents), but it is in the data words that objdiff compares.

armcc gives some data objects a `.data` section each (the delegate tables of `sqbaselib.cpp`, each with its
own `.conststring`). objdiff pairs sections by name, so such a unit claims one `.data` range per section.

## Bootstrapping symbols.txt

`symbols.txt` was generated by `tools/ctr/analyze.py` and is maintained by hand from there on:

```sh
python tools/ctr/analyze.py config/eur/config.toml
python tools/dti_classes.py --entries build/entries.txt
python tools/ctr/analyze.py config/eur/config.toml --regenerate --entries build/entries.txt
```

The analysis finds functions by walking `.text` from the entry point. The extent of each function follows from its
control flow, and the next function starts where the previous one ends. Its second run starts from entries that are
proven: the functions the class vtables point to (`tools/dti_classes.py`), the static initializers, and the calls,
whose form (`bl` or `blx`) gives the ARM/Thumb state of the target. It repeats while a call contradicts a guess.

`--regenerate` discards all `fn_` and `lbl_` symbols and analyzes again while keeping every symbol that was given a
name, with its size. Data inside ranges that a unit claims in `splits.txt` is never labelled. Corrections made by hand
to `fn_` symbols are lost: prefer a new entry to a correction when the evidence allows it. Do not run the analysis
again without `--regenerate` either: it cuts some C library functions again (40,094 functions instead of 40,034).

### Other versions

`usa`, `jpn`, `kor` and `twn` (paused, `SPEC.md`) were bootstrapped the same way, without
hand corrections:

```sh
python tools/ctr/analyze.py config/<v>/config.toml
python tools/dti_classes.py --version <v> --entries build/entries_<v>.txt
python tools/ctr/analyze.py config/<v>/config.toml --regenerate --entries build/entries_<v>.txt
python tools/port_functions.py <v>
```

`dti_classes.py` knows the `MtDTI` constructor of each version (found by eur's bytes).
`port_functions.py` puts eur's hand-corrected C library functions where their bytes are,
calls and pool addresses left out: the analysis cuts the same Thumb functions into pieces
in every version (327 placed in `usa`, 301 in `jpn` and `twn`, 298 in `kor`; the others
are under 8 bytes or found at more than one place). Each version then builds and passes
`relink_check.py`. `configure.py --version <v>` builds only the units of that version's
`splits.txt`: the other versions have none yet.

## Checking the split

`link.py` copies from the original image whatever no source claims, so `build/eur/code.bin: OK` says nothing about
the split. `python tools/ctr/relink_check.py` (after `ninja split`) does: it starts from an empty image, places every
split object at the addresses of `symbols.txt`, applies its relocations and compares. On 2026-12-17 the result is
identical, except for what no object holds: 76 bytes of alignment after Thumb functions and the string pool. On the
first analysis it found six functions with a wrong state or wrong bounds that the normal build did not show.

## Similar functions (coddog)

`python tools/ctr/coddog_elf.py` writes `build/eur/coddog/code.o` and its `decomp.yaml`: the
original `.text`, one symbol per function, and the mapping symbols (`$a`, `$t`, `$d`) of
the split objects, so that objdiff reads each function in its state and skips its pools.
`--root <project> --version <v>` does the same for another project with this layout (it
writes into that project's `build/`, which git ignores). Then, with coddog 0.6.3:

```sh
cd build/eur/coddog && coddog match fn_00D672EC -t 0.9
coddog compare2 build/eur/coddog/decomp.yaml eur <other>/decomp.yaml jpn -t 0.98 -m 12 --sort-by vram-addr
```

coddog 0.6.3 accepts no ARM platform name, so `decomp.yaml` says `psp` and the 327 Thumb
functions are left out (`--platform n3ds` for a later coddog). The platform only matters
to a hash that these commands do not use.

## Clones of finished functions

`python tools/ctr/clone_units.py` (after `ninja`) lists the functions still in assembly whose
bytes are those of a function at 100 %, apart from the symbols of their relocations,
when the symbols of both pair one to one: the template's source with other names gives
them. It reads the split objects, where a relocated field holds only its addend, so no
instruction has to be decoded; a string the split put in an object stands for its
content. `--constants` also takes literal pool words that differ (not instruction
immediates), `--out DIR` writes a draft unit and its split block for each clone of a
one-function unit, and `families` lists the unsplit functions that repeat each other
and nothing finished yet: what to write first.

A clone is a candidate: same bytes do not prove the same types. First run (2026-12-17):
the `getDTI` template `game/unit_005DDBC4.cpp` gives 1,017 clones, every function
`ldr r0, =<symbol>; bx lr` (`getDTI` and other functions returning a global's address);
`families` finds 1,249 families of 7,065 functions. The 1,017 drafts, one unit per
function as in the other projects, all matched on the first compile and are linked;
`configure.py` reads the game units from `splits.txt`. Second template: the largest
small family (`game/unit_00106518.cpp`, 0x38 bytes) gave its 406 clones, all at 100 %;
the next two (0x28 and 0x2C bytes) 171 and 359. One of them needed its two calls in the
original order: a call written as the argument of the other is compiled after it.

## Changes for this project

On top of the changes dqmj3-decomp made to BigRed's tools (listed in `notes/PROVENANCE.md`):

- `tools/ctr/analyze.py`: `--entries`, entries from `[init_array]`, and the repeated pass over contradicted calls
  (above); data labels end at the static initializer table.
- `tools/ctr/split.py`: two attributes of data symbols in `symbols.txt`. A word of data is taken for an address when
  it has the value of one; with 16 MB of image, integers of a table often do (zlib's `lenfix` looked like 12
  pointers). `no_pointers` keeps every word of the symbol as it is; `function_pointers` only relocates words that are
  the start of a function (`configuration_table`).
- `tools/ctr/linker.py`: the entry of a Thumb function in the static initializer table keeps its +1.
- `tools/ctr/relink_check.py`, `tools/dti_classes.py`, `tools/ctr/coddog_elf.py`: new.

Attribute from dqmj3-decomp: `keep_pool` on a function keeps a trailing LDR-only literal pool in its size
(`build_tree` of zlib).

## Known gaps

- **Function boundaries are a starting point.** 114 functions of the last analysis have control flow the analysis could not follow, and
  the boundaries inside the C library are unreliable (`notes/SPLITS.md`). Fix `symbols.txt` when you run into one.
- **The wide string pool** (`.constwstring`) is not located: it probably starts at 0x00EBC37C.
- **Sections without a symbol are placed in order.** A unit whose object has several such sections of the same kind
  relies on the free space in its ranges being in the same order.
- **Data symbols are coarse.** A data symbol starts where something points to and ends at the next one.
- **No exception tables.** `.ARM.exidx` and `.ARM.extab` sections of compiled objects are ignored.
- **One version.** Only the European v1.1 update is set up.
