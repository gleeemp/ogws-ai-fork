#include <Pack/types_pack.h>

#include <nw4r/math.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_80260314.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_802629F0.h>
#include <Pack/RPUtility/RPUtlShadowDrawer.h>
#include <egg/gfxe/eggDrawGX.h>
#include <revolution/GX.h>

// Extern Functions
extern "C" int fn_80288ABC(void* pObj);
extern "C" int fn_80288AC4(void* pObj);
extern "C" int fn_80288ACC(void* pObj);
extern "C" void fn_80288AD4(void* pObj);
extern "C" void fn_80288ADC(void* pObj);
extern "C" void fn_80288B4C(void* pObj);
extern "C" void fn_80288BBC(void* pObj);
extern "C" void fn_80288BC4(void* pObj);
extern "C" void fn_80288BCC(void* pObj);
extern "C" void fn_80288DD8(void* pObj);

// Extern Data
extern const f32 lbl_804C3660;
extern const f32 lbl_804C3680;
extern nw4r::math::VEC3 lbl_804A7134[];
extern nw4r::math::VEC3 lbl_804A714C[];
extern EGG::Matrix34f lbl_804A71B8;
extern GXColor lbl_804BE178;

/**
 * @brief Tests whether the state is in the valid range
 *
 * @param pObj Object
 */
extern "C" bool fn_802629CC(Unk80260314Obj* pObj) {
    s32 state = pObj->mUnk114;

    if (state >= 1 && state <= 6) {
        return true;
    } else {
        return false;
    }
}

/**
 * @brief Forwards to the sound object
 *
 * @param pObj Object
 */
extern "C" void fn_802629C4(Unk80260314Obj* pObj) {
    fn_80288BCC(pObj->mpUnk230);
}

/**
 * @brief Forwards to the sound object
 *
 * @param pObj Object
 */
extern "C" void fn_802629BC(Unk80260314Obj* pObj) {
    fn_80288BC4(pObj->mpUnk230);
}

/**
 * @brief Forwards to the sound object
 *
 * @param pObj Object
 */
extern "C" void fn_802629B4(Unk80260314Obj* pObj) {
    fn_80288BBC(pObj->mpUnk230);
}

/**
 * @brief Forwards to the sound object
 *
 * @param pObj Object
 */
extern "C" void fn_802629AC(Unk80260314Obj* pObj) {
    fn_80288B4C(pObj->mpUnk230);
}

/**
 * @brief Forwards to the sound object
 *
 * @param pObj Object
 */
extern "C" void fn_802629A4(Unk80260314Obj* pObj) {
    fn_80288ADC(pObj->mpUnk230);
}

/**
 * @brief Forwards to the sound object
 *
 * @param pObj Object
 */
extern "C" void fn_8026299C(Unk80260314Obj* pObj) {
    fn_80288AD4(pObj->mpUnk230);
}

/**
 * @brief Forwards to the sound object
 *
 * @param pObj Object
 */
extern "C" void fn_80262994(Unk80260314Obj* pObj) {
    fn_80288DD8(pObj->mpUnk230);
}

/**
 * @brief Tests whether the sound object is in any active state
 *
 * @param pObj Object
 */
extern "C" int fn_80262930(Unk80260314Obj* pObj) {
    if (fn_80288ACC(pObj->mpUnk230) || fn_80288AC4(pObj->mpUnk230) ||
        fn_80288ABC(pObj->mpUnk230)) {
        return 1;
    }
    return 0;
}

/**
 * @brief Tests whether the sound object is in a playing state
 *
 * @param pObj Object
 */
extern "C" int fn_802628DC(Unk80260314Obj* pObj) {
    int result = 0;

    if (fn_80288ACC(pObj->mpUnk230)) {
        result = 1;
    } else if (fn_80288AC4(pObj->mpUnk230)) {
        result = 1;
    }

    return result;
}

/**
 * @brief Draws the shadow volume of the object
 *
 * @param pObj Object
 */
