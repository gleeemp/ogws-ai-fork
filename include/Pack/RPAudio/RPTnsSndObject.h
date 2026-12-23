#ifndef RP_AUDIO_TNS_SND_OBJECT_H
#define RP_AUDIO_TNS_SND_OBJECT_H
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>
#include <Pack/RPGraphics/RPGrpModelRecord.h>

#include <egg/gfxe.h>

#include <nw4r/math.h>

//! @addtogroup rp_audio
//! @{

// Forward declarations
class RPSysEffect;
class RPGrpShadowTexture;
class Unk803C4658;
template <int N> class TRPSndObject;
class RPTnsSndEntry;     // fabricated: see below
class RPTnsSndPosSource; // fabricated: see below
struct RPTnsSndEntryList; // fabricated: see below
struct RPTnsSndSub;      // fabricated: see below

/**
 * @brief Tennis scene sound object (fabricated name)
 *
 * @details The real class name is not in symbols.txt (its methods are the
 * fn_8021C9D4..fn_8021DB78 group in TRPSndObject4.cpp). The layout below is
 * proven by the offsets those methods use: pointer members at 0x8..0x14,
 * model holder at 0x1C, model records at 0x24/0x28, manager index at 0x40,
 * four mirrored position vectors at 0x44, state at 0xBC and flags at 0xC0.
 * The class name is invented and marked fabricated; member names are by
 * offset where no use proves a meaning.
 */
class RPTnsSndObject : public RP_DEBUG_STUB_2 {
public:
    TRPSndObject<4>* mpSndObject; // at 0x4
    RPTnsSndPosSource* mpUnk08; // at 0x8
    RPTnsSndPosSource* mpUnk0C; // at 0xC
    RPTnsSndPosSource* mpUnk10; // at 0x10
    RPTnsSndSub* mpUnk14;       // at 0x14 (the trail object, see Unk803C40B8)
    RPGrpShadowTexture* mpShadowTexture; // at 0x18
    void* mpUnk1C; // at 0x1C
    void* mpUnk20; // at 0x20
    RPGrpModelRecord* mpRecord1; // at 0x24
    RPGrpModelRecord* mpRecord2; // at 0x28
    s32 mUnk2C; // at 0x2C
    s32 mUnk30; // at 0x30
    s32 mUnk34; // at 0x34
    RPTnsSndSub* mpUnk38; // at 0x38
    u32 mUnk3C; // at 0x3C
    u32 mUnk40; // at 0x40
    nw4r::math::VEC3 mVecs[4]; // at 0x44
    nw4r::math::_VEC3 mVec74; // at 0x74
    s32 mUnk80; // at 0x80
    f32 mUnk84; // at 0x84
    f32 mUnk88; // at 0x88 (value RPTns_8023A7D4 scales its trail value by)
    f32 mUnk8C; // at 0x8C
    f32 mUnk90; // at 0x90
    f32 mUnk94; // at 0x94
    f32 mUnk98; // at 0x98
    f32 mUnk9C; // at 0x9C
    f32 mUnkA0; // at 0xA0
    f32 mUnkA4; // at 0xA4
    f32 mUnkA8; // at 0xA8
    f32 mUnkAC; // at 0xAC
    f32 mUnkB0; // at 0xB0
    f32 mUnkB4; // at 0xB4
    f32 mUnkB8; // at 0xB8
    s32 mUnkBC; // at 0xBC (cmpwi in fn_8021A110, so a signed word)
    u32 mFlagsC0; // at 0xC0
    RPTnsSndEntryList* mpUnkC4; // at 0xC4
    RPTnsSndEntry* mpEntryC8; // at 0xC8
    RPTnsSndEntry* mpEntryCC; // at 0xCC
    RPSysEffect* mppEffects[12]; // at 0xD0
};

/**
 * @brief Position source object held at RPTnsSndObject+0x8/0xC/0x10 (fabricated)
 *
 * @details Five position vectors start at 0x8 (stride 0xC); the mirror
 * methods in TRPSndObject4.cpp read elements 0, 2, 3 and 4, and the
 * fn_8021CB48/fn_8021CB54 accessors return elements 1 and 0. The owner word at
 * 0x4 is the object the source is linked into (fn_8021BC9C and friends point
 * it back at their receiver).
 */
struct RPTnsSndPosSource {
    char unk0[0x4];      // at 0x0
    void* mpOwner;       // at 0x4
    nw4r::math::VEC3 mVecs[5]; // at 0x8
    f32 mUnk44;          // at 0x44
    f32 mUnk48;          // at 0x48
};

/**
 * @brief Ring of entry slots at RPTnsSndObject+0xC4 (fabricated)
 *
 * @details base/end bound the array, head/tail the used range and free the
 * next reusable slot: fn_8021C04C takes an entry from tail and advances it,
 * fn_8021BE50 returns one to the ring. The entries are RPTnsSndEntry pointers.
 */
struct RPTnsSndEntryList {
    RPTnsSndEntryList() {
        mpBase = new RPTnsSndEntry*[11];
        mpEnd = mpBase + 10;
        mpHead = mpBase;
        mpTail = mpBase;
        mpFree = mpBase;
    }

    RPTnsSndEntry** mpBase; // at 0x0
    RPTnsSndEntry** mpEnd;  // at 0x4
    RPTnsSndEntry** mpHead; // at 0x8
    RPTnsSndEntry** mpTail; // at 0xC
    RPTnsSndEntry** mpFree; // at 0x10

    /**
     * @brief Removes an entry from the ring, shifting the rest down
     *
     * @param pEntry Entry to remove
     * @return Whether the entry was in the ring
     */
    bool Remove(RPTnsSndEntry* pEntry);

