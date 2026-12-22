#include <Pack/RPGraphics/RPGrpShadowTexture.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <nw4r/math.h>
#include <Pack/RPSports/RPBowScene/RPBowLane.h>

extern const f32 lbl_804C68F8;
extern const f32 lbl_804C68FC;

namespace Bowling {

/**
 * @brief Initializes the entries of the lane array
 *
 * @param pObj Object
 * @param idx First entry to initialize
 */
void fn_8034E974(void* pObj, int idx) {
    Unk803CA9D8* pLanes = (Unk803CA9D8*)pObj;
    f32 f2 = idx == 0 ? lbl_804C68F8 : pLanes->mMtx[0][0].m[0][3];
    f32 f1 = lbl_804C68F8;
    f32 f0 = lbl_804C68FC;

    for (int i = idx; i < 10; i++) {
        pLanes->mMtx[i][0] =
            nw4r::math::MTX34(f1, f1, f1, f2, f1, f1, f1, f1, f1, f1, f1, f0);
        pLanes->mMtx[i][1] =
            nw4r::math::MTX34(f1, f1, f1, f2, f1, f1, f1, f1, f1, f1, f1, f0);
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

// Extern Functions
extern "C" void system_halt(char* pFile, int line, char* pMsg, ...);

// Extern Data
extern const f32 lbl_804C6900;
extern const f32 lbl_804C6904;
extern const f32 lbl_804C692C;
extern char lbl_803C5418[];
extern char lbl_803C5428[];

/**
 * @brief Fits the shadow texture to the ten matrices and updates the models
 *
 * @param pObj Object
 */
// TODO(fork): 99.23% registers: the centre block's paired-single registers (retail
// packs min/max into ps2/ps0 with the 0.5f in f3) and the operand order of the two
// adjust multiplies still differ; the slots, offsets and immediates all match.
extern "C" void fn_8034F168(Unk803CA9D8* pObj) {
    nw4r::math::MTX34 mtx;
    PSMTXIdentity(mtx.mtx);

    if (pObj->mUnk3D4 == 0) {
        pObj->mpShadowTexture->AddModel(pObj->mpModels[0], lbl_804C6900);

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

        RPGrpShadowTexture* pShadowTexture = pObj->mpShadowTexture;

        if (!((lbl_804C6904 + maxDist) * lbl_804C692C >= 0.0f)) {
            system_halt(lbl_803C5428, 0xBF, lbl_803C5418);
        }

        pShadowTexture->mUnk74 = (lbl_804C6904 + maxDist) * lbl_804C692C;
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
 * @brief Object with a virtual table reached at offset 0x44
 */
class IRPBowUnkModel {
public:
    virtual void vf08();                               // at 0x8
    virtual void vf0C();                               // at 0xC
    virtual void vf10();                               // at 0x10
    virtual void vf14();                               // at 0x14
    virtual void vf18(RPGrpModel* pModel, void* pArg); // at 0x18
};

/**
 * @brief Object registering two models
 */
struct RPBowModelPair {
    u8 pad_00[0x8];            // at 0x0
    RPGrpModel* mpModel8;      // at 0x8
    RPGrpModel* mpModelC;      // at 0xC
};

/**
 * @brief Registers two models and builds the bounding info of the first
 *
 * @param pObj Object
 * @param pModel First model
 * @param pModel2 Second model
 */
extern "C" void fn_8034F444(RPBowModelPair* pObj, RPGrpModel* pModel,
                            RPGrpModel* pModel2) {
    pObj->mpModel8 = pModel;
    pObj->mpModelC = pModel2;

    void* pArg = pObj != NULL ? (void*)((u8*)pObj + 4) : (void*)pObj;
    ((IRPBowUnkModel*)pModel)->vf18(pModel, pArg);

    if (pModel2 != NULL) {
        ((IRPBowUnkModel*)pModel2)->vf18(pModel2, pArg);
    }

    pModel->CreateBoundingInfo(1);
}

