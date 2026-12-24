#ifndef RP_SPORTS_GOL_PLAYER_MODEL_H
#define RP_SPORTS_GOL_PLAYER_MODEL_H
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/IRPGrpModelCallback.h>
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPSports/RPGolScene/RPGol_802AD660.h>

#include <nw4r/math.h>

// Forward declarations
class RPGolMapObjBase;

//! @addtogroup rp_gol
//! @{

/**
 * @brief Mii golfer the player drives at +0x28 (0x100 bytes)
 *
 * Layout evidence: the constructor (RPGolAvatar.cpp) builds it for a
 * `::operator new(0x100)` block, gives it the three vtables of lbl_803C80C8
 * (its own at +0x0, an RPSysKokeshi at +0x4 and a third polymorphic base at
 * +0xB8), then fills +0xBC, +0xC0 and +0xC4 with fn_80290A48, the constructor
 * of the 0x50-byte RPGolMapObjBase, and copies a 0x30-byte sound value to
 * +0xD0. Only the members the golf units reach are named.
 *
 * TODO(fork): placeholder names: the class is unnamed in the binary, and its
 * third base at +0xB8 is only known as the callback fn_802B1648 hands to
 * RPGrpModel::SetCallback (IRPGrpModelCallback).
 */
class RPGolPlayerModel : public RPGolStubHead,
                          public RPSysKokeshi,
                          public IRPGrpModelCallback {
public:
    /**
     * @brief Constructor
     *
     * @param pGenInfo Mii generation parameters
     */
    RPGolPlayerModel(const RPSysKokeshiGenInfo* pGenInfo);

    /**
     * @brief Destructor
     */
    virtual ~RPGolPlayerModel();

    RPGolMapObjBase* mpUnkBC; // at 0xBC
    RPGolMapObjBase* mpUnkC0; // at 0xC0
    RPGolMapObjBase* mpUnkC4; // at 0xC4
    void* mpUnkC8;            // at 0xC8
    f32 mUnkCC;               // at 0xCC
    nw4r::math::_MTX34 mUnkD0; // at 0xD0
};

//! @}

#endif
