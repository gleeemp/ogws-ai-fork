#ifndef RP_SPORTS_TNS_8022C4A4_H
#define RP_SPORTS_TNS_8022C4A4_H
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>
#include <Pack/types_pack.h>

class RPGrpModelRecord;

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
    char unk04[0x34 - 0x4];        // at 0x4
    f32 mUnk34;                    // at 0x34
    f32 mUnk38;                    // at 0x38
    f32 mUnk3C;                    // at 0x3C
    f32 mUnk40;                    // at 0x40
    char unk44[0x48 - 0x44];       // at 0x44
    f32 mUnk48;                    // at 0x48
    f32 mUnk4C;                    // at 0x4C
    f32 mUnk50;                    // at 0x50
    f32 mUnk54;                    // at 0x54
    char unk58[0x5C - 0x58];       // at 0x58
    f32 mUnk5C;                    // at 0x5C
    f32 mUnk60;                    // at 0x60
    f32 mUnk64;                    // at 0x64
    f32 mUnk68;                    // at 0x68
    char unk6C[0x70 - 0x6C];       // at 0x6C
    f32 mUnk70;                    // at 0x70
    f32 mUnk74;                    // at 0x74
    f32 mUnk78;                    // at 0x78
    f32 mUnk7C;                    // at 0x7C
};

/**
 * @brief Node whose deleting destructor this unit emits, vtable lbl_803C43D8
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * vtable (lbl_803C43D8, three slots) holds this unit's destructor and nothing
 * else, so the class adds no virtual of its own over RP_DEBUG_STUB_2.
 */
class Unk803C43D8 : public RP_DEBUG_STUB_2 {
public:
    virtual ~Unk803C43D8(); // at 0x8
};

/**
 * @brief Node whose deleting destructor this unit emits, vtable lbl_803C43E4
 *
 * TODO(fork): placeholder name; same evidence as Unk803C43D8. Its vtable
 * (lbl_803C43E4, three slots) holds this unit's destructor and nothing else.
 */
class Unk803C43E4 : public RP_DEBUG_STUB_2 {
public:
    virtual ~Unk803C43E4(); // at 0x8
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

/**
 * @brief List of nodes, with its free list
 */
struct TListNodeList {
    TListNode* mpNodeArray; // at 0x0
    TListNode* mpLastNode;  // at 0x4
    TListNode mHead;        // at 0x8
    u32* mpValue;           // at 0x14
    TListNode* mpFreeNode;  // at 0x18
    u32 field_0x1C;         // at 0x1C
    u32 field_0x20;         // at 0x20
    u32 field_0x24;         // at 0x24
};

#endif
