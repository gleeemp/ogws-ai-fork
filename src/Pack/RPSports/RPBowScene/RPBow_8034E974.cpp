#include <Pack/RPGraphics/RPGrpShadowTexture.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <nw4r/math.h>
#include <Pack/RPSports/RPBowScene/RPBowLane.h>

extern const f32 lbl_804C68F8;
extern const f32 lbl_804C68FC;

extern "C" bool fn_801C3490(void* pCullingCtx, const nw4r::math::VEC3* pos, f32 radius);

namespace Bowling {

/**
 * @brief Initializes the entries of the lane array
 *
 * @param pObj Object
 * @param idx First entry to initialize
 */
void fn_8034E974(void* pObj, int idx) {
    Unk803CA9D8* pLanes = (Unk803CA9D8*)pObj;
    f32 f0;
    f32 f1;
    f32 f2;
    if (idx == 0) { f2 = lbl_804C68F8; } else { f2 = pLanes->mMtx[0][0].m[0][3]; }
    f1 = lbl_804C68F8;
    f0 = lbl_804C68FC;

    for (int i = idx; i < 10; i++) {
        pLanes->mMtx[i][0] =
            nw4r::math::MTX34(f1, f1, f1, f2, f1, f1, f1, f1, f1, f1, f1, f0);
        pLanes->mMtx[i][1] =
            nw4r::math::MTX34(f1, f1, f1, f2, f1, f1, f1, f1, f1, f1, f1, f0);
    }
}

/**
 * @brief Builds the two matrices of one lane from its reference matrix
 *
 * @param pObj Object holding the lane matrices
 * @param idx Lane to build
 * @param pResultMtx Matrix the built position is tested against
 * @param pMtx Reference matrix of the lane
 * @param flag Whether the pins are already placed
 * @param height Height the reference matrix drops by
 */
void fn_8034EADC(void* pObj, int idx, nw4r::math::MTX34* pResultMtx,
                 const nw4r::math::MTX34* pMtx, bool flag, f32 height) {
    Unk803CA9D8* pLanes = (Unk803CA9D8*)pObj;
    nw4r::math::VEC3 out;

    nw4r::math::MTX34 dropMtx(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, -height,
                              0.0f, 0.0f, 1.0f, 0.0f);
    nw4r::math::MTX34 worldMtx;
    PSMTXConcat(pMtx->mtx, dropMtx.mtx, worldMtx.mtx);

    nw4r::math::VEC3 pos(worldMtx.m[0][3], worldMtx.m[1][3], worldMtx.m[2][3]);

    if (!fn_801C3490(pResultMtx, &pos, 4.0f)) {
        pLanes->mMtx[idx][0] = nw4r::math::MTX34(
            0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
            -193.0f);
    } else {
        pLanes->mMtx[idx][0] = worldMtx;
    }

    if (pMtx->m[2][3] < -196.0f) {
        pLanes->mMtx[idx][1] = nw4r::math::MTX34(
            0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
            -193.0f);
        return;
    }

    nw4r::math::MTX34 turnMtx(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, -height,
                              0.0f, 0.0f, 1.0f, 0.0f);
    nw4r::math::MTX34 pinMtx;
    nw4r::math::MTX34 flipped = *pMtx;
    flipped.m[1][0] *= -1.0f;
    flipped.m[1][1] *= -1.0f;
    flipped.m[1][2] *= -1.0f;
    flipped.m[1][3] *= -1.0f;
    PSMTXConcat(flipped.mtx, turnMtx.mtx, pinMtx.mtx);

    if (!flag) {
        f32 rowStep = 0.6f;
        nw4r::math::VEC3 rows[6] = {
            nw4r::math::VEC3(0.0f, rowStep, 0.0f), nw4r::math::VEC3(0.0f, 1.2f, 0.0f),
            nw4r::math::VEC3(0.0f, 1.8f, 0.0f),   nw4r::math::VEC3(0.0f, 2.4f, 0.0f),
            nw4r::math::VEC3(0.0f, 2.9f, 0.0f),   nw4r::math::VEC3(0.0f, 3.3f, 0.0f),
        };
        f32 laneEnd = -192.0f;
        f32 zBound = laneEnd + rowStep;
        f32 minY = -rowStep;
        f32 deepest = 0.0f;

        for (u32 i = 0; i < 6; i++) {
            PSMTXMultVec(pinMtx, rows[i], out);

            if (out.y > minY && out.z > zBound) {
                f32 d = minY - out.y;
                if (deepest > d) {
                    deepest = d;
                }
            }
        }

        pinMtx.m[1][3] += deepest;
    }

    nw4r::math::VEC3 pos2(pinMtx.m[0][3], pinMtx.m[1][3], pinMtx.m[2][3]);

    if (!fn_801C3490(pResultMtx, &pos2, 4.0f)) {
        pLanes->mMtx[idx][1] = nw4r::math::MTX34(
            0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
            -193.0f);
    } else {
        pLanes->mMtx[idx][1] = pinMtx;
    }
}

} // namespace Bowling

