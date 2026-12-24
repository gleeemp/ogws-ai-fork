#ifndef RP_GOL_WIND_H
#define RP_GOL_WIND_H
#include <Pack/types_pack.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

// fabricated: layouts below are inferred from the offsets the wind update
// functions in RPGolWind.cpp read and write; member names follow those uses.
// Evidence for each layout is noted at its class.

// Forward declarations
#include <Pack/RPSports/RPGolScene/RPGolWindStubObj.h>

class RPGolPlayerSoundActor;
class RPGolPowerBar;

//! Interface of the objects owned by the wind entries (allocated in
//! fn_802BB044, one instance per entry, each of a different concrete type;
//! the slot order is the one the call sites in this unit use: V7 is the
//! call at vtable offset 0x24, V8 at 0x28, and so on from the first slot
//! at 0x8). Data members are only the state words fn_802BAD34 reads
//! through entries 0 and 11.
class RPGolWindEntryObj {
public:
    virtual void V0();
    virtual void V1(u32 arg, s32 flag);
    virtual void V2();
    virtual void V3(u32 value);
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7(u8 flag);
    virtual bool V8();

    char unk04[0x8 - 0x4]; // at 0x4
    void* m8;              // at 0x8
    char unk0C[0x18 - 0xC];
    s32 m18; // at 0x18
    char unk1C[0x114 - 0x1C];
    s32 m114; // at 0x114
};

//! One wind entry slot: the entry object plus its flags and tick count
//! (fn_802BB044 memsets 14 of these at the wind object + 0x8).
struct RPGolWindEntry {
    RPGolWindEntryObj* mpObj; // at 0x0
    u8 m4;                    // at 0x4
    u8 m5;                    // at 0x5
    u8 unk6[2];               // at 0x6
    u32 m8;                   // at 0x8
};

//! 48-byte matrix copied out of an entry object by fn_802BDD70/fn_802BDE24
//! (those functions store 12 floats at the destination).
struct RPGolWindMatrix {
    f32 m[12];
};

//! One entry's column values in the grid at RPGolWindSound + 0x90: the
//! column index is the config mode's base plus the column count's index.
struct RPGolWindGridRow {
    u8 mValues[9]; // at 0x0
};

//! Wind sound state (allocated in fn_802BB3D4, size 0xD0).
class RPGolWindSound {
public:
    s32 m0;                // at 0x0 (player index stored by fn_802C3E4C)
    s32 m4;                // at 0x4 (entry count copied by fn_802C3FC4)
    s32 mScore[4];         // at 0x8 (total strokes minus par per player)
    u8 m18[4];             // at 0x18 (one flag per entry, set by fn_802C2604)
    u8 m1C;                // at 0x1C
    s32 m20[5];            // at 0x20 (one per entry, count RPGolWind8D0::m338)
    s32 m34;          // at 0x34
    u8 m38;           // at 0x38
    char unk39[0x3C - 0x39];
    s32 m3C;              // at 0x3C (RPGolPlayerManager.cpp copies the club index here)
    u8 m40;               // at 0x40
    u8 mStates[10];       // at 0x41
    char unk4B;           // at 0x4B
    f32 m4C;              // at 0x4C (RPGolPlayerManager.cpp stores a count here)
    f32 m50;              // at 0x50
    char unk54[0x58 - 0x54];
    s32 m58;              // at 0x58 (sound id fn_802C2750 stores)
    s32 m5C;              // at 0x5C
    s32 m60;              // at 0x60
    s32 m64;              // at 0x64
    u8 m68;               // at 0x68
    char unk69[0x6C - 0x69];
    s32 m6C;              // at 0x6C
    s32 m70;              // at 0x70
    s32 m74;              // at 0x74
    u8 m78;               // at 0x78
    s32 m7C;              // at 0x7C
    bool m80;             // at 0x80
    u8 m81[0xB];          // at 0x81 (per-column values, fn_802C2604 fills them)
    s32 m8C;              // at 0x8C (column count, fn_802C2604 stores it)
    RPGolWindGridRow mGrid[4]; // at 0x90 (one row per entry)
    u8 mB4;       // at 0xB4 (fn_802AC0E4 clears it)
    s32 mB8;      // at 0xB8 (column base, fn_802C2604 stores it)
    u8 mBC;      // at 0xBC
    char unkBD[3];
    u32 mC0; // at 0xC0
    bool mC4; // at 0xC4
    u8 mC5;  // at 0xC5
    char unkC6[2];
    u32 mC8; // at 0xC8
    u8 mCC;  // at 0xCC
};

