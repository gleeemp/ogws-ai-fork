# Equivalent tier

C in this folder is **behaviour-equivalent** to the original code, not byte-matching. It is a third state a function
can be in, beside matched and open:

- **matched**: the source compiles to the same bytes as retail. The only state the game's own build links.
- **equivalent**: this folder. Clean C for one function, compiled with the game's compiler and shown by a
  differential harness to end every trial the way retail's code ends it: same return registers, same writes to the
  same objects with the same values, same calls with the same arguments, over a fixed-seed set of random inputs.
  Tested, not proven.
- **open**: neither.

The point is the functions the matching path could not close: a function that three matching runs released leaves that
path, and instead of a fourth run it gets hand-written C here, from the disassembly and a decompiler's draft, and the
harness decides. The tier is cheap for these because the harness answers "does it behave" instead of "is it the same
bytes", and the code reads as source: real types and members, loops, no pointer arithmetic where a field exists.

## The build is untouched

`equiv/` is not in `configure.py` and no object of it is linked. The matching build, its units and `main.dol` are the
same with or without this folder: nothing here can break the retail hash, and nothing here is a match. Merging an
equivalent function back into `src/` would make the build differ from retail, so it stays a separate record until a
port needs the behaviour.

## `equiv.tsv`

One row per certified file, tab-separated:

| column | what it holds |
| --- | --- |
| `function` | the function's symbol name, as the unit's object spells it |
| `unit` | the unit the function belongs to, the way the build report names it, without the module prefix |
| `tier` | `EQUIVALENT`; a row is only written on that verdict |
| `trials` | how many trials the verdict came from |
| `untested` | why a trial could not be compared (`-` when every trial ran): a paired-single instruction, a privileged one, a fault on a pointer the trial itself invented. A reason here is never a pass |
| `file` | the source in this folder |
| `commit` | the commit that added the file |
| `coverage` | the percentage of the function's retail instructions the verdict's trials executed; a row is only written at 90% or more (`--min-coverage`) |

A verdict counts only the code the trials reached. The harness says how much of the retail function it executed,
and a run whose trials agreed but walked less than the threshold prints `UNPROVEN` instead of `EQUIVALENT`: a body
behind a branch no trial took was never compared, so a difference there would have certified nothing. A row whose
function comes out `UNPROVEN`, `NOT EQUIVALENT` or `UNTESTED` on a fresh run does not belong in this table; the
report of the ticket that dropped it says which, and why.

## Re-checking a row

The harness is `equiv_test.py` in the matching tooling, which is not part of this repository (`<kit>` below). It needs a PowerPC emulator, so it runs from a venv rather than
the system Python:

    python3 -m venv <venv>
    <venv>/bin/pip install unicorn==2.1.4
    <venv>/bin/python <kit>/packs/decomp/equiv_test.py <function> --candidate equiv/<unit>/<function>.c --trials 100

From the workspace root, since a relative path resolves there (`repos/<game>/equiv/...` is this checkout's file; an
absolute path also works):

    <venv>/bin/python <kit>/packs/decomp/equiv_test.py <function> --candidate repos/<game>/equiv/<unit>/<function>.c --trials 100

A function whose branches need starting memory or per-call stub behaviour has a setup file beside its body,
`<function>.setup.json`; pass it for the row to reproduce:

    <venv>/bin/python <kit>/packs/decomp/equiv_test.py <function> --candidate repos/<game>/equiv/<unit>/<function>.c \
        --trials 100 --setup repos/<game>/equiv/<unit>/<function>.setup.json

The verdict is one line: `EQUIVALENT n/N coverage NN%`, `UNPROVEN` with the share it compared, `NOT EQUIVALENT` with
the first trial that differs and how, or `UNTESTED` with the reason. `--min-coverage P` moves the threshold a verdict
has to reach (default 90). Re-run a row after a change to its file; a row whose verdict is no longer `EQUIVALENT` at
or above the threshold does not belong in `equiv.tsv`.

## Files without a row

A `.c` file here with no row in `equiv.tsv` is not certified: treat it as a draft.

## What a row does not say

- It is not a match: the bytes differ, by design.
- It is behaviour on the trials tried, not proof for every input. A body the trials never exercise a path of can still
  be wrong there - which is what the `coverage` column measures, and why a shallow verdict is `UNPROVEN` and not a
  row. The trials' arguments and data are the harness's own invention: it cannot satisfy a guard on a value it does
  not know about, so a function whose first branch tests a byte of a structure it fabricates stays below the
  threshold however correct its C is.
- An object is compared by its retail identity: a name the map cannot place needs the harness's `--alias` argument,
  and two literals of the same bytes in the same section are one object. A `NOT EQUIVALENT` line that names a global
  is worth reading before believing it.
- A function whose unit's types are a later revision than retail's cannot be certified by any body: a clean body
  stores at the wrong offsets and the harness reports the first one. `l2c_init` is such a case, so it is in this
  folder but has no row.
