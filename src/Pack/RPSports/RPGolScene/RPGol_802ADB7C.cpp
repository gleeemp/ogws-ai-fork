#include <Pack/types_pack.h>
#include <revolution/MTX/mtx.h>
#include <revolution/MTX/mtxvec.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjPin.h>
#include <types.h>
#include <egg/gfxe/eggDrawGX.h>
#include <nw4r/math.h>
#include <Pack/RPSports/RPGolScene/RPGolCamera.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>
#include <Pack/RPSports/RPGolScene/RPGolFieldManager.h>
#include <Pack/RPSports/RPGolScene/RPGolResourceManager.h>
#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>

// Blend weights and animation rates of the pin, indexed by blend step
const f32 lbl_8038EA00[16] = {0.0f, 0.133f, 0.266f, 0.4f, 0.533f, 0.666f, 0.8f, 0.933f, 1.066f, 1.3f, 1.433f, 1.566f, 1.6f, 1.733f, 1.866f, 2.0f};

const f32 lbl_8038EA40[16] = {1.0f, 1.2f, 1.4f, 1.8f, 2.0f, 2.2f, 2.4f, 2.8f, 3.0f, 3.2f, 3.4f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f};

// Declarations of functions defined in other units
extern "C" void fn_802956EC(f32* pMtx, f32 angle);

// Declarations of data defined in other units
extern "C" u8 lbl_804C44D0;

extern "C" u8 lbl_804C44D1;
extern "C" u8 lbl_804C44D2;

//! Scene object the pin's state and the simulated ball are reached through
extern "C" RPGolField8D0* lbl_804BF8D0;

//! Camera manager singleton
extern "C" void* lbl_804BF860;

// Declarations of functions defined in other units
extern "C" void fn_8029605C(nw4r::math::VEC3* pVec, nw4r::math::VEC3* pOut);

extern "C" void fn_8028FA1C(RPGolMapObjPin* pObj, u32 flag);

extern "C" BOOL fn_802B66C4(const void* a, const void* b, f32 f1, f32 f2, f32 f3,
                            nw4r::math::VEC3* pOutPoint, f32* pOutDist);

extern "C" void fn_802902CC(RPGolMapObjBase* pObj);
extern "C" void fn_802904BC(RPGolMapObjBase* pObj);
extern "C" void fn_80290580(RPGolMapObjBase* pObj);

extern "C" void fn_80290588(RPGolMapObjBase* pObj, u16 model, u32 anm,
                            const char* pName, u32 flag);

extern "C" void fn_80290778(RPGolMapObjBase* pObj, void* pArg1, void* pArg2,
                            u16 model, const char* pName, int mode, u32 arg7,
                            u32 arg8, u32 arg9, u32 arg10);

extern "C" void fn_80291694(s32 index, f32 value);
extern "C" void fn_80291720(s32 index, RPGrpModel* pModel, BOOL useMaterial);
extern "C" f32 fn_8029683C(f32 value, f32 min, f32 max);
extern "C" f32 fn_8029BD90(RPGolCamera* pThis, const nw4r::math::VEC3* pPos);
extern "C" const f32 lbl_804C4538;
extern "C" const f32 lbl_804C44D4;
extern "C" const f32 lbl_804C44F0;
extern "C" const f32 lbl_804C44F4;

// Model and joint resources of the pin
extern "C" const char* lbl_804BE860;

extern "C" const char* lbl_804BE864;
extern "C" const char* lbl_804BE868;
extern "C" const char* lbl_803C7F50[];
extern "C" char lbl_8038EA80[];

/**
 * @brief Constructor
 */
RPGolMapObjPin::RPGolMapObjPin() : mUnkB8(0.0f) {}

// TODO(fork): 99.97% registers: one sth stores the compare's masked joint
// index where retail stores the raw call result; the joint names come from the
// unit's string blob until its data is decompiled.
/**
 * @brief Sets up the pin's models, callback joints and animations
 *
 * @param pObj Pin object
 * @param pArg1 First registration parameter
 * @param pArg2 Second registration parameter
 */
