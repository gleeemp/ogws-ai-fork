# Notes from an AI-assisted fork

This fork of [doldecomp/ogws](https://github.com/doldecomp/ogws) (base: upstream `e5a4d369`, 2026-10-25) was
pushed forward by a fleet of AI coding agents working in parallel, with a deterministic gate that only accepts a
change when the rebuilt executable still hashes to retail. The code here is **AI-generated** and has not been
reviewed line by line by a human. It is published as a **reference**, not as a pull request: upstream's
[AI and LLM policy](../README.md#ai-and-llm-policy) does not accept LLM-written SDK code, and its maintainers decide what,
if anything, is useful to them.

Snapshot: **2026-12-23**. Numbers will be updated as the work continues.

## Progress

| | Matched | Linked (complete) |
| --- | --- | --- |
| Code | 80.01% (2,778,624 bytes) | 49.66% |
| Code, under the code rules | 78.56% (2,719,768 bytes) | |
| Data | 51.15% | 74.58% |
| Functions | 13,478 / 14,122 (95.44%) | |
| Units | | 835 / 1,189 |

"Matched" is objdiff's 100% per function. "Linked" means the unit is built as `Matching` in `configure.py` and the
linked `main.dol` is still byte-identical to retail (`config/RSPE01_01/build.sha1`). Every merge into this fork's
main branch was checked that way. "Under the code rules" counts only matched functions whose source also reads as
source: no members read by raw offset, no calls through hand-declared mangled names or raw vtable slots, no type
defined twice, no code that exists only to steer the compiler (see `AGENTS.md`, "Code rules profile"). The gap
between the two Code rows is cleanup work in progress.

By category (matched code / linked code / functions matched):

| Category | Matched code | Linked code | Functions |
| --- | --- | --- | --- |
| NW4R | 95.66% | 93.65% | 2,244 / 2,250 |
| EGG | 94.66% | 71.26% | 837 / 851 |
| RVL SDK | 99.99% | 92.66% | 2,866 / 2,868 |
| RVLFaceLib | 100% | 100% | 204 / 204 |
| homeButtonMiniLib | 100% | 100% | 132 / 132 |
| RPKernel | 89.83% | 71.39% | 533 / 545 |
| RPSystem | 98.31% | 76.25% | 351 / 353 |
| RPGraphics | 82.32% | 25.76% | 360 / 369 |
| RPAudio | 100% | 39.62% | 83 / 83 |
| RPUtility | 53.09% | 12.87% | 404 / 446 |
| RPSportsCommon | 65.07% | 6.81% | 1,084 / 1,197 |
| Tennis | 80.94% | 12.23% | 981 / 1,045 |
| Baseball | 82.40% | 19.98% | 1,208 / 1,271 |
| Golf | 66.18% | 6.41% | 898 / 994 |
| Boxing | 51.92% | 9.35% | 757 / 884 |
| Bowling | 32.68% | 5.57% | 536 / 629 |

What is left is mostly large functions: of the open functions, 27 are under 40 instructions, 236 are 40-150,
305 are 150-500 and 76 are larger. Small functions are 100% matched; functions over 150 instructions 71%.

## Ground rules the agents worked under

The rules themselves are `AGENTS.md`, which is in this repository. One thing it does not say: parts of the SDK, MSL and
MetroTRK were brought over from other public CC0 decompilations of the same libraries and adapted to this layout,
rather than written by a model, and upstream can take those from the original projects.

Assembly is used only where the original compiler cannot produce the function from C. [assembly.md](assembly.md) lists
every function that uses it.

## Findings that may help upstream

[matching.md](matching.md) has what the agents learned about the compiler, near misses, linking and tools. Each point
was confirmed by at least one function or unit matching once it was applied.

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
