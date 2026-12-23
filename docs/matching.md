# Matching guide

What this fork learned about matching this game's code with its compiler: how to read a difference, how to find a cause
that many functions share, and what linking a unit needs. Function names are examples to look up in the source. The
rules for what may be committed are in [../AGENTS.md](../AGENTS.md).

## When a function is almost there

First fix what is wrong earlier: the callee, global or literal, then inlining, then control flow. A function of the
wrong size has a structure problem. When every instruction is right and only registers or order differ, look here
before trying declaration orders:

| Retail shows | Cause and fix | Example |
| --- | --- | --- |
| `lwz r12, X(obj)`, `lwz r12, Y(r12)`; ours uses r4-r6 | A real virtual call. Use the class: X = 0x44 is `RPGrpModel`, X = 0x68 is `RPGrpModelAnm`. Otherwise a base of X bytes and a derived class with the virtuals; the first slot is at 8 | `fn_802DEDDC` |
| `li rX, -1` one store late, or one pair swapped in a long run of stores | A short `for` loop the compiler unrolled. Write the loop | `fn_801F67CC`, `fn_801E72D0` |
| Scratch registers skip r5, r6 or r7 | The function passes its own extra parameters on. Add them only when the callers set them | `fn_80216B98` |
| Loads around a table or float in another order | The `.rodata` or `.sdata2` extern lacks `const` | `fn_80206030` |
| One value in the neighbouring register, or a compare that loads its sides in the other order | It was read through an inline getter. Use the getter at every site of the file | `fn_801FAF28`, `fn_802DC27C` |
| One callee-saved register off by one everywhere | A block was an inline helper: `static inline`, results by reference | `fn_802B2F90` |
| Two float registers swapped around a compare with zero | The helper holds `f32 zero = 0.0f` | `fn_802B4474` |
| Matrix columns loaded z, y, x and stored in order | An inline `SetColumn(p, x, y, z)`: arguments are evaluated last to first | `fn_802B36EC` |
| Swapped float registers in a vector | Build it with its constructor | |
| Two operands of one `fadds` or `fmuls` swapped, or a sum read first | Operand order, or a value named before the store | `fn_8024BD18` |
| A constant one bit from the literal | A folded product: `0.3f * 8.3f`, not `2.49f` | `fn_802B1AA4` |
| `(v - lo) / (hi - lo)` then `(hi - lo) * x + lo`, with the constants loaded before the call | An inline remap with a power curve. Constants passed as arguments stay unfolded and load first. Write `Curve(v, lo, hi, outLo, outHi, power)` once and use it at every site | `fn_802B5808` |
| One reload of the low bound at the end of a clamped result | The last step is its own inline: `LimitLow(result, low)`, not a `? :` in the caller | `fn_802B58D8` |
| The same table scan in many functions, each one register off | One inline lookup that returns the entry: `FindShot(id)` as a `for` loop with a `return` inside | `fn_80277340` |
| Only the frame size differs, by 0x20 | A scratch `f32 q[4]` is really a 3x4 matrix (0x30 bytes): the callee writes a matrix, so type it `MTX34` | `fn_8027685C` |
| `fcmpu x, 0.0f` with the value on the left | A truth test: `if (send)`. `send != 0.0f` puts the constant on the left | `fn_8032E71C` |
| A flag from a compare sits in the wrong callee-saved register | `BOOL near = a < b;`, not `bool` | `fn_8029B43C` |
| Two reads of `p->mMember.field` take swapped scratch registers | The member object is read through an accessor: `p->getFrameCtrl().mEndFrame` | `fn_80307F54` |
| One plain store of a member, late or in another register | A setter: `SetDistance(d)` | `fn_802F2440` |
| Two calls joined by an operator run in the other order | No locals: call both inside the expression, the right operand runs first | `fn_8022BC38` |
| A constructor stores one constant into an array element by element from a kept base | Seventeen plain statements, not a loop | `fn_802B0120` |
| A member is loaded again where retail keeps the first load (or the other way round) | One of the two getters is `const` and the other is not: a `const` load is never reused for a plain one. Change the method in the header | `Unk803CA910::VF_0x0C` |
| `system_halt("eggX.h", 119, "range > 0.f")` inside a scene function | A setter or getter of that engine header, inlined with its assert. Write it there under `#line`, never by hand at the call | `fn_8027896C` |
| `x != angle`, the 0 to 180 check, `SinCosFIdx`, `sin / cos` into the next member | `EGG::Screen::SetFovy(angle)`; the "layout" object is a screen | `fn_80319C98` |
| A saved register holds the address of a stack struct across a call | The struct is a temporary inside the call's argument list, not a named local | `Unk803CA910::VF_0x0C` |
| `frsp` between a clamp and its use | The clamp wrote the global itself and the call read the global again; no local | `fn_8027896C` |
| Callee-saved registers in another order around a `u16` id | The getter returns a wider integer than the member | `fn_801D9E50` |
| r30 and r31 swapped between two locals | Declare the one assigned later before the other, or choose with `? :` instead of `if`/`else` | `fn_8026F0B4` |
| An index is masked or copied once more than in retail | A `u16` or `u8` local that was `u32` | `fn_80308024` |
| A pair of vectors 4 bytes too high on the stack | Two named vectors, not `VEC3 v[2]` (24 bytes, so 8-aligned) | `fn_80319C98` |

