# Notes from an AI-assisted fork

This fork of [doldecomp/ogws](https://github.com/doldecomp/ogws) (base: upstream `e5a4d369`, 2026-10-25) was
pushed forward by a fleet of AI coding agents working in parallel, with a deterministic gate that only accepts a
change when the rebuilt executable still hashes to retail. The code here is **AI-generated** and has not been
reviewed line by line by a human. It is published as a **reference**, not as a pull request: upstream's
[AI and LLM policy](../README.md#ai-and-llm-policy) does not accept LLM-written SDK code, and its maintainers decide what,
if anything, is useful to them.

Snapshot: **2026-12-22**. Numbers will be updated as the work continues.

## Progress

| | Matched | Linked (complete) |
| --- | --- | --- |
| Code | 71% (2,465,796 bytes) | 42.68% |
| Code, under the code rules | 69.67% (2,411,976 bytes) | |
| Data | 50.42% | 73.05% |
| Functions | 12,889 / 14,121 (91.28%) | |
| Units | | 707 / 1,160 |

"Matched" is objdiff's 100% per function. "Linked" means the unit is built as `Matching` in `configure.py` and the
linked `main.dol` is still byte-identical to retail (`config/RSPE01_01/build.sha1`). Every merge into this fork's
main branch was checked that way. "Under the code rules" counts only matched functions whose source also reads as
source: no members read by raw offset, no calls through hand-declared mangled names or raw vtable slots, no type
defined twice, no code that exists only to steer the compiler (see `AGENTS.md`, "Code rules profile"). The gap
between the two Code rows is cleanup work in progress.

By category (matched code / linked code / functions matched):

| Category | Matched code | Linked code | Functions |
| --- | --- | --- | --- |
| NW4R | 95.66% | 90.42% | 2,244 / 2,250 |
| EGG | 93.37% | 62.29% | 829 / 851 |
| RVL SDK | 99.99% | 88.43% | 2,866 / 2,868 |
| RVLFaceLib | 100% | 100% | 204 / 204 |
| homeButtonMiniLib | 100% | 100% | 132 / 132 |
| RPKernel | 81.21% | 63.96% | 522 / 545 |
| RPSystem | 96.89% | 49.53% | 350 / 353 |
| RPGraphics | 81.63% | 25.76% | 358 / 369 |
| RPAudio | 100% | 39.62% | 83 / 83 |
| RPUtility | 45.62% | 5.82% | 383 / 446 |
| RPSportsCommon | 46.57% | 0.16% | 976 / 1,197 |
| Tennis | 46.95% | 0.23% | 842 / 1,045 |
| Baseball | 56.59% | 0.80% | 1,094 / 1,270 |
| Golf | 55.17% | 1.32% | 832 / 994 |
| Boxing | 38.16% | 0.48% | 675 / 884 |
| Bowling | 23.78% | 0.83% | 499 / 629 |

What is left is mostly large functions: of the open functions, 100 are under 40 instructions, 582 are 40-150,
464 are 150-500 and 86 are larger. Small functions are 99% matched; functions over 150 instructions 58%.

## Ground rules the agents worked under

The rules themselves are `AGENTS.md`, which is in this repository. One thing it does not say: parts of the SDK, MSL and
MetroTRK were brought over from other public CC0 decompilations of the same libraries and adapted to this layout,
rather than written by a model, and upstream can take those from the original projects.

Assembly is used only where the original compiler cannot produce the function from C. [assembly.md](assembly.md) lists
every function that uses it.

## Findings that may help upstream

These are compiler and toolchain behaviours the agents ran into repeatedly. Each was confirmed by at least one
function or unit matching once it was applied.

### Matching functions (MWCC as configured here)

- Stack arrays are 8-aligned only when their size is a multiple of 8.
- A member declared `T**` where retail indexes it inline is usually `T* arr[N]`; one header fix can match several
  functions at once.
- A retail function with a C name needs `extern "C"`, or it mangles and objdiff never pairs it.
- objdiff pairs by symbol name: a `symbols.txt` name that C++ cannot produce (wrong length prefix) must be fixed
  first.
- Each nested `if (this != NULL)` in a destructor adds one `beq`; count the target's branches to get the nesting.
- An adjustor thunk is inlined when it calls a same-unit function directly; going through a function pointer keeps
  the 8-byte thunk.
- An array scan over `[base, end)` that tests `end - 1` first is `while (--p >= base)`, not a do-while.
- Calls through a real class with virtual functions match where a raw `(*(void***)p)[n]` cast leaves the vtable in
  the wrong register. A polymorphic object's first virtual slot is at vtable offset 8.
- Array `new` allocates `elemSize * count + 0x10`; `new u8[size]` plus `__construct_new_array` reproduces it.
- Unrolled stores into an array member must be written in retail order: the base is reloaded after each store.
- A near miss with two registers swapped is often a missing inline helper: write the repeated steps as a small inline
  function whose parameters are in the order retail evaluates them. A vector built through its constructor and a member
  read into a named local before a store fix the same kind of difference.
- Hand-written destructors rarely survive a real class: a base with a virtual destructor makes the compiler emit
  retail's destructors, their null checks and the `@N@` thunks. One null check too few means one class too few in the
  hierarchy.
- `andc` comes from `value > 0`, `or` from `value != 0` after `neg`.
- When a function plateaus, the order to close it is `AGENTS.md`'s: wrong referent, then the inlining and call set,
  then control flow, and only then registers and scheduling. A function of the wrong size is a structure problem.

### Linking units (a 100% unit still has to link)

- objdiff scores per function and pairs by name, so a unit can be 100% and still fail the hash. Compare
  `nm -n build/RSPE01_01/obj/<unit>.o` with `nm -n build/RSPE01_01/src/<unit>.o` and the section sizes from
  `readelf -SW` before flipping a unit to `Matching`.
- Function order in the object depends on the compiler and flags: `GC/2.7` with `-inline deferred` emits functions
  in reverse source order; `GC/3.0a5.2` with `-ipa file` keeps source order. Reordering the source fixed several
  units with no code change.
- `.data`/`.sdata` follow declaration order; `.bss`/`.sbss` come out reversed. A zero-initialised scalar goes to
  `.bss` even where retail has it in `.sdata`: write the retail bytes literally.
- The MSL C units whose retail slices carry `extab`/`extabindex` (`buffer_io`, `file_io`, `mbstring`, `direct_io`,
  `mem`, `FILE_POS`) link with `-Cpp_exceptions on` for that object.
- `mwldeppc` places `DECL_WEAK` functions in reverse declaration order.
- A `__sinit_` function sits after the last function of its file, so each `.ctors` entry marks where a source file
  ends. A split that puts code of one file into two units shows up as an initialiser that builds another unit's data.
- With `-inline deferred`, static locals take their `.bss` space in source order while functions are emitted in reverse.
- `__arraydtor$N` is numbered by the compiler, so a header change can rename it in units nobody touched; `symbols.txt`
  then needs the new number.
- A `.text` longer than the retail slice means the source file holds functions retail places in another unit; the
  split has to change before the unit can link.
- `undefined: '<symbol>'` when flipping a unit means its data was never decompiled, or the data belongs to another
  unit that is not linked yet (for example `l2cb` lives in `l2c_utils`).
- Every data-section boundary in `splits.txt` must be 8-byte aligned or `mwldeppc` dies in `ELF_gen.c`; `.ctors`
  keeps 4-byte boundaries.

## Tooling notes

- Byte-identical "twins" are common: over a thousand open functions had a matched function with identical bytes
  elsewhere (many trivial destructors). Copying the twin's source first is cheap.
- [decomp-permuter](https://github.com/simonlindholm/decomp-permuter) drives MWCC under wibo correctly, but its C
  front end rejects the C++ in `src/Pack`, `src/nw4r` and much of `src/egg`, so it only helps the plain-C units.
  Note that most `.c` units under `src/revolution` and `src/MSL` are built with `-lang=c++` here; only MetroTRK is
  plain C. A trial on 12 near-miss C functions (about 3 hours on 9 threads, 20k to 76k iterations each) gave one
  clean match (`__less_dec`); permuter "zero" scores still need an objdiff check, since some only reach 100% by
  changing behaviour. Worth it on demand for functions under about 40 instructions, not as a standing pass.
- Other people's public forks of upstream hold unmerged work: 36 branches were checked function by function and
  35 functions plus one linked unit were taken (credited below). Most branches gave nothing usable here: their
  matches sat on header rewrites that break other units, on `asm` bodies, or on units this tree does not split.
- Other Wii decompilations share the libraries. Their decomp.dev reports show 260 functions open here (219 of the
  229 open Revolution SDK functions, plus NW4R and EGG) matched at the same size in at least one of
  `ACreTeam/cf-decomp`, `SMGCommunity/Petari`, `SMGCommunity/Garigari`, `doldecomp/forecast`,
  `yannicksuter/mscharged-decomp`, `koopthekoopa/wii-ipl`, `projectPiki/pik1wii`, `projectPiki/pik2wii` and others. Those are being checked here one by one; what matches is credited below.

## Using this as a reference

- Upstream base: `e5a4d369`. `git diff e5a4d369 -- src/<path>` shows what changed for any unit.
- The fork is one commit on top of that base. The reason a near miss stayed open is in a `TODO(fork)` comment at the
  function.
- Style follows `docs/contributing.md` where the agents managed it; expect raw offsets, placeholder names
  (`fn_XXXXXXXX`, `lbl_XXXXXXXX`) and thin documentation in game code.

## Credits: work taken from other forks

Functions in this fork that were matched from another person's public fork of the same upstream project, taken with
adaptation (names, headers and helpers changed to fit this tree). Nothing here is offered upstream.

- **GibHaltmannKill**, `Tokaroy/ogws` branch `nw4r-ef` (`a807c2c2`) and `Luminyx1/ogws` branch `nw4r-ef`
  (`f8c271e5`, the same commits): 28 functions in `nw4r/ef` — `ef_drawdirectionalstrategy` (24), including
  `DrawDirectionalBillboard`, `CalcRotate` and `CalcLocalTransform`; `ef_drawbillboardstrategy` (3, `DrawYBillboard`,
  `DrawDirectionalBillboard`, `DrawNormalBillboard`); `ef_particlemanager::Calc` (1). `ef_particlemanager` is linked
  as `Matching`; the `ef_drawbillboardstrategy` link was refused (our object still lacks the five `CalcAhead_*`
  functions retail keeps in that unit).
- **Chloe**, `akiramusic000/ogws` branch `match-axfx` (`9f02c5c0`): 5 functions — `AXFXReverbHiExp` 9/9,
  `AXFXReverbHiExpDpl2` 9/9, and `AXFXChorusExpSettings` and `__CalcLFO` in `AXFXChorusExp` (4/7; the fork's
  `AXFXChorusExpCallback` scored below ours and was not taken).
- **Texline666**, `Tanline666/ogws` branch `sports-common-misc` (`2359475c`): `RPGrpRenderer::StartDebugDraw`.
- **GibHaltmannKill**, `Tokaroy/ogws` branch `rp-snd` (`0a8550ae`, the same commit as `Luminyx1/ogws` `rp-snd`):
  `RPSndAudioMgr::openArchiveRP` (the archive is set up from the read buffer, not from the path).

## Credits: work taken from other projects

All of these are public CC0 projects. "Matched with" means the function was ported or corrected by reading that
project's source, with names, headers and helpers adapted to this tree.

- doldecomp/forecast, commit `92a5782`: 5 functions (`btm_initiate_rem_name`, `btm_process_remote_name` in
  `BTE/btm_inq`; `GXSetTevColor`, `GXSetTevColorS10`, `GXSetTevKColor` in `GX/GXTev`; `__GXSetTmemConfig` in
  `GX/GXTexture`), and later functions matched with it in `MTX/mtx`, `GX/GXFifo`, `GX/GXTexture`, `MSL/alloc`,
  `MSL/wprintf` and the MetroTRK processor files.
- ACreTeam/cf-decomp, commit `ecef279`: 8 functions (`gap_config_cfm` in `BTE/gap`; `btm_pm_proc_mode_change` in
  `BTE/btm_pm`; `hidh_l2cif_data_ind`, `hidh_conn_initiate` in `BTE/hidh_conn`; `PORT_DataInd`, `PORT_PortNegInd` in
  `BTE/port`; `WPADiRetrieveChannel` in `WPAD`).
- Nikman800/wiiplay, commit `abd0cbf`: the largest source, about 185 functions in 64 units matched with it.
  - EGG `gfxe`: `eggLightObject`, `eggLightTexture`, `eggShadowTexture`, `eggModelBoundingInfo`, the post effects and
    draw paths.
  - NW4R: `ef_drawsmoothstripestrategy`, `ef_drawstripestrategy`, `ef_drawdirectionalstrategy`, `ef_animcurve`, the
    `emform` shapes and `lyt_window`.
  - Revolution SDK: `WPADHIDParser`, `KPAD`, `GX` (`GXInit`, `GXFifo`, `GXMisc`, `GXTev`, `GXTexture`), `VI`, `SIBios`,
    `mem_expHeap`, `NWC24`, `VF`, `AXFXChorusExp` and part of `MTX/mtx`.
  - The shared game engine: `RPKernel`, `RPGraphics`, `RPSystem` and `RPAudio`.
  - MSL (`alloc`, `ansi_fp`, `printf`, `strtold`, `wprintf`) and MetroTRK.
- hotlandsoftware/wii-news-channel, commit `128e3ff`: about 35 functions in 19 units matched with it, in the Bluetooth
  stack (`btm_acl`, `btm_inq`, `btm_sco`, `btu_hcif`, `l2c_link`, `l2c_main`, `rfc_ts_frames`, `bte_main`), `GX`,
  `MSL/printf`, `MSL/wprintf` and MetroTRK.
- akiramusic000/Rhae and SMGCommunity/Petari: a few functions in `eggG3DUtility`, `VF`, `rfc_mx` and `MSL/alloc`.