//! The wind object at lbl_804BF948 (allocated 0xCC bytes in fn_802BB3D4,
//! initialised by fn_802BB044): 14 entry slots, three allocator words,
//! the sound state pointer, the current entry index and two words the
//! initialiser stores at 0xC4/0xC8.
class RPGolWind948 {
public:
    virtual ~RPGolWind948(); // at 0x8

    u8 m4; // at 0x4
    u8 m5; // at 0x5
    u8 m6; // at 0x6
    u8 unk7;
    RPGolWindEntry mEntries[14]; // at 0x8
    u32 mB[3];                   // at 0xB0
    RPGolWindSound* mpSound;     // at 0xBC
    s32 mC0;                     // at 0xC0
    s32 mC4;                     // at 0xC4
    s32 mC8;                     // at 0xC8
};

//! One state of a golf state group (0x14 bytes): the base every state in the
//! groups below derives from. The manager constructor in RPGol_802AC42C.cpp
//! builds them at +0x4, +0x18, ... of each group; the shot and wind functions
//! select one by passing its address to fn_802AC2A0, and fn_802AC238 calls
//! its slot at 0xC when the selected state is activated.
//! TODO(fork): the binary gives each state its own class and vtable (43 of
//! them), so the groups below are written as arrays of this base.
class RPGolWindState : public RP_DEBUG_STUB_1 {
public:
    virtual ~RPGolWindState(); // at 0x8
    virtual void VF_0x0C(); // at 0xC

    char unk04[0x14 - 0x4]; // at 0x4
};