// Extern Functions
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, s32 freeFlag);

extern "C" RP_DEBUG_STUB_1* fn_8034F4D0(RP_DEBUG_STUB_1* pObj, s32 freeFlag);

//! Number of lanes handled by this unit
static const int LANE_COUNT = 4;

/**
 * @brief Object referenced by the lane holder
 */
struct RPBowLaneHolderUnk {
    u8 pad_0x00[0x34];  // at 0x0
    u8 mFlag;           // at 0x34
};

/**
 * @brief Does nothing
 */
extern "C" void fn_8034F164() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_8034F440() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_8034F56C() {}

struct RPBowLaneOrder {
    s32 mIdx[4];
};

extern RPBowLaneOrder lbl_80393350;

/**
 * @brief Finds the lane object of the specified lane and reads its value
 *
 * @param pObj Lane holder
 */
extern "C" int fn_8034F53C(Unk803CAA20* pObj) {
    if (pObj->mUnkF4 == -1) {
        return 1;
    }

    return pObj->mLanes[pObj->mUnkF4].mpObj->VF_0x2C();
}

/**
 * @brief Finds the first lane that finished its frame
 *
 * @param pObj Lane holder
 * @param lane Lane to test
 */
extern "C" int fn_8034F570(Unk803CAA20* pObj, s32 lane) {
    RPBowLaneOrder order = lbl_80393350;

    for (u32 i = 0; i < LANE_COUNT; i++) {
        s32 idx = order.mIdx[i];

        if (pObj->mLanes[idx].mFlag &&
            pObj->mLanes[idx].mpObj->VF_0x28() &&
            pObj->mLanes[idx].mFrame > 0) {
            if (idx == 0) {
                pObj->mState = 0;
            }

            pObj->mLanes[idx].mState = 0;
            pObj->mLanes[idx].mpObj->VF_0x24(false);
            pObj->mLanes[idx].mFlag = 0;
            return 1;
        }

        if (idx == lane) {
            return 0;
        }
    }

    if (lane != -1) {
        return pObj->mLanes[lane].mFlag == 0;
    }

    return pObj->mLanes[pObj->mUnkF4].mFlag == 0;
}

/**
 * @brief Sets the state of the specified lane
 *
 * @param pObj Lane holder
 * @param idx Lane index
 * @param state New state
 */
extern "C" void fn_8034F6A0(Unk803CAA20* pObj, u32 idx, bool state) {
    if (idx == 0) {
        if (state) {
            if (!pObj->mLanes[idx].mFlag) {
                pObj->mState = 1;
            }
        }

        if (!state || !((RPBowLaneHolderUnk*)pObj->mpUnkF0)->mFlag) {
            pObj->mState = 0;
        }
    }

    pObj->mLanes[idx].mState = state;

    if (!state) {
        return;
    }

    pObj->mLanes[idx].mFlag = 1;
    pObj->mUnkF4 = idx;
}

/**
 * @brief Copies the lane matrices of one model from the object
 *
 * @param pObj Object holding the models and matrices
 * @param pModel Model to copy
 */
extern "C" void fn_8034F070(Unk803CA9D8* pObj, RPGrpModel* pModel) {
    for (int i = 0; i < 2; i++) {
        if (pModel == pObj->mpModels[i]) {
            for (u32 j = 0; j < 10; j++) {
                nw4r::math::MTX34* pDst = pModel->ReferWorldMtx((u16)(j + 1));
                nw4r::math::MTX34* pSrc = &pObj->mMtx[(u16)j][i];

                *pDst = *pSrc;
            }
        }
    }
}

// Extern Data
extern const f32 lbl_804C6900;
extern const f32 lbl_804C6904;
extern const f32 lbl_804C692C;

/**
 * @brief Fits the shadow texture to the ten matrices and updates the models
 *
 * @param pObj Object
 */
