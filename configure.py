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

# fmt: off

import argparse
import sys
from os import walk
from os.path import join as joinpath
from pathlib import Path
from typing import List

from tools.project import (
    Object,
    ProgressCategory,
    ProjectConfig,
    calculate_progress,
    generate_build,
    is_windows,
)

# Game versions
DEFAULT_VERSION = 1
VERSIONS = [
    "RSPE01_00",
    "RSPE01_01",  # USA Rev 1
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
    type=str.upper,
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
    "--binutils",
    metavar="BINARY",
    type=Path,
    help="path to binutils (optional)",
)
parser.add_argument(
    "--compilers",
    metavar="DIR",
    type=Path,
    help="path to compilers (optional)",
)
parser.add_argument(
    "--map",
    action="store_true",
    help="generate map file(s)",
)
parser.add_argument(
    "--debug",
    action="store_true",
    help="build with debug info (non-matching)",
)
if not is_windows():
    parser.add_argument(
        "--wrapper",
        metavar="BINARY",
        type=Path,
        help="path to wibo or wine (optional)",
    )
parser.add_argument(
    "--dtk",
    metavar="BINARY | DIR",
    type=Path,
    help="path to decomp-toolkit binary or source (optional)",
)
parser.add_argument(
    "--objdiff",
    metavar="BINARY | DIR",
    type=Path,
    help="path to objdiff-cli binary or source (optional)",
)
parser.add_argument(
    "--sjiswrap",
    metavar="EXE",
    type=Path,
    help="path to sjiswrap.exe (optional)",
)
parser.add_argument(
    "--ninja",
    metavar="BINARY",
    type=Path,
    help="path to ninja binary (optional)",
)
parser.add_argument(
    "--verbose",
    action="store_true",
    help="print verbose output",
)
parser.add_argument(
    "--non-matching",
    dest="non_matching",
    action="store_true",
    help="builds equivalent (but non-matching) or modded objects",
)
parser.add_argument(
    "--warn",
    dest="warn",
    type=str,
    choices=["all", "off", "error"],
    help="how to handle warnings",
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
version_num = VERSIONS.index(config.version)

# Extra flags for clangd parser
config.extra_clang_flags = [
    "-Iinclude/MSL/internal",  # Allow clangd to see internal MSL headers
    "-Wno-invalid-offsetof",  # Silence non-POD offsetof
    "-fshort-wchar",          # Force wide characters as 16-bit
]


def find_directories(root_path: str, recursive: bool) -> list[str]:
    found = [root_path]

    for dirpath, dirnames, _ in walk(root_path):
        found += [joinpath(dirpath, x) for x in dirnames]

        if not recursive:
            break

    return found


# Add BTE directories
config.extra_clang_flags.extend([
    f"-isystem{x}" for x in
    find_directories("include/revolution/BTE", recursive=True)
])


# Apply arguments
config.build_dir = args.build_dir
config.dtk_path = args.dtk
config.objdiff_path = args.objdiff
config.binutils_path = args.binutils
config.compilers_path = args.compilers
config.generate_map = args.map
config.non_matching = args.non_matching
config.ninja_path = args.ninja
config.sjiswrap_path = args.sjiswrap
config.progress = args.progress
if not is_windows():
    config.wrapper = args.wrapper
# Don't build asm unless we're --non-matching
if not config.non_matching:
    config.asm_dir = None

# Tool versions
config.binutils_tag = "2.42-1"
config.compilers_tag = "20250812"
config.dtk_tag = "v1.7.1"
config.objdiff_tag = "v3.4.1"
config.sjiswrap_tag = "v1.2.2"
config.wibo_tag = "1.0.0-beta.5"

# Project
config.config_path = Path("config") / config.version / "config.yml"
config.check_sha_path = Path("config") / config.version / "build.sha1"
config.asflags = [
    "-mgekko",
    "--strip-local-absolute",
    "-I include",
    f"-I build/{config.version}/include",
    f"--defsym BUILD_VERSION={version_num}",
]
config.ldflags = [
    "-fp hardware",
    "-nodefaults",
]
if args.debug:
    config.ldflags.append("-g")  # Or -gdwarf-2 for Wii linkers
if args.map:
    config.ldflags.append("-mapunused")
    # config.ldflags.append("-listclosure") # For Wii linkers

# Use for any additional files that should cause a re-configure when modified
config.reconfig_deps = []

# Optional numeric ID for decomp.me preset
# Can be overridden in libraries or objects
config.scratch_preset_id = None

# Base flags, common to most GC/Wii games.
# Generally leave untouched, with overrides added below.
cflags_base = [
    "-nodefaults",
    "-proc gekko",
    "-align powerpc",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions off",
    "-O4,p",
    "-inline auto",
    '-pragma "cats off"',
    '-pragma "warn_notinlined off"',
    "-maxerrors 1",
    "-nosyspath",
    "-RTTI off",
    "-fp_contract on",
    "-str reuse",
    "-i include",
    "-i include/MSL",
    "-i include/MSL/internal",
    f"-i build/{config.version}/include",
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",
    "-ir include/revolution/BTE",  # thanks broadcom...
    "-DREVOLUTION",  # BTE changes
]

# Debug flags
if args.debug:
    cflags_base.extend(["-sym dwarf-2", "-DDEBUG=1"])
else:
    cflags_base.append("-DNDEBUG=1")

# Warning flags
if args.warn == "all":
    cflags_base.append("-W all")
elif args.warn == "off":
    cflags_base.append("-W off")
elif args.warn == "error":
    cflags_base.append("-W error")

cflags_pedantic = [
    "-w unused",
    "-w missingreturn",
    "-w hidevirtual",
    "-w filecaps",
    "-w sysfilecaps",
    "-w tokenpasting",
    "-w impl_float2int",
    '-pragma "warn_no_explicit_virtual on"',
    "-w err",
]

# Metrowerks library flags
cflags_runtime = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-fp_contract off",
    "-D_IEEE_LIBM",
]

# MetroTRK flags
cflags_trk = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-inline deferred",
    "-sdata 0",
]

# NW4R utility library flags
cflags_libnw4r_ut = [
    *cflags_base,
    *cflags_pedantic,
    "-enc SJIS",
    "-fp_contract off",
    "-ipa file",
    "-i include/nw4r",
]

# NW4R effect library flags
cflags_libnw4r_ef = [
    *cflags_base,
    *cflags_pedantic,
    "-enc SJIS",
    "-fp_contract off",
    "-ipa file",
    "-i include/nw4r",
]

# NW4R math library flags
cflags_libnw4r_math = [
    *cflags_base,
    *cflags_pedantic,
    "-enc SJIS",
    "-fp_contract off",
    "-ipa file",
    "-i include/nw4r",
]

# NW4R sound library flags
cflags_libnw4r_snd = [
    *cflags_base,
    *cflags_pedantic,
    "-enc SJIS",
    "-fp_contract off",
    "-ipa file",
    "-i include/nw4r",
]

# NW4R 3D graphics library flags
cflags_libnw4r_g3d = [
    *cflags_base,
    *cflags_pedantic,
    "-enc SJIS",
    "-fp_contract off",
    "-ipa file",
    "-i include/nw4r",
]

# NW4R layout library flags
cflags_libnw4r_lyt = [
    *cflags_base,
    *cflags_pedantic,
    "-enc SJIS",
    "-fp_contract off",
    "-ipa file",
    "-i include/nw4r",
]

# NW4R debug library flags
# TODO(texline) verify this
cflags_libnw4r_db = [
    *cflags_base,
    *cflags_pedantic,
    "-enc SJIS",
    "-fp_contract off",
    "-ipa file",
    "-i include/nw4r",
]

# NW4R RFL extension flags
cflags_libnw4r_g3d_scnrfl = [
    *cflags_base,
    *cflags_pedantic,
    "-enc SJIS",
    "-fp_contract on",
    "-use_lmw_stmw on",
    "-inline deferred",
    "-i include/nw4r",
]

# EGG flags
cflags_egg = [
    *cflags_base,
    # *cflags_pedantic,
    "-enc SJIS",
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-i include/nw4r",
    "-ir include/egg",  # TODO(kiwi) remove after refactor
]

# RVL SDK flags
cflags_rvl = [
    *cflags_base,
    "-enc SJIS",
    "-fp_contract off",
    "-ipa file",
]

# RVLFaceLib flags
cflags_rfl = [
    *cflags_base,
    "-enc SJIS",
    "-fp_contract off",
    "-Cpp_exceptions on",
    "-ipa file",
]

# homeButtonMiniLib flags
cflags_hbm = [
    *cflags_base,
    *cflags_pedantic,
    "-sdata 0",
    "-sdata2 0",
    "-enc SJIS",
    "-lang c++",
    "-fp_contract off",
    "-ipa file",
    "-i include/nw4r",
    "-i include/homeButtonMiniLib",
]

# RP flags
cflags_rp = [
    *cflags_base,
    *cflags_pedantic,
    "-DPACK_SPORTS",
    "-enc SJIS",
    "-inline deferred",
    "-fp_contract on",
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-i include/nw4r",
    "-ir include/egg",  # TODO(kiwi) remove after refactor
    "-i include/Pack",
]

# RP flags (include precompiled header)
cflags_rp_pch = [
    *cflags_rp,
    "-prefix SportsPack.mch",
]

config.linker_version = {
    "RSPE01_00": "GC/3.0a5",
    "RSPE01_01": "GC/3.0a5.2",
}[config.version]


Matching = True                   # Object matches and should be linked
NonMatching = False               # Object does not match and should not be linked
Equivalent = config.non_matching  # Object should be linked when configured with --non-matching


# Object is only matching for specific versions
def MatchingFor(*versions):
    return config.version in versions


