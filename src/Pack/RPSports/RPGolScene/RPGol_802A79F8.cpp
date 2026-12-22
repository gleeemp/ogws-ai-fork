#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>
#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayerManager.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>

#include <egg/core/eggController.h>

// Extern Functions
extern "C" void fn_802C4818(void* pObj);
// TODO(fork): R13 kept for the base ctor: only a constructor of RPGolClubItem itself
// gets the base call without a null check, but it would also store a compiler-made
// __vt__13RPGolClubItem where retail stores this unit's zero vtable data.
extern "C" void __ct__15RP_DEBUG_STUB_1Fv(void* pObj);
// TODO(fork): R13 kept for the base dtor: only a compiler-generated destructor passes
// freeFlag 0; `p->~T()` passes -1 (measured 99.96%) and `delete` passes 1.
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int freeFlag);
extern "C" EGG::CoreController* fn_802A0CA8(RPGolPlayer* pObj);
extern "C" void fn_802C7660(RPGolClub795C* pObj,
                            EGG::CoreController* pController);

// Extern Functions (rotation helper)
extern "C" void fn_802A3758(const Vec* pIn, Vec* pOut, f32 angle);

// Extern Data
extern "C" RPGolWindCtxHolder* lbl_804BF890;
extern "C" RPGolPlayerManager* lbl_804BF8D0;
extern "C" RPGolClub* lbl_804BF900;
extern "C" u8 lbl_803C7E10[];

/**
 * @brief Calls a function through the current object's vtable
 */
extern "C" void fn_802A7C50() {
    RPGolClubItem* pItem = lbl_804BF900->mItems[lbl_804BF900->mIndex];

    pItem->V13();
}

/**
 * @brief Stops the rumble and updates the scene's controller object
 *
 * @param pObj Object
 */
extern "C" void fn_802A7BFC(RPGolClub* pObj) {
    EGG::CoreController* pController =
        fn_802A0CA8(lbl_804BF8D0->mpCurrentPlayer);
    pController->stopRumbleMgr();

    pController = fn_802A0CA8(lbl_804BF8D0->mpCurrentPlayer);
    fn_802C7660(&pObj->mp20[8], pController);
}

/**
 * @brief Constructor
 *
 * @param pObj Object
 * @param arg Argument stored in the object
 */
extern "C" RPGolClubItem* fn_802A7B80(RPGolClubItem* pObj, u32 arg) {
    __ct__15RP_DEBUG_STUB_1Fv(pObj);
    pObj->m4 = arg;
    *(u32*)pObj = (u32)lbl_803C7E10;

    pObj->mp8 = new RPGolMapObjBase();

    pObj->mpC = new RPGolMapObjBase();

    return pObj;
}

/**
 * @brief Destroys an object and optionally frees it
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_802A7B24(RPGolClubItem* pObj, int freeFlag) {
    // The destructive destructor rechecks the pointer it receives
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Rotates the vector about the object's axis and scales it by the blend
 *
 * @param pArg Unused
 * @param pObj Vector the rotation starts from
 * @param pVec Vector the result is written to
 * @param pOut Receives the value scaled by the first parameter
 * @param a Blend factor
 * @param b Lower limit of the blend
 * @param c Upper limit of the blend
 * @param d Angle, in units of the constant
 * @param e Value scaled by the first parameter
 */
// TODO(fork): 91.67% scheduling: the scale is a VEC3Scale (ps_muls0) in retail; the prologue order is left.
extern "C" void fn_802A7A64(void*, const Vec* pObj, Vec* pVec, f32* pOut, f32 a,
                            f32 b, f32 c, f32 d, f32 e) {
    fn_802A3758(pObj, pVec, 0.017453292f * d);

    f32 scale = a * (c - b) + b;
    nw4r::math::VEC3Scale((nw4r::math::VEC3*)pVec, (nw4r::math::VEC3*)pVec, scale);
    *pOut = e * a;
}

/**
 * @brief Gets one of the two objects owned by this object
 *
 * @param pObj Object
 * @return The object selected by the current context
 */
extern "C" RPGolClubSide* fn_802A7A40(RPGolClubItem* pObj) {
    if (lbl_804BF8D0->mpCurrentPlayer->mUnk80 != 0) {
        return pObj->mp8;
    }

    return pObj->mpC;
}

/**
 * @brief Tests whether the position is farther than 2500 from the shot position
 *
 * @param pArg Unused
 * @param pObj Camera object whose position is measured
 * @return Nonzero when the squared distance is greater than 2500
 */
// TODO(fork): 86.44% scheduling: retail hoists the load of pObj->mpUnk40 above the
// prologue store (stw r0); every plain spelling keeps the store first.
extern "C" s32 fn_802A7A00(void*, RPGolCameraStatic* pObj) {
    const Vec* pPos = (const Vec*)pObj->mpUnk40;
    const Vec* pShot = (const Vec*)lbl_804BF890->mpCtx->mpUnk4C;
    f32 dist = PSVECSquareDistance(pPos, pShot);
    return dist > 2500.0f;
}

/**
 * @brief Forwards an object to another function
 *
 * @param pObj Object
 * @param pArg Argument
 */
extern "C" void fn_802A79F8(void*, void* pArg) {
    fn_802C4818(pArg);
}
