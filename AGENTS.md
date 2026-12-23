# ogws (fork) — rules for agents

A matching decompilation of the sports title (US revision 1, `RSPE01_01`), forked from the public `doldecomp/ogws`
project (CC0) and taken towards 100%. Branch `frame-vr/main`; `origin` is upstream and is only fetched. The fork is
published as a reference only (see `docs/fork-notes.md`); nothing is offered upstream as a pull request.

Read all of this file: every section applies to every function you touch.

## Goal

A matching decomp, but the source is the real goal: C and C++ that the original developers could plausibly have
written, in the style of the library or game code around it. A match that needs code no developer would write is
worth less than an honest non-matching function, and it does not count here (see Fakematches).

- When several spellings compile to the same bytes, write the one that shows the meaning. Constants are the usual
  case: `1.0f / 60` or `(f32)(M_PI / 180)` rather than the folded literal, unless people write it as a decimal
  (`0.5f`, `0.1f`).
- Use the types, enums, classes and inlines that already exist. Look for earlier uses of a field before naming it,
  and declare a field in its class rather than reading `*(T*)((u8*)p + 0x40)`; a raw offset is a placeholder for an
  unknown type, not a style.
- Call functions by their C or C++ name: declare the class (with its virtual functions, in order) and call the
  method, the constructor, `delete` or `::operator new`. Never declare a mangled symbol (`__dt__...Fv`,
  `__ct__...`, `__nw__FUl`, `__vt__...`) by hand, and never call through `(*(void***)p)[n]`.
- Match upstream's style: `docs/contributing.md` (naming, includes, `// at 0x..` offset comments, Doxygen).

## Mindset

Work from evidence and doubt your own guesses. When a function stalls on a choice that nothing decides, leave it
non-matching with a `// TODO(fork): ...` that says what is left, and move on: evidence often turns up later in a
neighbouring function, another unit or another project. A wrong commitment is harder to undo than a TODO. Do not give
up early on a function that is still improving either. Report hard calls (ambiguous structure, a shaky name, a change
to a shared header) in your report or commit message instead of burying them.

## Evidence

In order of strength:

1. Names upstream already had: `config/RSPE01_01/symbols.txt` as upstream ships it and upstream's matched code.
2. Strings in the binary: assert and panic messages, `OSReport` text, file and resource names.
3. Source that matches another public decomp of the same library (NW4R, EGG, the SDK, MSL), for example
   `SMGCommunity/Petari`, `doldecomp/forecast`, `ACreTeam/cf-decomp`, `doldecomp/mkw`, `zeldaret/ss`. Take
   source-level facts from them (names, field order, control flow, whether an inline existed), never register,
   frame or scheduling details: their compiler versions and flags differ.
4. How a value is used: what it is passed to, compared with, set by; an allocation size names the type it holds.

Names that this fork or an earlier agent wrote (`fn_`, `unk`, `lbl_`, invented field names) are labels, not
evidence: do not cite them back as proof. A compiler explanation shows why a spelling compiles as it does, not that
the developers wrote it; use it to choose between spellings a person would write equally readily.

## Fakematches

A fakematch compiles to the same bytes but is clearly not what the developers wrote: pointless casts, temporaries
with no meaning, odd control flow, compiler tricks. Do not commit one. If only a fakematch matches, release the
function (restore the previous body, save the attempt, give the reason class).

- The gate refuses the clear cases in any added line: `asm`, `#pragma`, hand-declared mangled names, raw vtable
  casts, `PAD_STACK`, `volatile` locals, the forms R13, R17 and R18 below forbid.
- **The frame is not evidence.** A frame difference can be closed many ways, so a frame match says nothing about the
  source. If every instruction matches and only the frame or `r1` offsets differ, the function is "frame-only":
  release it with that reason. A frame that is too small usually means a missing inlined helper, not a missing local.
- **Choose the spelling that invents nothing.** A plain local beats a new helper; an existing helper beats a new one.
  An invented helper, struct or accessor must be one whose members belong together and that reads better, marked
  `// fabricated`.
- **Follow the file's own idioms.** A form no other function in the file or library uses is suspect.
- An assignment nested in a ternary or a compound assignment (`a -= (b = a * k);`) removes register copies and so
  matches far more often than developers wrote it: try the plain statements first and keep it only when nothing
  plain matches. Assigning inside an `if`/`while` condition is fine for a call or lookup tested against NULL or 0.
- **An accessor without a symbol is a hypothesis**: apply it at every site that touches the member. If any function
  gets worse, it is refuted; do not keep it only where it helps.
- **Permuter and m2c output are hints, not source.** Take the idea and write it as a person would.
- Temporary tricks (a `volatile` pad, a marker call, `#pragma dont_inline`) are fine for diagnosis; remove them
  before you measure anything else and before you finish.

## A high match is not correct code

objdiff ignores register names and scores a wrong offset as a small difference, so logic bugs hide in the last
percent: a wrong field offset or array index, a wrong mask bit or compare constant, a call to the wrong function,
swapped stores, a misplaced brace, the wrong stack local passed to a call, `MAX` for `MIN`. For every operand that
differs, check the data flow. Even 100% can hide one: objdiff does not score where a switch's jump-table entries
point, so a case label on the wrong body passes.

## Code rules profile

The fork follows the rule catalogue of the `game-decomp-code-rules` skill (rule numbers R1 and up). This section is
its project profile and overrides the skill where they differ.

