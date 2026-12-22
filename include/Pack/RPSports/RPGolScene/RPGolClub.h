#ifndef RP_GOL_CLUB_H
#define RP_GOL_CLUB_H
#include <Pack/RPSports/RPGolScene/RPGolMapObjBase.h>
#include <Pack/types_pack.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

class RPSysEffect;
class RPGolClub795C;

// fabricated: the classes of the club/aim unit are unnamed in the binary; the
// layouts below are the ones its functions read and write. Every member is
// declared at the offset the code uses, and each class notes the evidence for
// its name and body.

//! Display state of one of the club's models: fn_802A9854 stores 1 or 2 in the
//! byte at +0x2 through the club's side object, and RPGolAvatar.cpp stores the
//! same two values into the model objects it keeps at +0xBC/+0xC0/+0xC4 of the
//! player (2 hides the club model, 1 shows it).
struct RPGolClubModel {
    char unk00[0x2]; // at 0x0
    u8 m2;           // at 0x2
};

//! One of the two side objects of a club item: fn_802A7A40 returns one of the
//! two, and fn_802A9854 writes the display state of its model.
typedef RPGolMapObjBase RPGolClubSide;

//! One club of the player's bag (0x10 bytes, built by fn_802B6058,
//! fn_802B5B64, fn_802AFCE8 and fn_802B0120 from fn_802AA380): the two side
//! objects at +0x8/+0xC are its two sides. The word at +0x4 is the club type
//! fn_802A9744 switches on (0..3). Only the vtable slots this unit calls are
//! declared; the vtable of the objects themselves is not recovered here.
class RPGolClubItem {
public:
    virtual void V0();  // at 0x8
    virtual void V1(void* p, u16 h, f32* pA, f32* pB); // at 0xC
    virtual void V2(f32* pOut, f32 value);             // at 0x10
    virtual f32 V3(f32 limit, f32 value, u16 kind);    // at 0x14 excess power
    virtual f32 V4();   // at 0x18 the club's current value
    virtual f32 V5(f32 value, void* pArg); // at 0x1C blends it towards the frame
    virtual f32 V6();   // at 0x20 the sampled value fn_802A9744 passes on
    virtual void V7();  // at 0x24
    virtual s32 V8();   // at 0x28 the power the bar and the selection scale
    virtual s32 V9();   // at 0x2C the ratio fn_802A98D8 scales
    virtual void V10(); // at 0x30
    virtual void V11(); // at 0x34
    virtual f32 V12();  // at 0x38 the scale RPGolPowerBar applies to acceleration
    virtual void V13(); // at 0x3C

    s32 m4;                 // at 0x4 (club type: 0, 1, 2 or 3)
    RPGolClubSide* mp8;     // at 0x8
    RPGolClubSide* mpC;     // at 0xC
};

//! First part of the club's sound object (0x78 bytes, built inline by
//! fn_802AA380): four nw4r::snd::Sound3DActor pointers at +0x0 and the audio
//! actor subobject at +0x10 (vtable __vt__19RPSndAudioActorBase, its four
//! sound handles at +0x58).
struct RPGolClubSoundBase {
    char unk00[0x78]; // at 0x0
};

//! The club's sound object (0x84 bytes, kept at RPGolClub+0x4): its own vtable
//! follows the base at +0x78, the state byte fn_802AA380 clears at +0x7C, and
//! the word fn_802A9744 sets to the current player's mask at +0x80.
//! fn_802A9840 calls slot 0x48; fn_802B7770 (RPGolMapObjMato.cpp) calls 0x5C.
class RPGolClubSound : public RPGolClubSoundBase {
public:
    virtual void V0();  // at 0x8
    virtual void V1();  // at 0xC
    virtual void V2();  // at 0x10
    virtual void V3();  // at 0x14
    virtual void V4();  // at 0x18
    virtual void V5();  // at 0x1C
    virtual void V6();  // at 0x20
    virtual void V7();  // at 0x24
    virtual void V8();  // at 0x28
    virtual void V9();  // at 0x2C
    virtual void V10(); // at 0x30
    virtual void V11(); // at 0x34
    virtual void V12(); // at 0x38
    virtual void V13(); // at 0x3C
    virtual void V14(); // at 0x40
    virtual void V15(); // at 0x44
    virtual void V16(); // at 0x48

