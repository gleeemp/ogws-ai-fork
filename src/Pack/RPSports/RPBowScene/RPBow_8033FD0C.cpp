#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/types_pack.h>

#include <egg/math.h>

#include <nw4r/g3d.h>
#include <nw4r/math.h>

// Extern Functions
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, int freeFlag);

// Data left in the retail binary, not yet reproduced from source
extern f32 lbl_804C6440; // Joint matrix element

//! Number of joints in one ball path
#define JOINT_NUM 0x5B

//! Size of one joint of a ball path
#define JOINT_SIZE 0x60

/**
 * @brief Object operated on by this unit (ball path manager)
 */
struct Unk8033FD0C {
    u8 pad_00[0x8];         // at 0x0
    RPGrpModel* pModels[2]; // at 0x8
};

/**
 * @brief One ball path, two arrays of joint matrices
 */
struct UnkBallPath {
    u8 pad_00[0x10];               // at 0x0
    nw4r::math::MTX34 mMtxs[0x2];  // at 0x10
};

extern "C" void fn_803400A0(Unk8033FD0C* pThis,
                            RPGrpModel* pModel) DECOMP_DONT_INLINE;

/**
 * @brief Clears the joint matrices of the specified ball paths
 *
 * @param pJoints Joint matrices
 * @param start First joint to clear
 */
extern "C" void fn_8033FD0C(u8* pJoints, s32 start) {
    f32 value = lbl_804C6440;

    for (s32 i = start; i < JOINT_NUM; i++) {
        u8* pJoint = pJoints + i * JOINT_SIZE;

        for (s32 j = 0; j < 2; j++) {
            nw4r::math::MTX34 mtx;

            mtx._00 = value;
            mtx._01 = value;
            mtx._02 = value;
            mtx._03 = value;
            mtx._10 = value;
            mtx._11 = value;
            mtx._12 = value;
            mtx._13 = value;
            mtx._20 = value;
            mtx._21 = value;
            mtx._22 = value;
            mtx._23 = value;

            *(nw4r::math::MTX34*)(pJoint + 0x10 + j * 0x30) = mtx;
        }
    }
}

/**
 * @brief Writes the joint matrices of one model back to the model
 *
 * @param pThis Ball path manager
 * @param pModel Model to write to
 */
extern "C" void fn_803400A0(Unk8033FD0C* pThis, RPGrpModel* pModel) {
    for (s32 i = 0; i < 2; i++) {
        if (pThis->pModels[i] != pModel) {
            continue;
        }

        u8* pJoints = (u8*)pThis + i * 0x30;

        for (s32 j = 0; j < JOINT_NUM; j++) {
            nw4r::math::MTX34* pMtx =
                const_cast<nw4r::math::MTX34*>(pModel->GetWorldMtx((u16)(j + 1)));

            *pMtx =
                *(nw4r::math::MTX34*)(pJoints + j * JOINT_SIZE + 0x10);
        }
    }
}

/**
 * @brief Virtual function of this unit
 */
extern "C" void fn_80340194(Unk8033FD0C*) {}

/**
 * @brief Draws the models of this unit
 *
 * @param pThis Ball path manager
 */
extern "C" void fn_80340198(Unk8033FD0C* pThis) {
    EGG::Matrix34f mtx;
    PSMTXIdentity(mtx);

    for (s32 i = 0; i < 2; i++) {
        nw4r::g3d::ScnObj* pScnObj = pThis->pModels[i]->GetScnObj();
        if (pScnObj != NULL) {
            pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
        }

        pThis->pModels[i]->UpdateFrame();
        pThis->pModels[i]->Calc();
        pThis->pModels[i]->Entry();
    }
}

/**
 * @brief Virtual function of this unit
 */
extern "C" void fn_8034021C(Unk8033FD0C*) {}

/**
 * @brief Sets the models this unit works on
 *
 * @param pThis Ball path manager
 * @param pModelA First model
 * @param pModelB Second model
 */
extern "C" void fn_80340220(Unk8033FD0C* pThis, RPGrpModel* pModelA,
                            RPGrpModel* pModelB) {
    pThis->pModels[0] = pModelA;
    pThis->pModels[1] = pModelB;

    pModelA->SetCallback((IRPGrpModelCallback*)((u8*)pThis + 0x4));
    pModelB->SetCallback((IRPGrpModelCallback*)((u8*)pThis + 0x4));
}

/**
 * @brief Destroys this manager and optionally frees it
 *
 * @param pThis Ball path manager
 * @param freeFlag Whether the manager should be freed
 * @return Destroyed manager
 */
extern "C" Unk8033FD0C* fn_80340298(Unk8033FD0C* pThis,
                                     int freeFlag) DECOMP_DONT_INLINE;

extern "C" Unk8033FD0C* fn_80340298(Unk8033FD0C* pThis, int freeFlag) {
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
 * @brief Writes the joint matrices from the address of the models
 *
 * @param pSub Models
 * @param pModel Model to write to
 */
extern "C" void fn_803402F4(void* pSub, RPGrpModel* pModel) {
    fn_803400A0((Unk8033FD0C*)((u8*)pSub - 0x4), pModel);
}

/**
 * @brief Destroys this manager from the address of its models
 *
 * @param pSub Models
 * @param freeFlag Whether the manager should be freed
 */
extern "C" void* fn_803402FC(void* pSub, int freeFlag) {
    return fn_80340298((Unk8033FD0C*)((u8*)pSub - 0x4), freeFlag);
}

/**
 * @brief Virtual function of this unit
 */
extern "C" void fn_80340304(Unk8033FD0C*) {}
