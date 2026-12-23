#ifndef RP_SPORTS_TNS_8022C4A4_H
#define RP_SPORTS_TNS_8022C4A4_H
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>
#include <Pack/types_pack.h>

class RPGrpModelRecord;

// Forward declarations
struct TListNodeList;
class Unk803C43E4;

// fabricated: the classes whose functions live in RPTns_8022C4A4.cpp are
// unnamed in the binary. The layouts below are the ones its functions read and
// write; each class is named after the address that identifies it in the
// binary, and each member sits at the offset every one of those functions uses.

/**
 * @brief The state object of one slot: the object at +0x4 of Unk8022C4A4Slot
 *
 * fn_8022CAD4 and friends (other units) take it as their argument.
 */
class Unk8022C4A4State;

/**
 * @brief Object reached from Unk8022C4A4State at +0xC8
 *
 * fn_8022D790 waits for its position at +0xC to run ahead of the slot's own
 * while its value at +0x1BC is negative.
 */
class Unk8022C4A4Sub {
public:
    char unk00[0xC - 0x0];  // at 0x0
    f32 mUnk0C;             // at 0xC (position compared with the slot's +0x18)
    char unk10[0x1BC - 0x10]; // at 0x10
    f32 mUnk1BC;            // at 0x1BC (negative while the slot waits)
};

class Unk8022C4A4State {
public:
    char unk00[0xBC - 0x0];       // at 0x0
    s32 mState;                   // at 0xBC (1 = fn_8022D924 counts the slot down)
    char unkC0[0xC8 - 0xC0];      // at 0xC0
    Unk8022C4A4Sub* mpSub;        // at 0xC8 (NULL while the state is idle)
    char unkCC[0x1C4 - 0xCC];     // at 0xCC
    s32 mMode;                    // at 0x1C4 (2 = the mode fn_8022E93C skips)
};

/**
 * @brief One element of the slot array a scene walks
 *
 * fn_8022D0EC stores the owning scene at +0x208 of every element of
 * `pScene->mpArray->mpEntries`. The members below are the ones this unit's
 * functions reach; the rest of the object is unknown.
 */
class Unk8022C4A4Slot {
public:
    char unk00[0x4 - 0x0];              // at 0x0
    Unk8022C4A4State* mpState;          // at 0x4
    char unk08[0x10 - 0x8];             // at 0x8
    s32 mCounter;                       // at 0x10 (fn_8022D924 counts it down)
    char unk14[0x18 - 0x14];            // at 0x14
    f32 mUnk18;                         // at 0x18 (compared with the state's +0xC)
    char unk1C[0x24 - 0x1C];            // at 0x1C
    RPGrpModelRecord* mpModelRecord;    // at 0x24 (fn_8022D028 builds it)
    char unk28[0x208 - 0x28];           // at 0x28
    Unk803C43E4* mpOwner;               // at 0x208 (fn_8022D0EC stores the scene here)
    char unk20C[0x274 - 0x20C];         // at 0x20C
};

/**
 * @brief 0x80-byte widget built by fn_8022E310 (vtable lbl_803C4438)
 *
 * The constructor calls fn_80219CD8 (the constructor of its base, in another
 * unit) and then stores the vtable and the four groups of four floats below.
 * Because the base constructor has no name yet, the vptr is carried as data
 * rather than as a base class with a constructor.
 *
 * TODO(fork): the same object is declared as Unk8022C4A4 in the unit, for the
 * one virtual fn_8022E100 calls; merging them needs the ten other virtuals of
 * lbl_803C4438, which are not named yet.
 */
class Unk803C4438 {
public:
    void** mpVtbl;                 // at 0x0 (lbl_803C4438)
    void* mpUnk04;                 // at 0x4 (fn_8022D950 passes it on)
    f32 mUnk08;                    // at 0x8 (fn_8022D950 writes a roll here)
    s32 mUnk0C;                    // at 0xC (fn_8022DD0C indexes the pmf table)
    s32 mUnk10;                    // at 0x10 (fn_8022D590's countdown)
    s32 mUnk14;                    // at 0x14 (fn_8022DD0C counts it up)
    f32 mUnk18;                    // at 0x18 (fn_8022E110 initializes it)
    f32 mUnk1C;                    // at 0x1C (fn_8022D950 lerps a roll here)
    f32 mUnk20;                    // at 0x20 (fn_8022DD0C's input value)
    f32 mUnk24;                    // at 0x24 (fn_8022E110 initializes it)
    s32 mUnk28;                    // at 0x28 (fn_8022D950 counts it up)
    s32 mUnk2C;                    // at 0x2C (fn_8022E110's sound flag)
    f32 mUnk30;                    // at 0x30
    f32 mUnk34;                    // at 0x34
    f32 mUnk38;                    // at 0x38
    f32 mUnk3C;                    // at 0x3C
    f32 mUnk40;                    // at 0x40
    f32 mUnk44;                   // at 0x44
    f32 mUnk48;                    // at 0x48
    f32 mUnk4C;                    // at 0x4C
    f32 mUnk50;                    // at 0x50
    f32 mUnk54;                    // at 0x54
    f32 mUnk58;                    // at 0x58 (fn_8022D950 lerps it into a roll)
    f32 mUnk5C;                    // at 0x5C
    f32 mUnk60;                    // at 0x60
    f32 mUnk64;                    // at 0x64
    f32 mUnk68;                    // at 0x68
    f32 mUnk6C;                    // at 0x6C (fn_8022D950's signed pan source)
    f32 mUnk70;                    // at 0x70
    f32 mUnk74;                    // at 0x74
    f32 mUnk78;                    // at 0x78
    f32 mUnk7C;                    // at 0x7C
};

