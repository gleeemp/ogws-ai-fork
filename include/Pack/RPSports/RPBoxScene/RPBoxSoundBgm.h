#ifndef RP_BOX_SOUND_BGM_H
#define RP_BOX_SOUND_BGM_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene/RPBox_802E0DD4SndActor.h>

#include <nw4r/math.h>

//! @addtogroup rp_box
//! @{

/**
 * @brief Per-player sound entry of the boxing scene's sound object
 *
 * TODO(fork): placeholder names; the object below is not named in
 * symbols.txt. Layout evidence: fn_802EDAAC resets the three vectors of
 * each entry (0x14/0x20/0x2C and 0x48/0x54/0x60), which places the entries
 * at 0x4 and 0x38, and fn_802ECC84 passes the pointer at +0x0 to
 * fn_802E15AC and the one at +0xC to fn_802E1FAC.
 */
struct Unk802EE1DCEntry {
    // total size: 0x34
    void* mpUnk0;            // at 0x0
    char unk4[0xC - 0x4];    // at 0x4
    void* mpUnkC;            // at 0xC
    nw4r::math::VEC3 mVec10; // at 0x10
    nw4r::math::VEC3 mVec1C; // at 0x1C
    nw4r::math::VEC3 mVec28; // at 0x28
};

/**
 * @brief Sound object owned by the boxing scene at 0xA4
 *
 * TODO(fork): placeholder name; fn_802EE1DC creates it with `operator
 * new(0x78)` and stores the word at 0x74 (`lbl_803C9670`), which is left
 * unnamed because nothing in this unit reads it.
 */
struct Unk802EE1DCObj {
    // total size: 0x78
    void* mpUnk0;                 // at 0x0
    Unk802EE1DCEntry mEntries[2]; // at 0x4
    Unk802E0DD4Obj16* mpActor;    // at 0x6C
    s32 mUnk70;                   // at 0x70
    char unk74[0x78 - 0x74];      // at 0x74
};

//! @}

#endif
