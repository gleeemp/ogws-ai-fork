#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPSports/RPGolScene/RPGolCamera.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>
#include <Pack/RPSports/RPGolScene/RPGolConfig.h>

#include <nw4r/math.h>

extern "C" {
// Extern Functions
void fn_80290CFC(void* pArg);
void* fn_80292294(void* pArg);
void fn_80292678(void* pArg1, void* pArg2);
void fn_80294584(void* pArg);
void fn_80296E30(void* pDst, void* pArg1, void* pArg2);
void fn_8029C0A0(void* pObj);
void fn_8029C2F8(RPGolCameraStatic* pObj);
void fn_8029C5FC(RPGolCameraStatic* pObj, int flag);
f32 fn_802A3560(const nw4r::math::VEC2* pVecA,
                const nw4r::math::VEC2* pVecB);
void fn_802A35EC(nw4r::math::_VEC2* pVec, s32 arg, f32 rad);
void fn_802A36E0(const nw4r::math::VEC2* pIn, nw4r::math::VEC2* pOut, f32 rad);
void fn_802A37C8(void* pDst, void* pSrc);
void fn_802A39E0(void* pOut, const void* pIn);
void fn_802A3DE4(void* pArg1, void* pArg2, void* pArg3, int arg4, int arg5,
                 int arg6);
void fn_80295B78(void* pObj);
u32 fn_8029D3AC();
void fn_802957E4(f32* pMtx, const nw4r::math::VEC2* pVec, f32 angle);
void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, int freeFlag);

// Extern Data
void* lbl_804BF868;
void* lbl_804BF870;
void* lbl_804BF908;
f32 lbl_804BF8B8;
f32 lbl_804BF8BC;
f32 lbl_804C4110;
u32 lbl_803C7A80[];

Unk8029C180Root* lbl_804BF8D0;

RPGolConfig* lbl_804BF8C4;
}

/**
 * @brief Updates the static camera's position and view
 *
 * @param pObj Object
 */
// TODO(fork): 94.22% registers: FPR assignment of the from/to temps in points[]
// and of the saved y, and the r4/r5 load order in the mpUnk40 += blocks
extern "C" void fn_8029C2F8(RPGolCameraStatic* pObj) {
    Unk8029C180Ctx* pContext = lbl_804BF8D0->pContext;
    f32 f31;
    f32 f30;
    f32 f29;
    f32 f28;
    f32 f1;
    f32 points[10];
    nw4r::math::_VEC3 out;
    nw4r::math::_VEC2 vec;
    nw4r::math::_VEC2 to;
    nw4r::math::_VEC2 from;

    pObj->m48 = pContext->field_0x40;
    pObj->m4C = pContext->field_0x44;
    vec.x = pContext->field_0x40;
    vec.x = -vec.x;
    vec.y = -pObj->m4C;

    if (fn_8029D3AC() != 0) {
        f28 = 0.5f;
        f1 = -180.0f;
        f31 = 5.0f;
        f30 = 4.7f;
        f29 = 23.0f;
    } else {
        u16 mode = lbl_804BF8D0->pContext->mUnk6C;
        bool turn = mode == 6 || mode == 10 || mode == 11;

        if (turn) {
            f28 = -10.0f;
            f1 = -170.0f;
            f31 = 0.5f;
            f30 = 3.5f;
            f29 = 22.0f;
        } else {
            f28 = -8.0f;
            f1 = -180.0f;
            f31 = 3.5f;
            f30 = 4.0f;
            f29 = 22.0f;
        }
    }

    if (pContext->field_0x80 != 0) {
        f31 = -f31;
    }

    f1 = 0.017453292f * f1;
    if (pContext->field_0x80 != 0) {
        f1 = -f1;
    }

    fn_802A35EC(&vec, 0, f1);
    fn_802957E4((f32*)pObj->mpRow, (nw4r::math::VEC2*)&vec,
                0.017453292f * f28);

    nw4r::math::VEC3* pUp = pObj->mpUnk40;
    pUp->x = pContext->mPos.x;
    pUp->y = pContext->mPos.y;
    pUp->z = pContext->mPos.z;

    pObj->mpUnk40->x += pObj->mpRow[0].x * f31 + pObj->mpRow[2].x * f29;
    pObj->mpUnk40->y += f30;
    pObj->mpUnk40->z += pObj->mpRow[0].z * f31 + pObj->mpRow[2].z * f29;

    fn_802A39E0(&to, (const Vec*)pObj->mpRow);
    fn_802A39E0(&from, (const Vec*)pObj->mpUnk40);

    f32 f11 = from.x;
    f32 f9 = to.x;
    f32 f10 = from.y;
    f32 f7 = to.y;

    points[0] = f11;
    points[1] = f10;
    points[2] = f11 + f9 * -10.0f;
    points[3] = f10 + f7 * -10.0f;
    points[4] = f11 + f9 * -5.0f;
    points[5] = f10 + f7 * -5.0f;
    points[6] = f11 + f9 * 5.0f;
    points[7] = f10 + f7 * 5.0f;
    points[8] = f11 + f9 * 10.0f;
    points[9] = f10 + f7 * 10.0f;

    f28 = pObj->mpUnk40->y;
    f32* pPoint = points;
    for (int i = 0; i < 5; i++) {
        fn_802A3DE4(lbl_804BF908, pPoint, &out, 0, 0, 0);
        f32 y = out.y + f30;
        if (y > pObj->mpUnk40->y) {
            pObj->mpUnk40->y = y;
        }
        pPoint += 2;
    }

    if (pObj->mpUnk40->y > f28) {
        f32 diff = pObj->mpUnk40->y - f28;

        pObj->mpRow[2].y += diff / f29;
        fn_80295B78(pObj->mpRow);
    }
}

