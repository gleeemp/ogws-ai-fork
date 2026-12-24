# Compiler behaviour

What MWCC does with a given source form, collected from functions that matched. How to use it:
[matching.md](matching.md).

## General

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

Compared source forms that decided near misses:

- `x / 2.0f` compiles to `x * 0.5f` with the operands of the next multiply swapped; write the division where the
  registers of a halved value are exchanged.
- `value * t` and `t * value` differ in register order when one side is a load. Naming the loaded member in a local
  and putting it first (`f32 distance = pCam->x; distance * t`) is a third form.
- A read through `GetX() const` moves above stores and gets its own register; a plain member read does not.
- Copying a constant table to the stack is a local array initialiser; a 12-byte constant copied whole is a pointer to
  member function.
- `bool r = false; if (a < b) r = true; return r;` gives `li`, `bge`, `li`. A block shared by several functions as
  one `static inline` fixes exchanged r30/r31 in all of them.
- A block of seven words (state, next, last, previous, timer, last timer, counter) is `RPUtlStateBase<Enum>`.
- Where a loop counter is declared (top of the function, before the loop, in the `for`) decides which saved register
  it gets.
- `cmplwi rX, A` with no branch, then `cmplwi rX, B; bne; b` is two separate tests that assign the same value: `if (x ==
  A) v = a; if (x == B) v = a; else v = ...;`, not `||` or a `switch`.
- A search loop that returns `&table[i]` matched as `for (i = 0; table[i].id != 0; i++)`; a pointer walked beside the
  index swapped two registers once the search was inlined twice.
- A three-float vector copied with `lfs`/`stfs` and one copied with `lwz`/`stw` are different classes: only the first
  has a user-written copy.
- An array member whose class has an inline constructor: the first element is written straight, the loop runs over the
  rest. A loop that seems to start one element late means the array begins one element earlier.
- `if (p != NULL && f()) { return true; } return false;` in an inline gives `li r0,1; b; li r0,0`; `return p && f();`
  does not.
- Declaring the locals first and assigning them in another order sets registers apart from load order (`s32 mode; f32
  value; value = ...; mode = ...;`).
- `f(get(a), get(b))` evaluates the second argument first; two locals evaluate in the order written.
- A vtable store of the base that stays in front of field stores means the base constructor sets those fields.
- A helper that calls a virtual through the second base of an object is a method of that base.
- An id lookup through a chain of inline calls costs a register when it is written out in each overload. As a helper
  with a named result (`u32 id = ...; return id;`, `RPSndUtility::getSoundId`) it matched eight functions at once;
  returning the expression directly matched only some of them.
- `u32` and `unsigned int` are different overloads. A literal id must be written `5u` to reach the `unsigned int` one.
- A class whose first base has no virtuals and whose later bases have gets its own table after the bases, and every
  virtual has a slot there, overrides included.
- The same forty methods at several addresses, differing in one constant, are one template: tennis, baseball, golf and
  bowling use `TRPSportsSndObject<4>`, boxing `TRPSportsSndObject<4, 8>`.
- A derived destructor that is only "delete if the flag is positive" means every base destructor is inline and empty,
  even when the base has a copy of its own in the image (`EGG::ShadowTexture`).

## Loops and inline helpers

- A loop whose counter and index registers are swapped, in several functions, is itself an inline helper
  (`startRounds()`), and often so is the sequence around it (`startMode(pObj->mUnk28)`).
- `entries[(u8)i]` in retail with a signed counter is an inline accessor that takes a `u8`; the counter is an `int`.
- A flag set or cleared and then tested: the helper returns the flag (`if (SetBoxFlag(&m31, i, on))`).
- A value read from a constant table before a store of 0 is the argument of an inline helper.
- The last loop's counter in another register than the earlier ones': one counter declared at the top, shared.
- `do {} while (--i >= 0)` with a flag inside keeps a loop from being unrolled.
- Repeated random-number code with wrong locals: the helper updates the globals directly (`RPTnsRandom::getS32()`,
  nine functions at once). `extrwi. r0, r0, 1, 30` is `getS32() & 1`.
- Comparison registers swapped in a flag test: the test is an inline on the object, not on the value.
- A literal 0.0 loaded before a global that is subtracted: the global is read through an inline getter and is not
  `const` (`GetFrameStep()`). Where the global is itself a call argument the direct read matches; try both.
- `return p != NULL && f(p);` with the result in the wrong saved register: name the pointer in a local first.
- An extra `b` at the head of a compare chain is a case that only breaks (`case 2: break;`).

## Floats and vectors

- `x == 0.0f` with the constant in f0 and the value in f1 (or the reverse of ours): the value is read through an
  inline getter, also behind a chain (`pBoxer->mpArms[0]->GetUnk4E4() == 0.0f`, `fn_802D98BC`).
- The two sides of a division in swapped registers: index the table in place (`(1.0f - pRates[i]) / (1.0f - value)`)
  and name only the value that is used again (`fn_80305900`).