    u8 m7C;          // at 0x7C
    char unk7D[3];   // at 0x7D
    u32 m80;         // at 0x80 (player mask)
};

//! The club's per-swing state at RPGolClub+0x1874 (0x1AC bytes, built by
//! RPGolSimulateManagerObj): the fields fn_802A8280 samples the club value from.
struct RPGolClubState {
    char unk00[0x4C];    // at 0x0
    f32* mp4C;           // at 0x4C (three floats: the stroke's position)
    char unk50[0xC];     // at 0x50
    u8 m5C;              // at 0x5C (whether the owner has a stroke)
    char unk5D;          // at 0x5D
    u8 m5E;              // at 0x5E (stroke mode)
    char unk5F[0x90 - 0x5F]; // at 0x5F
    u16 m90;             // at 0x90 (stroke kind)
    char unk92[0x98 - 0x92]; // at 0x92
    s32 m98;             // at 0x98 (stroke result)
};

//! The club/aim object at lbl_804BF900 (0x1878 bytes): fn_802AA380 builds it,
//! fn_802AA33C deletes it and fn_802AA714's base is the same stub. It owns the
//! sound object at +0x4, the effect at +0x8, the four clubs at +0xC and the
//! sampled club value tables behind the icon index at +0x1C.
class RPGolClub : public RP_DEBUG_STUB_1 {
public:
    virtual ~RPGolClub() {} // at 0x8

    RPGolClubSound* mpSound; // at 0x4
    RPSysEffect* mpEffect;   // at 0x8 (the effect fn_802AA380 creates)
    RPGolClubItem* mItems[4]; // at 0xC
    s32 mIndex;              // at 0x1C (selected club, 0..3)
    RPGolClub795C* mp20;     // at 0x20 (array of 9, built by fn_802AA044)
    f32 m24[0x101];          // at 0x24 (sampled value per icon index)
    f32* mp428;              // at 0x428 (the curve fn_802A8E34 points into m830)
    f32 m42C[0x101];         // at 0x42C (the curve the bar draws)
    f32 m830[0x10B];         // at 0x830
    s32 mC5C[0x101];         // at 0xC5C (icon index of each club value)
    s32 m1060[0x101];        // at 0x1060 (neighbour below mC5C, -9999 if none)
    s32 m1464[0x101];        // at 0x1464 (neighbour above mC5C)
    s32 m1868;               // at 0x1868 (last sampled icon index, -9999 if none)
    f32 m186C;               // at 0x186C (last sampled club value)
    s32 m1870;               // at 0x1870 (frames the club has blended for)
    RPGolClubState* mp1874;  // at 0x1874
};

// fabricated: retail's destructor of the class below tests the pointer twice,
// which an intermediate base with an inline destructor produces.
class RPGolClubStub : public RP_DEBUG_STUB_1 {
public:
    virtual ~RPGolClubStub() {}
};

//! Class whose constructor is at 0x802AA2A4 and whose deleting destructor is at
//! 0x8029B1DC (vtable at 0x803C795C, destructor only). fabricated: the name is
//! the vtable's address because nothing names the class.
class RPGolClub795C : public RPGolClubStub {
public:
    RPGolClub795C() {} // at 0x802AA2A4
    virtual ~RPGolClub795C() {} // at 0x8

    u16 m4;        // at 0x4 (rumble pattern, first 16 cells)
    u16 m6;        // at 0x6 (rumble pattern, second 16 cells)
    char m8[0x20]; // at 0x8 (pattern text: 16 cells, then 4 more)
    s32 m28;       // at 0x28 (frame count)
};

//! The four-byte object fn_802AA044 creates for the pattern table entries
//! (vtable lbl_803C7E70). fabricated: named for its vtable.
class RPGolClub7E70 : public RP_DEBUG_STUB_1 {
public:
    virtual ~RPGolClub7E70() {} // at 0x8
};

//! One 0x10-byte entry of the collision entry table at RPGolClub7E88+0xC: the
//! two halfwords at +4..+0xE index the vertex arrays at +4/+8 of the owner (the
//! field at +4 the array at +4, the others the array at +8) and +0xE is the
//! entry's own index, returned by fn_802A3F78 and used as a bit number.
struct RPGolKColEntry {
    f32 m0;  // at 0x0
    u16 m4;  // at 0x4
    u16 m6;  // at 0x6
    u16 m8;  // at 0x8
    u16 mA;  // at 0xA
    u16 mC;  // at 0xC
    u16 mE;  // at 0xE
};