/**
 * @brief The slot container built by fn_8022D0EC (vtable lbl_803C43D8)
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * vtable (lbl_803C43D8, three slots) holds this unit's destructor and nothing
 * else, so the class adds no virtual of its own over RP_DEBUG_STUB_2. The
 * class itself is defined in the unit: its constructor builds the slot array
 * and the two node lists, and no separate constructor symbol exists in the
 * binary.
 */
class Unk803C43D8;

/**
 * @brief Node whose deleting destructor this unit emits, vtable lbl_803C43E4
 *
 * TODO(fork): placeholder name; same evidence as Unk803C43D8. Its vtable
 * (lbl_803C43E4, three slots) holds this unit's destructor and nothing else.
 */
class Unk803C43E4 : public RP_DEBUG_STUB_2 {
public:
    virtual ~Unk803C43E4(); // at 0x8

    s32 mCount;               // at 0x4 (50 slots; fn_8022D0EC sets it)
    Unk803C43D8* mpContainer; // at 0x8
    f32 mUnkC;                // at 0xC
    f32 mUnk10;               // at 0x10
    f32 mUnk14;               // at 0x14
    f32 mUnk18;               // at 0x18
    f32 mUnk1C;               // at 0x1C
    f32 mUnk20;               // at 0x20
    s32 mUnk24;               // at 0x24
};

/**
 * @brief Node whose deleting destructor this unit emits, vtable lbl_803C4468
 *
 * TODO(fork): placeholder name; same evidence as Unk803C43D8. Its vtable
 * (lbl_803C4468, four slots) holds this unit's destructor and nothing else.
 */
class Unk803C4468 : public RP_DEBUG_STUB_2 {
public:
    virtual ~Unk803C4468(); // at 0x8
};

/**
 * @brief Roll settings entry reached from lbl_804BDDF0, as this unit sees it
 *
 * TODO(fork): placeholder name; fn_80233BF4 points lbl_804BDDF0 at entries of
 * the table at lbl_803C4418. fn_8022D950 lerps between +0x8 and +0xC and
 * checks the word at +0x0.
 */
struct Unk803C4418Entry {
    u32 mUnk00;             // at 0x0
    f32 mUnk04;             // at 0x4 (the frame delta fn_8022D590 adds)
    f32 mUnk08;             // at 0x8 (the lerp low end)
    f32 mUnk0C;             // at 0xC (the lerp high end)
};

/**
 * @brief Sound context at lbl_804BF768, as the scene units see it
 *
 * TODO(fork): placeholder; shared with RPTns_8023E50C.h (one layout).
 * fn_8022D950 follows the pointer at 0x24 to the scene's roll object and
 * reads the word at 0xC of its 0x1A0 pointer.
 */
struct Unk804BF768 {
    char unk00[0x10 - 0x0];  // at 0x0
    s32 mUnk10;              // at 0x10
    void* mpUnk14;           // at 0x14
    void* mpUnk18;           // at 0x18
    void* mpUnk1C;           // at 0x1C
    char unk20[0x24 - 0x20]; // at 0x20
    void* mpUnk24;           // at 0x24
    void* mpUnk28;           // at 0x28
    void* mpUnk2C;           // at 0x2C
    void* mpUnk30;           // at 0x30
};

/**
 * @brief Roll object at 0x24 of Unk804BF768, as this unit sees it
 *
 * TODO(fork): placeholder; only the pointer at 0x1A0 is followed here.
 */
struct Unk8022C4A4Roll {
    u8 unk00[0x1A0 - 0x0]; // at 0x0
    void* mpUnk1A0;        // at 0x1A0
};

/**
 * @brief Roll context at 0x1A0 of Unk8022C4A4Roll, as this unit sees it
 *
 * TODO(fork): placeholder; fn_8022D950 checks the word at 0xC to pick the
 * sign of the roll's sine.
 */
struct Unk8022C4A4RollCtx {
    u8 unk00[0xC - 0x0]; // at 0x0
    s32 mUnkC;           // at 0xC
};