config.warn_missing_config = True
config.warn_missing_source = False
config.precompiled_headers = [
    {
        "source": "SportsPack.pch",
        "mw_version": config.linker_version,
        "cflags": ["-lang=c++", *cflags_rp],
    },
]
config.libs = [
    {
        "lib": "libnw4r_ut",
        "mw_version": config.linker_version,
        "cflags": cflags_libnw4r_ut,
        "progress_category": "nw4r",  # str | List[str]
        "objects": [
            Object(Matching, "nw4r/ut/ut_list.cpp"),
            Object(Matching, "nw4r/ut/ut_LinkList.cpp"),
            Object(Matching, "nw4r/ut/ut_binaryFileFormat.cpp"),
            Object(Matching, "nw4r/ut/ut_CharStrmReader.cpp"),
            Object(not MatchingFor("RSPE01_00"), "nw4r/ut/ut_TagProcessorBase.cpp"),
            Object(Matching, "nw4r/ut/ut_IOStream.cpp"),
            Object(Matching, "nw4r/ut/ut_FileStream.cpp"),
            Object(Matching, "nw4r/ut/ut_DvdFileStream.cpp"),
            Object(Matching, "nw4r/ut/ut_DvdLockedFileStream.cpp"),
            Object(Matching, "nw4r/ut/ut_NandFileStream.cpp"),
            Object(Matching, "nw4r/ut/ut_LockedCache.cpp"),
            Object(Matching, "nw4r/ut/ut_Font.cpp"),
            Object(Matching, "nw4r/ut/ut_RomFont.cpp"),
            Object(Matching, "nw4r/ut/ut_ResFontBase.cpp"),
            Object(Matching, "nw4r/ut/ut_ResFont.cpp"),
            Object(not MatchingFor("RSPE01_00"), "nw4r/ut/ut_CharWriter.cpp"),
            Object(not MatchingFor("RSPE01_00"), "nw4r/ut/ut_TextWriterBase.cpp"),
        ]
    },
    {
        "lib": "libnw4r_ef",
        "mw_version": config.linker_version,
        "cflags": cflags_libnw4r_ef,
        "progress_category": "nw4r",  # str | List[str]
        "objects": [
            Object(not MatchingFor("RSPE01_00"), "nw4r/ef/ef_draworder.cpp"),
            Object(not MatchingFor("RSPE01_00"), "nw4r/ef/ef_effect.cpp"),
            Object(not MatchingFor("RSPE01_00"), "nw4r/ef/ef_effectsystem.cpp"),
            Object(not MatchingFor("RSPE01_00"), "nw4r/ef/ef_emitter.cpp"),
            Object(NonMatching, "nw4r/ef/ef_animcurve.cpp"),
            Object(not MatchingFor("RSPE01_00"), "nw4r/ef/ef_particle.cpp"),
            Object(not MatchingFor("RSPE01_00"), "nw4r/ef/ef_particlemanager.cpp"),
            Object(not MatchingFor("RSPE01_00"), "nw4r/ef/ef_resource.cpp"),
            Object(Matching, "nw4r/ef/ef_util.cpp"),
            Object(Matching, "nw4r/ef/ef_handle.cpp"),
            Object(not MatchingFor("RSPE01_00"), "nw4r/ef/ef_emitterform.cpp"),
            Object(not MatchingFor("RSPE01_00"), "nw4r/ef/ef_creationqueue.cpp"),
            Object(not MatchingFor("RSPE01_00"), "nw4r/ef/emform/ef_emform.cpp"),
            Object(Matching, "nw4r/ef/emform/ef_point.cpp"),
            Object(Matching, "nw4r/ef/emform/ef_line.cpp"),
            Object(Matching, "nw4r/ef/emform/ef_disc.cpp"),
            Object(Matching, "nw4r/ef/emform/ef_sphere.cpp"),
            Object(Matching, "nw4r/ef/emform/ef_cylinder.cpp"),
            Object(Matching, "nw4r/ef/emform/ef_torus.cpp"),
            Object(Matching, "nw4r/ef/emform/ef_cube.cpp"),
            Object(Matching, "nw4r/ef/drawstrategy/ef_drawstrategybuilder.cpp"),
            Object(not MatchingFor("RSPE01_00"), "nw4r/ef/drawstrategy/ef_drawstrategyimpl.cpp"),
            Object(Matching, "nw4r/ef/drawstrategy/ef_drawbillboardstrategy.cpp"),
            Object(Matching, "nw4r/ef/drawstrategy/ef_drawdirectionalstrategy.cpp"),
            Object(NonMatching, "nw4r/ef/drawstrategy/ef_drawfreestrategy.cpp"),
            Object(Matching, "nw4r/ef/drawstrategy/ef_drawlinestrategy.cpp"),
            Object(Matching, "nw4r/ef/drawstrategy/ef_drawpointstrategy.cpp"),
            Object(Matching, "nw4r/ef/drawstrategy/ef_drawstripestrategy.cpp"),
            Object(Matching, "nw4r/ef/drawstrategy/ef_drawsmoothstripestrategy.cpp"),
            Object(Matching, "nw4r/ef/ef_res_emitter_ac.cpp"),
            Object(Matching, "nw4r/ef/ef_res_animcurve_ac.cpp"),
        ]
    },
    {
        "lib": "libnw4r_math",
        "mw_version": config.linker_version,
        "cflags": cflags_libnw4r_math,
        "progress_category": "nw4r",  # str | List[str]
        "objects": [
            Object(Matching, "nw4r/math/math_arithmetic.cpp"),
            Object(Matching, "nw4r/math/math_triangular.cpp"),
            Object(Matching, "nw4r/math/math_types.cpp"),
            Object(Matching, "nw4r/math/math_geometry.cpp"),
        ]
    },

    {
        "lib": "libnw4r_snd",
        "mw_version": config.linker_version,
        "cflags": cflags_libnw4r_snd,
        "progress_category": "nw4r",  # str | List[str]
        "objects": [
            Object(Matching, "nw4r/snd/snd_AnimSound.cpp"),
            Object(Matching, "nw4r/snd/snd_AxManager.cpp"),
            Object(Matching, "nw4r/snd/snd_AxVoice.cpp"),
            Object(Matching, "nw4r/snd/snd_AxVoiceManager.cpp"),
            Object(Matching, "nw4r/snd/snd_AxfxImpl.cpp"),
            Object(Matching, "nw4r/snd/snd_Bank.cpp"),
            Object(Matching, "nw4r/snd/snd_BankFile.cpp"),
            Object(Matching, "nw4r/snd/snd_BasicPlayer.cpp"),
            Object(Matching, "nw4r/snd/snd_BasicSound.cpp"),
            Object(Matching, "nw4r/snd/snd_Channel.cpp"),
            Object(Matching, "nw4r/snd/snd_DisposeCallbackManager.cpp"),
            Object(Matching, "nw4r/snd/snd_DvdSoundArchive.cpp"),
            Object(Matching, "nw4r/snd/snd_EnvGenerator.cpp"),
            Object(Matching, "nw4r/snd/snd_ExternalSoundPlayer.cpp"),
            Object(Matching, "nw4r/snd/snd_FrameHeap.cpp"),
            Object(not MatchingFor("RSPE01_00"), "nw4r/snd/snd_FxChorus.cpp"),
            Object(Matching, "nw4r/snd/snd_FxDelay.cpp"),
            Object(Matching, "nw4r/snd/snd_FxReverbHi.cpp"),
            Object(Matching, "nw4r/snd/snd_FxReverbHiDpl2.cpp"),
            Object(Matching, "nw4r/snd/snd_InstancePool.cpp"),
            Object(Matching, "nw4r/snd/snd_Lfo.cpp"),
            Object(Matching, "nw4r/snd/snd_MemorySoundArchive.cpp"),
            Object(Matching, "nw4r/snd/snd_MidiSeqPlayer.cpp"),
            Object(Matching, "nw4r/snd/snd_MmlParser.cpp"),
            Object(Matching, "nw4r/snd/snd_MmlSeqTrack.cpp"),
            Object(Matching, "nw4r/snd/snd_MmlSeqTrackAllocator.cpp"),
            Object(Matching, "nw4r/snd/snd_NandSoundArchive.cpp"),
            Object(Matching, "nw4r/snd/snd_RemoteSpeaker.cpp"),
            Object(Matching, "nw4r/snd/snd_RemoteSpeakerManager.cpp"),
            Object(Matching, "nw4r/snd/snd_SeqFile.cpp"),
            Object(Matching, "nw4r/snd/snd_SeqPlayer.cpp"),
            Object(Matching, "nw4r/snd/snd_SeqSound.cpp"),
            Object(not MatchingFor("RSPE01_00"), "nw4r/snd/snd_SeqSoundHandle.cpp"),
            Object(Matching, "nw4r/snd/snd_SeqTrack.cpp"),
            Object(Matching, "nw4r/snd/snd_Sound3DActor.cpp"),
            Object(Matching, "nw4r/snd/snd_Sound3DListener.cpp"),
            Object(Matching, "nw4r/snd/snd_Sound3DManager.cpp"),
            Object(Matching, "nw4r/snd/snd_SoundActor.cpp"),
            Object(Matching, "nw4r/snd/snd_SoundArchive.cpp"),
            Object(Matching, "nw4r/snd/snd_SoundArchiveFile.cpp"),
            Object(Matching, "nw4r/snd/snd_SoundArchiveLoader.cpp"),
            Object(Matching, "nw4r/snd/snd_SoundArchivePlayer.cpp"),
            Object(Matching, "nw4r/snd/snd_SoundHandle.cpp"),
            Object(not MatchingFor("RSPE01_00"), "nw4r/snd/snd_SoundHeap.cpp"),
            Object(Matching, "nw4r/snd/snd_SoundPlayer.cpp"),
            Object(Matching, "nw4r/snd/snd_SoundStartable.cpp"),
            Object(Matching, "nw4r/snd/snd_SoundSystem.cpp"),
            Object(Matching, "nw4r/snd/snd_SoundThread.cpp"),
            Object(Matching, "nw4r/snd/snd_StrmChannel.cpp"),
            Object(Matching, "nw4r/snd/snd_StrmFile.cpp"),
            Object(Matching, "nw4r/snd/snd_StrmPlayer.cpp"),
            Object(Matching, "nw4r/snd/snd_StrmSound.cpp"),
            Object(Matching, "nw4r/snd/snd_StrmSoundHandle.cpp"),
            Object(Matching, "nw4r/snd/snd_Task.cpp"),
            Object(Matching, "nw4r/snd/snd_TaskManager.cpp"),
            Object(Matching, "nw4r/snd/snd_TaskThread.cpp"),
            Object(Matching, "nw4r/snd/snd_Voice.cpp"),
            Object(Matching, "nw4r/snd/snd_VoiceManager.cpp"),
            Object(Matching, "nw4r/snd/snd_Util.cpp"),
            Object(Matching, "nw4r/snd/snd_WaveFile.cpp"),
            Object(Matching, "nw4r/snd/snd_WaveSound.cpp"),
            Object(Matching, "nw4r/snd/snd_WaveSoundHandle.cpp"),
            Object(Matching, "nw4r/snd/snd_WsdFile.cpp"),
            Object(Matching, "nw4r/snd/snd_WsdPlayer.cpp"),
            Object(Matching, "nw4r/snd/snd_adpcm.cpp"),
        ]
    },
    {
        "lib": "libnw4r_g3d",
        "mw_version": config.linker_version,
        "cflags": cflags_libnw4r_g3d,
        "progress_category": "nw4r",  # str | List[str]
        "objects": [
            Object(Matching, "nw4r/g3d/res/g3d_rescommon.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resdict.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resfile.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resmdl.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resshp.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_restev.cpp", mw_version = "GC/3.0a5.2"),
            Object(Matching, "nw4r/g3d/res/g3d_resmat.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resvtx.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_restex.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resnode.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resanm.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resanmvis.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resanmclr.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resanmtexpat.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resanmtexsrt.cpp"),
            Object(not MatchingFor("RSPE01_00"), "nw4r/g3d/res/g3d_resanmchr.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_reslightset.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resanmamblight.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resanmlight.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resanmfog.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resanmcamera.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resanmscn.cpp"),
            Object(Matching, "nw4r/g3d/res/g3d_resanmshp.cpp"),
            Object(Matching, "nw4r/g3d/g3d_anmvis.cpp"),
            Object(Matching, "nw4r/g3d/g3d_anmclr.cpp"),
            Object(Matching, "nw4r/g3d/g3d_anmtexpat.cpp"),
            Object(Matching, "nw4r/g3d/g3d_anmtexsrt.cpp"),
            Object(Matching, "nw4r/g3d/g3d_anmchr.cpp"),
            Object(Matching, "nw4r/g3d/g3d_anmshp.cpp"),
            Object(Matching, "nw4r/g3d/g3d_anmscn.cpp"),
            Object(Matching, "nw4r/g3d/g3d_obj.cpp"),
            Object(Matching, "nw4r/g3d/g3d_anmobj.cpp"),
            Object(Matching, "nw4r/g3d/platform/g3d_gpu.cpp"),
            Object(Matching, "nw4r/g3d/platform/g3d_tmem.cpp"),
            Object(Matching, "nw4r/g3d/platform/g3d_cpu.cpp"),
            Object(not MatchingFor("RSPE01_00"), "nw4r/g3d/g3d_state.cpp"),
            Object(Matching, "nw4r/g3d/g3d_draw1mat1shp.cpp"),
            Object(Matching, "nw4r/g3d/g3d_calcview.cpp"),
            Object(Matching, "nw4r/g3d/g3d_dcc.cpp"),
            Object(Matching, "nw4r/g3d/g3d_workmem.cpp"),
            Object(Matching, "nw4r/g3d/g3d_calcworld.cpp"),
            Object(Matching, "nw4r/g3d/g3d_draw.cpp"),
            Object(Matching, "nw4r/g3d/g3d_camera.cpp"),
            Object(Matching, "nw4r/g3d/g3d_basic.cpp"),
            Object(Matching, "nw4r/g3d/g3d_maya.cpp"),
            Object(Matching, "nw4r/g3d/g3d_xsi.cpp"),
            Object(Matching, "nw4r/g3d/g3d_3dsmax.cpp"),
            Object(not MatchingFor("RSPE01_00"), "nw4r/g3d/g3d_scnobj.cpp"),
            Object(not MatchingFor("RSPE01_00"), "nw4r/g3d/g3d_scnroot.cpp"),
            Object(Matching, "nw4r/g3d/g3d_scnmdlsmpl.cpp"),
            Object(Matching, "nw4r/g3d/g3d_scnmdl.cpp"),
            Object(Matching, "nw4r/g3d/g3d_calcmaterial.cpp"),
            Object(Matching, "nw4r/g3d/g3d_init.cpp"),
            Object(Matching, "nw4r/g3d/g3d_scnmdl1mat1shp.cpp"),
            Object(Matching, "nw4r/g3d/g3d_scnproc.cpp"),
            Object(Matching, "nw4r/g3d/g3d_fog.cpp"),
            Object(Matching, "nw4r/g3d/g3d_light.cpp"),
            Object(Matching, "nw4r/g3d/g3d_calcvtx.cpp"),
        ]
    },
    {
        "lib": "libnw4r_lyt",
        "mw_version": config.linker_version,
        "cflags": cflags_libnw4r_lyt,
        "progress_category": "nw4r",  # str | List[str]
        "objects": [
            Object(Matching, "nw4r/lyt/lyt_init.cpp"),
            Object(Matching, "nw4r/lyt/lyt_pane.cpp"),
            Object(Matching, "nw4r/lyt/lyt_group.cpp"),
            Object(Matching, "nw4r/lyt/lyt_layout.cpp"),
            Object(Matching, "nw4r/lyt/lyt_picture.cpp"),
            Object(Matching, "nw4r/lyt/lyt_textBox.cpp"),
            Object(Matching, "nw4r/lyt/lyt_window.cpp"),
            Object(Matching, "nw4r/lyt/lyt_bounding.cpp"),
            Object(NonMatching, "nw4r/lyt/lyt_material.cpp"),
            Object(Matching, "nw4r/lyt/lyt_texMap.cpp"),
            Object(Matching, "nw4r/lyt/lyt_drawInfo.cpp"),
            Object(not MatchingFor("RSPE01_00"), "nw4r/lyt/lyt_animation.cpp"),
            Object(Matching, "nw4r/lyt/lyt_resourceAccessor.cpp"),
            Object(Matching, "nw4r/lyt/lyt_arcResourceAccessor.cpp"),
            Object(Matching, "nw4r/lyt/lyt_common.cpp"),
        ]
    },
    {
        "lib": "libnw4r_db",
        "mw_version": config.linker_version,
        "cflags": cflags_libnw4r_db,
        "progress_category": "nw4r",
        "objects": [
            Object(NonMatching, "nw4r/db/db_exception.cpp"),
        ]
    },
    {
        "lib": "libnw4r_g3d_scnrfl",
        "mw_version": config.linker_version,
        "cflags": cflags_libnw4r_g3d_scnrfl,
        "progress_category": "nw4r",  # str | List[str]
        "objects": [
            Object(Matching, "nw4r/g3d/g3d_scnrfl.cpp"),
        ],
    },
    {
        "lib": "egg",
        "mw_version": config.linker_version,
        "cflags": cflags_egg,
        "progress_category": "egg",  # str | List[str]
        "objects": [
            Object(Matching, "egg/gfxe/eggShadowTextureManager.cpp"),
            Object(Matching, "egg/gfxe/eggStateGX.cpp"),
            Object(Matching, "egg/gfxe/eggTextureBuffer.cpp"),
            Object(Matching, "egg/gfxe/eggAnalizeDL.cpp"),
            Object(Matching, "egg/gfxe/eggCapTexture.cpp"),
            Object(Matching, "egg/gfxe/eggCpuTexture.cpp"),
            Object(Matching, "egg/gfxe/eggDrawGX.cpp"),
            Object(NonMatching, "egg/gfxe/eggDrawPathBase.cpp"),
            Object(NonMatching, "egg/gfxe/eggDrawPathBloom.cpp"),
            Object(NonMatching, "egg/gfxe/eggDrawPathDOF.cpp"),
            Object(Matching, "egg/gfxe/eggDrawPathHDR.cpp"),
            Object(Matching, "egg/gfxe/eggDrawPathShadowVolume.cpp"),
            Object(Matching, "egg/gfxe/eggDrawPathXluSnap.cpp"),
            Object(Matching, "egg/gfxe/eggFog.cpp"),
            Object(Matching, "egg/gfxe/eggFogManager.cpp"),
            Object(NonMatching, "egg/gfxe/eggG3DUtility.cpp"),
            Object(Matching, "egg/gfxe/eggGfxEngine.cpp"),
            Object(NonMatching, "egg/gfxe/eggLightManager.cpp", extra_cflags=["-sdata 0"]),
            Object(NonMatching, "egg/gfxe/eggLightTexture.cpp"),
            Object(NonMatching, "egg/gfxe/eggLightTextureManager.cpp"),
            Object(NonMatching, "egg/gfxe/eggModelBoundingInfo.cpp"),
            Object(Matching, "egg/gfxe/eggModelEx.cpp"),
            Object(Matching, "egg/gfxe/eggModelSnapshot.cpp"),
            Object(Matching, "egg/gfxe/eggPostEffectBase.cpp"),
            Object(Matching, "egg/gfxe/eggPostEffectBlur.cpp"),
            Object(Matching, "egg/gfxe/eggPostEffectBlurGather.cpp"),
            Object(Matching, "egg/gfxe/eggPostEffectBlurSimple.cpp"),
            Object(Matching, "egg/gfxe/eggPostEffectHDR.cpp"),
            Object(Matching, "egg/gfxe/eggPostEffectMask.cpp"),
            Object(Matching, "egg/gfxe/eggPostEffectSimple.cpp"),
            Object(Matching, "egg/gfxe/eggScnRootEx.cpp"),
            Object(Matching, "egg/gfxe/eggScreen.cpp"),
            Object(Matching, "egg/gfxe/eggShadowTexture.cpp"),
            Object(Matching, "egg/gfxe/eggIScnProc.cpp"),
            Object(Matching, "egg/gfxe/eggScnRenderer.cpp"),
            Object(NonMatching, "egg/gfxe/eggLightObject.cpp"),
            Object(Matching, "egg/gfxe/eggPostEffectMaskDOF.cpp"),
            Object(Matching, "egg/gfxe/eggScreenEffectBase.cpp"),
            Object(NonMatching, "egg/gfxe/eggFrustum.cpp"),
            Object(Matching, "egg/gfxe/eggGXUtility.cpp"),
            Object(Matching, "egg/gfxe/eggIDrawGX.cpp"),
            Object(NonMatching, "egg/gfx/eggDrawHelper.cpp"),
            Object(Matching, "egg/gfx/eggProjection.cpp"),
            Object(Matching, "egg/prim/eggAssert.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(NonMatching, "egg/geom/eggPlane.cpp", mw_version="Wii/0x4201_127", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "egg/math/eggMath.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "egg/math/eggMatrix.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "egg/math/eggQuat.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "egg/math/eggVector.cpp", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "egg/core/eggExpHeap.cpp"),
            Object(Matching, "egg/core/eggFrmHeap.cpp"),
            Object(Matching, "egg/core/eggHeap.cpp"),
            Object(Matching, "egg/core/eggAllocator.cpp"),
            Object(Matching, "egg/core/eggThread.cpp"),
            Object(Matching, "egg/core/eggSystem.cpp"),
            Object(Matching, "egg/core/eggTaskThread.cpp"),
            Object(Matching, "egg/core/eggGraphicsFifo.cpp"),
            Object(Matching, "egg/core/eggColorFader.cpp"),
            Object(Matching, "egg/core/eggSceneManager.cpp"),
            Object(NonMatching, "egg/core/eggController.cpp"),
            Object(not MatchingFor("RSPE01_00"), "egg/core/eggStream.cpp"),
            Object(Matching, "egg/core/eggDisplay.cpp"),
            Object(not MatchingFor("RSPE01_00"), "egg/core/eggVideo.cpp"),
            Object(Matching, "egg/core/eggXfb.cpp"),
            Object(Matching, "egg/core/eggXfbManager.cpp"),
            Object(Matching, "egg/core/eggDvdRipper.cpp"),
            Object(Matching, "egg/core/eggDvdFile.cpp"),
            Object(Matching, "egg/core/eggScene.cpp"),
            Object(not MatchingFor("RSPE01_00"), "egg/core/eggProcessMeter.cpp"),
            Object(Matching, "egg/core/eggDisposer.cpp"),
            Object(Matching, "egg/core/eggArchive.cpp"),
            Object(Matching, "egg/core/eggDecomp.cpp"),
            Object(Matching, "egg/core/eggAsyncDisplay.cpp"),
            Object(Matching, "egg/core/eggCntFile.cpp"),
            Object(Matching, "egg/audio/eggAudioArcPlayerMgr.cpp"),
            Object(Matching, "egg/audio/eggAudioExpMgr.cpp"),
            Object(not MatchingFor("RSPE01_00"), "egg/audio/eggAudioFxMgr.cpp"),
            Object(Matching, "egg/audio/eggAudioHeapMgr.cpp"),
            Object(Matching, "egg/audio/eggAudioMgr.cpp"),
            Object(Matching, "egg/audio/eggAudio3DActor.cpp"),
            Object(Matching, "egg/audio/eggAudioSystem.cpp"),
            Object(Matching, "egg/util/eggMsgRes.cpp"),
            Object(Matching, "egg/util/eggEffect.cpp"),
            Object(Matching, "egg/util/eggException.cpp"),
        ],
    },
    {
        "lib": "Runtime.PPCEABI.H",
        "mw_version": config.linker_version,
        "cflags": cflags_runtime,
        "progress_category": "sdk",  # str | List[str]
        "objects": [
            Object(Matching, "runtime/__mem.c"),
            Object(Matching, "runtime/__va_arg.c"),
            Object(Matching, "runtime/global_destructor_chain.c"),
            Object(NonMatching, "runtime/NMWException.c", extra_cflags=["-lang=c++", "-Cpp_exceptions on"]),
            Object(Matching, "runtime/ptmf.c"),
            Object(Matching, "runtime/runtime.c"),
            Object(Matching, "runtime/__init_cpp_exceptions.cpp"),
            Object(Matching, "runtime/Gecko_ExceptionPPC.c"),
            Object(Matching, "runtime/GCN_mem_alloc.c"),
        ],
    },
    {
        "lib": "MSL_C",
        "mw_version": "GC/3.0a3",
        "cflags": cflags_runtime,
        "progress_category": "sdk",  # str | List[str]
        "objects": [
            Object(Matching, "MSL/alloc.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "MSL/ansi_files.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(NonMatching, "MSL/ansi_fp.c"),
            Object(Matching, "MSL/arith.c"),
            Object(Matching, "MSL/buffer_io.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "MSL/direct_io.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(NonMatching, "MSL/errno.c"),
            Object(Matching, "MSL/file_io.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "MSL/FILE_POS.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(NonMatching, "MSL/locale.c"),
            Object(Matching, "MSL/mbstring.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "MSL/mem.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "MSL/mem_funcs.c"),
            Object(Matching, "MSL/math_api.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "MSL/misc_io.c"),
            Object(Matching, "MSL/printf.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-Cpp_exceptions on"]),
            Object(Matching, "MSL/rand.c"),
            Object(Matching, "MSL/scanf.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "MSL/string.c"),
            Object(Matching, "MSL/strtold.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(Matching, "MSL/strtoul.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(NonMatching, "MSL/wctype.c"),
            Object(Matching, "MSL/wmem.c"),
            Object(Matching, "MSL/wprintf.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-Cpp_exceptions on"]),
            Object(Matching, "MSL/wstring.c"),
            Object(Matching, "MSL/wchar_io.c"),
            Object(Matching, "MSL/uart_console_io_gcn.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(NonMatching, "MSL/abort_exit_ppc_eabi.c"),
            Object(Matching, "MSL/math_sun.c", extra_cflags=["-Cpp_exceptions on"]),
            Object(NonMatching, "MSL/math_float.c"),
            Object(Matching, "MSL/extras.c"),
            Object(Matching, "MSL/float.c"),
            Object(Matching, "MSL/e_acos.c"),
            Object(Matching, "MSL/e_asin.c"),
            Object(Matching, "MSL/e_atan2.c"),
            Object(Matching, "MSL/e_fmod.c"),
            Object(Matching, "MSL/e_pow.c"),
            Object(Matching, "MSL/e_rem_pio2.c"),
            Object(Matching, "MSL/k_cos.c"),
            Object(Matching, "MSL/k_rem_pio2.c"),
            Object(Matching, "MSL/k_sin.c"),
            Object(Matching, "MSL/k_tan.c"),
            Object(Matching, "MSL/s_atan.c"),
            Object(Matching, "MSL/s_ceil.c"),
            Object(Matching, "MSL/s_copysign.c"),
            Object(Matching, "MSL/s_cos.c"),
            Object(Matching, "MSL/s_floor.c"),
            Object(Matching, "MSL/s_frexp.c"),
            Object(Matching, "MSL/s_ldexp.c"),
            Object(Matching, "MSL/s_modf.c"),
            Object(Matching, "MSL/s_sin.c"),
            Object(Matching, "MSL/s_tan.c"),
            Object(Matching, "MSL/w_acos.c"),
            Object(Matching, "MSL/w_asin.c"),
            Object(Matching, "MSL/w_atan2.c"),
            Object(Matching, "MSL/w_fmod.c"),
            Object(Matching, "MSL/w_pow.c"),
            Object(Matching, "MSL/e_sqrt.c"),
            Object(Matching, "MSL/math_ppc.c"),
            Object(Matching, "MSL/w_sqrt.c"),
        ],
    },
    {
        "lib": "MetroTRK",
        "mw_version": "GC/2.7",
        "cflags": cflags_trk,
        "progress_category": "sdk",  # str | List[str]
        "objects": [
            Object(Matching, "MetroTRK/debugger/Portable/mainloop.c"),
            Object(Matching, "MetroTRK/debugger/Portable/nubevent.c"),
            Object(Matching, "MetroTRK/debugger/Portable/nubinit.c"),
            Object(Matching, "MetroTRK/debugger/Portable/msg.c"),
            Object(Matching, "MetroTRK/debugger/Portable/msgbuf.c"),
            Object(Matching, "MetroTRK/debugger/Portable/serpoll.c", extra_cflags=["-sdata 8"]),
            Object(Matching, "MetroTRK/debugger/Os/dolphin/usr_put.c"),
            Object(Matching, "MetroTRK/debugger/Portable/dispatch.c"),
            Object(Matching, "MetroTRK/debugger/Portable/msghndlr.c", extra_cflags=["-sdata2 0", "-str nopool"]),
            Object(Matching, "MetroTRK/debugger/Portable/support.c"),
            Object(Matching, "MetroTRK/debugger/Portable/mutex_TRK.c"),
            Object(Matching, "MetroTRK/debugger/Portable/notify.c"),
            Object(Matching, "MetroTRK/debugger/Processor/flush_cache.c"),
            Object(Matching, "MetroTRK/debugger/Portable/mem_TRK.c"),
            Object(Matching, "MetroTRK/debugger/Portable/string_TRK.c"),
            Object(Matching, "MetroTRK/debugger/Processor/targimpl.c"),
            Object(Matching, "MetroTRK/debugger/Processor/targsupp.c"),
            Object(Matching, "MetroTRK/debugger/Processor/mpc_7xx_603e.c"),
            Object(Matching, "MetroTRK/debugger/Export/mslsupp.c"),
            Object(Matching, "MetroTRK/debugger/Processor/__exception.c"),
            Object(Matching, "MetroTRK/debugger/Os/dolphin/dolphin_trk.c"),
            Object(Matching, "MetroTRK/debugger/Portable/main_TRK.c"),
            Object(Matching, "MetroTRK/debugger/Os/dolphin/dolphin_trk_glue.c", extra_cflags=["-sdata2 0", "-inline off", "-str nopool"]),
            Object(Matching, "MetroTRK/debugger/Os/dolphin/targcont.c"),
            Object(Matching, "MetroTRK/debugger/Os/dolphin/target_options.c"),
            Object(Matching, "MetroTRK/debugger/Os/dolphin/UDP_Stubs.c"),
            Object(Matching, "MetroTRK/gamedev/main.c", extra_cflags=["-sdata 8"]),
            Object(Matching, "MetroTRK/gamedev/CircleBuffer.c"),
            Object(Matching, "MetroTRK/gamedev/MWCriticalSection_gc.c"),
        ],
    },
    {
        "lib": "RVL_SDK",
        "mw_version": config.linker_version,
        "cflags": cflags_rvl,
        "progress_category": "sdk",  # str | List[str]
        "objects": [
            Object(NonMatching, "revolution/NdevExi2AD/DebuggerDriver.c"),
            Object(Matching, "revolution/NdevExi2AD/exi2.c"),
            Object(NonMatching, "revolution/KPAD/KPAD.c"),
            Object(Matching, "revolution/PAD/Pad.c"),
            Object(NonMatching, "revolution/WPAD/WPAD.c"),
            Object(Matching, "revolution/WPAD/WPADHIDParser.c"),
            Object(Matching, "revolution/WPAD/WPADEncrypt.c"),
            Object(Matching, "revolution/WPAD/WPADMem.c"),
            Object(Matching, "revolution/WPAD/debug_msg.c"),
            Object(Matching, "revolution/EUART/euart.c"),
            Object(Matching, "revolution/EXI/EXIBios.c",
                   extra_cflags=["-schedule off"]),
            Object(Matching, "revolution/EXI/EXIUart.c"),
            Object(Matching, "revolution/EXI/EXICommon.c"),
            Object(Matching, "revolution/FS/fs.c"),
            Object(Matching, "revolution/GX/GXInit.c"),
            Object(Matching, "revolution/GX/GXFifo.c"),
            Object(Matching, "revolution/GX/GXAttr.c"),
            Object(Matching, "revolution/GX/GXMisc.c"),
            Object(Matching, "revolution/GX/GXGeometry.c"),
            Object(Matching, "revolution/GX/GXFrameBuf.c"),
            Object(Matching, "revolution/GX/GXLight.c"),
            Object(Matching, "revolution/GX/GXTexture.c"),
            Object(Matching, "revolution/GX/GXBump.c"),
            Object(Matching, "revolution/GX/GXTev.c"),
            Object(Matching, "revolution/GX/GXPixel.c"),
            Object(Matching, "revolution/GX/GXDraw.c"),
            Object(Matching, "revolution/GX/GXDisplayList.c"),
            Object(Matching, "revolution/GX/GXTransform.c"),
            Object(Matching, "revolution/GX/GXPerf.c"),
            Object(Matching, "revolution/IPC/ipcMain.c"),
            Object(Matching, "revolution/IPC/ipcclt.c"),
            Object(Matching, "revolution/IPC/memory.c"),
            Object(Matching, "revolution/IPC/ipcProfile.c"),
            Object(Matching, "revolution/MEM/mem_heapCommon.c"),
            Object(Matching, "revolution/MEM/mem_expHeap.c"),
            Object(Matching, "revolution/MEM/mem_frameHeap.c"),
            Object(Matching, "revolution/MEM/mem_allocator.c"),
            Object(Matching, "revolution/MEM/mem_list.c"),
            Object(Matching, "revolution/MTX/mtx.c"),
            Object(Matching, "revolution/MTX/mtxvec.c"),
            Object(Matching, "revolution/MTX/mtx44.c"),
            Object(Matching, "revolution/MTX/vec.c"),
            Object(Matching, "revolution/MTX/quat.c"),
            Object(Matching, "revolution/NAND/nand.c"),
            Object(Matching, "revolution/NAND/NANDOpenClose.c"),
            Object(Matching, "revolution/NAND/NANDCore.c"),
            Object(Matching, "revolution/NAND/NANDCheck.c"),
            Object(Matching, "revolution/OS/OS.c"),
            Object(Matching, "revolution/OS/OSAlarm.c"),
            Object(Matching, "revolution/OS/OSAlloc.c"),
            Object(Matching, "revolution/OS/OSArena.c"),
            Object(Matching, "revolution/OS/OSAudioSystem.c"),
            Object(Matching, "revolution/OS/OSCache.c"),
            Object(Matching, "revolution/OS/OSContext.c"),
            Object(Matching, "revolution/OS/OSError.c"),
            Object(Matching, "revolution/OS/OSExec.c"),
            Object(Matching, "revolution/OS/OSFatal.c"),
            Object(Matching, "revolution/OS/OSFont.c"),
            Object(Matching, "revolution/OS/OSInterrupt.c"),
            Object(Matching, "revolution/OS/OSLink.c"),
            Object(Matching, "revolution/OS/OSMessage.c"),
            Object(Matching, "revolution/OS/OSMemory.c"),
            Object(Matching, "revolution/OS/OSMutex.c"),
            Object(Matching, "revolution/OS/OSReset.c"),
            Object(Matching, "revolution/OS/OSRtc.c"),
            Object(Matching, "revolution/OS/OSSync.c"),
            Object(Matching, "revolution/OS/OSThread.c"),
            Object(Matching, "revolution/OS/OSTime.c"),
            Object(Matching, "revolution/OS/OSUtf.c"),
            Object(Matching, "revolution/OS/OSIpc.c"),
            Object(Matching, "revolution/OS/OSStateTM.c"),
            Object(Matching, "revolution/OS/__start.c"),
            Object(Matching, "revolution/OS/OSPlayRecord.c"),
            Object(Matching, "revolution/OS/OSStateFlags.c"),
            Object(Matching, "revolution/OS/OSNet.c"),
            Object(Matching, "revolution/OS/__ppc_eabi_init.c"),
            Object(not MatchingFor("RSPE01_00"), "revolution/SC/scsystem.c"),
            Object(Matching, "revolution/SC/scapi.c"),
            Object(Matching, "revolution/SC/scapi_prdinfo.c"),
            Object(Matching, "revolution/USB/usb.c"),
            Object(Matching, "revolution/VI/vi.c"),
            Object(Matching, "revolution/VI/i2c.c"),
            Object(Matching, "revolution/VI/vi3in1.c"),
            Object(Matching, "revolution/WUD/WUD.c"),
            Object(Matching, "revolution/WUD/WUDHidHost.c"),
            Object(Matching, "revolution/WUD/debug_msg.c"),
            Object(Matching, "revolution/AI/ai.c"),
            Object(Matching, "revolution/ARC/arc.c"),
            Object(Matching, "revolution/AX/AX.c"),
            Object(Matching, "revolution/AX/AXAlloc.c"),
            Object(Matching, "revolution/AX/AXAux.c"),
            Object(Matching, "revolution/AX/AXCL.c"),
            Object(Matching, "revolution/AX/AXOut.c"),
            Object(Matching, "revolution/AX/AXSPB.c"),
            Object(Matching, "revolution/AX/AXVPB.c"),
            Object(Matching, "revolution/AX/AXComp.c"),
            Object(Matching, "revolution/AX/DSPCode.c"),
            Object(Matching, "revolution/AX/AXProf.c"),
            Object(Matching, "revolution/AXFX/AXFXReverbHi.c"),
            Object(Matching, "revolution/AXFX/AXFXReverbHiDpl2.c"),
            Object(Matching, "revolution/AXFX/AXFXReverbHiExp.c"),
            Object(Matching, "revolution/AXFX/AXFXReverbHiExpDpl2.c"),
            Object(Matching, "revolution/AXFX/AXFXDelay.c"),
            Object(Matching, "revolution/AXFX/AXFXChorus.c"),
            Object(Matching, "revolution/AXFX/AXFXChorusExp.c"),
            Object(Matching, "revolution/AXFX/AXFXLfoTable.c"),
            Object(Matching, "revolution/AXFX/AXFXSrcCoef.c"),
            Object(Matching, "revolution/AXFX/AXFXHooks.c"),
            Object(Matching, "revolution/BASE/PPCArch.c"),
            Object(Matching, "revolution/DB/db.c"),
            Object(Matching, "revolution/DSP/dsp.c"),
            Object(Matching, "revolution/DSP/dsp_debug.c"),
            Object(Matching, "revolution/DSP/dsp_task.c"),
            Object(Matching, "revolution/DVD/dvdfs.c"),
            Object(not MatchingFor("RSPE01_00"), "revolution/DVD/dvd.c"),
            Object(Matching, "revolution/DVD/dvdqueue.c"),
            Object(Matching, "revolution/DVD/dvderror.c"),
            Object(Matching, "revolution/DVD/dvdidutils.c"),
            Object(Matching, "revolution/DVD/dvdFatal.c"),
            Object(Matching, "revolution/DVD/dvd_broadway.c"),
            Object(NonMatching, "revolution/SI/SIBios.c"),
            Object(Matching, "revolution/SI/SISamplingRate.c"),
            Object(Matching, "revolution/TPL/TPL.c"),
            Object(Matching, "revolution/WENC/wenc.c"),
            Object(NonMatching, "revolution/CNT/cnt.c"),
            Object(Matching, "revolution/ESP/esp.c"),
            Object(Matching, "revolution/NET/nettime.c"),
            Object(NonMatching, "revolution/NET/NETVersion.c"),
            Object(Matching, "revolution/NWC24/NWC24StdApi.c"),
            Object(Matching, "revolution/NWC24/NWC24FileApi.c"),
            Object(Matching, "revolution/NWC24/NWC24Config.c"),
            Object(Matching, "revolution/NWC24/NWC24Utils.c"),
            Object(Matching, "revolution/NWC24/NWC24Manage.c"),
            Object(Matching, "revolution/NWC24/NWC24MsgObj.c"),
            Object(Matching, "revolution/NWC24/NWC24MBoxCtrl.c"),
            Object(Matching, "revolution/NWC24/NWC24Mime.c"),
            Object(Matching, "revolution/NWC24/NWC24Parser.c"),
            Object(Matching, "revolution/NWC24/NWC24MsgCommit.c"),
            Object(Matching, "revolution/NWC24/NWC24Schedule.c"),
            Object(Matching, "revolution/NWC24/NWC24DateParser.c"),
            Object(Matching, "revolution/NWC24/NWC24FriendList.c"),
            Object(Matching, "revolution/NWC24/NWC24SecretFList.c"),
            Object(Matching, "revolution/NWC24/NWC24Time.c"),
            Object(Matching, "revolution/NWC24/NWC24Ipc.c"),
            Object(Matching, "revolution/NWC24/NWC24Download.c"),
            Object(Matching, "revolution/NWC24/NWC24System.c"),
            Object(Matching, "revolution/VF/pf_clib.c"),
            Object(Matching, "revolution/VF/pf_code.c"),
            Object(Matching, "revolution/VF/pf_service.c"),
            Object(Matching, "revolution/VF/pf_str.c"),
            Object(Matching, "revolution/VF/pf_w_clib.c"),
            Object(Matching, "revolution/VF/pf_driver.c"),
            Object(Matching, "revolution/VF/pdm_bpb.c"),
            Object(Matching, "revolution/VF/pdm_disk.c"),
            Object(Matching, "revolution/VF/pdm_partition.c"),
            Object(Matching, "revolution/VF/pdm_mbr.c"),
            Object(Matching, "revolution/VF/pdm_dskmng.c"),
            Object(Matching, "revolution/VF/pf_cache.c"),
            Object(Matching, "revolution/VF/pf_cluster.c"),
            Object(Matching, "revolution/VF/pf_dir.c"),
            Object(Matching, "revolution/VF/pf_entry.c"),
            Object(Matching, "revolution/VF/pf_entry_iterator.c", mw_version="GC/3.0a5"),
            Object(Matching, "revolution/VF/pf_fat.c"),
            Object(Matching, "revolution/VF/pf_fat12.c"),
            Object(Matching, "revolution/VF/pf_fat16.c"),
            Object(Matching, "revolution/VF/pf_fat32.c"),
            Object(Matching, "revolution/VF/pf_fatfs.c"),
            Object(Matching, "revolution/VF/pf_file.c"),
            Object(Matching, "revolution/VF/pf_path.c"),
            Object(Matching, "revolution/VF/pf_sector.c"),
            Object(Matching, "revolution/VF/pf_volume.c"),
            Object(Matching, "revolution/VF/pf_cp932.c", mw_version="GC/3.0a5"),
            Object(Matching, "revolution/VF/pf_api_util.c"),
            Object(Matching, "revolution/VF/pf_attach.c"),
            Object(Matching, "revolution/VF/pf_detach.c"),
            Object(Matching, "revolution/VF/pf_errnum.c"),
            Object(Matching, "revolution/VF/pf_fclose.c"),
            Object(Matching, "revolution/VF/pf_finfo.c"),
            Object(Matching, "revolution/VF/pf_fopen.c"),
            Object(Matching, "revolution/VF/pf_fread.c"),
            Object(Matching, "revolution/VF/pf_fseek.c"),
            Object(Matching, "revolution/VF/pf_fwrite.c"),
            Object(Matching, "revolution/VF/pf_getdev.c"),
            Object(Matching, "revolution/VF/pf_init_prfile2.c"),
            Object(Matching, "revolution/VF/pf_remove.c"),
            Object(Matching, "revolution/VF/pf_unmount.c"),
            Object(Matching, "revolution/VF/pf_filelock.c"),
            Object(Matching, "revolution/VF/pf_system.c"),
            Object(Matching, "revolution/VF/d_vf.c"),
            Object(Matching, "revolution/VF/d_vf_sys.c"),
            Object(Matching, "revolution/VF/d_hash.c"),
            Object(Matching, "revolution/VF/d_time.c"),
            Object(Matching, "revolution/VF/d_common.c"),
            Object(Matching, "revolution/VF/nand_drv.c"),
            Object(Matching, "revolution/VF/sd_drv.c"),
            Object(Matching, "revolution/BTE/uusb.c", extra_cflags=["-sdata 8"]),
        ],
    },
    {
        "lib": "BTE",
        "mw_version": "GC/3.0a3",
        "cflags": cflags_rvl,
        "progress_category": "sdk",  # str | List[str]
        "objects": [
            Object(Matching, "revolution/BTE/gki.c", extra_cflags=["-inline", "noauto", "-ipa", "off"]),
            Object(Matching, "revolution/BTE/hcisu.c"),
            Object(Matching, "revolution/BTE/bta_dm_cfg.c"),
            Object(Matching, "revolution/BTE/bta_hh_cfg.c"),
            Object(Matching, "revolution/BTE/bta_sys_cfg.c"),
            Object(Matching, "revolution/BTE/bte_main.c", extra_cflags=["-inline", "noauto"]),
            Object(Matching, "revolution/BTE/bd.c", extra_cflags=["-inline", "noauto"]),
            # NonMatching until the bta_hh source lands: the retail bta_hh.o defines
            # bta_sys_cfg/p_bta_sys_cfg, so a source-built bta_sys.o cannot link beside it.
            Object(Matching, "revolution/BTE/bta_sys.c", extra_cflags=["-inline off"]),
            Object(Matching, "revolution/BTE/bta_dm_act.c"),
            Object(Matching, "revolution/BTE/bta_dm_api.c"),
            Object(Matching, "revolution/BTE/bta_dm_main.c"),
            Object(Matching, "revolution/BTE/bta_dm_pm.c"),
            Object(Matching, "revolution/BTE/bta_hh_act.c"),
            Object(Matching, "revolution/BTE/bta_hh_api.c"),
            Object(Matching, "revolution/BTE/bta_hh_main.c"),
            Object(Matching, "revolution/BTE/bta_hh_utils.c"),
            Object(Matching, "revolution/BTE/btm_acl.c"),
            Object(Matching, "revolution/BTE/btm_dev.c"),
            Object(Matching, "revolution/BTE/btm_devctl.c"),
            Object(Matching, "revolution/BTE/btm_inq.c"),
            Object(Matching, "revolution/BTE/btm_main.c"),
            Object(Matching, "revolution/BTE/btm_pm.c"),
            Object(Matching, "revolution/BTE/btm_sco.c"),
            Object(Matching, "revolution/BTE/btm_sec.c"),
            Object(Matching, "revolution/BTE/btu_hcif.c"),
            Object(Matching, "revolution/BTE/btu_init.c"),
            Object(Matching, "revolution/BTE/wbt_ext.c"),
            Object(Matching, "revolution/BTE/gap_api.c"),
            Object(Matching, "revolution/BTE/gap_conn.c"),
            Object(Matching, "revolution/BTE/gap_utils.c"),
            Object(Matching, "revolution/BTE/btsnd_hcic.c"),
            Object(Matching, "revolution/BTE/hidd_api.c"),
            Object(Matching, "revolution/BTE/hidd_conn.c", extra_cflags=["-inline", "noauto"]),
            Object(Matching, "revolution/BTE/hidd_pm.c"),
            Object(Matching, "revolution/BTE/hidh_api.c"),
            Object(Matching, "revolution/BTE/hidh_conn.c"),
            Object(Matching, "revolution/BTE/l2c_api.c"),
            Object(Matching, "revolution/BTE/l2c_csm.c"),
            Object(Matching, "revolution/BTE/l2c_link.c"),
            Object(Matching, "revolution/BTE/l2c_main.c", extra_cflags=["-DL2CAP_CFG_EXT"]),
            Object(Matching, "revolution/BTE/l2c_utils.c"),
            Object(Matching, "revolution/BTE/port_api.c"),
            Object(Matching, "revolution/BTE/port_rfc.c"),
            Object(Matching, "revolution/BTE/port_utils.c"),
            Object(Matching, "revolution/BTE/rfcomm_l2cap.c"),
            Object(Matching, "revolution/BTE/rfc_mx.c"),
            Object(Matching, "revolution/BTE/rfc_port.c", extra_cflags=["-DL2CAP_APPL_NO_TX_COMPLETE", "-inline", "noauto"]),
            Object(Matching, "revolution/BTE/rfc_ts_frames.c"),
            Object(Matching, "revolution/BTE/rfc_utils.c"),
            Object(Matching, "revolution/BTE/sdp_api.c"),
            Object(Matching, "revolution/BTE/sdp_db.c"),
            Object(Matching, "revolution/BTE/sdp_discovery.c"),
            Object(Matching, "revolution/BTE/sdp_main.c"),
            Object(Matching, "revolution/BTE/sdp_server.c"),
            Object(Matching, "revolution/BTE/sdp_utils.c"),
        ]
    },
    {
        "lib": "RVLFaceLib",
        "mw_version": config.linker_version,
        "cflags": cflags_rfl,
        "progress_category": "rfl",  # str | List[str]
        "objects": [
            Object(not MatchingFor("RSPE01_00"), "RVLFaceLib/RFL_System.c"),
            Object(Matching, "RVLFaceLib/RFL_NANDLoader.c"),
            Object(not MatchingFor("RSPE01_00"), "RVLFaceLib/RFL_NANDAccess.c"),
            Object(not MatchingFor("RSPE01_00"), "RVLFaceLib/RFL_Model.c"),
            Object(not MatchingFor("RSPE01_00"), "RVLFaceLib/RFL_MakeTex.c"),
            Object(Matching, "RVLFaceLib/RFL_Icon.c"),
            Object(not MatchingFor("RSPE01_00"), "RVLFaceLib/RFL_HiddenDatabase.c"),
            Object(not MatchingFor("RSPE01_00"), "RVLFaceLib/RFL_Database.c"),
            Object(not MatchingFor("RSPE01_00"), "RVLFaceLib/RFL_Controller.c"),
            Object(not MatchingFor("RSPE01_00"), "RVLFaceLib/RFL_MiddleDatabase.c"),
            Object(not MatchingFor("RSPE01_00"), "RVLFaceLib/RFL_MakeRandomFace.c"),
            Object(Matching, "RVLFaceLib/RFL_DefaultDatabase.c"),
            Object(not MatchingFor("RSPE01_00"), "RVLFaceLib/RFL_DataUtility.c"),
            Object(not MatchingFor("RSPE01_00"), "RVLFaceLib/RFL_NWC24.c"),
            Object(not MatchingFor("RSPE01_00"), "RVLFaceLib/RFL_Format.c"),
        ],
    },
    {
        "lib": "homebuttonMiniLib",
        "mw_version": config.linker_version,
        "cflags": cflags_hbm,
        "progress_category": "hbm",  # str | List[str]
        "objects": [
            Object(Matching, "homebuttonMiniLib/HBMBase.cpp"),
            Object(Matching, "homebuttonMiniLib/HBMAnmController.cpp"),
            Object(Matching, "homebuttonMiniLib/HBMFrameController.cpp"),
            Object(Matching, "homebuttonMiniLib/HBMGUIManager.cpp"),
            Object(Matching, "homebuttonMiniLib/HBMController.cpp"),
            Object(Matching, "homebuttonMiniLib/HBMRemoteSpk.cpp"),
        ],
    },
    {
        "lib": "RP",
        "mw_version": config.linker_version,
        "cflags": cflags_rp_pch,
        "progress_category": "kernel",  # str | List[str]
        "objects": [
            Object(Matching, "main.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysSystem.cpp", extra_cflags=["-inline noauto"]),
            Object(Matching, "Pack/RPKernel/IRPSysHostIOSocket.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysHostIOSocketManager.cpp"),
            Object(Matching, "Pack/RPKernel/RP_DEBUG_STUB_0.cpp"),
            Object(not MatchingFor("RSPE01_00"), "Pack/RPKernel/RPSysTextWriter.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysMessage.cpp"),
            Object(NonMatching, "Pack/RPKernel/RPSysKokeshi.cpp"),
            Object(NonMatching, "Pack/RPKernel/RPSysKokeshiManager.cpp"),
            Object(Matching, "Pack/RPKernel/RP_DEBUG_STUB_1.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysEffectMgr.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysEffectBase.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysLayout.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysFrameCtrl.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysEffectCreator.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysWideTextWriter.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysLytAnmObj.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysLytResAccessor.cpp"),
            Object(not MatchingFor("RSPE01_00"), "Pack/RPKernel/RPSysLytTextBox.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysLytBounding.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysFile.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysAvatar.cpp"),
            Object(NonMatching, "Pack/RPKernel/RPSysTutorialWinMgr.cpp"),
            Object(not MatchingFor("RSPE01_00"), "Pack/RPKernel/RPSysLytPicture.cpp"),
            Object(NonMatching, "Pack/RPKernel/RPSysTagProcessor.cpp"),
            Object(not MatchingFor("RSPE01_00"), "Pack/RPKernel/RPSysController.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysKokeshiIcon.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysKokeshiGenInfo.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysKokeshiLocation.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysKokeshiOverloadInfo.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysMiddleDBGenInfo.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysMiddleDB.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysLytAllocator.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysLytDynamicAnm.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysKokeshiIterater.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysCursorDrawMgr.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysStringUtility.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysKokeshiCtrlDataLoader.cpp"),
            Object(NonMatching, "Pack/RPKernel/RPSysPauseMenu.cpp"),
            Object(NonMatching, "Pack/RPKernel/RPSysSystemWinMgr.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysHomeMenuMgr.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysOfficialDB.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysLytWindow.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysKokeshiCtrlDataMgr.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysKokeshiCtrlMgr.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysAppMiiManager.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysPairingMgr.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysControllerMgr.cpp"),
            Object(Matching, "Pack/RPKernel/RPSysNWC24Manager.cpp"),
            Object(NonMatching, "Pack/RPKernel/RPSysParticleManager.cpp"),
        ],
    },
    {
        "lib": "RP",
        "mw_version": config.linker_version,
        "cflags": cflags_rp_pch,
        "progress_category": "system",  # str | List[str]
        "objects": [
            Object(NonMatching, "Pack/RPSystem/RPSysSceneCreator.cpp"),
            Object(not MatchingFor("RSPE01_00"), "Pack/RPSystem/RPSysScene.cpp"),
            Object(Matching, "Pack/RPSystem/RPSysRenderMode.cpp"),
            Object(not MatchingFor("RSPE01_00"), "Pack/RPSystem/RPSysSceneMgr.cpp"),
            Object(Matching, "Pack/RPSystem/RPSysProjectLocal.cpp"),
            Object(Matching, "Pack/RPSystem/RPSysGameConfig.cpp"),
            Object(Matching, "Pack/RPSystem/RPSysTagParms.cpp"),
            Object(NonMatching, "Pack/RPSystem/RPSysLoadScene.cpp"),
            Object(NonMatching, "Pack/RPSystem/RP_80186E40.cpp"),
            Object(NonMatching, "Pack/RPSystem/RPSysResourceManager.cpp"),
            Object(Matching, "Pack/RPSystem/RPSysQueuedScene.cpp"),
            Object(NonMatching, "Pack/RPSystem/RPSysCommonObject.cpp"),
            Object(not MatchingFor("RSPE01_00"), "Pack/RPSystem/RPSysDvdStatus.cpp"),
            Object(Matching, "Pack/RPSystem/RPSysSaveDataMgr.cpp"),
            Object(not MatchingFor("RSPE01_00"), "Pack/RPSystem/RPSportsSystemData.cpp"),
            Object(not MatchingFor("RSPE01_00"), "Pack/RPSystem/RPSportsPlayerData.cpp"),
            Object(Matching, "Pack/RPSystem/RPSysFontManager.cpp"),
            Object(not MatchingFor("RSPE01_00"), "Pack/RPSystem/RPSysSaveData.cpp"),
            Object(NonMatching, "Pack/RPSystem/RPSysPauseMgr.cpp"),
            Object(not MatchingFor("RSPE01_00"), "Pack/RPSystem/RPPartySystemData.cpp"),
            Object(not MatchingFor("RSPE01_00"), "Pack/RPSystem/RPPartyPlayerData.cpp"),
            Object(Matching, "Pack/RPSystem/RPSysPlayerMgr.cpp"),
            Object(not MatchingFor("RSPE01_00"), "Pack/RPSystem/RPSysPlayer.cpp"),
        ],
    },
    {
        "lib": "RP",
        "mw_version": config.linker_version,
        "cflags": cflags_rp_pch,
        "progress_category": "graphics",  # str | List[str]
        "objects": [
            Object(Matching, "Pack/RPGraphics/RPGrpCamera.cpp"),
            Object(NonMatching, "Pack/RPGraphics/RPGrpDrawPathManager.cpp", extra_cflags=["-inline noauto"]),
            Object(Matching, "Pack/RPGraphics/RPGrpLightManager.cpp"),
            Object(Matching, "Pack/RPGraphics/RPGrpModel.cpp"),
            Object(not MatchingFor("RSPE01_00"), "Pack/RPGraphics/RPGrpModelAnm.cpp"),
            Object(NonMatching, "Pack/RPGraphics/RPGrpModelAnmImplement.cpp"),
            Object(NonMatching, "Pack/RPGraphics/RPGrpModelImplement.cpp"),
            Object(Matching, "Pack/RPGraphics/RPGrpModelMisc.cpp"),
            Object(NonMatching, "Pack/RPGraphics/RPGrpModelManager.cpp"),
            Object(Matching, "Pack/RPGraphics/RPGrpModelResManager.cpp"),
            Object(NonMatching, "Pack/RPGraphics/RPGrpRenderer.cpp"),
            Object(Matching, "Pack/RPGraphics/RPGrpScreen.cpp"),
            Object(NonMatching, "Pack/RPGraphics/RPGrpView.cpp"),
            Object(Matching, "Pack/RPGraphics/RPGrpViewRender2D.cpp"),
            Object(Matching, "Pack/RPGraphics/RPGrpViewRender3D.cpp"),
            Object(NonMatching, "Pack/RPGraphics/RPGrpModelScene.cpp"),
            Object(Matching, "Pack/RPGraphics/RPGrpDrawPathLightMap.cpp"),
            Object(Matching, "Pack/RPGraphics/RPGrpModelBoundingInfo.cpp"),
            Object(Matching, "Pack/RPGraphics/RPGrpDrawPathShadowTexture.cpp"),
            Object(Matching, "Pack/RPGraphics/RPGrpShadowTexture.cpp"),
            Object(NonMatching, "Pack/RPGraphics/RPGrpModelMaterial.cpp"),
            Object(NonMatching, "Pack/RPGraphics/RPGrpModelRecord.cpp"),
            Object(Matching, "Pack/RPGraphics/RPGrpTexture.cpp"),
            Object(Matching, "Pack/RPGraphics/RPGrpCaptureTexture.cpp"),
            Object(Matching, "Pack/RPGraphics/RPGrpFogManager.cpp"),
            Object(Matching, "Pack/RPGraphics/RPGrpProjectionObject.cpp"),
            Object(NonMatching, "Pack/RPGraphics/RPGrpModelRfl.cpp"),
        ],
    },
    {
        "lib": "RP",
        "mw_version": config.linker_version,
        "cflags": cflags_rp_pch,
        "progress_category": "audio",  # str | List[str]
        "objects": [
            Object(NonMatching, "Pack/RPAudio/RPSndAudioMgr.cpp"),
            Object(not MatchingFor("RSPE01_00"), "Pack/RPAudio/RPSndSpeakerMgr.cpp"),
            Object(Matching, "Pack/RPAudio/RPSndObject.cpp"),
            Object(Matching, "Pack/RPAudio/RPSndUtility.cpp"),
            Object(Matching, "Pack/RPAudio/RPSndMoveParam.cpp"),
            Object(Matching, "Pack/RPAudio/RPSndHomeMenuArcMgr.cpp"),
            Object(Matching, "Pack/RPAudio/RPSndStaticMgr.cpp"),
        ],
    },
    {
        "lib": "RP",
        "mw_version": config.linker_version,
        "cflags": cflags_rp_pch,
        "progress_category": "utility",  # str | List[str]
        "objects": [
            Object(Matching, "Pack/RPUtility/RPUtlDohMath.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlRigid.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlAccAnalyzer.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlCollisionModel.cpp"),
            Object(Matching, "Pack/RPUtility/RP_DEBUG_STUB_2.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlCollisionChecker.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlSimpleShadow.cpp"),
            Object(Matching, "Pack/RPUtility/RPUtlGameResourceMgr.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlDirMath.cpp",
                   extra_cflags=["-use_lmw_stmw off"]),
            Object(NonMatching, "Pack/RPUtility/RPUtlRand.cpp"),
            Object(Matching, "Pack/RPUtility/RPUtlModel.cpp"),
            Object(Matching, "Pack/RPUtility/RPUtlViewClipper.cpp"),
            Object(Matching, "Pack/RPUtility/RPUtlRandom.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlMath.cpp", extra_cflags=["-inline noauto"]),
            Object(NonMatching, "Pack/RPUtility/RPUtlMapData.cpp"),
            Object(Matching, "Pack/RPUtility/RPUtlShadowDrawer.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlObject.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtl_801BFEA8.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtl_801C0D90.cpp"),
            Object(Matching, "Pack/RPUtility/RPUtlKokeshi.cpp"),
            Object(Matching, "Pack/RPUtility/RPUtlResourceManager.cpp"),
            Object(Matching, "Pack/RPUtility/RPUtlModelDebug.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlDohGraphSun.cpp"),
            Object(Matching, "Pack/RPUtility/RPUtlDebugStub1.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlDebugStub2.cpp"),
            Object(Matching, "Pack/RPUtility/RPUtlDebugStub3.cpp"),
            Object(Matching, "Pack/RPUtility/RPSportsUtlModel_unsplit.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtl_801C3250.cpp"),
            Object(Matching, "Pack/RPUtility/RPUtl_801C3374.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlLytBase.cpp"),
            Object(Matching, "Pack/RPUtility/RPUtlLyt.cpp"),
            Object(Matching, "Pack/RPUtility/RPUtl_801C4704.cpp"),
            Object(Matching, "Pack/RPUtility/RPUtl_801C4828.cpp"),
            Object(Matching, "Pack/RPUtility/RPUtlBaseSequence.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtl_801C4B7C.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPSportsUtlModelRigid.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtl_801C67B8.cpp"),
            Object(Matching, "Pack/RPUtility/RPUtl_801C71F4.cpp"),
            Object(Matching, "Pack/RPUtility/RPUtl_801C72A0.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtl_801C734C.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtl_801C74F8.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlLytFrameCursor.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtl_801C9E7C.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtlLoadSaveDataScene.cpp"),
            Object(NonMatching, "Pack/RPUtility/RPUtl_801CBB98.cpp"),
        ],
    },
    {
        "lib": "RP",
        "mw_version": config.linker_version,
        "cflags": cflags_rp_pch,
        "progress_category": "sports",  # str | List[str]
        "objects": [
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_801CCB70.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_801CD384.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_801CDD90.cpp"),
            Object(Matching, "Pack/RPSports/RPSportsCommon/RPSportsAppMiiManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_801CE7F8.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsKokeshiLyt.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsKokeshiLytDebug.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsButtonA.cpp"),
            Object(Matching, "Pack/RPSports/RPSportsCommon/RPSports_801D1408.cpp"),
            Object(Matching, "Pack/RPSports/RPSportsCommon/RPSports_801D15E8.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_801D1868.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsBodyManager.cpp"),
            Object(Matching, "Pack/RPSports/RPSportsCommon/RPSysBootScene.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSysPlayerSelectScene.cpp"),
            Object(Matching, "Pack/RPSports/RPSportsCommon/RPSportsMenuBgModel.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSysLytMenuFrame.cpp"),
            Object(Matching, "Pack/RPSports/RPSportsCommon/RPSysKokeshiHead.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSysMenuKokeshiMgr.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSysLytRimoconEntry.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSysLytPlayerSelect.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_801DF984.cpp", extra_cflags=["-inline noauto"]),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSysNunchukCheckScene.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPPartyMenuBgModel.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_801E51B4.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsStaticMem.cpp", extra_cflags=["-inline noauto"]),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_801E74FC.cpp", extra_cflags=["-inline noauto"]),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_801E7EB4.cpp", extra_cflags=["-inline noauto"]),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_801E92E0.cpp", extra_cflags=["-inline noauto"]),
            Object(Matching, "Pack/RPSports/RPSportsCommon/RPSportsLogoModel.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLytPlayAdvice.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_801EAF88.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsPlayAdviceSound.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsPackTitleScene.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsTrainingMenuScene.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsPhysicalMenuScene.cpp"),
            Object(Matching, "Pack/RPSports/RPSportsCommon/RPSportsPhysicalResultScene.cpp"),
            Object(Matching, "Pack/RPSports/RPSportsCommon/RPSportsPhysicalPreviewScene.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_801EE354.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsBaseScene.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLytSkillGraph.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_801F14F0.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_801F18FC.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLytWipeReplay.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_801F44C4.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsMainScene.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_801F6EBC.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_801F72D4.cpp"),
            Object(Matching, "Pack/RPSports/RPSportsCommon/RPSports_801F8750.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_801F9150.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_801F9710.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLytIntroMedal.cpp", extra_cflags=["-inline noauto"]),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_801FD328.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_80200600.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLytTrainingResult.cpp"),
            Object(Matching, "Pack/RPSports/RPSportsCommon/RPSports_802013D0.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_80201A48.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_802043B4.cpp", extra_cflags=["-inline noauto"]),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLytReplay.cpp"),
            Object(Matching, "Pack/RPSports/RPSportsCommon/RPSports_80206B24.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_80206E1C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSportsLytTitleBG.cpp"),
            Object(Matching, "Pack/RPSports/RPSportsCommon/RPSports_80209A58.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_8020A1A8.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_8020AF18.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_8020B340.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_8020B904.cpp", extra_cflags=["-inline", "noauto"]),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_8020DED4.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_8020F96C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPSportsCommon/RPSports_80212160.cpp", extra_cflags=["-inline", "noauto"]),
            Object(Matching, "Pack/RPSports/RPSportsCommon/RPSports_80213E14.cpp"),
        ],
    },
    {
        "lib": "RP",
        "mw_version": config.linker_version,
        "cflags": cflags_rp_pch,
        "progress_category": "tennis",  # str | List[str]
        "objects": [
            Object(Matching, "Pack/RPSports/RPTnsScene/RPTnsScene.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_8021462C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_80216810.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_802178E0.cpp"),
            Object(Matching, "Pack/RPSports/RPTnsScene/RPTns_80219F5C.cpp"),
            Object(Matching, "Pack/RPSports/RPTnsScene/RPTns_8021A5E4.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_8021A804.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_8021BB1C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_80220994.cpp"),
            Object(Matching, "Pack/RPSports/RPTnsScene/RPTns_80221664.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_80221908.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_80222B40.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_80225530.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_80227C3C.cpp"),
            Object(Matching, "Pack/RPSports/RPTnsScene/RPTns_802281FC.cpp"),
            Object(Matching, "Pack/RPSports/RPTnsScene/RPTns_8022870C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_80228DD8.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_8022A17C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_8022A988.cpp"),
            Object(Matching, "Pack/RPSports/RPTnsScene/RPTns_8022B438.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_8022B7D4.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_8022C4A4.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_8022EBA4.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_8022EEB4.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_8022F1EC.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_80230904.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_80230F74.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_8023198C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_80232118.cpp"),
            Object(Matching, "Pack/RPSports/RPTnsScene/RPTns_80232A20.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_80232A84.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_80233F68.cpp"),
            Object(Matching, "Pack/RPSports/RPTnsScene/RPTns_80234488.cpp"),
            Object(Matching, "Pack/RPSports/RPTnsScene/RPTns_802356E4.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_80235CD0.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_80237A28.cpp"),
            Object(Matching, "Pack/RPSports/RPTnsScene/RPTns_802383B4.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_802385EC.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_80238A18.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_80238FB4.cpp"),
            Object(Matching, "Pack/RPSports/RPTnsScene/RPTns_802392B8.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_8023964C.cpp"),
            Object(Matching, "Pack/RPSports/RPTnsScene/RPTns_8023A484.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_8023A7D4.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_8023BD9C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_8023C74C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_8023CF58.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_8023D650.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_8023D998.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_8023E50C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_8023EF24.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_8023F5BC.cpp"),
            Object(Matching, "Pack/RPSports/RPTnsScene/RPTns_8023F968.cpp"),
            Object(Matching, "Pack/RPSports/RPTnsScene/RPTns_80240008.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_80240138.cpp", extra_cflags=["-inline noauto"]),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_80240454.cpp", extra_cflags=["-inline noauto"]),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_80241D88.cpp", extra_cflags=["-inline noauto"]),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_80242828.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_80242CC4.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_80242FD8.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_8024326C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_802434B0.cpp"),
            Object(Matching, "Pack/RPSports/RPTnsScene/RPTns_802437EC.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_80244198.cpp"),
            Object(Matching, "Pack/RPSports/RPTnsScene/RPTns_80246EEC.cpp"),
            Object(Matching, "Pack/RPSports/RPTnsScene/RPTns_80247450.cpp"),
            Object(Matching, "Pack/RPSports/RPTnsScene/RPTns_802479CC.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_80248050.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_8024846C.cpp"),
            Object(Matching, "Pack/RPSports/RPTnsScene/RPTns_80248BB8.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_80249284.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_802499F8.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_8024AB30.cpp"),
            Object(Matching, "Pack/RPSports/RPTnsScene/RPTns_8024B0A4.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_8024B734.cpp"),
            Object(Matching, "Pack/RPSports/RPTnsScene/RPTns_8024C194.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_8024C450.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_8024DD74.cpp"),
            Object(NonMatching, "Pack/RPSports/RPTnsScene/RPTns_8024DFCC.cpp"),
        ],
    },
    {
        "lib": "RP",
        "mw_version": config.linker_version,
        "cflags": cflags_rp_pch,
        "progress_category": "baseball",  # str | List[str]
        "objects": [
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsbScene.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbBall.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsb_8024EE1C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsb_8024F1FC.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsb_802519F4.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsb_802528C4.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbField.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbFieldScore.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbAvatarAnim.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbFieldCloud.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbBat.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsb_802590E0.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsb_802597F4.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbCharacter.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsb_8025C2C8.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbBatAnim.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsb_8025EB90.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsb_8025F468.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbMotion.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsb_8025FF4C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsb_80260314.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsb_80263EE4.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsb_80264194.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsb_80265870.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsb_80268F8C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsb_8026A19C.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsb_8026D800.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsb_8026E62C.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsb_8026E8D4.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsb_8026ECCC.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsb_8026FA2C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsb_8026FED0.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbGame.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsb_802734E0.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsb_8027383C.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsb_802739E0.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsb_80274934.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsb_80274BA8.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsb_80275104.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsb_80275424.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsb_80275710.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbCommon.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsb_80277D0C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsb_80278CC0.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsb_8027A510.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsb_8027A8DC.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsbResults.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsb_8027B7A0.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsbVsGame.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsb_8027C2F0.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsb_8027D3EC.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbRangeBoard.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsb_80281024.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbAreaHit.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbRangeBoardData.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsb_802831B8.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsb_80283974.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsb_80283DD4.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbEnvironment.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbBatting.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsb_80287E04.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsb_80289ACC.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsb_8028A088.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsbGameResult.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbPIBbl.cpp"),
            Object(Matching, "Pack/RPSports/RPBsbScene/RPBsb_8028BFD0.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBsbScene/RPBsbGuide.cpp"),
        ],
    },
    {
        "lib": "RP",
        "mw_version": config.linker_version,
        "cflags": cflags_rp_pch,
        "progress_category": "golf",  # str | List[str]
        "objects": [
            Object(Matching, "Pack/RPSports/RPGolScene/RPGolScene.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolMain.cpp"),
            Object(Matching, "Pack/RPSports/RPGolScene/RPGolResourceManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolCameraManager.cpp"),
            Object(Matching, "Pack/RPSports/RPGolScene/RPGol_8028F424.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolMapObjBase.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolFieldManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolDrawManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolUtlMtx.cpp"),
            Object(Matching, "Pack/RPSports/RPGolScene/RPGol_80295CB0.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolUtlVec.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolMapObjTree.cpp",
                   extra_cflags=["-inline noauto"]),
            Object(Matching, "Pack/RPSports/RPGolScene/RPGolMapObjTreeWater.cpp"),
            Object(Matching, "Pack/RPSports/RPGolScene/RPGolMapObjTee.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolMapObjBall.cpp", extra_cflags=["-inline noauto"]),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolSimulateManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolCamera.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolCameraStatic.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolConfig.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolPlayer.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolPlayerManager.cpp"),
            Object(Matching, "Pack/RPSports/RPGolScene/RPGolMath.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGol_802a3a6c.cpp"),
            Object(Matching, "Pack/RPSports/RPGolScene/RPGolMathTrig.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolKCol.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolCameraTilt.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGol_802A79F8.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolClub.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGol_802AAD34.cpp"),
            Object(Matching, "Pack/RPSports/RPGolScene/RPGol_802AAF88.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGol_802AB388.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGol_802AC42C.cpp"),
            Object(Matching, "Pack/RPSports/RPGolScene/RPGol_802AD660.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGol_802ADB7C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolMapObjPin.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolCourseSelectScene.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGol_802AF8E8.cpp"),
            Object(Matching, "Pack/RPSports/RPGolScene/RPGol_802AFDD8.cpp"),
            Object(Matching, "Pack/RPSports/RPGolScene/RPGol_802B020C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolFukidasi.cpp"),
            Object(Matching, "Pack/RPSports/RPGolScene/RPGol_802B08A0.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolAvatar.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolPowerBar.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGol_802B4F2C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGol_802B5764.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGol_802B5C58.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGol_802B614C.cpp"),
            Object(Matching, "Pack/RPSports/RPGolScene/RPGol_802B697C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolMapObjMato.cpp"),
            Object(Matching, "Pack/RPSports/RPGolScene/RPGol_802B831C.cpp"),
            Object(Matching, "Pack/RPSports/RPGolScene/RPGol_802B8474.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGol_802B8568.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolWind.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGol_802BBEB4.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolLytGolf.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGol_802BF4F8.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGolLytScorecard.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGol_802C16A4.cpp"),
            Object(Matching, "Pack/RPSports/RPGolScene/RPGol_802C441C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGol_802C445C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGol_802C58D4.cpp"),
            Object(NonMatching, "Pack/RPSports/RPGolScene/RPGol_802C5B10.cpp"),
            Object(Matching, "Pack/RPSports/RPGolScene/RPGolLytExplanation.cpp"),
            Object(Matching, "Pack/RPSports/RPGolScene/RPGolMapObjMatoPin.cpp"),
            Object(Matching, "Pack/RPSports/RPGolScene/RPGol_802C7384.cpp"),
            Object(Matching, "Pack/RPSports/RPGolScene/RPGol_802C7660.cpp"),
        ],
    },
    {
        "lib": "RP",
        "mw_version": config.linker_version,
        "cflags": cflags_rp_pch,
        "progress_category": "boxing",  # str | List[str]
        "objects": [
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBox_802C7924.cpp"),
            Object(Matching, "Pack/RPSports/RPBoxScene/RPBoxMainGame.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxScene.cpp"),
            Object(Matching, "Pack/RPSports/RPBoxScene/RPBox_802CB9F4.cpp"),
            Object(Matching, "Pack/RPSports/RPBoxScene/RPBox_802CBE54.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxEffect.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBox_802CF94C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBox_802D4CB8.cpp"),
            Object(Matching, "Pack/RPSports/RPBoxScene/RPBox_802D5298.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBox_802D558C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBox_802DA574.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBox_802DAA84.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBox_802DC27C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBox_802DCA18.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBox_802DD1F0.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxStage.cpp"),
            Object(Matching, "Pack/RPSports/RPBoxScene/RPBox_802E0DD4.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBox_802E1B18.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxGlove.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBox_802E9774.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxSound.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxAvatar.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBox_802F56A4.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBox_802F5818.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxSandbagA.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBox_802F71B0.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBox_802F82C8.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxSandbagB.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxBall.cpp"),
            Object(Matching, "Pack/RPSports/RPBoxScene/RPBox_802FC7F8.cpp"),
            Object(Matching, "Pack/RPSports/RPBoxScene/RPBox_802FCA7C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBox_802FD228.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBox_802FE93C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBox_802FFE04.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBox_803001EC.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBox_803024C0.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBox_80303DB4.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBox_803048BC.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxPunch.cpp"),
            Object(Matching, "Pack/RPSports/RPBoxScene/RPBox_803057B8.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBox_80305BCC.cpp"),
            Object(Matching, "Pack/RPSports/RPBoxScene/RPBoxLytMessage.cpp"),
            Object(Matching, "Pack/RPSports/RPBoxScene/RPBox_80306A48.cpp"),
            Object(Matching, "Pack/RPSports/RPBoxScene/RPBox_80306A8C.cpp"),
            Object(Matching, "Pack/RPSports/RPBoxScene/RPBox_803073D0.cpp"),
            Object(Matching, "Pack/RPSports/RPBoxScene/RPBoxLytFTest.cpp"),
            Object(Matching, "Pack/RPSports/RPBoxScene/RPBoxLytPoint.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxLytGauge.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxLytEx.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBox_8030C014.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBoxScene/RPBoxLytLife.cpp"),
            Object(Matching, "Pack/RPSports/RPBoxScene/RPBox_80312BA8.cpp"),
        ],
    },
    {
        "lib": "RP",
        "mw_version": config.linker_version,
        "cflags": cflags_rp_pch,
        "progress_category": "bowling",  # str | List[str]
        "objects": [
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_80313028.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_80315998.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_8031641C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_80319C98.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowSwing.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_8031C388.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_8031EFE4.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_80320EFC.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_80323790.cpp", extra_cflags=["-inline off"]),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_80327F0C.cpp"),
            Object(Matching, "Pack/RPSports/RPBowScene/RPBow_80329350.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_80329658.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowActiveBall.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_8032ADD8.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_8032EA58.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowGlobalLaneManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_80330EBC.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_80330FE8.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowNpcManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowManagerContext.cpp"),
            Object(Matching, "Pack/RPSports/RPBowScene/RPBow_80332C24.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_80332D14.cpp"),
            Object(Matching, "Pack/RPSports/RPBowScene/RPBowPinSetter.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_803349E0.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_803363D0.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_803381DC.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_8033A558.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_8033B690.cpp"),
            Object(Matching, "Pack/RPSports/RPBowScene/RPBow_8033FD0C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowObstacleManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_80340C34.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_803433E4.cpp"),
            Object(Matching, "Pack/RPSports/RPBowScene/RPBow_8034656C.cpp"),
            Object(Matching, "Pack/RPSports/RPBowScene/RPBowPlayerLaneNpc.cpp"),
            Object(Matching, "Pack/RPSports/RPBowScene/RPBow_803475E4.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_80347D0C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_80348158.cpp"),
            Object(Matching, "Pack/RPSports/RPBowScene/RPBow_8034C1AC.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_8034C95C.cpp"),
            Object(Matching, "Pack/RPSports/RPBowScene/RPBowMotionBlur.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowBallReturnRack.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowBackgroundNpcManager.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_8034E974.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_8034F710.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_803501D8.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_80350F78.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_80351D58.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_80353214.cpp"),
            Object(Matching, "Pack/RPSports/RPBowScene/RPBow_803536C4.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_80353C8C.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBowTrajectoryGuide.cpp"),
            Object(NonMatching, "Pack/RPSports/RPBowScene/RPBow_803547A4.cpp"),
            Object(Matching, "Pack/RPSports/RPBowScene/RPBow_80354C78.cpp"),
            Object(Matching, "Pack/RPSports/RPBowScene/RPBow_80354CAC.cpp")
        ],
    },
]


# Optional callback to adjust link order. This can be used to add, remove, or reorder objects.
# This is called once per module, with the module ID and the current link order.
#
# For example, this adds "dummy.c" to the end of the DOL link order if configured with --non-matching.
# "dummy.c" *must* be configured as a Matching (or Equivalent) object in order to be linked.
def link_order_callback(module_id: int, objects: List[str]) -> List[str]:
    # Don't modify the link order for matching builds
    if not config.non_matching:
        return objects
    if module_id == 0:  # DOL
        return objects + ["dummy.c"]
    return objects


# Uncomment to enable the link order callback.
# config.link_order_callback = link_order_callback


# Optional extra categories for progress tracking
config.progress_categories = [
    ProgressCategory("nw4r", "NW4R"),
    ProgressCategory("egg", "EGG"),
    ProgressCategory("sdk", "RVL SDK"),
    ProgressCategory("rfl", "RVLFaceLib"),
    ProgressCategory("hbm", "homeButtonMiniLib"),

    ProgressCategory("kernel", "RPKernel"),
    ProgressCategory("system", "RPSystem"),
    ProgressCategory("graphics", "RPGraphics"),
    ProgressCategory("audio", "RPAudio"),
    ProgressCategory("utility", "RPUtility"),

    ProgressCategory("sports", "RPSportsCommon"),
    ProgressCategory("tennis", "RPTnsScene"),
    ProgressCategory("baseball", "RPBsbScene"),
    ProgressCategory("golf", "RPGolScene"),
    ProgressCategory("boxing", "RPBoxScene"),
    ProgressCategory("bowling", "RPBowScene"),
]
config.progress_all = False
config.progress_each_module = args.verbose
config.progress_use_fancy = True
config.progress_code_fancy_frac = 2500
config.progress_code_fancy_item = "skill points"
config.progress_data_fancy_frac = 100
config.progress_data_fancy_item = "stamps"

# Optional extra arguments to `objdiff-cli report generate`
config.progress_report_args = [
    # Marks relocations as mismatching if the target value is different
    # Default is "functionRelocDiffs=none", which is most lenient
    # "--config functionRelocDiffs=data_value",
]

if args.mode == "configure":
    # Write build.ninja and objdiff.json
    generate_build(config)
elif args.mode == "progress":
    # Print progress information
    calculate_progress(config)
else:
    sys.exit("Unknown mode: " + args.mode)

# fmt: on