extern "C" void fn_802AE6C0(RPGolMapObjPin* pObj, void* pArg1, void* pArg2) {
    RPGrpHandle model = RPGolResourceManager::createModel(
        lbl_804BE860, RPGolResourceManager::EArchive_GameCommon);

    fn_80290778(pObj, pArg1, pArg2, model, lbl_804BE864, 0, 0, 1, 0x7000, 0);
    fn_80290588(pObj, model, RPGrpModelAnm::Anm_Clr, lbl_804BE864, 1);
    fn_80290588(pObj, model, RPGrpModelAnm::Anm_Shp, lbl_804BE864, 1);

    pObj->mpModel->unkC |= 0x10;

    RPGrpModel* pModel = pObj->mpModel;
    pModel->CreateBoundingInfo(1);
    pModel->SetCallback(pObj);

    pObj->mUnk5E = pModel->GetJointIndex(lbl_8038EA80 + 0x47);
    u32 joint = pModel->GetJointIndex(lbl_8038EA80 + 0x51);
    pObj->mUnk60 = joint;
    if (joint < pObj->mUnk5E) {
        u16 oldJoint = pObj->mUnk5E;
        pObj->mUnk5E = joint;
        pObj->mUnk60 = oldJoint;
    }

    RPGrpModelAnm* pAnm = pObj->mpModel->GetModelAnm();
    pAnm->CreateBuffer(RPGrpModelAnm::Anm_Chr, 3);
    for (u8 i = 0; i < 3; i++) {
        pAnm->RegistFromResFile(RPGrpModelAnm::Anm_Chr, i, model,
                                lbl_803C7F50[i]);
        pAnm->Start(RPGrpModelAnm::Anm_Chr, i, 0.0f);
        pAnm->SetBlendAnm(RPGrpModelAnm::Anm_Chr, i, i);
        pAnm->SetUpdateRate(RPGrpModelAnm::Anm_Chr, i, 1.0f);
        pAnm->SetBlendWeight(RPGrpModelAnm::Anm_Chr, i, 1.0f, 0);
    }

    fn_80290778(&pObj->mNode, pArg1, pArg2, model, lbl_804BE868, 0, 0, 1, 0, 0);
    fn_80290588(&pObj->mNode, model, RPGrpModelAnm::Anm_Clr, lbl_804BE868, 1);

    pObj->mNode.mpModel->unkC |= 0x10;

    pObj->mUnk58 =
        (f32)pObj->mpModel->GetModelAnm()->GetNumFrame(RPGrpModelAnm::Anm_Clr, 0) -
        1.0f;
}

// TODO(fork): 97.2% registers: the basis block's FPR map differs; retail keeps
// the computed values in f0-f5 and the six matrix copies in f6-f11.
/**
 * @brief Updates the pin's animation blend, bounding basis and screen scale
 *
 * @param pObj Pin object
 */
