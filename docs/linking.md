# Linking guide

How to turn a unit whose functions all match into a linked one. Matching itself: [matching.md](matching.md).

## Check the borders first

Most borders in `splits.txt` were guessed, and a unit cut in the wrong place cannot link however well it matches. Two
proofs, both readable from the split assembly:

1. **Constant pools.** Each source file has its own pool in `.sdata2` and never holds one value twice. Two neighbours
   that read the same constant are one file, unless both also own an equal value: then the shared one is a real
   `extern const`, or a few functions sit on the wrong side of the border.
2. **Static initialisers.** The function a `.ctors` word points to is the last one compiled in its file. Only inline
   functions and thunks (`@4@__dt__...`) the file emitted come after it. A unit that opens with one has taken it from
   the unit before; a unit with ordinary functions after one is two files.

3. **String pools.** The strings a file uses in functions form one pool in `.rodata`. Two units that read one pool are
   one file. In the pool, strings of pointer definitions come first, then name tables nobody reads
   (`static const char* const sNames[]`), then strings used in functions.
4. **Vtables.** A vtable is emitted in the file that defines the class's first virtual that is neither inline nor pure.

5. **One literal twice.** A file keeps each float or double literal once. Two copies of one value, each read only by
   `lfs` (or only by `lfd`), are two files. No linked unit breaks this rule. The border is a function boundary that no
   constant is read across, and the first constant of the new file sits on an 8-byte boundary. A named `const` can give
   a false copy.
6. **Padding in `.data`.** An object is aligned to 8 only when its size is a multiple of 8. A zero word in front of an
   object whose size is not a multiple of 8 is the end of a file: every file's section starts on 8 bytes.

7. **A gap in front of an 8-aligned constant.** A zero word in `.sdata2` before a double or a conversion constant, where our
   object has none, is a border as well (`801C72A0`).
8. **Inline copies at the end.** A weak destructor or constructor after a file's last function was emitted by that file,
   so the border is behind it. Small functions that a new border causes to be inlined belong to the neighbour's class.

Joining works the other way: a constant read from the neighbouring unit means one file, and an `undefined: lbl_804C...`
from the linker is the same hint.

An empty 4-byte function that a `.ctors` word names is an initialiser too: name it `__sinit_\<file>_cpp` in
`symbols.txt`, give the unit the `.ctors` word, and add a static object with an empty constructor.

Then, for a border that moved: give the unit its `.ctors` word, the variables its initialiser sets (`.bss`), its
vtable (`.data`) and its constants, and write the initialiser as the variable's own initialiser
(`VEC3 table[4] = {VEC3(...), ...};`). `dtk` reports a cyclic link order when some unit claims data that belongs to a
later file; shorten that claim. An empty virtual that retail places first in the file is defined last in the source.

The bowling lane character is the worked example: its initialiser, seat table, vtable and thunk were in the next unit,
its overrides were free functions, and its base's empty virtuals sat in two other units. With those right it linked.

## What the linker needs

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
- A tuning value read by one function is a static inside that function, not an extern: `extern const f32 lbl_...` on a
  writable `.sdata` value scores 100% but cannot link. See the `.sdata` rows in [matching.md](matching.md).
- A relocation to an old `fn_...` name also scores 100% and fails to link once the function is a method.
- The strings of a header function show how it was defined. In `.data` as `@STRING@name`: inside its class, or `inline`.
  In the file's own pool: outside its class (`EGG::IBinary<T>::SetBinary`).
- Strings in a pool that no code reads are what is left of a name table nothing used: write the table as a plain
  global, the linker drops it and keeps the strings (`RPBsb_80283974.cpp`).
- A sequence scene is `class X : public RPUtlBaseSequence, public Unk803C17F8` (`RPUtlBaseSequence.h`): states from
  0x40, its own virtuals from slot 0x40. Upcast to the second base with `&static_cast<Unk803C17F8&>(*p)`; an implicit
  pointer conversion adds a null check.
