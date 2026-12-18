#!/usr/bin/env python3

###
# Generates build files for the project.
# This file also includes the project configuration,
# such as compiler flags and the object matching status.
#
# Usage:
#   python3 configure.py
#   ninja
#
# Append --help to see available options.
###

import argparse
import re
import sys
from pathlib import Path

from tools.project import (
    Matching,
    NonMatching,
    Object,
    ProgressCategory,
    ProjectConfig,
    calculate_progress,
    generate_build,
    is_windows,
)

# Game versions
DEFAULT_VERSION = 0
VERSIONS = [
    "eur",  # 0: CTR-U-BFGP, update v1.1 (remaster version 1): the decompiled one
    # Paused (SPEC.md): built from their split only, no source placed yet
    "usa",  # 1: CTR-P-BFGE, Monster Hunter 4 Ultimate, cartridge v1.0
    "jpn",  # 2: CTR-P-BFGJ, Monster Hunter 4G, cartridge Rev 1
    "kor",  # 3: CTR-P-BFGK, Monster Hunter 4G, cartridge
    "twn",  # 4: CTR-P-BFGZ, Monster Hunter 4G, cartridge
]

parser = argparse.ArgumentParser()
parser.add_argument(
    "mode",
    choices=["configure", "progress"],
    default="configure",
    help="script mode (default: configure)",
    nargs="?",
)
parser.add_argument(
    "-v",
    "--version",
    choices=VERSIONS,
    type=str.lower,
    default=VERSIONS[DEFAULT_VERSION],
    help="version to build",
)
parser.add_argument(
    "--build-dir",
    metavar="DIR",
    type=Path,
    default=Path("build"),
    help="base build directory (default: build)",
)
parser.add_argument(
    "--compilers",
    metavar="DIR",
    type=Path,
    help="path to compilers, containing <version>/bin/armcc.exe (optional)",
)
if not is_windows():
    parser.add_argument(
        "--wrapper",
        metavar="BINARY",
        type=Path,
        help="path to wibo or wine (optional)",
    )
parser.add_argument(
    "--objdiff",
    metavar="BINARY",
    type=Path,
    help="path to objdiff-cli (optional)",
)
parser.add_argument(
    "--non-matching",
    dest="non_matching",
    action="store_true",
    help="also link units that do not match yet (the result is not verified)",
)
parser.add_argument(
    "--no-progress",
    dest="progress",
    action="store_false",
    help="disable progress calculation",
)
args = parser.parse_args()

config = ProjectConfig()
config.version = str(args.version)

# Apply arguments
config.build_dir = args.build_dir
config.compilers_path = args.compilers
config.objdiff_path = args.objdiff
config.non_matching = args.non_matching
config.progress = args.progress
if not is_windows():
    config.wrapper = args.wrapper
config.configure_args = sys.argv[1:]
if "progress" in config.configure_args:
    config.configure_args.remove("progress")

# Tool versions
# Used when the tool is neither passed on the command line nor found on PATH.
config.wibo_tag = "1.2.0"
config.objdiff_tag = "v3.8.2"

# RVCT 4.1. Builds 1049, 1440 and 1454 find the same functions of the image's zlib
# 1.2.5 (24; build 921: 22; every 4.0 build: 0) and are not told apart: 1049 taken.
# Provisional for the game code. See notes/COMPILER.md.
config.armcc_version = "4.1/b1049"
config.scratch_compilers = {
    "4.1/b1049": "armcc_41_1049",
}

# Base flags, common to most source files (from BigRed). Provisional for the game code.
cflags_base = [
    "--cpp",
    "--arm",
    "--cpu=MPCore",
    "--fpmode=fast",
    "--apcs=/interwork",
    "--split_sections",
    "-O3",
    "-Otime",
    "--no_rtti",
    "--no_rtti_data",
    "--signed_chars",
    "-Iinclude",
    "-Isrc",
]
# Code that is equivalent to the original but does not compile to the same
# instructions yet is wrapped in #ifdef NON_MATCHING
if args.non_matching:
    cflags_base.append("-DNON_MATCHING")
config.cflags = cflags_base

# Units of the version built, from its splits.txt: the game units are all of its game/
# files (one per function or group of functions), the library objects below only those
# the version places.
SPLIT_UNITS = re.findall(
    r"^(\S+):$", Path(f"config/{config.version}/splits.txt").read_text(encoding="utf-8"), re.M
)
# A game unit without its source yet (cut for try_unit.py) stays in assembly.
GAME_UNITS = [name for name in SPLIT_UNITS
              if name.startswith("game/") and Path("src", name).exists()]