/**
 * @brief Node of the lists owned by this unit
 *
 * Declared here once for the units of the scene that walk these lists; the
 * other copies still in their own units are open cleanup work (R1).
 */
struct TListNode {
    u32* mpValue;      // at 0x0
    TListNode* mpNext; // at 0x4
    TListNode* mpPrev; // at 0x8
};

// The element constructor __construct_new_array runs on every node, and the
// runtime routine that calls it; both as this unit uses them.
extern "C" TListNode* fn_8022D49C(TListNode* pNode);
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 size, u32 count);

/**
 * @brief List of nodes, with its free list
 */
struct TListNodeList {
    TListNodeList(s32 count) {
        mHead.mpValue = new u32;
        mHead.mpNext = NULL;
        mHead.mpPrev = NULL;
        mpValue = new u32;
        mpFreeNode = NULL;
        field_0x1C = 0;

        TListNode* pNodeArray = (TListNode*)__construct_new_array(
            ::operator new[](count * sizeof(TListNode) + 0x10),
            (void*)fn_8022D49C, NULL, sizeof(TListNode), count);

        mpNodeArray = pNodeArray;
        mpLastNode = pNodeArray + count - 1;
        mHead.mpNext = NULL;
        mHead.mpPrev = NULL;
        field_0x1C = 0;
        mpFreeNode = pNodeArray;

        TListNode* pNode = pNodeArray;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < mpLastNode);

        pNode->mpNext = NULL;
        field_0x20 = 0;
        field_0x24 = 0;
    }

    /**
     * @brief Empties the list and rebuilds its free list
     */
    void Reset() {
        mHead.mpNext = NULL;
        mHead.mpPrev = NULL;
        field_0x1C = 0;
        mpFreeNode = mpNodeArray;

        TListNode* pNode = mpNodeArray;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < mpLastNode);

        pNode->mpNext = NULL;
        field_0x20 = 0;
        field_0x24 = 0;
    }

    TListNode* mpNodeArray; // at 0x0
    TListNode* mpLastNode;  // at 0x4
    TListNode mHead;        // at 0x8
    u32* mpValue;           // at 0x14
    TListNode* mpFreeNode;  // at 0x18
    u32 field_0x1C;         // at 0x1C
    u32 field_0x20;         // at 0x20
    u32 field_0x24;         // at 0x24
};

/**
 * @brief Object at the value of a list node, as fn_8022C708 reads it
 */
class Unk8022C708Obj {
public:
    char unk00[0x10 - 0x0]; // at 0x0
    f32 mUnk10;           // at 0x10
    char unk14[0x1B0 - 0x14]; // at 0x14
    s32 mUnk1B0;          // at 0x1B0
    char unk1B4[0x1C4 - 0x1B4]; // at 0x1B4
    s32 mUnk1C4;          // at 0x1C4
    char unk1C8[0x1D8 - 0x1C8]; // at 0x1C8
    f32 mUnk1D8;          // at 0x1D8
};

/**
 * @brief Array of the two node lists fn_8022C708 moves nodes between
 */
class Unk8022C708Array {
public:
    char unk00[0xC - 0x0];    // at 0x0
    TListNodeList* mpListA; // at 0xC
    TListNodeList* mpListB; // at 0x10
    char unk14[0x18 - 0x14]; // at 0x14
    void* mpUnk18;          // at 0x18
};

/**
 * @brief Object whose lists fn_8022C708 walks
 */
class Unk8022C708 {
public:
    char unk00[0x8 - 0x0];     // at 0x0
    Unk8022C708Array* mpArray; // at 0x8
};

/**
 * @brief One accelerometer sample of the ring buffer
 */
struct Unk8022E534Point {
    f32 x; // at 0x0
    f32 y; // at 0x4
};

/**
 * @brief Object whose accelerometer history fn_8022E534 ranks
 *
 * The ring at +0x4 holds the samples; +0x404 is the position the walk starts
 * from and the six values at +0x434 keep the largest sample distances.
 */
class Unk8022E534 {
public:
    char unk00[0x4 - 0x0];             // at 0x0
    Unk8022E534Point mPoints[128];    // at 0x4 (ends at 0x404)
    Unk8022E534Point* mpUnk404;       // at 0x404
    f32 mUnk408;                     // at 0x408
    f32 mUnk40C;                     // at 0x40C
    f32 mUnk410;                     // at 0x410
    f32 mUnk414;                     // at 0x414
    f32 mUnk418;                     // at 0x418
    f32 mUnk41C;                     // at 0x41C
    f32 mUnk420;                     // at 0x420
    f32 mUnk424;                     // at 0x424
    s32 mUnk428;                     // at 0x428
    s32 mUnk42C;                     // at 0x42C
    f32 mUnk430;                     // at 0x430
    f32 mValues[6];                  // at 0x434
    char unk44C[0x458 - 0x44C];       // at 0x44C
};

#endif