    /**
     * @brief Tests whether an entry is in the used range of the ring
     *
     * @param pEntry Entry to look for
     */
    bool Contains(RPTnsSndEntry* pEntry);

    /**
     * @brief Appends an entry unless it is already there or the ring is full
     *
     * @param pEntry Entry to append
     */
    void Append(RPTnsSndEntry* pEntry);

    /**
     * @brief Returns the slot after one, wrapping at the end
     *
     * @param pp Slot
     */
    RPTnsSndEntry** Next(RPTnsSndEntry** pp);

    /**
     * @brief Returns the slot before one, wrapping at the start
     *
     * @param pp Slot
     */
    RPTnsSndEntry** Prev(RPTnsSndEntry** pp);
};

/**
 * @brief One entry of the sound object's ring, returned by fn_8021BD48 (fabricated)
 *
 * @details The fields are the ones the tennis scene reads: the position at
 * 0x8, the value at 0x1BC and the two pointers at 0x1E0/0x1E4 that the scene
 * update passes on (0x1E0 is the player object fn_802191E0 writes through).
 */
class RPTnsSndEntry {
public:
    char unk00[0x8];           // at 0x0
    nw4r::math::VEC3 mVec08;   // at 0x8
    char unk14[0x1BC - 0x14];  // at 0x14
    f32 mUnk1BC;              // at 0x1BC
    f32 mUnk1C0;              // at 0x1C0
    s32 mUnk1C4;              // at 0x1C4 (state RPTns_8021A804 compares with 2)
    u32 mUnk1C8;              // at 0x1C8
    char unk1CC[0x1D0 - 0x1CC]; // at 0x1CC
    s32 mUnk1D0;              // at 0x1D0
    char unk1D4[0x1D8 - 0x1D4]; // at 0x1D4
    f32 mUnk1D8;              // at 0x1D8
    RPTnsSndObject* mpSound; // at 0x1DC (the sound object the entry belongs to)
    void* mpUnk1E0;           // at 0x1E0
    void* mpUnk1E4;           // at 0x1E4
    char unk1E8[0x1F8 - 0x1E8]; // at 0x1E8
    nw4r::math::VEC3 mVec1F8; // at 0x1F8
};

/**
 * @brief Subobject reached through RPTnsSndObject+0x14 and +0x38 (fabricated)
 *
 * @details Both pointers only ever have the word at 0x8 read: RPTns_802178E0
 * compares it with 0/1 and passes it to EGG::CoreControllerMgr::getNthController.
 */
struct RPTnsSndSub {
    char unk0[0x4];      // at 0x0
    union {
        void* mpOwner;   // at 0x4 (nodes linked into RPTnsSndObject::mpUnk14)
        s32 mUnk04;      // at 0x4 (index RPTns_8021A804 reads through mpUnk38)
        u16 mUnk04Half;  // at 0x4 (frame count fn_80224874 reads)
    };
    s32 mUnk8;           // at 0x8
    f32 mUnk0C;          // at 0xC (weight fn_80219DE8 passes on)
    char unk10[0x14 - 0x10]; // at 0x10
    union {
        s32 mUnk14;      // at 0x14 (state RPTns_8023A7D4 tests through 0x38)
        f32 mUnk14f;     // at 0x14 (the same word as a weight, fn_80219DE8)
    };
    f32 mUnk18;          // at 0x18 (position weight RPTns_80235CD0 compares)
    char unk1C[0x24 - 0x1C]; // at 0x1C
    f32 mUnk24;          // at 0x24 (weight RPTns_80235CD0 squares)
    s32 mUnk28;          // at 0x28 (flag RPTns_80235CD0 tests)
    char unk2C[0x54 - 0x2C]; // at 0x2C
    f32 mUnk54;          // at 0x54 (aim angle fn_8021A3BC writes)
};

/**
 * @brief Per-object info array reached through the sound manager (fabricated)
 */
struct RPTnsSndInfoArray {
    char unk0[0x4];        // at 0x0
    s32 mUnk04;            // at 0x4 (state compared with cmpwi)
    s32 mUnk08;            // at 0x8
    s32 mUnk0C;            // at 0xC
    u32 mUnk10;            // at 0x10
    u32 mUnk14;            // at 0x14
    u32 mFlags[1];         // at 0x18
    char unk1C[0x28 - 0x1C]; // at 0x1C
    s32 mUnk28;            // at 0x28
    s32 mUnk2C;            // at 0x2C
    s32 mUnk30;            // at 0x30
    s32 mUnk34;            // at 0x34
};

/**
 * @brief Manager subobject holding the info array pointer (fabricated)
 */
struct RPTnsSndInfoHolder {
    char unk0[0x1A0]; // at 0x0
    RPTnsSndInfoArray* mpInfo; // at 0x1A0
};

/**
 * @brief Sound manager reached through lbl_804BF768 (fabricated)
 */
struct RPTnsSndMgr {
    char unk0[0x14]; // at 0x0
    Unk803C4658* mpUnk14; // at 0x14
    u32* mpTable;    // at 0x18
    char unk1C[0x24 - 0x1C]; // at 0x1C
    RPTnsSndInfoHolder* mpInfoHolder; // at 0x24
};

/**
 * @brief Object behind RPTnsSndObject+0x1C, holding a model (fabricated)
 */
struct RPTnsSndModelHolder {
    char unk0[0x4]; // at 0x0
    RPGrpModel* mpModel; // at 0x4
};

/**
 * @brief Object returned for RPTnsSndObject+0x14 (fabricated)
 */
struct RPTnsSndUnkObj {
    char unk0[0x1EC]; // at 0x0
    void* mpUnk1EC;   // at 0x1EC
};

//! @}

#endif
