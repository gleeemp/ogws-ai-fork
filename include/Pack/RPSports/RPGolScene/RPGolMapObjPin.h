#ifndef RP_GOL_MAP_OBJ_PIN_H
#define RP_GOL_MAP_OBJ_PIN_H
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/IRPGrpModelCallback.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjBase.h>

//! @addtogroup rp_gol
//! @{

/**
 * @brief Golf map object (a pin: a map object that hangs a line below itself)
 *
 * fabricated: the class has no name in the binary, so it is named after the
 * unit that holds its constructor, its callback and its update functions.
 * It is a map object that the model calls back through
 * RPGrpModel::SetCallback, and it holds one more map object node inline. The
 * field manager keeps an array of them, 0xEC bytes apart.
 */
class RPGolMapObjPin : public RPGolMapObjBase, public IRPGrpModelCallback {
public:
    RPGolMapObjPin();
    virtual ~RPGolMapObjPin() {} // at 0x8

    virtual void EditJointLocalMtx(RPGrpModel* pModel, u16 idx,
                                   nw4r::math::MTX34* pMtx,
                                   nw4r::math::VEC3* pScale); // at 0xC

    f32 mUnk54;                // at 0x54 (alpha the drawn line fades with)
    f32 mUnk58;                // at 0x58 (animation length in frames, minus one)
    u8 mUnk5C;                 // at 0x5C (set while the pin is off camera)
    char unk5D;                // at 0x5D
    u16 mUnk5E;                // at 0x5E (first model callback joint index)
    u16 mUnk60;                // at 0x60 (second model callback joint index)
    char unk62[0x64 - 0x62];   // at 0x62
    RPGolMapObjBase mNode;     // at 0x64
    f32 mUnkB4;                // at 0xB4 (normalized blend index)
    f32 mUnkB8;                // at 0xB8 (angle the line is tilted with)
    f32 mUnkBC[4][3];          // at 0xBC (basis tested against the ball point)
};

//! @}

#endif