- **What counts.** A function counts as matched only when objdiff reports 100% *and* it passes every [match] rule:
  R4 (no offset dereferences: `*(T*)((u8*)p + 0x40)`, `(*(T**)p)->x`, `*(T*)(*(u8**)p + 8)`), R13 (real classes:
  no calls through hand-declared mangled names such as `calc__11RPSysLayoutFv(p)`, no raw vtable slot calls, no
  stand-in classes whose virtuals are all `v0`..`vN` slots, cast onto an object to reach its vtable), R1 (a type is
  defined once, in its header: no second copy with a different body in a unit),
  R17 (no fake code: `volatile` locals or carriers, empty `if`/`else` blocks, bare `;` statements, `do { } while (0)`
  in a body, self-assignment, a lone `+ 0` / `* 1`, `PAD_STACK`) and R18 (no inline assembly in a C/C++ body).
  Byte-identical but failing is **MATCH-PENDING**: it is reported, not counted, and the workspace's gate refuses a
  batch whose own added lines put a 100% function in that state. Raw offsets are still fine as scaffolding in a
  function that does not match yet, and an old offset body that an honest fix brings to 100% lands as MATCH-PENDING
  for cleanup.
- **Exceptions.** When the bytes really need a form a rule forbids, write `// RULE-EXCEPTION: R17, <reason the
  bytes give>` inside the function. An exception bends a style rule; it never licenses fake code, and every one is
  reviewed.
- **ORIGINAL-ASM.** Functions the original wrote in assembly (upstream's `asm` paired-single math, for example) are
  listed apart and counted neither way.
- **Dialect.** Metrowerks CodeWarrior for the GameCube/Wii (`GC/2.7` to `GC/3.0a5.2` per library, see
  `configure.py`): C++98 without exceptions, `-enum int`; the SDK and C libraries are C. Write only what that
  compiler accepts.
- **Naming**: upstream's `docs/contributing.md`, which the Goal section points at. Placeholders `fn_XXXXXXXX`,
  `lbl_XXXXXXXX`, `unkXX` members and `UnkXXXXXXXX` types are open naming work (R7), not failures; never replace one
  with a confident invented name.
- **Unknown members.** Fill unknown gaps with upstream's `char unk10[0x14 - 0x10];` form, named by offset (R27).
  Padding named `pad`/`dummy` that only pushes known members into place is fake.
- **Relaxed.** R2 (every global declared once, in its header) is advisory while the owning unit of a `lbl_`/`fn_`
  symbol is undecompiled: a local `extern` of a placeholder is allowed, and moves to the header when the owner is
  matched. R33 (a header comment per function) is not required; upstream does not write them.
- **Order of work.** Free fixes (comments, layout) go in their own commit. Then each code-changing fix is followed by
  the per-function check and the byte check (`main.dol: OK`). A fix that breaks a match is reverted or reshaped,
  never kept.

## Matching workflow

- Draft with m2c for orientation only, never over the asm: read the asm in `build/RSPE01_01/asm/` and the matched
  code around it for style.
- Fix differences in this order: wrong referent (callee, global, literal), then the inlining and call set, then
  control flow, then the order of loads and stores, then instruction selection, then registers, then the frame.
  A function of the wrong size is a structure problem. Registers and the frame often fix themselves.
- The score is a guide, not the goal: a change that fixes something earlier in that order can lower it. Keep it when
  the asm explains it and it invents nothing; note both scores in the TODO.
- One change at a time, then recompile: small changes move registers and scheduling elsewhere.
- Use a tool (Python, a shell) for offsets, sizes and hex arithmetic.
- Only registers or order differ: check the table in `docs/matching.md` first. Add a cause there when you find a new one.

## Comments in source

- `// TODO(fork): ...`: a known problem, a guess to check, or what is left to match. Delete it when it is no longer
  true.
- `// fabricated`: a name, helper or struct invented with no evidence, to make the code compile or read.
- `// @bug ...`: a bug in the original code (upstream's form).
- Field offsets: `// at 0x1EC`, as upstream.

Reasoning and evidence go in the commit message or the report, not in long comments.

## Build

- The disc image is a symlink in `orig/RSPE01_01/` to your own copy. Never copy, move or commit it; `orig/*/*`
  and every `*.dol`/`*.elf`/`*.o` are ignored and must stay so.
- `python3 configure.py && timeout -k 10 1200 ninja`. A good build ends with `build/RSPE01_01/main.dol: OK` (the
  rebuilt executable hashes to the retail one, `config/RSPE01_01/build.sha1`) and prints the progress table.
- Progress per unit and function: `build/RSPE01_01/report.json` (objdiff's report). `build/tools/objdiff-cli`
  diffs one unit: compile that unit and diff a single symbol in about 0.2 s, against minutes for a full `ninja`,
  so the throughput comes from that loop.

## What agents may change

The whole game is in scope. What stays:

- No leaked material of any kind (SDK sources, leaked symbols or headers, licensed-developer material). Debug
  information left in retail builds is fine. This matters more for the SDK and libraries, not less.
- Agents may change `src/`, `include/`, `config/RSPE01_01/` (splits, symbols) and `configure.py` (object list,
  Matching flags). Never `tools/`, `orig/` or the build's own scripts.
- A function counts as done only when objdiff reports it at 100%, `ninja` still ends with `main.dol: OK`, it is not
  MATCH-PENDING (Code rules profile), and the code follows the Fakematches rules. No edits to the comparison or report tools.

## Commits

Never rebase, even where a skill says to: merge the main branch into the lane branch instead.


One commit per unit or batch, naming its paths. Never commit `build/`, `orig/` or anything the build writes.

## Sources of these rules

Adapted from the agent guides of `stuffed9/wrbs-decomp` (`CLAUDE.md`) and `doldecomp/sms` (`AGENTS.md`), both CC0; what
the work found is in `docs/matching.md`.