# Game units not at 100 % yet (the gap is noted in TASKS.md)
GAME_NON_MATCHING: set[str] = {
    "game/unit_00251EBC.cpp",
    "game/unit_002B6638.cpp",
    "game/unit_00339E50.cpp",
    "game/unit_00356ED4.cpp",
    "game/unit_005A3740.cpp",
    "game/unit_005DD318.cpp",
    "game/unit_005DDBD4.cpp",
    "game/unit_005E023C.cpp",
    "game/unit_005E2288.cpp",
    "game/unit_005E25CC.cpp",
    "game/unit_005E28BC.cpp",
    "game/unit_005E30AC.cpp",
    "game/unit_005E33F4.cpp",
    "game/unit_005E35CC.cpp",
    "game/unit_005E3730.cpp",
    "game/unit_005E3834.cpp",
    "game/unit_005E46C8.cpp",
    "game/unit_005E47B4.cpp",
    "game/unit_005E5414.cpp",
    "game/unit_005E588C.cpp",
    "game/unit_005E59F4.cpp",
    "game/unit_005E64C0.cpp",
    "game/unit_005E6BC0.cpp",
    "game/unit_005E7108.cpp",
    "game/unit_005E7204.cpp",
    "game/unit_005E7308.cpp",
    "game/unit_005E7B40.cpp",
    "game/unit_005E8CC4.cpp",
    "game/unit_005E9678.cpp", "game/unit_005E76A0.cpp",
    "game/unit_005E9B9C.cpp",
    "game/unit_005E9D24.cpp",
    "game/unit_005EBB24.cpp",
    "game/unit_005EDED4.cpp",
    "game/unit_00B46708.cpp",
}

config.libs = [
    {
        "lib": "game",
        "cflags": cflags_base,
        "progress_category": "game",
        # Every game/ file of splits.txt, Matching unless listed in GAME_NON_MATCHING
        "objects": [
            Object(NonMatching if name in GAME_NON_MATCHING else Matching, name)
            for name in GAME_UNITS
        ],
    },
    {
        # zlib 1.2.5 (zlib license, libs/zlib/README): 24 functions found byte for byte with
        # builds 1049, 1440 and 1454 and --cpu=MPCore (notes/COMPILER.md). libs/zlib/stub has
        # the headers armcc lacks. The image holds zlib 1.2.1 too (below).
        "lib": "zlib",
        "src_dir": "libs",
        "armcc_version": "4.1/b1049",
        "cflags": [
            "--c90",
            "--arm",
            "--cpu=MPCore",
            "--apcs=/interwork",
            "--split_sections",
            "-O3",
            "-Otime",
            "--no_dep_name",
            "-Ilibs/zlib/stub",
        ],
        "progress_category": "lib",
        "objects": [
            Object(Matching, f"zlib/{name}.c")
            for name in (
                "adler32", "crc32", "deflate", "inffast", "inflate", "inftrees", "trees", "zutil",
            )
        ],
    },
    {
        # zlib 1.2.1 (zlib license, libs/zlib-1.2.1/README), the second copy: same build and
        # --cpu as 1.2.5 (notes/COMPILER.md). Both copies define the same names, so this one
        # is compiled under the analysis names of symbols.txt (libs/zlib-1.2.1/stub/names.h).
        "lib": "zlib-1.2.1",
        "src_dir": "libs",
        "armcc_version": "4.1/b1049",
        "cflags": [
            "--c90",
            "--arm",
            "--cpu=MPCore",
            "--apcs=/interwork",
            "--split_sections",
            "-O3",
            "-Otime",
            "--no_dep_name",
            "-Ilibs/zlib/stub",
            "--preinclude=libs/zlib-1.2.1/stub/names.h",
        ],
        "progress_category": "lib",
        "objects": [
            Object(Matching, f"zlib-1.2.1/{name}.c")
            for name in ("adler32", "crc32", "deflate", "inflate", "inftrees", "trees", "zutil")
        ],
    },
]

for lib in config.libs:
    lib["objects"] = [obj for obj in lib["objects"] if obj.name in SPLIT_UNITS]

# Categories for progress tracking. Code without a source file is attributed to
# one of these by the regions in config/<version>/config.toml.
config.progress_categories = [
    ProgressCategory("game", "Game"),
    ProgressCategory("sdk", "Runtime and SDK"),
    ProgressCategory("nw", "NintendoWare"),
    ProgressCategory("net", "Network libraries"),
    ProgressCategory("lib", "Other libraries"),
    ProgressCategory("unknown", "Unidentified"),
]

config.progress_image_title = None  # badges are drawn by tools/common/progress_badges.py

if args.mode == "configure":
    # Write build.ninja and objdiff.json
    generate_build(config)
elif args.mode == "progress":
    # Print progress information
    calculate_progress(config)
else:
    sys.exit("Unknown mode: " + args.mode)
