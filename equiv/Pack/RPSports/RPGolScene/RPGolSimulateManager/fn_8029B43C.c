#include <types.h>

#include <nw4r/math.h>
#include <revolution/MTX/vec.h>

#include <Pack/RPSports/RPGolScene/RPGolPlayerManager.h>
#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>

// Declarations of functions defined in other units
extern "C" void fn_802973DC(RPGolSimulateManagerObj* pObj);
extern "C" nw4r::math::VEC3* fn_80292294(void* pCtx);
extern "C" int fn_8028ED9C();
extern "C" BOOL fn_80297088(RPGolSimulateManagerObj* pObj);
extern "C" void fn_802972E0(RPGolSimulateManagerObj* pObj);
extern "C" void fn_802973F4(RPGolSimulateManagerObj* pObj);
extern "C" void fn_80299ACC(RPGolSimulateManagerObj* pObj);
extern "C" void fn_80299BE4(RPGolSimulateManagerObj* pObj);
extern "C" void fn_802B02A8(RPGolSimulateManagerItem* pItem, int flag);

// Declarations of globals in other units
extern "C" RPGolPlayerManager* lbl_804BF8D0;
extern "C" void* lbl_804BF868;

//! Distance (squared) below which every item is reset
extern const f32 lbl_804C4108;

/**
 * @brief Advances the simulation: the ball state machine, then the items
 *
 * @param pThis Manager
 */
extern "C" void fn_8029B43C(RPGolSimulateManager* pThis) {
    RPGolSimulateManagerObj* pObj = pThis->pCurrent;

    if (pObj->field_5C) {
        if (pObj->field_138 != 0) {
            fn_80299ACC(pObj);
        } else {
            fn_80299BE4(pObj);
        }
    } else if (!pObj->field_5D && pObj->field_B8) {
        fn_802973DC(pObj);
    }

    fn_802972E0(pThis->pCurrent);
    fn_802973F4(pThis->pCurrent);

    if (fn_8028ED9C() != 0) {
        return;
    }

    // The items only follow the ball when it is close to the camera target
    BOOL isNear = PSVECSquareDistance((const Vec*)pThis->pCurrent->mpUnk4C,
                                      (const Vec*)fn_80292294(lbl_804BF868)) <
                  lbl_804C4108;

    for (s32 i = 0; i < 4; i++) {
        // Both operands are evaluated whatever the distance is
        BOOL isActive = fn_80297088(&pThis->objects[i]);
        fn_802B02A8(&pThis->pItems[i], isActive && isNear);
    }
}