extern "C" void fn_802627AC(Unk80260314Obj* pObj) {
    RPUtlShadowDrawer drawer;

    drawer.unk30 = 2;

    drawer.mLocalMtx = lbl_804A71B8;
    drawer.mLocalMtx._03 = pObj->mUnk1C4.x;
    drawer.mLocalMtx._13 = pObj->mUnk1C4.y;
    drawer.mLocalMtx._23 = pObj->mUnk1C4.z;
    drawer.mLocalMtx._13 = lbl_804C3660;
    drawer.mColor.r = lbl_804BE178.r;
    drawer.mColor.g = lbl_804BE178.g;
    drawer.mColor.b = lbl_804BE178.b;
    drawer.mColor.a = lbl_804BE178.a;

    if (pObj->mUnkF4 != 0) {
        EGG::DrawGX::BeginDrawShadowVolume(0);
        EGG::DrawGX::SetVtxState(EGG::DrawGX::VTXTYPE_CYLINDER);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
        GXSetCullMode(GX_CULL_BACK);
        drawer.drawShadow();
        GXSetBlendMode(GX_BM_SUBTRACT, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
        GXSetCullMode(GX_CULL_FRONT);
        drawer.drawShadow();
    }
}

/**
 * @brief Tests whether the height difference is below the threshold
 *
 * @param pObj Object
 */
extern "C" bool fn_8026278C(Unk80260314Obj* pObj) {
    return pObj->mMtx25C._13 - pObj->mMtx7C._13 < lbl_804C3680;
}

/**
 * @brief Copies the object's matrix to its matrix object and updates it
 *
 * @param pObj Object
 */
extern "C" void fn_80262714(Unk80260314Obj* pObj) {
    Unk80263878Obj* pMtx = pObj->mpMtx258;

    pMtx->mMtx._00 = pObj->mMtx25C._00;
    pMtx->mMtx._01 = pObj->mMtx25C._01;
    pMtx->mMtx._02 = pObj->mMtx25C._02;
    pMtx->mMtx._03 = pObj->mMtx25C._03;
    pMtx->mMtx._10 = pObj->mMtx25C._10;
    pMtx->mMtx._11 = pObj->mMtx25C._11;
    pMtx->mMtx._12 = pObj->mMtx25C._12;
    pMtx->mMtx._13 = pObj->mMtx25C._13;
    pMtx->mMtx._20 = pObj->mMtx25C._20;
    pMtx->mMtx._21 = pObj->mMtx25C._21;
    pMtx->mMtx._22 = pObj->mMtx25C._22;
    pMtx->mMtx._23 = pObj->mMtx25C._23;

    pObj->mpMtx258->unk18();
}

/**
 * @brief Initializes the object
 *
 * @param pObj Object
 * @param arg Whether to use the alternative placement
 */
extern "C" void fn_8026256C(Unk80260314Obj* pObj, int arg) {
    pObj->mUnk3E0 = 1;
    pObj->mUnk3E8 = lbl_804C3660;
    pObj->mUnk3C8 = lbl_804C3660;
    pObj->mUnk3C4 = lbl_804C3660;
    pObj->mUnk3C0 = lbl_804C3660;
    pObj->mUnk3CC.z = lbl_804C3660;
    pObj->mUnk3CC.y = lbl_804C3660;
    pObj->mUnk3CC.x = lbl_804C3660;
    pObj->mUnk1D0.z = lbl_804C3660;
    pObj->mUnk1D0.y = lbl_804C3660;
    pObj->mUnk1D0.x = lbl_804C3660;

    for (int i = 0; i < 3; i++) {
        pObj->mMtx294[i] = pObj->mMtx324[i];
    }
    pObj->mUnk3E4 = lbl_804C3660;

    if (arg != 0) {
        pObj->mUnk3B4 = lbl_804A714C[0].x;
        pObj->mUnk3B8 = lbl_804A714C[0].y;
        pObj->mUnk3BC = lbl_804A714C[0].z;
    } else {
        pObj->mUnk3B4 = lbl_804A7134[0].x;
        pObj->mUnk3B8 = lbl_804A7134[0].y;
        pObj->mUnk3BC = lbl_804A7134[0].z;
    }
}
