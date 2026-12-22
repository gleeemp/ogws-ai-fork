// Behaviour-equivalent tier: runs the ball's per-frame update chain, driving
// its ground contact, ballistics and wind-field feedback on the shot states and
// restoring the wind field when the ball comes to rest.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolFieldManager.h>
#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>

extern "C" const f32 lbl_804C4044;
extern "C" const f32 lbl_804C4084;
extern "C" RPGolWindMode* lbl_804BF8C4;
extern "C" RPGolWind8D0* lbl_804BF8D0;
extern "C" RPGolFieldManager* lbl_804BF868;

extern "C" void fn_80298E70(RPGolSimulateManagerObj* pObj, s32 arg);
extern "C" void fn_80298C98(RPGolSimulateManagerObj* pObj, s32 arg);
extern "C" s32 fn_802985B8(RPGolSimulateManagerObj* pObj, s32 arg);
extern "C" void fn_802988E0(RPGolSimulateManagerObj* pObj, s32 arg);
extern "C" s32 fn_80291118(RPGolFieldManager* pCtx,
                           const nw4r::math::VEC3* pPos,
                           nw4r::math::VEC3* pVec, f32* pValue, s32* pIndex,
                           s32* pMatoIndex, nw4r::math::VEC3* pC0,
                           f32 scale);
extern "C" void fn_80298A44(RPGolSimulateManagerObj* pObj,
                            nw4r::math::VEC3* pVec, s32 flag, f32 scale,
                            f32 scale2, f32 scale3);
extern "C" void fn_802AC1C4(void* pPos, s32 index, s32 matoIndex);
extern "C" void fn_80297A00(RPGolSimulateManagerObj* pObj, s32 arg1,
                            s32 arg2);
extern "C" void fn_80299528(RPGolSimulateManagerObj* pObj);

//! Whether the scene is in one of the two ball-tracking shot modes
static inline bool IsShotMode() {
    return lbl_804BF8C4->m94 == 5 || lbl_804BF8C4->m94 == 8;
}

//! Whether the layout's stroke is supported by the ball's contact update
static inline bool IsActiveStroke(u16 stroke) {
    return stroke == 6 || stroke == 10 || stroke == 11;
}

/**
 * @brief Runs one frame of the ball's update chain
 *
 * @param pObj Ball object
 * @param arg Whether to force the update
 */
extern "C" void fn_80299890(RPGolSimulateManagerObj* pObj, s32 arg) {
    s32 flag = 0;

    fn_80298E70(pObj, arg);
    fn_80298C98(pObj, arg);

    if (!IsShotMode()) {
        RPGolWind334* pLayout = lbl_804BF8D0->mp334;
        if (!IsActiveStroke(pLayout->m6C)) {
            if (fn_802985B8(pObj, arg) != 0) {
                pObj->unk5E[0] = 1;
            }
            fn_802988E0(pObj, arg);
        }
    }

    if (IsShotMode()) {
        nw4r::math::VEC3 copied;
        nw4r::math::VEC3 vec;
        f32 value;
        s32 index;

        if (fn_80291118(lbl_804BF868, pObj->mpUnk4C, &vec,
                        &value, &index, &pObj->field_BC, &pObj->field_C0,
                        lbl_804C4044) != 0) {
            copied = vec;
            fn_80298A44(pObj, &copied, 0, value, lbl_804C4044, lbl_804C4084);
            if (pObj->field_50 == 0 || arg != 0) {
                fn_802AC1C4(pObj->mpUnk4C, index, pObj->field_BC);
            }
            flag = 1;
        } else {
            flag = 0;
        }
    }

    fn_80297A00(pObj, flag, arg);
    fn_80299528(pObj);

    if (IsShotMode() && (pObj->field_50 == 0 || arg != 0)) {
        if ((pObj->field_54 >= 8 && pObj->field_90 != 0) ||
            pObj->field_98 != 0) {
            fn_802AC1C4(pObj->mpUnk4C, 0, 0);
        }
    }
}