extern "C" void fn_802AE444(RPGolMapObjPin* pObj) {
    pObj->mUnkB8 *= 0.94f;

    f32 weight = lbl_804C44D4 - 0.7f * pObj->mUnkB8;
    u8 i = 0;
    RPGrpModelAnm* pAnm = pObj->mpModel->GetModelAnm();
    for (; i < 3; i++) {
        pAnm->SetUpdateRate(RPGrpModelAnm::Anm_Chr, i, weight);
    }

    f32 scale = pObj->mUnkB4 * lbl_804C44F0 + lbl_804C44F0;
    f32 x = pObj->mMtx[6] * scale;
    f32 y = pObj->mMtx[7] - 0.55f;
    f32 z = pObj->mMtx[8] * scale;

    pObj->mUnkBC[0][0] = pObj->mMtx[0];
    pObj->mUnkBC[0][1] = pObj->mMtx[1];
    pObj->mUnkBC[0][2] = pObj->mMtx[2];
    pObj->mUnkBC[1][0] = pObj->mMtx[3];
    pObj->mUnkBC[1][1] = pObj->mMtx[4];
    pObj->mUnkBC[1][2] = pObj->mMtx[5];
    pObj->mUnkBC[2][1] = y;
    pObj->mUnkBC[2][0] = x;
    pObj->mUnkBC[2][2] = z;
    pObj->mUnkBC[3][1] = y * 3.6f + (pObj->mMtx[10] + lbl_804C44F4);
    pObj->mUnkBC[3][0] = x * 3.6f + pObj->mMtx[9];
    pObj->mUnkBC[3][2] = z * 3.6f + pObj->mMtx[11];

    BOOL flag = lbl_804BF8D0->mpUnk334->mUnk6C == 6 ||
                lbl_804BF8D0->mpUnk334->mUnk6C == 10 ||
                lbl_804BF8D0->mpUnk334->mUnk6C == 11;
    if (flag) {
        nw4r::math::VEC3* pA = pObj->mpUnk4C;
        nw4r::math::VEC3* pB =
            ((RPGolSimulateManager*)lbl_804BF890)->pCurrent->mpUnk4C;
        f32 dZ = pA->z - pB->z;
        f32 dX = pA->x - pB->x;
        nw4r::math::VEC2 dist;
        dist.x = dX;
        dist.y = dZ;
        f32 dist2 = dist.x * dist.x + dist.y * dist.y;
        BOOL isNear = dist2 < 5625.0f;
        if (isNear) {
            if (pObj->mUnk5C != 0) {
                pObj->mUnk5C = 0;
            }
            fn_8028FA1C(pObj, 0);
        }
    }

    if (pObj->mUnk5C == 0) {
        f32 alpha = pObj->mUnk54 - 0.02f;
        pObj->mUnk54 = alpha < 0.0f ? 0.0f : alpha;
    }

    fn_80290580(pObj);

    RPGolCamera* pCamera = (RPGolCamera*)((RPGolCameraManager*)lbl_804BF860)->mp0C;
    f32 value = fn_8029683C(fn_8029BD90(pCamera, pObj->mpUnk4C),
                           1000.0f, lbl_804C4538);
    f32 range = lbl_804C4538 - 1000.0f;
    f32 screenScale = 0.0f == range
                          ? lbl_804C44D4
                          : lbl_804C44D4 * (value - 1000.0f) / range +
                                lbl_804C44D4;

    pObj->mScale.x = pObj->mScale.y = pObj->mScale.z = screenScale;
    pObj->mNode.mScale.x = pObj->mNode.mScale.y = pObj->mNode.mScale.z =
        screenScale;
}

/**
 * @brief Checks the pin against the camera and updates its state
 *
 * @param pObj Pin object
 */
extern "C" void fn_802AE33C(RPGolMapObjPin* pObj) {
    pObj->mUnk5C = 1;
    BOOL flag = lbl_804BF8D0->mpUnk334->mUnk6C == 6 ||
                lbl_804BF8D0->mpUnk334->mUnk6C == 10 ||
                lbl_804BF8D0->mpUnk334->mUnk6C == 11;
    if (flag) {
        nw4r::math::VEC3* pA = pObj->mpUnk4C;
        nw4r::math::VEC3* pB =
            ((RPGolSimulateManager*)lbl_804BF890)->pCurrent->mpUnk4C;
        f32 dZ = pA->z - pB->z;
        f32 dX = pA->x - pB->x;
        nw4r::math::VEC3 dist;
        dist.x = dX;
        dist.y = dZ;
        f32 dist2 = dist.x * dist.x + dist.y * dist.y;
        BOOL isNear = dist2 < 5625.0f;
        if (isNear) {
            if (pObj->mUnk5C != 0) {
                pObj->mUnk5C = 0;
            }
            fn_8028FA1C(pObj, 0);
        }
    }
    pObj->mUnk54 = (pObj->mUnk5C != 0) ? 1.0f : 0.0f;
    fn_8028FA1C(pObj, 1);
    pObj->mUnkB8 = 0.0f;
}

/**
 * @brief Checks the pin against the camera and updates its state
 *
 * @param pObj Pin object
 */
