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
| A load earlier than ours: above `stw r31` in the prologue, above a store, or before a `li` | The parameter it reads through is `const T*`. Loads from `const` objects move above stores, plain ones never do; a `const` alias or cast in the body often does nothing | `fn_801D71E0`, `fn_80347638` |
| The same early load, but the pointer must stay writable | The member is read through an inline `GetX() const` | `fn_8029BE40` |
| The zero of a loop counter mixes with the zeros stored before the loop | Declare the counter in the `for` | `fn_801FC378` |
| State, next, last, previous, timer, last timer, counter in a row, updated once a frame | `RPUtlStateBase<Enum>`: `Calc(1.0f)`, `Reset(state)`, `Clear()`. With an integer type the compare loads its sides in the other order | `fn_801F4A98` |
| A vector copied with one member changed, its loads bunched | Copy the whole vector, then change the member | `fn_803466B0` |
| A new object and `this` in each other's saved register | The allocation and its field stores are an inline create function | `fn_80274F84` |
| Loads around a table or float in another order | The `.rodata` or `.sdata2` extern lacks `const` | `fn_80206030` |
| A value in writable `.sdata`, read by one function only, is loaded above a store | A tuning value declared inside the function: `static f32 sSpeed = 3.0f;`. At file level it loads late; as `const` it loads early but moves to `.sdata2`. Do not declare the extern `const` | `fn_802607C4`, `fn_80275810` |
| The same for a name or a name table in `.sdata` | `static const char* sNames[] = {"a", "b"};` inside the function, not `const char* const` | `fn_801F27E8` |
| In a loop, `add rX, this, i * 4` before a call, and one more saved register | The function is a real constructor of a class with array members: `mpModels[i] = Construct(...); mpModels[i]->f();` | `RPBoxStagePair` |
| The resource manager is loaded before the call that makes the argument | Name it first: `RPGrpModelResManager* pMgr = RPGrpModelResManager::GetCurrent();` | `fn_801F27E8` |
| A counted loop's setup survives around one step, constants in saved registers | A loop over a one-entry table: an 8-byte `.sdata` slot can hold one pointer | `fn_802E071C` |
| One value in the neighbouring register, or a compare that loads its sides in the other order | It was read through an inline getter. Use the getter at every site of the file | `fn_801FAF28`, `fn_802DC27C` |
| One callee-saved register off by one everywhere | A block was an inline helper: `static inline`, results by reference | `fn_802B2F90` |
| Two float registers swapped around a compare with zero | The helper holds `f32 zero = 0.0f` | `fn_802B4474` |
| Matrix columns loaded z, y, x and stored in order | An inline `SetColumn(p, x, y, z)`: arguments are evaluated last to first | `fn_802B36EC` |
| Swapped float registers in a vector | Build it with its constructor | |
| Two operands of one `fadds` or `fmuls` swapped, or a sum read first | Operand order, or a value named before the store | `fn_8024BD18` |
| A constant one bit from the literal | A folded product: `0.3f * 8.3f`, not `2.49f` | `fn_802B1AA4` |
| Two loads kept across several stores, the same shape twice | One inline `setUp(a, b)` called twice, reading a typed table member, not a loop with casts | `Unk8026E440::setUp` |
| A loop's counter and offset in each other's register, everything else equal | The loop is an inline member function called at that place | `calcGame` in `RPBsb_8027A8DC` |
| A block of conversions repeated with other registers each time | No helper: the locals are written out at each place, one set of names each | `RPBsbEnvironment::enterOpen` |
| Only some fields of a small struct are zeroed before they are set, and the struct is copied by words | A helper returns the struct by value and a second inline takes it by reference | `RPBsbEnvironment::calcClose` |
| Two pointers read from globals in each other's saved register, no declaration order helps | One of them is kept as `void*` and cast at each use | `RPBsbEnvironment::init` |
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
| A hand-written guard flag and `__register_global_object` | A static object inside the function, with a constructor and destructor: `static RPBsbFieldData2 sHit;` | `RPBsbFielders` |
| A long condition block that returns a flag, a few registers off | An inline `if ... return true; else if ... return true; return false;` with the shared difference in a local | `RPBsbScore::calcResult` |
| A search unrolled nine times | An inline `for` with a `return` inside, taking the value as `s32`, called from a second inline loop | `RPBsb_80265870.cpp` |
| A two-row table zeroed in one unrolled run | `for` over rows, `for` over columns, not two loops in a row | `RPBsb_80265870.cpp` |
| The translation of a matrix is stored from a kept pointer | `f32* pMtx = m;` before the call that uses the matrix, then `pMtx[3] = x;` | `RPBsb_80265870.cpp` |
| Retail calls a function that ours inlines (`-inline deferred`) | `DECOMP_DONT_INLINE` on its declaration | `fn_802685B0` |
| A constructor that stores vtables and copies 12-byte constants between runs of zeros | One class family: the shared start is the base's constructor, each constant is a state's `set`. Lay the vtables side by side, equal slots are the base's | `RPBsbGame.h` |
| Loop registers rotated around `p->arr[i]`, everything else equal | The element is read through a getter, `GetObject(i)`, at every site; loops over the same count share one `i` | `fn_8022C4C8`, `fn_80230280` |
| `add r0, base, i` where ours adds `i, base` | The getter takes the base into a local first: `s32 base = GetBase(); return table[base + i];` | `fn_8029CCBC` |
| Lists of nodes with permuted scratch registers | The pool template: `RPTnsObjectPoolBase<T>` (`Acquire`, `Release`, `ReleaseCurrent`, `Reset`). Do not write the list code by hand | `fn_8022AC7C` |
| A block repeats the body of another small function of the file | It is a call to it that `-inline auto` expanded. Write the call | `fn_80241FD4` |
| Two temporaries with their stack slots in the opposite order | The block is one `static inline` helper | `fn_801EBBF8` |
| A by-value struct whose temporary lies below its parameter copy | A compound literal in the argument list, not a named local | `fn_801CE040` |
| `mr r0, r3` and later `cntlzw r0, r0` | The result of the call is held in a local, and the callee returns `bool` or `s32`, not `u8` | |
| Sound manager calls written out at each place | The inlines of `RPSndAudioMgr.h`: `startSystemSe`, `startSystemSeWithRemote`, `startSystemSeWithPlayer` | `fn_801D3140` |
| Position and matrix written to an object in the same way twice | One helper taking both by reference; the pool or object is passed to it, not its owner | `fn_8022AD90` |
| A 3x3 matrix copied as three words, three words, three words | Three row copies through a row pointer, not one struct copy | `fn_8022FC00` |