//! The 0x2A4-byte object at lbl_804BF908 (vtable lbl_803C7E88): fn_802AA714
//! builds it out of the format strings at lbl_8038E928, fn_802AAC10 creates it
//! (0x2A4 bytes) and fn_802AABCC deletes it. The functions of RPGolKCol.cpp
//! take it as their first argument and read the collision grid below.
//! fabricated: named for its vtable.
class RPGolClub7E88 : public RP_DEBUG_STUB_1 {
public:
    virtual ~RPGolClub7E88() {} // at 0x8
    virtual void V0();          // at 0xC

    u8* mp4;                   // at 0x4 (0xC-byte vertex array indexed by RPGolKColEntry::m4)
    u8* mp8;                   // at 0x8 (0xC-byte vertex array indexed by m6/m8/mA/mC)
    RPGolKColEntry* mpEntries; // at 0xC (entry table, 0x10 bytes each)
    u8* mp10;                  // at 0x10 (node table the grid walk descends)
    f32 mUnk14;                // at 0x14
    f32 mUnk18;                // at 0x18
    f32 mUnk1C;                // at 0x1C
    f32 mUnk20;                // at 0x20
    u32 mUnk24;                // at 0x24
    u32 mUnk28;                // at 0x28
    u32 mUnk2C;                // at 0x2C
    u32 mUnk30;                // at 0x30
    u32 mUnk34;                // at 0x34
    u32 mUnk38;                // at 0x38
    f32 mUnk3C;                // at 0x3C
    f32 mUnk40[3];             // at 0x40 (point fn_802A58CC and fn_802A599C store)
    f32 mUnk4C[2];             // at 0x4C (point fn_802A4068 projects through)
    f32 mUnk54;                // at 0x54
    u16* mp58;                 // at 0x58 (current entry of the list)
    s32 mUnk5C;                // at 0x5C (last plane index)
    u8* mp60;                  // at 0x60 (0x1C-byte plane entries indexed by entry number)
    RPGolKColEntry* mp64;      // at 0x64 (entry fn_802A5E38 selects)
    f32 mUnk68[3];             // at 0x68
    f32 mUnk74;                // at 0x74
    f32 mUnk78;                // at 0x78
    u16 mUnk7C[0x100];         // at 0x7C (the 0x200-byte result buffer; 0x27C is its end)
    u16* mp27C;                // at 0x27C (cursor into mUnk7C)
    u16* mp280;                // at 0x280 (start of the current entry list)
    u32 mUnk284;               // at 0x284
    f32 mUnk288[3];            // at 0x288 (position fn_802A58F4 searches from)
    f32 mUnk294[2];            // at 0x294 (circle centre of the fn_802A433C test)
    f32 mUnk29C;               // at 0x29C (its radius)
    s32 mUnk2A0;               // at 0x2A0
};

//! The four-byte object at lbl_804BF910 (vtable lbl_803C7E98): fn_802AACE8
//! creates it, fn_802AA6B0 is its empty destructor, fn_802AA6B4 its deleting
//! destructor and fn_802AACA4 deletes it. fabricated: named for its vtable.
class RPGolClub7E98 : public RP_DEBUG_STUB_1 {
public:
    virtual ~RPGolClub7E98() {} // at 0x8
    virtual void V0();          // at 0xC
};

//! The 0x668-byte object at lbl_804BF918 (vtable lbl_803C7EA8): fn_802AAF44
//! creates it, fn_802AAF00 deletes it. The word at +0x604 it clears is the
//! message count fn_802AADEC fills the buffers behind it with.
//! fabricated: named for its vtable.
class RPGolClub7EA8 : public RP_DEBUG_STUB_1 {
public:
    virtual ~RPGolClub7EA8() {} // at 0x8
    virtual void V0();          // at 0xC

    char mBuffer[0x20][0x30]; // at 0x4 (one formatted message each)
    s32 m604;                // at 0x604 (number of buffers in use)
    char unk608[0x668 - 0x608];
};

#endif
