#include <Pack/RPUtility/RPUtlVec3.h>
#include <egg/math.h>
#include <revolution/MTX/mtx.h>
#include <revolution/MTX/vec.h>
#include <types.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80260314.h>

// Extern Functions
extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 elemSize,
                              u32 count);
extern "C" void fn_80254AD0(Vec* pVec, void* pSource);
extern "C" void fn_802588A0(void* pObj, void* pUnk, int value);
extern "C" void fn_801C48F4(void* pObj, void* pUnk);

// Declarations of data defined in this unit


extern "C" Vec lbl_804A746C;
extern "C" s32 fn_80254B08(void* pObj, s32 arg);
extern "C" void fn_801BEB18(Mtx m);

//! Static basis array initialized by fn_80268FE8
extern "C" void __construct_array(void* pArray, void* pCtor, void* pDtor,
                                  u32 elemSize, u32 count);
extern "C" void fn_801BEC2C(nw4r::math::VEC3* pOut,
                           const nw4r::math::MTX34* pMtx, s32 idx);
extern "C" void fn_80258AC4(void* pObj, nw4r::math::MTX34* pMtxIn,
                           nw4r::math::MTX34* pOut);
extern "C" RPGrpModel* fn_801C143C(RPSysKokeshi* pObj);

/**
 * @brief Advances the animation value and notifies the owner once it is over
 *        its limit
 */
extern "C" void fn_8026943C(Unk80260314Obj* pObj) {
    f32 value = pObj->mUnk120 + pObj->mUnk118;

    pObj->mUnk120 = value;

    if (value > pObj->mUnk48C) {
        fn_801C48F4(pObj, pObj->unk414);
    }
}

/**
 * @brief Updates the model matrix from the transform of this object
 */
extern "C" void fn_802692D0(Unk80260314Obj* pObj) {
    Unk80260314Model* pModel = pObj->mpUnk54;
    Unk80260314ModelData* pData;
    RPGrpModel* pBodyModel;
    EGG::Matrix34f out;
    EGG::Matrix34f mtx;
    Vec v;
    u16 idx;

    if (pModel == NULL) {
        return;
    }
    pData = pModel->mpUnk08;
    if (pData == NULL) {
        return;
    }
    if (!fn_80254B08(pData, pObj->mUnk10C)) {
        return;
    }

    v.x = lbl_804A746C.x;
    v.y = lbl_804A746C.y;
    v.z = lbl_804A746C.z;
    pBodyModel = pObj->mpKokeshi->GetBodyModel();
    idx = (u16)pObj->mUnkFC;
    pBodyModel->GetWorldMtx(idx, &out);
    fn_801BEB18(mtx.mtx);
    mtx._03 = v.x;
    mtx._13 = v.y;
    mtx._23 = v.z;
    PSMTXConcat(out, mtx, mtx);
    fn_802588A0(pObj, &mtx, 2);
    PSMTXConcat(mtx, pData->mMtx30, mtx);
    pData->mMtx = mtx;
    if (pObj->mUnk485 != 0) {
        pData->mUnkA8 = 0;
        pData->mUnkC0 = -1;
    }
}

/**
 * @brief Copies the position of the model of this object
 */
extern "C" void fn_80269268(Unk80260314Obj* pObj) {
    if (pObj->mpUnk54 != NULL) {
        Vec vec;

        fn_80254AD0(&vec, pObj->mpUnk54->mpUnk08);

        if (pObj->mpUnk54->mUnk0D != 0) {
            pObj->mUnk148 = vec.x;
            pObj->mUnk14C = vec.y;
            pObj->mUnk150 = vec.z;
        }
    }
}

/**
 * @brief Updates the joint matrices of the avatar and its model
 */
extern "C" void fn_80268FE8(Unk80260314Obj* pObj) {
    EGG::Matrix34f jointMtx;
    EGG::Matrix34f handMtx;
    EGG::Matrix34f basis;
    EGG::Matrix34f handMtx2;
    EGG::Vector3f tmp;
    EGG::Vector3f v8;
    RPGrpModel* pModel;
    pObj->mpKokeshi->GetHeadJointMtx(&jointMtx);
    pObj->mpKokeshi->GetBodyModel()->GetWorldMtx(1, &handMtx);

    static RPUtlVec3 sAxes[4];

    for (s32 i = 0; i < 3; i++) {
        fn_801BEC2C(&tmp, &handMtx, i);
        *(EGG::Vector3f*)&sAxes[i] = tmp;
    }

    fn_801BEC2C(&v8, &jointMtx, 3);

    sAxes[3].x = v8.x;
    sAxes[3].y = v8.y;
    sAxes[3].z = v8.z;
    basis.m[0][0] = sAxes[1].x;
    basis.m[1][0] = sAxes[1].y;
    basis.m[2][0] = sAxes[1].z;
    basis.m[0][1] = sAxes[2].x;
    basis.m[1][1] = sAxes[2].y;
    basis.m[2][1] = sAxes[2].z;
    basis.m[0][2] = sAxes[0].x;
    basis.m[1][2] = sAxes[0].y;
    basis.m[2][2] = sAxes[0].z;
    basis.m[0][3] = v8.x;
    basis.m[1][3] = v8.y;
    basis.m[2][3] = v8.z;

    fn_80258AC4(pObj, &basis, &jointMtx);

    pModel = pObj->mpKokeshi->GetNigaoeModel();
    if (pModel->GetScnObj() != NULL) {
        pModel->GetScnObj()->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &jointMtx);
    }
    pModel->Calc();

    pObj->mMtx1DC = jointMtx;

    pObj->mpKokeshi->GetRightHandJointMtx(&handMtx2);
    fn_802588A0(pObj, &handMtx2, 0);

    pModel = fn_801C143C(pObj->mpKokeshi);
    if (pModel->GetScnObj() != NULL) {
        pModel->GetScnObj()->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &handMtx2);
    }
    pModel->Calc();
}

/**
 * @brief Registers the state of this object with its owner
 */
extern "C" void fn_80268F8C(Unk80260314Obj* pObj) {
    RPGrpModel* pModel = pObj->mpKokeshi->GetBodyModel();

    pModel->GetWorldMtx((u16)pObj->mUnkF8, &pObj->mMtx25C);

    fn_802588A0(pObj, &pObj->mMtx25C, 2);
}