A better score is not proof. `fn_80220BB0` reaches 100% with two invented parameters that its callers never set, so it
stays open. `fn_802780E4` matches with a helper that breaks the same
expression a few lines earlier, so that helper was not the original one either.

## More compiler behaviour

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
- Hand-written destructors rarely survive a real class: a base with a virtual destructor makes the compiler emit
  retail's destructors, their null checks and the `@N@` thunks. One null check too few means one class too few in the
  hierarchy.
- `andc` comes from `value > 0`, `or` from `value != 0` after `neg`.

## Linking a unit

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

## Finding a cause that many functions share

This moved the count faster than working through functions one at a time:

1. Sort the open functions by kind of difference: registers only, order only, same length, length off.
2. Print about 20 of one kind and look for a repeated shape.
3. Solve one by hand.
4. Script the fix, try it on every open function in a scratch copy, and list what improves.
5. Read each hit, keep the plausible ones, rebuild, and compare every function's score with the build before.

On 2026-12-22 real virtual calls gave 9 functions this way, a search over single plain edits 4, `const` 3, and real
loops 2, all from functions that had been put aside as register differences.

Other sources that paid, best first: identical functions inside the binary, other public decompilations of the same
libraries, a sibling game on the same engine (see the credits in [fork-notes.md](fork-notes.md)), and correcting file
splits before matching what is in them.

## After one match, look sideways

A function that falls to a new helper has siblings. The four golf clubs shared one curve: two hits from a permuter
gave the helper, and the helper gave ten functions. The baseball table scan gave seven in one file. So:

1. Name what the probe found (an inline, a getter, a type), and look for the class that already owns it.
2. Search the tree for the same shape, open or matched, and use the one helper everywhere it occurs.
3. List the asserts: each one names a header, a line and an expression, so it names the inline that stood there and
   every function that used it. One pass over them gave three engine setters and three functions.
4. Remove a private view of a class (`struct Unk..._Player`) when the real class has the accessor.

## Tools

- Byte-identical "twins" are common: over a thousand open functions had a matched function with identical bytes
  elsewhere (many trivial destructors). Copying the twin's source first is cheap.
- [decomp-permuter](https://github.com/simonlindholm/decomp-permuter) drives MWCC under wibo correctly, but its C
  front end rejects the C++ in `src/Pack`, `src/nw4r` and much of `src/egg`, so it only helps the plain-C units.
  For C++ this fork used its own small permuter: tree-sitter parses the function, only edits a person could have
  written are tried, and the unit is compiled with its own command line.
  Note that most `.c` units under `src/revolution` and `src/MSL` are built with `-lang=c++` here; only MetroTRK is
  plain C. A trial on 12 near-miss C functions (about 3 hours on 9 threads, 20k to 76k iterations each) gave one
  clean match (`__less_dec`); permuter "zero" scores still need an objdiff check, since some only reach 100% by
  changing behaviour. Worth it on demand for functions under about 40 instructions, not as a standing pass.
- Other people's public forks of upstream hold unmerged work: 36 branches were checked function by function and
  35 functions plus one linked unit were taken (credited in [fork-notes.md](fork-notes.md)). Most branches gave nothing usable here: their
  matches sat on header rewrites that break other units, on `asm` bodies, or on units this tree does not split.
- Other Wii decompilations share the libraries. Their decomp.dev reports show 260 functions open here (219 of the
  229 open Revolution SDK functions, plus NW4R and EGG) matched at the same size in at least one of
  `ACreTeam/cf-decomp`, `SMGCommunity/Petari`, `SMGCommunity/Garigari`, `doldecomp/forecast`,
  `yannicksuter/mscharged-decomp`, `koopthekoopa/wii-ipl`, `projectPiki/pik1wii`, `projectPiki/pik2wii` and others. Those are being checked here one by one; what
  matches is credited in fork-notes.
