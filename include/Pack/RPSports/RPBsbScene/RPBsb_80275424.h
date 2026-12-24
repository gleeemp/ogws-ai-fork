#ifndef RP_SPORTS_BSB_80275424_H
#define RP_SPORTS_BSB_80275424_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RPUtlLytBase.h>
#include <Pack/RPUtility/RPUtlObject.h>

//! @addtogroup rp_bsb
//! @{

/**
 * @brief Layout object held at 0x18 of RPBsbLytTimer
 *
 * TODO(fork): placeholder name and derivation; the class between the base
 * and the byte at 0xAD is not recovered yet.
 */
class RPBsbLytTimerObj : public RPUtlLytBase {
public:
    char unk08[0xAD - 0x08]; // at 0x8
    u8 mUnkAD;               // at 0xAD
};

/**
 * @brief Shows one of two layouts for some time, vtable 803C66D0
 *
 * TODO(fork): placeholder name; no symbol in the binary names the class.
 */
class RPBsbLytTimer : public Unk803C17F8 {
public:
    RPBsbLytTimer();

    virtual ~RPBsbLytTimer(); // at 0x8
    virtual void create();    // at 0xC
    virtual void init();      // at 0x10
    virtual void reset();     // at 0x14
    virtual int calc();       // at 0x18
    virtual int draw();       // at 0x1C
    virtual void VF_0x24();   // at 0x24

public:
    RPUtlLytBase* mpUnk14;     // at 0x14
    RPBsbLytTimerObj* mpUnk18; // at 0x18
    s32 mUnk1C;                // at 0x1C
    f32 mUnk20;                // at 0x20
    u32 mUnk24;                // at 0x24
    u32 mUnk28;                // at 0x28
    u32 mUnk2C;                // at 0x2C
};

//! @}

#endif
