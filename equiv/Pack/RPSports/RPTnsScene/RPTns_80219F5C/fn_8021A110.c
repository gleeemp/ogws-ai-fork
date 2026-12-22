#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8021A5E4.h>

#include <nw4r/math.h>

// Data left in the retail binary, not yet reproduced from source
extern const f32 lbl_804C24A4;

// Extern Functions
extern "C" void fn_8021C9D4(RPTnsSndObject* pObj, s32 arg);
extern "C" s32 fn_80221F20(RPTnsSndSub* pSub, s32 arg0, s32 arg1, s32 arg2,
                           s32 arg3, s32 arg4);
extern "C" RPTnsSndEntry* fn_8021BD48(RPTnsSndObject* pObj);
extern "C" void fn_802233D8(RPTnsSndEntry* pEntry, s32 arg,
                            nw4r::math::VEC3* pVec, s32 arg2);
extern "C" void fn_8021D26C(RPTnsSndObject* pObj, nw4r::math::VEC3* pOut,
                            nw4r::math::VEC3* pIn);
extern "C" nw4r::math::VEC3* fn_8021CB54(RPTnsSndObject* pObj);

// Extern Data
extern "C" Unk803C38C8* lbl_804BF770;

/**
 * @brief Switches the object's state from the target distance
 *
 * @param pObj Object
 * @param state Requested state
 */
extern "C" void fn_8021A110(Unk803C3CA8* pObj, s32 state) {
    RPTnsSndObject* pSound = pObj->mpUnk04;

    if (pSound->mUnkBC == 1) {
        if (pSound->mpEntryC8 != NULL && pObj->mUnk14 == 0 &&
            pSound->mpUnk14->mUnk8 == 3) {
            fn_8021C9D4(pSound, 2);
        }
        return;
    }
    if (state == pSound->mpUnk14->mUnk8) {
        return;
    }
    if (lbl_804BF770->mUnk10 == 0) {
        fn_8021C9D4(pSound, state == 0 ? 0 : 1);
        return;
    }

    if (state == 0) {
        if (fn_80221F20(pSound->mpUnk14, 0, 0, 0, 0, 0) != 0) {
            fn_8021C9D4(pSound, 0);
            return;
        }
        if (fn_80221F20(pSound->mpUnk14, 1, 0, 0, 0, 0) != 0) {
            fn_8021C9D4(pSound, 1);
            return;
        }
        RPTnsSndEntry* pTarget = fn_8021BD48(pSound);
        if (pTarget == NULL) {
            fn_8021C9D4(pSound, 0);
            return;
        }
        nw4r::math::VEC3 vec;
        fn_802233D8(pTarget, 5, &vec, 0);
        fn_8021D26C(pSound, &vec, &vec);
        if (vec.x - fn_8021CB54(pSound)->x >= lbl_804C24A4) {
            fn_8021C9D4(pSound, 0);
        } else {
            fn_8021C9D4(pSound, 1);
        }
    } else {
        if (fn_80221F20(pSound->mpUnk14, 1, 0, 0, 0, 0) != 0) {
            fn_8021C9D4(pSound, 1);
            return;
        }
        if (fn_80221F20(pSound->mpUnk14, 0, 0, 0, 0, 0) != 0) {
            fn_8021C9D4(pSound, 0);
            return;
        }
        RPTnsSndEntry* pTarget = fn_8021BD48(pSound);
        if (pTarget == NULL) {
            fn_8021C9D4(pSound, 1);
            return;
        }
        nw4r::math::VEC3 vec;
        fn_802233D8(pTarget, 5, &vec, 0);
        fn_8021D26C(pSound, &vec, &vec);
        if (vec.x - fn_8021CB54(pSound)->x >= lbl_804C24A4) {
            fn_8021C9D4(pSound, 0);
        } else {
            fn_8021C9D4(pSound, 1);
        }
    }
}