- In a vtable a 0 slot is a pure virtual; a 0 after the last slot is padding.
- Literals enter `.sdata2` in evaluation order, so a pool that differs only in order names the source: `3.6f * (6.0f *
  scale)` puts 3.6 first. A constant that comes before the function's first use of it is the start value of a local
  (`f32 value = 0.0f;`) whose store the compiler dropped.
- A `.sdata` value loaded again after a member store is a file-level variable; a static inside the function is loaded
  once.
- The retail addresses of a file's in-function `.sdata` statics follow source order. Read against the function
  addresses they tell the order of the file: opposite directions mean `-inline deferred` (`RPBsb_80264194.cpp`).
- An empty initialiser whose object is not in the image: put `static nw4r::math::VEC3 sUnused;` at the end of the file.
  The linker drops the variable and keeps the initialiser. A class with a destructor would register it and add code.
- State objects are `RPUtlSequenceState<T>`; their symbols carry the length of the whole template name, for example
  `__vt__30RPUtlSequenceState<9RPBsbGame>`.
- A colour as a compound literal (`GXColor c = (GXColor){255, 255, 255, 255};`) enters `.sdata2` when its function is
  compiled, in the middle of the pool. A plain initialiser (`GXColor c = {...};`) always goes before all the floats.
- A header can add data of its own: anything that pulls in `nw4r/g3d` puts 8 bytes in `.sdata2` and a table in
  `.sdata`. When retail has neither, forward-declare the class and include the header only where it is used.
- File-level `.sbss` variables follow definition order.
- Weak tables show the class tree: a unit that builds an object with inline constructors also holds the table of every
  base with inline virtuals. A run of tables in retail that ours lacks names a base that is not declared yet
  (`Unk803C6300`).
- Vtables come out in reverse order of class declaration, so the include order decides the order in `.data`.
- A template member defined outside its class is emitted before the ones defined inside it. `TRPSndActor` has `update`
  and `updateVolume` there, declared as `updateVolume`, `update` ahead of the start functions (`RPSndObject.h`).
- An implicit destructor and `virtual ~X() {}` score the same and land in different places in the file. When only the
  place is wrong, write it out.
- Assert strings of a header function are weak `@STRING@function@N` objects and the image holds the first unit's copy
  only. Name the retail address `@STRING@...` with `scope:weak` and give the range to that unit; later copies are
  dropped. A link that is too long by the size of such strings has a copy too many.
- A pointer in `.sbss` must be defined, not `extern`, in the unit that owns its range.
- The functions of a scene class are overrides of `RPSportsBaseScene` from slot 0x5C: `OnConfigure`, `OnLoadResource`,
  `OnReset`, `OnCalculate`, `OnUserDraw`, `OnDebugDraw`, `OnExit`; `pauseCallBack` is at 0x40. As free functions they
  are dropped by the linker, because no vtable refers to them.
- An unused static string pointer is dropped, but its string stays at the start of the pool.
- Before linking, every function of the unit must be at 100%: one instruction too many moves all code behind it.
- One value twice in the pool of a unit is a border. `RPBoxLytMessage.cpp` fell into four files that way.
- A file-level `static const GXColor` is the first thing in its `.sdata2`.
- A symbol's size can include padding: an array followed by zeros is often shorter than `symbols.txt` says.
- Renaming a symbol breaks the link of any linked unit that still uses the old name.
- An inline destructor is emitted in every unit that needs it, at the end of that unit's functions, and the linker
  keeps the first unit's copy. So an inline destructor in retail tells which units use the class, and a wrong border
  puts the copy in the wrong place. The table goes with the first virtual that is neither inline nor pure.
- The tables and constant arrays of a unit follow its functions, so once a text border is proven the `.data` border
  follows from which functions read each object.
- Constant arrays of functions enter `.rodata` when they are parsed, floats and strings when code is generated. With
  `-inline deferred` the two run in opposite directions.
- Weak destructors in the wrong order: let the compiler write the destructor of a class that only holds others.
- A `.data` object of 0x10 holding `{0, 0, fn, 0}` is the vtable of a class whose only virtual is the destructor `fn`: write the class with its constructor and a non-inline virtual destructor, call it with `new`, and rename the three symbols (`__ct__`, `__dt__`, `__vt__`).
