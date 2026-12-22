#ifndef RP_SPORTS_BSB_80274CF0_H
#define RP_SPORTS_BSB_80274CF0_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_80272A5C.h>
#include <Pack/RPUtility/RPUtlLytBase.h>

// Forward declarations
class RPBsbTimerGroupMgr;

//! @addtogroup rp_bsb
//! @{

// Forward declarations
class Unk8027B9C0Obj;

/******************************************************************************
 *
 * RPBsbTimerGroupMgr
 *
 ******************************************************************************/

/**
 * @brief Manager word block read by RPBsbTimerGroup's update (fn_80274D18)
 *
 * The words at 0x4/0x8/0xC are the per-sub indexes its update compares
 * against, and the word at 0x60 is forwarded to fn_8027CA88. The pointer is
 * stored by the group constructor fn_8027508C.
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
struct RPBsbTimerGroupMgr {
    char unk00[0x4];          // at 0x0
    u32 mUnk04;               // at 0x4
    u32 mUnk08;               // at 0x8
    u32 mUnk0C;               // at 0xC
    char unk10[0x60 - 0x10];  // at 0x10
    u32 mUnk60;               // at 0x60
};

/******************************************************************************
 *
 * RPBsbTimerGroup
 *
 ******************************************************************************/

/**
 * @brief Object owning three RPBsbTimerState subs (0x3C bytes, vtable lbl_803C6658)
 *
 * The first 0x14 bytes are the object base (vtable, previous/next link, key
 * and state, built by fn_801BFE4C); the members from 0x14 are the ones this
 * unit drives: the animation flag at 0x14 fn_80274E54/fn_80274E98 toggle,
 * the state at 0x18 fn_80274D04 sets and fn_80274D18 switches on, the index
 * at 0x1C, the manager at 0x28 and the layout object at 0x2C. Its update
 * (fn_80274D18, slot 0x18) syncs each sub's index with the manager words.
 * The eight slots are the entries of lbl_803C6658, named by offset as open
 * work.
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class RPBsbTimerGroup {
public:
    virtual void unk08(); // at 0x8
    virtual void unk0C(); // at 0xC
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
    virtual void unk20(); // at 0x20
    virtual void unk24(); // at 0x24

    char unk04[0x14 - 0x04];        // at 0x4
    s32 mUnk14;                     // at 0x14
    s32 mUnk18;                     // at 0x18
    u32 mUnk1C;                     // at 0x1C
    u32 mUnk20;                     // at 0x20
    f32 mUnk24;                     // at 0x24
    RPBsbTimerGroupMgr* mpMgr;      // at 0x28
    void* mpUnk2C;                  // at 0x2C
    RPBsbTimerState* mpObjs[3];     // at 0x30
};

/******************************************************************************
 *
 * RPBsbLytTimerObj
 *
 ******************************************************************************/

/**
 * @brief Layout object held at 0x18 of RPBsbLytTimer
 *
 * fn_801C33F0 and fn_801C3374 operate on it (their unit keeps the same
 * object as Unk801C3374) and the byte at 0xAD is the flag fn_802754AC
 * tests. Only the virtual slots 0x10 and 0x14 (calc and draw of the
 * RPUtlLytBase base) and the byte at 0xAD are evidenced here.
 *
 * TODO(fork): placeholder name and derivation; the class between the base
 * and the byte at 0xAD is not recovered yet.
 */
class RPBsbLytTimerObj : public RPUtlLytBase {
public:
    char unk04[0xAD - 0x04]; // at 0x4
    u8 mUnkAD;               // at 0xAD
};

/******************************************************************************
 *
 * RPBsbLytTimer
 *
 ******************************************************************************/

/**
 * @brief Timed layout object (0x30 bytes, vtable lbl_803C66D0)
 *
 * fn_802754AC (slot 0x18) plays the layout at 0x14 or at 0x18 once the
 * timer at 0x20 passes its limit, fn_80275428 (slot 0x1C) draws whichever
 * is set, and fn_80275630 clears the words from 0x1C. The eight slots are
 * the entries of lbl_803C66D0, named by offset as open work. The layout at
 * 0x14 is an Unk8027B300, a RPUtlLytBase.
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class RPBsbLytTimer {
public:
    virtual void unk08(); // at 0x8
    virtual void unk0C(); // at 0xC
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
    virtual void unk20(); // at 0x20
    virtual void unk24(); // at 0x24

    char unk04[0x14 - 0x04];          // at 0x4
    RPUtlLytBase* mpUnk14;            // at 0x14
    RPBsbLytTimerObj* mpUnk18;        // at 0x18
    s32 mUnk1C;                       // at 0x1C
    f32 mUnk20;                       // at 0x20
    u32 mUnk24;                       // at 0x24
    u32 mUnk28;                       // at 0x28
    u32 mUnk2C;                       // at 0x2C
};

/******************************************************************************
 *
 * Unk803C66F8
 *
 ******************************************************************************/

/**
 * @brief Timed layout object (0x30 bytes, vtable lbl_803C66F8)
 *
 * The sibling of RPBsbLytTimer: the same 0x30-byte shape over the same base,
 * but its byte at 0x2C is a flag where RPBsbLytTimer's word is a counter.
 * fn_802759E4 is its constructor, fn_8027591C (slot 0x14) resets it and posts
 * two messages on the layout at 0x14, and fn_8027571C (slot 0x18) updates it.
 * The eight slots are the entries of lbl_803C66F8, named by offset as open
 * work.
 *
 * TODO(fork): placeholder name and name only; no symbol in the binary names
 * the class.
 */
class Unk803C66F8 {
public:
    virtual void unk08(); // at 0x8
    virtual void unk0C(); // at 0xC
    virtual void unk10(); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18
    virtual void unk1C(); // at 0x1C
    virtual void unk20(); // at 0x20
    virtual void unk24(); // at 0x24

    char unk04[0x14 - 0x04];    // at 0x4
    Unk8027B9C0Obj* mpUnk14;   // at 0x14
    s32 mUnk18;                // at 0x18
    s32 mUnk1C;                // at 0x1C
    f32 mUnk20;                // at 0x20
    s32 mUnk24;                // at 0x24
    u32 mUnk28;                // at 0x28
    u8 mUnk2C;                 // at 0x2C
};

//! @}

#endif
