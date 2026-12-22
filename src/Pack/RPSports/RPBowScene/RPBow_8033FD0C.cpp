#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/types_pack.h>

#include <egg/math.h>

#include <nw4r/g3d.h>
#include <nw4r/math.h>

// Extern Functions
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, int freeFlag);

// Data left in the retail binary, not yet reproduced from source
extern const f32 lbl_804C6440; // Joint matrix element

//! Number of joints in one ball path
#define JOINT_NUM 0x5B

extern "C" void fn_803400A0(Unk803CA7C0* pThis,
                            RPGrpModel* pModel) DECOMP_DONT_INLINE;

/**
 * @brief Destroys this manager and optionally frees it
 *
 * @param pThis Ball path manager
 * @param freeFlag Whether the manager should be freed
 * @return Destroyed manager
 */
extern "C" Unk803CA7C0* fn_80340298(Unk803CA7C0* pThis,
                                     int freeFlag) DECOMP_DONT_INLINE;

/**
 * @brief Virtual function of this unit
 */
extern "C" void fn_80340304(Unk803CA7C0*) {}

/**
 * @brief Destroys this manager from the address of its models
 *
 * @param pObj Callback object
 * @param freeFlag Whether the manager should be freed
 */
extern "C" void* fn_803402FC(IRPGrpModelCallback* pObj, int freeFlag) {
    return fn_80340298((Unk803CA7C0*)((u8*)pObj - 0x4), freeFlag);
}

/**
 * @brief Writes the joint matrices from the address of the models
 *
 * @param pObj Callback object
 * @param pModel Model to write to
 */
extern "C" void fn_803402F4(IRPGrpModelCallback* pObj, RPGrpModel* pModel) {
    fn_803400A0((Unk803CA7C0*)((u8*)pObj - 0x4), pModel);
}

// TODO(fork): R13 kept: this is Unk803CA7C0's deleting destructor. Retail calls
// RP_DEBUG_STUB_1's destructor with flag 0, which only the compiler-generated
// destructor of a derived class emits; an explicit pThis->~RP_DEBUG_STUB_1()
// passes -1 instead (measured 99.96%), and defining ~Unk803CA7C0() here would
// rename this symbol and emit a second vtable beside lbl_803CA7C0.
extern "C" Unk803CA7C0* fn_80340298(Unk803CA7C0* pThis, int freeFlag) {
    if (pThis != NULL) {
        if (pThis != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pThis, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pThis);
        }
    }

    return pThis;
}

/**
 * @brief Sets the models this unit works on
 *
 * @param pThis Ball path manager
 * @param pModelA First model
 * @param pModelB Second model
 */
extern "C" void fn_80340220(Unk803CA7C0* pThis, RPGrpModel* pModelA,
                            RPGrpModel* pModelB) {
    pThis->mpModels[0] = pModelA;
    pThis->mpModels[1] = pModelB;

    pThis->mpModels[0]->SetCallback(pThis);
    pThis->mpModels[1]->SetCallback(pThis);
}

/**
 * @brief Virtual function of this unit
 */
extern "C" void fn_8034021C(Unk803CA7C0*) {}

/**
 * @brief Draws the models of this unit
 *
 * @param pThis Ball path manager
 */
extern "C" void fn_80340198(Unk803CA7C0* pThis) {
    EGG::Matrix34f mtx;
    PSMTXIdentity(mtx);

    for (s32 i = 0; i < 2; i++) {
        nw4r::g3d::ScnObj* pScnObj = pThis->mpModels[i]->GetScnObj();
        if (pScnObj != NULL) {
            pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
        }

        pThis->mpModels[i]->UpdateFrame();
        pThis->mpModels[i]->Calc();
        pThis->mpModels[i]->Entry();
    }
}

/**
 * @brief Virtual function of this unit
 */
extern "C" void fn_80340194(Unk803CA7C0*) {}

/**
 * @brief Writes the joint matrices of one model back to the model
 *
 * @param pThis Ball path manager
 * @param pModel Model to write to
 */
extern "C" void fn_803400A0(Unk803CA7C0* pThis, RPGrpModel* pModel) {
    for (s32 i = 0; i < 2; i++) {
        if (pModel != pThis->mpModels[i]) {
            continue;
        }

        for (u16 j = 0; j < JOINT_NUM; j++) {
            nw4r::math::MTX34* pMtx = pModel->ReferWorldMtx(j + 1);

            *pMtx = pThis->mJoints[j].mMtxs[i];
        }
    }
}

/**
 * @brief Builds the two joint matrices of one ball path
 *
 * @param pThis Ball path manager
 * @param index Ball path index
 * @param pMtx Source transform
 * @param angle Path angle
 */
extern "C" void fn_8033FE5C(Unk803CA7C0* pThis, s32 index,
                            const nw4r::math::MTX34* pMtx, f32 angle) {
    nw4r::math::MTX34 trans1;
    trans1._00 = 1.0f;
    trans1._01 = 0.0f;
    trans1._02 = 0.0f;
    trans1._03 = 0.0f;
    trans1._10 = 0.0f;
    trans1._11 = 1.0f;
    trans1._12 = 0.0f;
    trans1._13 = -angle;
    trans1._20 = 0.0f;
    trans1._21 = 0.0f;
    trans1._22 = 1.0f;
    trans1._23 = 0.0f;

    nw4r::math::MTX34 tmp;
    PSMTXConcat(*pMtx, trans1, tmp);

    pThis->mJoints[index].mMtxs[0] = tmp;

    nw4r::math::MTX34 trans2;
    trans2._00 = 1.0f;
    trans2._01 = 0.0f;
    trans2._02 = 0.0f;
    trans2._03 = 0.0f;
    trans2._10 = 0.0f;
    trans2._11 = 1.0f;
    trans2._12 = 0.0f;
    trans2._13 = -angle;
    trans2._20 = 0.0f;
    trans2._21 = 0.0f;
    trans2._22 = 1.0f;
    trans2._23 = 0.0f;

    nw4r::math::MTX34 out;
    nw4r::math::MTX34 mtx = *pMtx;
    mtx._10 *= -1.0f;
    mtx._11 *= -1.0f;
    mtx._12 *= -1.0f;
    mtx._13 *= -1.0f;

    PSMTXConcat(mtx, trans2, out);
    pThis->mJoints[index].mMtxs[1] = out;
}

/**
 * @brief Clears the joint matrices of the specified ball paths
 *
 * @param pThis Ball path manager
 * @param start First joint to clear
 */
extern "C" void fn_8033FD0C(Unk803CA7C0* pThis, s32 start) {
    f32 value = lbl_804C6440;

    for (s32 i = start; i < JOINT_NUM; i++) {
        pThis->mJoints[i].mMtxs[0] = nw4r::math::MTX34(
            value, value, value, value, value, value, value, value, value,
            value, value, value);
        pThis->mJoints[i].mMtxs[1] = nw4r::math::MTX34(
            value, value, value, value, value, value, value, value, value,
            value, value, value);
    }
}