extern "C" void fn_802AE234(RPGolMapObjPin* pObj) {
    pObj->mUnk5C = 1;
    BOOL flag = lbl_804BF8D0->mpUnk334->mUnk6C == 6 ||
                lbl_804BF8D0->mpUnk334->mUnk6C == 10 ||
                lbl_804BF8D0->mpUnk334->mUnk6C == 11;
    if (flag) {
        nw4r::math::VEC3* pA = pObj->mpUnk4C;
        nw4r::math::VEC3* pB =
            ((RPGolSimulateManager*)lbl_804BF890)->pCurrent->mpUnk4C;
        f32 dZ = pA->z - pB->z;
        f32 dX = pA->x - pB->x;
        nw4r::math::VEC3 dist;
        dist.x = dX;
        dist.y = dZ;
        f32 dist2 = dist.x * dist.x + dist.y * dist.y;
        BOOL isNear = dist2 < 5625.0f;
        if (isNear) {
            if (pObj->mUnk5C != 0) {
                pObj->mUnk5C = 0;
            }
            fn_8028FA1C(pObj, 0);
        }
    }
    pObj->mUnk54 = (pObj->mUnk5C != 0) ? 1.0f : 0.0f;
    fn_8028FA1C(pObj, 1);
    pObj->mUnkB8 = 0.0f;
}

/**
 * @brief Advances the pin's animations and updates both of its models
 *
 * @param pObj Pin object
 */
extern "C" void fn_802AE148(RPGolMapObjPin* pObj) {
    pObj->mpModel->GetModelAnm()->SetFrame(
        RPGrpModelAnm::Anm_Clr, 0, (1.0f - pObj->mUnk54) * pObj->mUnk58);

    fn_802904BC(pObj);
    fn_80291720(2, pObj->mpModel, 0);
    fn_80291694(2, 1.375f * pObj->mUnk54);
    fn_802902CC(pObj);
    pObj->mpModel->SetCallbackJointIndex(pObj->mUnk5E);

    pObj->mNode.mpModel->GetModelAnm()->SetFrame(
        RPGrpModelAnm::Anm_Clr, 0, (1.0f - pObj->mUnk54) * pObj->mUnk58);

    fn_802904BC(&pObj->mNode);
    fn_802902CC(&pObj->mNode);
}

/**
 * @brief Draws the pin's line
 *
 * @param pObj Pin object
 */
extern "C" void fn_802AE07C(RPGolMapObjPin* pObj) {
    nw4r::math::VEC3 points[2] = {
        *(nw4r::math::_VEC3*)pObj->mpUnk4C, *(nw4r::math::_VEC3*)pObj->mpUnk4C};
    points[1].y += 30.0f * pObj->mScale.y;

    EGG::DrawGX::BeginDrawLine(EGG::DrawGX::COLORCHAN_COLOR,
                               EGG::DrawGX::ZMODE_XLU);

    GXColor color;
    color.r = lbl_804C44D0;
    color.g = lbl_804C44D1;
    color.b = lbl_804C44D2;
    color.a = (u8)(255.0f * pObj->mUnk54);

    EGG::DrawGX::DrawLine(points, 2, color, 6);
}

/**
 * @brief Tests whether a point lies within the pin's cylinder
 *
 * @param pObj Pin object
 * @param pPos Point tested against the pin
 * @param pOutPoint Closest point output (optional)
 * @param pOutDist Remaining distance output (optional)
 * @param f1 First radius part
 * @return Whether the point is within the cylinder
 */
extern "C" BOOL fn_802AE064(RPGolMapObjPin* pObj, const void* pPos,
                            nw4r::math::VEC3* pOutPoint, f32* pOutDist, f32 f1) {
    return fn_802B66C4(pPos, pObj->mpUnk4C, f1, 0.1f, 30.0f,
                       pOutPoint, pOutDist);
}

/**
 * @brief Rebuilds a world matrix from the pin object and notifies its model
 *
 * @param pModel Model whose callback joint this pin edits
 * @param pMtx World matrix of the joint, updated in place
 */