extern "C" void fn_8034F168(Unk803CA9D8* pObj) {
    nw4r::math::MTX34 mtx;
    PSMTXIdentity(mtx.mtx);

    if (pObj->mUnk3D4 == 0) {
        pObj->GetShadowTexture()->AddModel(pObj->mpModels[0], lbl_804C6900);

        nw4r::math::VEC3 min(0.0f, 0.0f, 0.0f);
        nw4r::math::VEC3 max(0.0f, 0.0f, 0.0f);

        for (int i = 0; i < 10; i++) {
            nw4r::math::VEC3 v(pObj->mMtx[i][0].m[0][3], pObj->mMtx[i][0].m[1][3],
                               pObj->mMtx[i][0].m[2][3]);

            if (i == 0 || min.x > v.x) min.x = v.x;
            if (i == 0 || min.y > v.y) min.y = v.y;
            if (i == 0 || min.z > v.z) min.z = v.z;
            if (i == 0 || max.x < v.x) max.x = v.x;
            if (i == 0 || max.y < v.y) max.y = v.y;
            if (i == 0 || max.z < v.z) max.z = v.z;
        }

        nw4r::math::VEC3 center = (min + max) * lbl_804C692C;
        f32 maxDist = 0.0f;

        for (int i = 0; i < 10; i++) {
            nw4r::math::VEC3 diff =
                nw4r::math::VEC3(pObj->mMtx[i][0].m[0][3], pObj->mMtx[i][0].m[1][3],
                                 pObj->mMtx[i][0].m[2][3]) -
                center;
            f32 dist = PSVECMag(diff);

            if (maxDist < dist) maxDist = dist;
        }

        RPGrpShadowTexture* pShadowTexture = pObj->GetShadowTexture();

        pShadowTexture->SetAdjust((lbl_804C6904 + maxDist) / 2.0f);
        mtx.m[0][3] = center.x;
        mtx.m[1][3] = center.y;
        mtx.m[2][3] = center.z;
    }

    for (int i = 0; i < 2; i++) {
        RPGrpModel* pModel = pObj->mpModels[i];

        if (pModel != NULL) {
            nw4r::g3d::ScnObj* pScnObj = pObj->mpModels[i]->GetScnObj();
            if (pScnObj != NULL) {
                pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
            }

            pObj->mpModels[i]->UpdateFrame();
            pObj->mpModels[i]->Calc();
            pObj->mpModels[i]->Entry();
        }
    }
}

/**
 * @brief Destructor of the object at offset 0x4
 *
 * @param pObj Object
 * @param pArg Model argument
 */
extern "C" void fn_8034F52C(void* pObj, void* pArg) {
    void (*pFn)(Unk803CA9D8*, RPGrpModel*) =
        (void (*)(Unk803CA9D8*, RPGrpModel*))fn_8034F070;
    pFn((Unk803CA9D8*)((u8*)pObj - 4), (RPGrpModel*)pArg);
}

/**
 * @brief Destructor of the object at offset 0x4
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" RP_DEBUG_STUB_1* fn_8034F534(RP_DEBUG_STUB_1* pObj, s32 freeFlag) {
    RP_DEBUG_STUB_1* (*pFn)(RP_DEBUG_STUB_1*, s32) = fn_8034F4D0;
    return pFn((RP_DEBUG_STUB_1*)((u8*)pObj - 4), freeFlag);
}

/**
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
// TODO(fork): R13 kept: this is Unk803CA9D8's deleting destructor. Retail calls
// RP_DEBUG_STUB_1's destructor with flag 0, which only the compiler-generated
// destructor of a derived class emits; an explicit pObj->~RP_DEBUG_STUB_1()
// passes -1 instead, and defining ~Unk803CA9D8() here would rename this symbol
// and emit a second vtable beside the one in RPBow_8031641C's data.
extern "C" RP_DEBUG_STUB_1* fn_8034F4D0(RP_DEBUG_STUB_1* pObj,
                                        s32 freeFlag) {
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
 * @brief Registers two models and builds the bounding info of the first
 *
 * @param pObj Object holding the models
 * @param pModel First model
 * @param pModel2 Second model
 */
extern "C" void fn_8034F444(Unk803CA9D8* pObj, RPGrpModel* pModel,
                            RPGrpModel* pModel2) {
    pObj->mpModels[0] = pModel;
    pObj->mpModels[1] = pModel2;

    pObj->mpModels[0]->SetCallback(pObj);

    if (pObj->mpModels[1] != NULL) {
        pObj->mpModels[1]->SetCallback(pObj);
    }

    pObj->mpModels[0]->CreateBoundingInfo(1);
}

