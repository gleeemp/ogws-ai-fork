#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolCamera.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayer.h>
#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>

#include <nw4r/math.h>

// Extern Functions
//! Depth of a point along the camera's view (RPGolCamera.cpp)
extern "C" f32 fn_8029BD90(RPGolCamera* pThis, const nw4r::math::VEC3* pPos);
//! Constructor of the camera base class (RPGolCamera.cpp)
extern "C" RPGolCamera* fn_8029C0A0(RPGolCamera* pThis);
// TODO(fork): R13 kept: retail's body is the deleting destructor the compiler
// writes for this class (three nested pointer checks around one call that passes
// a free flag of 0), and only a class whose destructor it generates emits that
// call. This unit's vtable is the unit's unsplit data (fn_802C4970 and
// fn_802C531C are not decompiled), so the class cannot own it and its destructor
// cannot be a method; `p->~T()` passes -1 and `delete` passes 1, both of which
// lose the match (fn_802C5874 100% -> 84.96%).
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int freeFlag);

// Extern Data
//! Vtable of RPGolCameraC445C (this unit's unsplit data)
extern "C" u32 lbl_803C88B8[];
//! Root of the camera manager (RPGolCamera.cpp)
extern "C" Unk8029C180Root* lbl_804BF8D0;
//! Player object the golf scene drives (RPGolPlayer.cpp)
extern RPGolPlayerUnk900* lbl_804BF900;

/**
 * @brief Destroys an object and optionally frees it
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_802C5874(void* pObj, int freeFlag) {
    // The destructive destructor rechecks the pointer it receives
    if (pObj != NULL) {
        if (pObj != NULL) {
            if (pObj != NULL) {
                __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
            }
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Constructor
 *
 * @param pObj Camera object
 * @return Object
 */
extern "C" RPGolCameraC445C* fn_802C5830(RPGolCameraC445C* pObj) {
    fn_8029C0A0(pObj);

    pObj->mState = 4;
    // TODO(fork): the class's vtable cannot be emitted from this unit: two of
    // its entries (fn_802C4970, fn_802C531C) are still in the unit's split, so
    // the constructor stores the symbol instead.
    *(u32*)pObj = (u32)lbl_803C88B8;

    return pObj;
}

/**
 * @brief Runs this camera's update for a target that has none
 *
 * @param pObj Camera object
 */
extern "C" void fn_802C530C(RPGolCameraC445C* pObj) {
    pObj->unk14();
}

/**
 * @brief Tests whether the camera may be moved to the ball this frame
 * @details Refuses the move while the ball is short of the shot's mark, inside
 * the two windows around the shot's centre line, past the shot's limit, or
 * within 100 units of the camera.
 *
 * @return Whether the camera may be moved
 */
extern "C" s32 fn_802C4818(void) {
    RPGolSimulateManagerObj* pObj =
        ((RPGolSimulateManager*)lbl_804BF890)->pCurrent;
    s32 flag = 0;

    if (pObj->field_138 == 0 && pObj->field_114 >= 0) {
        flag = 1;
    }
    if (!flag) {
        return 0;
    }
    if (pObj->field_124 == 2) {
        return 0;
    }

    s32 pos = pObj->field_58;
    s32 center = pObj->field_10C;
    s32 limit = pObj->field_114;
    s32 minPos = 0x2D;
    s32 margin = 0x14;

    if (pObj->field_128 != 0 && lbl_804BF900->mUnk1C == 0) {
        minPos = 0x1E;
        margin = 0x1C;
    }

    if (pos < minPos) {
        return 0;
    }
    if (pos > center - margin && pos < center + 0x14) {
        return 0;
    }
    if (pos > limit - 0x3C) {
        return 0;
    }
    if (pos < center - 0x78) {
        return 0;
    }
    if (pos > center && pos < center + 0x1E && pos < limit - 0x15) {
        return 0;
    }

    nw4r::math::VEC3* pPos = &lbl_804BF8D0->pContext->mPos;
    nw4r::math::VEC2 diff;

    diff.y = pPos->z - pObj->field_E4.z;
    diff.x = pPos->x - pObj->field_E4.x;

    return !(diff.x * diff.x + diff.y * diff.y < 10000.0f);
}

//! Squared radius the camera keeps away from the ball

/**
 * @brief Gets the larger of the object's depth and this camera's own
 *
 * @param pObj Camera object
 * @param pArg Object whose position is measured, the ball
 * @return The larger of the two depths
 */
extern "C" f32 fn_802C445C(RPGolCameraC445C* pObj,
                           RPGolSimulateManagerObj* pArg) {
    f32 a = fn_8029BD90(pObj, &pArg->field_E4);
    f32 b = fn_8029BD90(pObj, &pObj->mUnk48);

    return (b > a) ? b : a;
}