- An interpolation of three members loaded in another order: name all three in locals first (`fn_802DCA18`).
- `fmadds` with the constant second (`f, fX, fConst, fY`): the scale is a parameter of an inline helper,
  `AddScaled(out, base, dir, scale)`. Written in place, `x * 2.0f + y` puts the constant first (`RPGolCameraB831C`).
- A stack vector stored twice, once per comparison: two inline distance tests, each with its own copy (`fn_8028F0E8`).
- `fadds f0, x, c` is `max = value; max += 0.15f;`. A product of constants that is not folded (`1.25f * 1.25f`) reads
  the member just stored.
- Stores moved ahead of a float-to-int store: write the plain store after the computed one.
- Call arguments loaded in reverse order are locals set before the call. `frsp` after `fneg` of an inline sine means
  the result went to a vector member first and was multiplied afterwards.
- A constant at the head of one file's pool that other files load by address is a `static const f32` class member
  defined there: folded at home, loaded elsewhere (`RPGolCamera::scDefaultFovY`).
- `_VEC3` copies by floats, `VEC3` by words. Assigning a `_VEC3` to a `VEC3` makes a stack temporary; cast instead:
  `VEC3 pos = (VEC3&)p->mVec;`.
- A constant order in the pool and the registers can both hang on one local:
  `f32 third = (f32)floor(value / 3.0f); value = 0.5f * third + 0.5f;` (`fn_80307610`).
- A table copied field by field, all loads first and the stores later, is `const`.

## Arguments before registers

A function at 95 to 99.9% whose difference reads as "registers" often passes a wrong argument list. Check every call in
it first: which argument registers does retail set, and which does the callee read?

- The caller's own declaration leaves out an argument the callee reads: every later value sits one register too low.
  Six functions reached 100% when the missing field was passed (`fn_801E4828`, `fn_8021D2D0`).
- A virtual with a parameter too few or too many (`RPGrpModelAnm::Regist` has a fourth, always 0). A stack matrix that
  our source never writes is an output parameter the declaration lacks (`unk3C(index, &mtx)`).
- r3 is the address of a stack object and the first argument is in r4: the function returns a structure by value
  (`OSCalendarTime fn_802095E0(u16)`). `T x = f(a); x.field++;` gives the temporary, the copy and the change.
- A call that sets no r4 although the callee reads it: the caller's own second parameter is passed on.
- An address set several blocks before the call belongs to a call that hides an argument behind an invented default.
- A frame far larger than retail's: buffers are shared. Collect the `addi rN, r1, offset` of each call; equal offsets in
  different branches are one variable at the top, buffers at a fixed step are one array (`wchar_t bufs[8][0x80]`), a
  block with its own copy of each buffer is an inline helper (`fn_80212290`, 87 to 100%).
- Constants copied to the stack at the top of a function are a local array (`u32 ids[6] = {...};`). Two flags set by
  `li 0` and `li 1` before the first test: `bool a = false; bool b = false; if (x == 1) { a = true; }`.
- Saved registers go to locals in the order they are declared: with the code right, move the declarations.

## Calls and tables

- Argument registers shifted by one with one skipped: another parameter is passed through. A call where ours reloads
  r3 and retail does not: the argument is the value just returned.
- `addi r31, r30, 0x20` to a name table: several `static const char* sX[]` in the file, not one table.
- `s8 sig[2] = {1, 2};` gives two direct `lbz` from the pool.
- The class behind a stand-in virtual call is found from the functions that fill the pointer and the slot's own code.
- A class with its vtable behind its members (offset 0x18, 0x20) declares those members before the first virtual.
- A limit defined in the same file as the function that reads it: a plain `x > LIMIT ? a : b` loads both sides at once.
  Retail's separate loads come from a getter that reads the counter cleared just before:
  `s32 remain = GetRemain(pObj);` with `return sLimit - pObj->mCount;` (`fn_8026F6AC`).
- Two local views of one global in the same directory cost registers and break the duplicate-type rule: give the global
  one shared class (`Unk803C38C8`).
- The order of saved registers follows a chain of getters: `p->GetA()->GetB()` gives other registers than two locals.
  The getter's return type has to be the type of the member.
- `for (s32 i = 8; i >= 0; i--)` over nine pointers stays a loop, four entries are unrolled. Retail not unrolled at
  four entries: `do { ... } while (--i >= 0);` with pointers to the tables that step down.
- An interpolation helper takes its limits by const reference (`RPUtlLerp`), its clamp takes the value by value.
- Exits of a `switch` that sit a fixed distance apart: an `if` at the end of the last `case`, not after the switch.
- Strings kept in saved registers are named locals (`const char* pName = "...";`). A flag kept in one is a named
  `s32 isShown = p->mUnk2C != 0;` passed on.
- Stores into a member and a string address swapped in one `case`: swap the two statements.
