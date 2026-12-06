# ogws (local fork) — rules for agents

A matching decompilation of the first Wii sports title, taken to 100%, (US revision 1, `RSPE01_01`), from the public `doldecomp/ogws`
project (CC0). This checkout is the workspace's local fork on branch `frame-vr/main`; `origin` is upstream and is
only fetched. Nothing here is pushed, published or offered upstream.

## Build

- The disc image is a symlink in `orig/RSPE01_01/` to the owner's copy under `~/frame-vr/discs/`. Never copy, move
  or commit it; `orig/*/*` and every `*.dol`/`*.elf`/`*.o` are ignored and must stay so.
- `python3 configure.py && timeout -k 10 1200 ninja`. A good build ends with `build/RSPE01_01/main.dol: OK` (the
  rebuilt executable hashes to the retail one, `config/RSPE01_01/build.sha1`) and prints the progress table.
- Progress per unit and function: `build/RSPE01_01/report.json` (objdiff's report). `build/tools/objdiff-cli`
  diffs one unit.

## What agents may decompile

Everything: the goal is the whole game at 100% (owner, 2026-12-05). Upstream's AI policy limits what upstream will
accept; this fork is never offered upstream, so it does not limit us. What stays:

- No leaked material of any kind (SDK sources, leaked symbols or headers, licensed-developer material). Debug
  information left in retail builds is fine. This matters more for the SDK and libraries, not less.
- Agents may change `src/`, `include/`, `config/RSPE01_01/` (splits, symbols) and `configure.py` (object list,
  Matching flags). Never `tools/`, `orig/` or the build's own scripts.
- A function counts as done only when objdiff reports it at 100% and `ninja` still ends with `main.dol: OK`. No
  inline or hand-written assembly as a way to match, and no edits to the comparison or the report tools. A function
  that cannot be matched without assembly is recorded as set aside, never counted.
- Match upstream's style: `docs/contributing.md`.
- The code stays local: nothing from this fork is published.

## Commits

One commit per unit or batch, naming its paths. Never commit `build/`, `orig/` or anything the build writes.