void RPGolMapObjPin::EditJointLocalMtx(RPGrpModel* pModel, u16 /* idx */,
                                       nw4r::math::MTX34* pMtx,
                                       nw4r::math::VEC3* /* pScale */) {
    nw4r::math::VEC3 axes[4] = {
        nw4r::math::VEC3(pMtx->m[0][0], pMtx->m[1][0], pMtx->m[2][0]),
        nw4r::math::VEC3(pMtx->m[0][1], pMtx->m[1][1], pMtx->m[2][1]),
        nw4r::math::VEC3(pMtx->m[0][2], pMtx->m[1][2], pMtx->m[2][2]),
        nw4r::math::VEC3(pMtx->m[0][3], pMtx->m[1][3], pMtx->m[2][3])};
    axes[0].y = (-2.0f) * mUnkB8 + axes[0].y;
    axes[2].y = (-1.0f) * mUnkB8 + axes[2].y;
    fn_8029605C(&axes[0], &axes[0]);
    fn_8029605C(&axes[2], &axes[2]);
    axes[2].y = 0.3f * mUnkB8 + axes[2].y;
    pMtx->m[0][0] = axes[0].x;
    pMtx->m[0][1] = axes[1].x;
    pMtx->m[0][2] = axes[2].x;
    pMtx->m[0][3] = axes[3].x;
    pMtx->m[1][0] = axes[0].y;
    pMtx->m[1][1] = axes[1].y;
    pMtx->m[1][2] = axes[2].y;
    pMtx->m[1][3] = axes[3].y;
    pMtx->m[2][0] = axes[0].z;
    pMtx->m[2][1] = axes[1].z;
    pMtx->m[2][2] = axes[2].z;
    pMtx->m[2][3] = axes[3].z;
    pModel->SetCallbackJointIndex(mUnk60);
}

/**
 * @brief Sets up the blend weights at the specified index
 *
 * @param pObj Object
 * @param index Table index
 * @param value Angle
 */
extern "C" void fn_802ADD2C(RPGolMapObjPin* pObj, int index, f32 value) {
    RPGrpModelAnm* pAnm = pObj->mpModel->GetModelAnm();
    f32 a = lbl_8038EA00[index];
    f32 b = lbl_8038EA40[index];
    f32 w[3];

    if (a < 1.0f) {
        w[1] = a;
        w[0] = 1.0f - a;
        w[2] = 0.0f;
    } else {
        w[0] = 0.0f;
        w[1] = 2.0f - a;
        w[2] = a - 1.0f;
    }

    for (u8 i = 0; i < 3; i++) {
        if (w[i] <= 0.0f) {
            pAnm->RemoveBlendAnm(RPGrpModelAnm::Anm_Chr, i, 0);
        } else {
            pAnm->SetBlendAnm(RPGrpModelAnm::Anm_Chr, i, i);
            pAnm->SetBlendWeight(RPGrpModelAnm::Anm_Chr, i, w[i], 0);
        }
        pAnm->SetUpdateRate(RPGrpModelAnm::Anm_Chr, i, b);
    }

    pAnm->SetUpdateRate(RPGrpModelAnm::Anm_Shp, 0, lbl_8038EA40[index]);
    fn_802956EC(pObj->mpUnk48, value);
    pObj->mUnkB4 = (f32)index / 15.0f;
}

/**
 * @brief Tests a point against this object's plane and returns the contact
 *
 * @param pObj Object
 * @param pVec Point to test
 * @param pOut Contact normal
 * @param pDist Contact distance
 * @return Whether the point touches the plane
 */
extern "C" int fn_802ADBA0(RPGolMapObjPin* pObj, const Vec* pVec, Vec* pOut,
                           f32* pDist) {
    Mtx mtx;
    Mtx inv;
    Vec vec;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            mtx[i][j] = pObj->mUnkBC[j][i];
        }
    }

    PSMTXInverse(mtx, inv);
    PSMTXMultVec(inv, pVec, &vec);

    if (vec.z * vec.z > 7.8399997f) {
        return 0;
    }

    if (vec.y * vec.y > 7.8399997f) {
        return 0;
    }

    if (vec.x * vec.x > 4.0f) {
        return 0;
    }

    if (vec.x > 0.0f) {
        pOut->x = pObj->mUnkBC[0][0];
        pOut->y = pObj->mUnkBC[0][1];
        pOut->z = pObj->mUnkBC[0][2];
        *pDist = vec.x - 1.0f;
    } else {
        pOut->x = -pObj->mUnkBC[0][0];
        pOut->y = -pObj->mUnkBC[0][1];
        pOut->z = -pObj->mUnkBC[0][2];
        *pDist = -vec.x - 1.0f;
    }

    return 1;
}

/**
 * @brief Adds to this object's value, saturating it at 1.0
 *
 * @param pObj Object
 * @param value Value to add
 */
extern "C" void fn_802ADB7C(RPGolMapObjPin* pObj, f32 value) {
    f32 result = pObj->mUnkB8 + value;
    pObj->mUnkB8 = (result > 1.0f) ? 1.0f : result;
}