A better score is not proof. `fn_80220BB0` reaches 100% with two invented parameters that its callers never set, so it
stays open. `fn_802780E4` matches with a helper that breaks the same
expression a few lines earlier, so that helper was not the original one either.

Compiler behaviour, by topic: [compiler-behaviour.md](compiler-behaviour.md). Linking and file borders:
[linking.md](linking.md).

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

Look at the calls before the registers: a missing argument shows up as a register difference, see
[compiler-behaviour.md](compiler-behaviour.md#arguments-before-registers). A scan that compared the argument registers of
every call in the open functions gave 18 functions in one day.

## After one match, look sideways

A function that falls to a new helper has siblings. The four golf clubs shared one curve: two hits from a permuter
gave the helper, and the helper gave ten functions. The baseball table scan gave seven in one file. So:

1. Name what the probe found (an inline, a getter, a type), and look for the class that already owns it.
2. Search the tree for the same shape, open or matched, and use the one helper everywhere it occurs.
3. List the asserts: each one names a header, a line and an expression, so it names the inline that stood there and
   every function that used it. One pass over them gave three engine setters and three functions.
4. Remove a private view of a class (`struct Unk..._Player`) when the real class has the accessor.

## What the score does not show

A function at 100% can still be wrong. Check these before calling a unit done:

- **Constant values.** Only the reference is compared, not the number behind it.
- **Jump tables.** A `switch` with its case numbers mixed up scores 100%. Comparing the tables of 171 matched switches
  found two wrong ones, both in boxing.
- **Neighbours.** One function below 100% in a unit can shift everything after it when the unit is linked.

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