/**
 * @brief Updates the static camera for this frame
 *
 * @param pObj Object
 * @param flag Whether the field of view is kept
 */
extern "C" void fn_8029C5FC(RPGolCameraStatic* pObj, int flag) {
    Unk8029C180Ctx* pContext = lbl_804BF8D0->pContext;

    if (pObj->m55 != 0) {
        fn_8029C2F8(pObj);
        return;
    }

    if (pObj->m54 != 0) {
        f32 value = pObj->m50 - 0.05f;

        pObj->m50 = value < 0.0f ? 0.0f : value;
    } else {
        f32 value = pObj->m50 + 0.05f;

        pObj->m50 = value > 1.0f ? 1.0f : value;
    }

    u16 mode = pContext->mUnk6C;
    bool turn = mode == 6 || mode == 10 || mode == 11;

    if (turn) {
        f32 limit = 0.17453292f;
        Unk8029C180Ctx* pCtx = lbl_804BF8D0->pContext;
        nw4r::math::VEC2* pVecB = (nw4r::math::VEC2*)&pCtx->field_0x40;
        f32 pos[3];

        fn_80296E30(&pos, fn_80292294(lbl_804BF868), &pCtx->mPos);
        fn_802A37C8(&pObj->m48, &pos);

        f32 angle = fn_802A3560((nw4r::math::VEC2*)&pObj->m48, pVecB);

        if (angle > limit) {
            f32 denom = 3.1415927f - limit;
            f32 result = 0.0f == denom
                             ? -limit
                             : -limit + (0.0f - -limit) * (angle - limit) / denom;

            fn_802A36E0(pVecB, (nw4r::math::VEC2*)&pObj->m48, result);
        } else if (angle < -limit) {
            f32 denom = -3.1415927f - -limit;
            f32 result = limit;

            result = 0.0f == denom
                         ? result
                         : result + (0.0f - result) * (angle - -limit) / denom;

            fn_802A36E0(pVecB, (nw4r::math::VEC2*)&pObj->m48, result);
        }
    } else {
        pObj->m48 = pContext->field_0x40;
        pObj->m4C = pContext->field_0x44;
    }

    f32 vec[2];

    vec[0] = pObj->m48;
    vec[1] = -pObj->m4C;
    vec[0] = -vec[0];

    fn_802957E4((f32*)pObj->mpRow, (nw4r::math::VEC2*)vec,
                0.017453292f * (pObj->m50 * 14.0f + 0.0f));

    f32 scale = pObj->m50;
    nw4r::math::VEC3* pDst = pObj->mpUnk40;

    pDst->x = pContext->mPos.x;
    f32 f4 = scale * 13.0f + 20.0f;
    pDst->y = pContext->mPos.y;
    f32 f2 = scale * 14.0f + 6.0f;
    pDst->z = pContext->mPos.z;

    pDst = pObj->mpUnk40;
    pDst->x += vec[0] * f4;

    pDst = pObj->mpUnk40;
    pDst->y += f2;

    pDst = pObj->mpUnk40;
    pDst->z += vec[1] * f4;

    if (flag == 0) {
        pObj->mFovY = pObj->m50 * (lbl_804BF8BC - lbl_804BF8B8) + lbl_804BF8B8;
    }
}

/**
 * @brief Sets up the camera without an argument
 *
 * @param pObj Object
 */
extern "C" void fn_8029C8A4(RPGolCameraStatic* pObj) {
    fn_8029C5FC(pObj, 0);
}

/**
 * @brief Runs the camera's update from its copy slot
 *
 * @param pObj Object
 */
extern "C" void fn_8029C8AC(RPGolCamera* pObj) {
    pObj->unk14();
}

/**
 * @brief Starts the camera of this unit
 *
 * @param pObj Object
 */
extern "C" void fn_8029C8BC(RPGolCameraStatic* pObj) {
    pObj->m54 = 0;
    pObj->m50 = 1.0f;
    pObj->m55 = 0;

    s32 mode = lbl_804BF8C4->field_94;
    bool useEntry = mode == 3 || mode == 6;

    if (useEntry) {
        Unk8029C180Ctx* pContext = lbl_804BF8D0->pContext;
        nw4r::math::VEC3 pos;

        void* pArg = &pContext->mPos;
        fn_80296E30(&pos, fn_80292294(lbl_804BF868), pArg);
        fn_802A37C8(&pObj->m48, &pos);
    } else {
        Unk8029C180Ctx* pContext = lbl_804BF8D0->pContext;

        pObj->m48 = pContext->field_0x40;
        pObj->m4C = pContext->field_0x44;
    }

    fn_8029C5FC(pObj, 1);
    fn_80294584(lbl_804BF870);
    fn_80292678(lbl_804BF868, pObj);
    fn_80290CFC(lbl_804BF868);
}

/**
 * @brief Constructor
 *
 * @param pObj Object
 * @return Object
 */
extern "C" RPGolCameraStatic* fn_8029C998(RPGolCameraStatic* pObj) {
    fn_8029C0A0(pObj);
    pObj->mState = 1;
    *(void**)pObj = lbl_803C7A80;
    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
// TODO(fork): R13 kept: this unit builds with inlining off, so a written destructor
// call passes freeFlag -1; only an inlined destructor chain passes 0, and the three
// null checks are that chain's. Releasing it would cost the match.
extern "C" void* fn_8029C9DC(RP_DEBUG_STUB_1* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The destructive destructor double checks the pointer it receives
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
 * @brief Resets the two static camera values
 */
extern "C" void fn_8029CA3C() {
    lbl_804BF8B8 = lbl_804C4110;
    lbl_804BF8BC = lbl_804C4110;
}