//! Wind entry table reached through the field manager at lbl_804BF920 + 0x14
//! (allocated 0x130 bytes by the manager constructor in RPGol_802AC42C.cpp).
//! The eight states of RPGolWindField (one per wind entry), a class each.
//! fabricated: names only; the classes are unnamed in the binary.
class RPGolWindFieldState0 : public RPGolWindState {
public:
    virtual ~RPGolWindFieldState0(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindFieldState1 : public RPGolWindState {
public:
    virtual ~RPGolWindFieldState1(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindFieldState2 : public RPGolWindState {
public:
    virtual ~RPGolWindFieldState2(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindFieldState3 : public RPGolWindState {
public:
    virtual ~RPGolWindFieldState3(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindFieldState4 : public RPGolWindState {
public:
    virtual ~RPGolWindFieldState4(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindFieldState5 : public RPGolWindState {
public:
    virtual ~RPGolWindFieldState5(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindFieldState6 : public RPGolWindState {
public:
    virtual ~RPGolWindFieldState6(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindFieldState7 : public RPGolWindState {
public:
    virtual ~RPGolWindFieldState7(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindField : public RP_DEBUG_STUB_1 {
public:
    virtual ~RPGolWindField(); // at 0x8

    RPGolWindFieldState0 mState0; // at 0x4
    RPGolWindFieldState1 mState1; // at 0x18
    RPGolWindFieldState2 mState2; // at 0x2C
    RPGolWindFieldState3 mState3; // at 0x40
    RPGolWindFieldState4 mState4; // at 0x54
    RPGolWindFieldState5 mState5; // at 0x68
    RPGolWindFieldState6 mState6; // at 0x7C
    RPGolWindFieldState7 mState7; // at 0x90
    s32 mEntries[10];       // at 0xA4
    s32 mIndex;             // at 0xCC
    s32 mD0;                // at 0xD0
    u8 mD4;                 // at 0xD4
    u8 unkD5[3];
    s32 mD8[10]; // at 0xD8 (indexed by mIndex in use)
    s32 m100[10]; // at 0x100 (indexed by mIndex in use)
    s32 m128;     // at 0x128
    u8 m12C;      // at 0x12C
};

//! Object at the field manager's +0x10 slot (allocated 0x128 bytes by the
//! manager constructor in RPGol_802AC42C.cpp): eight states, the float wind
//! values written by fn_802BC904 and read by fn_802BBACC, and the shot
//! record arrays fn_802BC904/fn_802BDC00 keep beside them.
//! The eight states of RPGolWind10, a class each.
//! fabricated: names only; the classes are unnamed in the binary.
class RPGolWind10State0 : public RPGolWindState {
public:
    virtual ~RPGolWind10State0(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWind10State1 : public RPGolWindState {
public:
    virtual ~RPGolWind10State1(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWind10State2 : public RPGolWindState {
public:
    virtual ~RPGolWind10State2(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWind10State3 : public RPGolWindState {
public:
    virtual ~RPGolWind10State3(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWind10State4 : public RPGolWindState {
public:
    virtual ~RPGolWind10State4(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWind10State5 : public RPGolWindState {
public:
    virtual ~RPGolWind10State5(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWind10State6 : public RPGolWindState {
public:
    virtual ~RPGolWind10State6(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWind10State7 : public RPGolWindState {
public:
    virtual ~RPGolWind10State7(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWind10 : public RP_DEBUG_STUB_1 {
public:
    virtual ~RPGolWind10(); // at 0x8

    RPGolWind10State0 mState0; // at 0x4
    RPGolWind10State1 mState1; // at 0x18
    RPGolWind10State2 mState2; // at 0x2C
    RPGolWind10State3 mState3; // at 0x40
    RPGolWind10State4 mState4; // at 0x54
    RPGolWind10State5 mState5; // at 0x68
    RPGolWind10State6 mState6; // at 0x7C
    RPGolWind10State7 mState7; // at 0x90
    f32 mEntries[10];           // at 0xA4
    u32 mIndex;                 // at 0xCC
    s32 mD0;                    // at 0xD0
    s32 mD4;                    // at 0xD4
    s32 mD8[10];                // at 0xD8
    s32 m100[10];               // at 0x100
};

//! Object whose float wind values the layout draw code reads through
//! fn_802BB4BC/fn_802BB508/fn_802BB588 (its callers in RPGolLytGolf and
//! RPGol_802BF4F8 also read a mode word at 0x34 and a flag at 0x68).
class RPGolWindParams {
public:
    //! Gets the value at m34
    //! Gets the value at 0x7C
    s32 GetM7C() const {
        return m7C;
    }

    s32 GetM34() const {
        return m34;
    }

    char unk00[0x34]; // at 0x0
    s32 m34;          // at 0x34
    char unk38[0x4C - 0x38];
    f32 m4C;          // at 0x4C
    f32 m50;          // at 0x50
    f32 m54;          // at 0x54
    char unk58[0x68 - 0x58];
    u8 m68; // at 0x68
    char unk69[0x78 - 0x69];
    u8 m78; // at 0x78
    char unk79[0x7C - 0x79];
    s32 m7C; // at 0x7C
    u8 m80;  // at 0x80
};

//! Object selected by RPGolWind900::m1C from the array at 0xC. fabricated:
//! the class is unnamed in the binary, its full vtable is unknown and the
//! slots are named by their vtable offset; only 0x28 is called by this unit.
class RPGolWind900Obj {
public:
    virtual void VF_0x08(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
    virtual void VF_0x10(); // at 0x10
    virtual void VF_0x14(); // at 0x14
    virtual void VF_0x18(); // at 0x18
    virtual void VF_0x1C(); // at 0x1C
    virtual void VF_0x20(); // at 0x20
    virtual void VF_0x24(); // at 0x24
    virtual void VF_0x28(); // at 0x28
};

//! Object at lbl_804BF900: its word at 0x1C is the current index into the
//! pointer array at 0xC (read that way by several golf units).
class RPGolWind900 {
public:
    char unk00[0xC];         // at 0x0
    RPGolWind900Obj* mC[4];  // at 0xC
    s32 m1C;                 // at 0x1C
};

//! State group at the manager's +0x4 slot (0x68 bytes: five states)
//! The five states of RPGolWindGroup04, a class each.
//! fabricated: names only; the classes are unnamed in the binary.
class RPGolWindGroup04State0 : public RPGolWindState {
public:
    virtual ~RPGolWindGroup04State0(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindGroup04State1 : public RPGolWindState {
public:
    virtual ~RPGolWindGroup04State1(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindGroup04State2 : public RPGolWindState {
public:
    virtual ~RPGolWindGroup04State2(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindGroup04State3 : public RPGolWindState {
public:
    virtual ~RPGolWindGroup04State3(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindGroup04State4 : public RPGolWindState {
public:
    virtual ~RPGolWindGroup04State4(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindGroup04 : public RP_DEBUG_STUB_1 {
public:
    virtual ~RPGolWindGroup04(); // at 0x8

    RPGolWindGroup04State0 mState0; // at 0x4
    RPGolWindGroup04State1 mState1; // at 0x18
    RPGolWindGroup04State2 mState2; // at 0x2C
    RPGolWindGroup04State3 mState3; // at 0x40
    RPGolWindGroup04State4 mState4; // at 0x54
};

//! State group at the manager's +0x8 slot (0xF8 bytes: eleven states)
//! The eleven states of RPGolWindGroup08, a class each.
//! fabricated: names only; the classes are unnamed in the binary.
class RPGolWindGroup08State0 : public RPGolWindState {
public:
    virtual ~RPGolWindGroup08State0(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindGroup08State1 : public RPGolWindState {
public:
    virtual ~RPGolWindGroup08State1(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindGroup08State2 : public RPGolWindState {
public:
    virtual ~RPGolWindGroup08State2(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindGroup08State3 : public RPGolWindState {
public:
    virtual ~RPGolWindGroup08State3(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindGroup08State4 : public RPGolWindState {
public:
    virtual ~RPGolWindGroup08State4(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindGroup08State5 : public RPGolWindState {
public:
    virtual ~RPGolWindGroup08State5(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindGroup08State6 : public RPGolWindState {
public:
    virtual ~RPGolWindGroup08State6(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindGroup08State7 : public RPGolWindState {
public:
    virtual ~RPGolWindGroup08State7(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindGroup08State8 : public RPGolWindState {
public:
    virtual ~RPGolWindGroup08State8(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindGroup08State9 : public RPGolWindState {
public:
    virtual ~RPGolWindGroup08State9(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindGroup08State10 : public RPGolWindState {
public:
    virtual ~RPGolWindGroup08State10(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindGroup08 : public RP_DEBUG_STUB_1 {
public:
    virtual ~RPGolWindGroup08(); // at 0x8

    RPGolWindGroup08State0 mState0; // at 0x4
    RPGolWindGroup08State1 mState1; // at 0x18
    RPGolWindGroup08State2 mState2; // at 0x2C
    RPGolWindGroup08State3 mState3; // at 0x40
    RPGolWindGroup08State4 mState4; // at 0x54
    RPGolWindGroup08State5 mState5; // at 0x68
    RPGolWindGroup08State6 mState6; // at 0x7C
    RPGolWindGroup08State7 mState7; // at 0x90
    RPGolWindGroup08State8 mState8; // at 0xA4
    RPGolWindGroup08State9 mState9; // at 0xB8
    RPGolWindGroup08State10 mState10; // at 0xCC
    s32 mE0;                   // at 0xE0
    s32 mE4;                   // at 0xE4 (frames the second stage has run)
    s32 mE8;                   // at 0xE8 (frames the current stage has run)
    s32 mEC;                   // at 0xEC (frames the last stage has left)
    u8 mF0;                    // at 0xF0
    u8 mF1;                    // at 0xF1
    u8 mF2;                    // at 0xF2
    char unkF3;
    s32 mF4;                   // at 0xF4
};

//! State group at the manager's +0xC slot (0x140 bytes: eleven states and
//! the shot progress fn_802BD320/fn_802BDC00 keep after them)
//! The eleven states of RPGolWindGroup0C, a class each.
//! fabricated: names only; the classes are unnamed in the binary.
class RPGolWindGroup0CState0 : public RPGolWindState {
public:
    virtual ~RPGolWindGroup0CState0(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindGroup0CState1 : public RPGolWindState {
public:
    virtual ~RPGolWindGroup0CState1(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindGroup0CState2 : public RPGolWindState {
public:
    virtual ~RPGolWindGroup0CState2(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindGroup0CState3 : public RPGolWindState {
public:
    virtual ~RPGolWindGroup0CState3(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindGroup0CState4 : public RPGolWindState {
public:
    virtual ~RPGolWindGroup0CState4(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindGroup0CState5 : public RPGolWindState {
public:
    virtual ~RPGolWindGroup0CState5(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindGroup0CState6 : public RPGolWindState {
public:
    virtual ~RPGolWindGroup0CState6(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindGroup0CState7 : public RPGolWindState {
public:
    virtual ~RPGolWindGroup0CState7(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindGroup0CState8 : public RPGolWindState {
public:
    virtual ~RPGolWindGroup0CState8(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindGroup0CState9 : public RPGolWindState {
public:
    virtual ~RPGolWindGroup0CState9(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindGroup0CState10 : public RPGolWindState {
public:
    virtual ~RPGolWindGroup0CState10(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
};

class RPGolWindGroup0C : public RP_DEBUG_STUB_1 {
public:
    //! Gets the value at mE4
    s32 GetE4() const {
        return mE4;
    }

    virtual ~RPGolWindGroup0C(); // at 0x8

    RPGolWindGroup0CState0 mState0; // at 0x4
    RPGolWindGroup0CState1 mState1; // at 0x18
    RPGolWindGroup0CState2 mState2; // at 0x2C
    RPGolWindGroup0CState3 mState3; // at 0x40
    RPGolWindGroup0CState4 mState4; // at 0x54
    RPGolWindGroup0CState5 mState5; // at 0x68
    RPGolWindGroup0CState6 mState6; // at 0x7C
    RPGolWindGroup0CState7 mState7; // at 0x90
    RPGolWindGroup0CState8 mState8; // at 0xA4
    RPGolWindGroup0CState9 mState9; // at 0xB8
    RPGolWindGroup0CState10 mState10; // at 0xCC
    f32 mE0;                    // at 0xE0
    s32 mE4;                    // at 0xE4
    s32 mE8;                    // at 0xE8
    s32 mEC;                    // at 0xEC
    s32 mF0[10];                // at 0xF0
    s32 m118[10];               // at 0x118
};

//! Holder of the field manager pointer (lbl_804BF920): the four state groups
//! and the field manager its constructor builds (fn_802AC42C in
//! RPGol_802AC42C.cpp allocates 0x30 bytes, constructs RP_DEBUG_STUB_1 and
//! stores vtable lbl_803C7F44). The five group pointers are its own
//! allocations; the members after them are read by the update functions in
//! RPGol_802AB388.cpp.
class RPGolWindManager : public RP_DEBUG_STUB_1 {
public:
    RPGolWindManager();
    virtual ~RPGolWindManager(); // at 0x8

    RPGolWindGroup04* mpGroup04; // at 0x4
    RPGolWindGroup08* mpGroup08; // at 0x8
    RPGolWindGroup0C* mpGroup0C; // at 0xC
    RPGolWind10* mpGroup10;      // at 0x10
    RPGolWindField* mpField;     // at 0x14
    RPGolWindState* mpUnk18;     // at 0x18 (state fn_802AC238 activates)
    RPGolWindState* mpUnk1C;     // at 0x1C (state fn_802AC2A0 selects)
    u32 mUnk20;                  // at 0x20
    u32 mUnk24;                  // at 0x24
    u8 mUnk28;                   // at 0x28
    s32 mUnk2C;                  // at 0x2C (0 idle, 3 active, 5 the fn_802ABD38 test)
};

//! 3-float vector, the shape the SDK takes as Vec (defined below).
struct RPGolWindVec3;

//! Shot context reached through lbl_804BF890 + 0x6B4
class RPGolWindCtx {
public:
    char unk00[0x4C];           // at 0x0
    RPGolWindVec3* mpUnk4C;    // at 0x4C (fn_802AB63C measures from it)
    char unk50[0x5C - 0x50];
    u8 m5C;                    // at 0x5C
    char unk5D[0x90 - 0x5D];
    u16 m90;                   // at 0x90 (state fn_802C1FC0 switches on)
    char unk92[0x98 - 0x92];
    s32 m98;                   // at 0x98
    s32 m9C;                   // at 0x9C
    char unkA0[0xD8 - 0xA0];
    //! The point fn_802C1FC0 measures a stroke position against: its x and
    //! its z, in that order, with the unused word between.
    f32 mD8; // at 0xD8
    f32 mDC; // at 0xDC
    f32 mE0; // at 0xE0
};

//! Holder of the shot context pointer (lbl_804BF890)
struct RPGolWindCtxHolder {
    char unk00[0x6B4];   // at 0x0
    RPGolWindCtx* mpCtx; // at 0x6B4
};

//! State reached through lbl_804BF868
struct RPGolWind868 {
    char unk00[0x6C]; // at 0x0
    u8 m6C;           // at 0x6C
    char unk6D[0x88 - 0x6D];
    u8 m88; // at 0x88
};

//! 3-float stroke position the club unit copies out of RPGolWind334+0x54.
struct RPGolWindVec3 {
    f32 x;
    f32 y;
    f32 z;
};

//! Object produced by the pointer at +0x74 of the object at lbl_804BF8D0+0x334
//! (the club unit also reads the stroke position at +0x54, the mode at +0x6C,
//! the hand flag at +0x80 and the player index at +0x84 of the same object).
struct RPGolWind334 {
    char unk00[0x24]; // at 0x0
    s32 m24;          // at 0x24
    char unk28[0x36 - 0x28];
    u8 m36;           // at 0x36
    char unk37[0x40 - 0x37]; // at 0x37
    RPGolWindVec3 m40; // at 0x40
    char unk4C[0x54 - 0x4C]; // at 0x4C
    RPGolWindVec3 m54; // at 0x54
    char unk60[0x6C - 0x60];
    u16 m6C;           // at 0x6C
    char unk6E[0x74 - 0x6E];
    f32 m74;           // at 0x74
    s32 m78;           // at 0x78
    char unk7C[0x80 - 0x7C];
    u8 m80;            // at 0x80
    char unk81[0x84 - 0x81];
    s32 m84;           // at 0x84
    char unk88[0x8C - 0x88];
    RPGolPowerBar* mp8C; // at 0x8C (the golfer's power bar)
};

//! Manager reached through lbl_804BF8D0
struct RPGolWind8D0 {
    char unk00[0x334];      // at 0x0
    RPGolWind334* mp334;    // at 0x334
    s32 m338;               // at 0x338
    u8 m33C;                // at 0x33C
    u8 m33D;                // at 0x33D
    char unk33E[0x344 - 0x33E];
    u8 m344; // at 0x344
    char unk345[0x348 - 0x345];
    s32 m348; // at 0x348
    char unk34C[0x4F0 - 0x34C];
    u8 m4F0; // at 0x4F0
};

//! 2-float value returned by fn_802BA930/fn_802BA9F8.
struct RPGolWindVec2 {
    f32 x;
    f32 y;

    RPGolWindVec2() {}
    RPGolWindVec2(f32 argX, f32 argY) : x(argX), y(argY) {}
};

namespace nw4r {
namespace snd {
namespace detail {
class BasicSound;
} // namespace detail
class SoundHandle;
} // namespace snd
} // namespace nw4r

//! Mirror of the sound manager fields the wind code touches, at their
//! RPSndAudioMgr offsets (include/Pack/RPAudio/RPSndAudioMgr.h): the
//! stream handle's attached sound at 0x924, the other handles at
//! 0x928/0x92C, the stream tick words and the fanfare-disable flag.
struct RPGolWindSndMgr {
    char unk00[0x924]; // at 0x0
    nw4r::snd::detail::BasicSound* mpStreamSound; // at 0x924
    nw4r::snd::detail::BasicSound* mpSystemSound; // at 0x928
    nw4r::snd::detail::BasicSound* mpWaveSound;   // at 0x92C
    char unk930[0x940 - 0x930];
    u32 m940; // at 0x940
    u32 m944; // at 0x944
    char unk948[0x970 - 0x948];
    bool mIsDisableFanfare; // at 0x970
};

//! Mode object reached through lbl_804BF8C4
struct RPGolWindMode {
    char unk00[0x94]; // at 0x0
    s32 m94;          // at 0x94
};

#endif
