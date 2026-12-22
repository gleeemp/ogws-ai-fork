#ifndef RP_BOX_EFFECT_H
#define RP_BOX_EFFECT_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RPUtlState.h>

//! @addtogroup rp_box
//! @{

/**
 * @brief Effect director of the boxing scene, vtable __vt__11Unk803C8AF4
 *
 * TODO(fork): placeholder names; the class is not named in symbols.txt, and
 * RPBoxMainGame.h views the same object as RPBoxMainGameObjAC. Only the
 * constructor uses this declaration so far.
 */
class Unk803C8AF4 {
public:
    Unk803C8AF4();

    s32 mType;                  // at 0x0
    RPUtlState<u8> mMain;       // at 0x4
    RPUtlState<u8> mSub;        // at 0x18
    u8 unk2C[0xEC - 0x2C];      // at 0x2C

    virtual ~Unk803C8AF4();     // at 0x8
    virtual void Reset();       // at 0xC
    virtual void Exit();        // at 0x10
    virtual void LoadResource();// at 0x14
    virtual void Calculate();   // at 0x18
    virtual void Draw();        // at 0x1C
    virtual void Configure();   // at 0x20
    virtual void Unconfigure(); // at 0x24
    virtual void UserCalc();    // at 0x28
};

//! @}

#endif
