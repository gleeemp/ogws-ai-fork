#ifndef RP_SPORTS_BOX_SCENE_RPBOX_80306A8C_H
#define RP_SPORTS_BOX_SCENE_RPBOX_80306A8C_H
#include <Pack/types_pack.h>

//! @addtogroup rp_sports
//! @{

/**
 * @brief Counts the hits a boxer takes in a row
 * @details RPBoxStage makes one for each boxer. Each hit starts a wait; the
 * count goes back to zero when the wait is over.
 *
 * TODO(fork): placeholder name; the class is not named in any string or
 * assert in the retail image.
 */
class Unk803C9D38 {
public:
    u16 mCount;  // at 0x0
    f32 mTimer;  // at 0x4
    u16 mLength; // at 0x8 (length of the wait)
    f32 mRate;   // at 0xC (part of the wait that is left)
    u16 mTotal;  // at 0x10
    s32 mUnk14;  // at 0x14

public:
    Unk803C9D38();
    virtual ~Unk803C9D38() {} // at 0x8

    void clear() {
        mCount = 0;
        mTimer = 0.0f;
        mLength = 0;
        mRate = 0.0f;
        mTotal = 0;
        mUnk14 = 2;
    }
}; // size = 0x1C

//! @}

#endif
