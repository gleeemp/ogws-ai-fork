#include <egg/math.h>
#include <revolution/MTX/vec.h>
#include <types.h>

// Forward declarations
class RPGrpModel;

/**
 * @brief Table of the functions called by the objects below
 */
struct Unk80268F8CVtbl {
    u8 pad_00[0x3C];                    // at 0x0
    void (*mFn3C)(void* pObj, u16 value, void* pUnk); // at 0x3C
};

/**
 * @brief Object holding the table above
 */
struct Unk80268F8CObj {
    u8 pad_00[0x44];              // at 0x0
    Unk80268F8CVtbl* mpVtbl;      // at 0x44
};

/**
 * @brief Second level object reached through the field at 0xA8
 */
struct Unk80268F8CInner {
    u8 pad_00[0xA4];              // at 0x0
    RPGrpModel* mpUnkA4;          // at 0xA4
    Unk80268F8CObj* mpUnkA8;      // at 0xA8
};

/**
 * @brief Object handled by this unit
 */
struct Unk80268F8C {
    u8 pad_00[0x40];                  // at 0x0
    Unk80268F8CInner* mpUnk40;        // at 0x40
    u8 pad_44[0xB4];                  // at 0x44
    u32 mUnkF8;                       // at 0xF8
    u8 pad_FC[0xE0];                  // at 0xFC
    EGG::Matrix34f mJointMtx;         // at 0x1DC
    u8 pad_20C[0x50];                 // at 0x20C
    u8 mUnk25C[0x54];                 // at 0x25C
};

/**
 * @brief Second object handled by this unit
 */
struct Unk8026943C {
    u8 pad_00[0x118]; // at 0x0
    f32 mUnk118;      // at 0x118
    u8 pad_11C[0x4];  // at 0x11C
    f32 mUnk120;      // at 0x120
    u8 pad_124[0x368]; // at 0x124
    f32 mUnk48C;       // at 0x48C
};

/**
 * @brief Object reached through the field at 0x54
 */
struct Unk80268F8CModel {
    u8 pad_00[0x8]; // at 0x0
    void* mpUnk08;  // at 0x8
    u8 pad_0C[0x1]; // at 0xC
    u8 mUnk0D;      // at 0xD
};

/**
 * @brief Object holding the model above
 */
struct Unk80269268 {
    u8 pad_00[0x40];             // at 0x0
    Unk80268F8CInner* mpUnk40;   // at 0x40
    u8 pad_44[0x10];             // at 0x44
    Unk80268F8CModel* mpUnk54;   // at 0x54
    u8 pad_58[0xA4];             // at 0x58
    u32 mUnkFC;                  // at 0xFC
    u8 pad_FE[0xC];              // at 0x100
    s32 mUnk10C;                 // at 0x10C
    u8 pad_110[0x38];            // at 0x110
    f32 mUnk148;                 // at 0x148
    f32 mUnk14C;                 // at 0x14C
    f32 mUnk150;                 // at 0x150
    u8 pad_154[0x331];           // at 0x154
    u8 mUnk485;                  // at 0x485
};

// Extern Functions
extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 count,
                              u32 elemSize);
extern "C" void fn_80254AD0(Vec* pVec, void* pSource);
extern "C" void fn_802588A0(void* pObj, void* pUnk, int value);
extern "C" void fn_801C48F4(void* pObj, void* pUnk);

// Declarations of data defined in this unit
extern EGG::Vector3f lbl_804A74B8[4];

extern "C" void fn_801BEA7C(void* pObj, int freeFlag);

/**
 * @brief Destroys the array of objects of this unit
 */
extern "C" void fn_8026924C(void) {
    __destroy_arr(lbl_804A74B8, (void*)fn_801BEA7C, 0xC, 0x4);
}

/**
 * @brief Advances the animation value and notifies the owner once it is over
 *        its limit
 */
extern "C" void fn_8026943C(Unk8026943C* pObj) {
    f32 value = pObj->mUnk120 + pObj->mUnk118;

    pObj->mUnk120 = value;

    if (value > pObj->mUnk48C) {
        fn_801C48F4(pObj, (u8*)pObj + 0x414);
    }
}

/**
 * @brief Registers the state of this object with its owner
 */
extern "C" void fn_80268F8C(Unk80268F8C* pObj) {
    Unk80268F8CObj* pObj2 = pObj->mpUnk40->mpUnkA8;

    pObj2->mpVtbl->mFn3C(pObj2, (u16)pObj->mUnkF8, (u8*)pObj + 0x25C);

    fn_802588A0(pObj, (u8*)pObj + 0x25C, 2);
}

// ---- T2335 retry functions ----
#include <revolution/MTX/mtx.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPKernel/RPSysKokeshi.h>

//! Matrix object reached through the model's field at 0x8
struct Unk802692D0Mtx {
    EGG::Matrix34f mMtx;   // at 0x0
    EGG::Matrix34f mMtx30; // at 0x30
    u8 pad_60[0x48];       // at 0x60
    u8 mUnkA8;            // at 0xA8
    u8 pad_A9[0x17];       // at 0xA9
    s32 mUnkC0;           // at 0xC0
};

//! View of the second level object with its vtable at 0x44
class Unk802692D0VObj {
public:
    u8 pad_00[0x44]; // at 0x0

    virtual void VF_0x08();
    virtual void VF_0x0C();
    virtual void VF_0x10();
    virtual void VF_0x14();
    virtual void VF_0x18();
    virtual void VF_0x1C();
    virtual void VF_0x20();
    virtual void VF_0x24();
    virtual void VF_0x28();
    virtual void VF_0x2C();
    virtual void VF_0x30();
    virtual void VF_0x34();
    virtual void VF_0x38();
    virtual void VF_0x3C(u16 value, void* pUnk); // at 0x3C
};

extern "C" Vec lbl_804A746C;
extern "C" s32 fn_80254B08(void* pObj, s32 arg);
extern "C" void fn_801BEB18(Mtx m);

/**
 * @brief Updates the model matrix from the transform of this object
 */
extern "C" void fn_802692D0(Unk80269268* pObj) {
    Unk80268F8CModel* pModel = pObj->mpUnk54;
    Unk802692D0Mtx* pMtx;
    Unk802692D0VObj* pObj2;
    EGG::Matrix34f out;
    EGG::Matrix34f mtx;
    Vec v;
    u16 idx;

    if (pModel == NULL) {
        return;
    }
    pMtx = (Unk802692D0Mtx*)pModel->mpUnk08;
    if (pMtx == NULL) {
        return;
    }
    if (!fn_80254B08(pMtx, pObj->mUnk10C)) {
        return;
    }

    v.x = lbl_804A746C.x;
    v.y = lbl_804A746C.y;
    v.z = lbl_804A746C.z;
    pObj2 = (Unk802692D0VObj*)pObj->mpUnk40->mpUnkA8;
    idx = (u16)pObj->mUnkFC;
    pObj2->VF_0x3C(idx, &out);
    fn_801BEB18(mtx.mtx);
    mtx._03 = v.x;
    mtx._13 = v.y;
    mtx._23 = v.z;
    PSMTXConcat(out, mtx, mtx);
    fn_802588A0(pObj, &mtx, 2);
    PSMTXConcat(mtx, pMtx->mMtx30, mtx);
    pMtx->mMtx = mtx;
    if (pObj->mUnk485 != 0) {
        pMtx->mUnkA8 = 0;
        pMtx->mUnkC0 = -1;
    }
}

//! Static basis array initialized by fn_80268FE8
extern "C" s8 lbl_804BF7EE;
extern "C" u8 lbl_804A74A8[];
extern "C" void fn_8025A4D0();
extern "C" void __construct_array(void* pArray, void* pCtor, void* pDtor,
                                  u32 elemSize, u32 count);
extern "C" void __register_global_object(void* pObj, void* pDtor, void* pNode);
extern "C" void fn_801BEC2C(nw4r::math::VEC3* pOut,
                           const nw4r::math::MTX34* pMtx, s32 idx);
extern "C" void fn_80258AC4(void* pObj, nw4r::math::MTX34* pMtxIn,
                           nw4r::math::MTX34* pOut);
extern "C" RPGrpModel* fn_801C143C(RPSysKokeshi* pObj);

/**
 * @brief Updates the joint matrices of the avatar and its model
 */
extern "C" void fn_80268FE8(Unk80268F8C* pObj) {
    EGG::Matrix34f jointMtx;
    EGG::Matrix34f handMtx;
    EGG::Matrix34f basis;
    EGG::Matrix34f handMtx2;
    EGG::Vector3f tmp;
    EGG::Vector3f v8;
    RPGrpModel* pModel;
    ((RPSysKokeshi*)pObj->mpUnk40)->GetHeadJointMtx(&jointMtx);
    ((RPGrpModel*)pObj->mpUnk40->mpUnkA8)->GetWorldMtx(1, &handMtx);

    if (!lbl_804BF7EE) {
        __construct_array(lbl_804A74B8, (void*)fn_8025A4D0,
                          (void*)fn_801BEA7C, 0xC, 4);
        __register_global_object(NULL, (void*)fn_8026924C, lbl_804A74A8);
        lbl_804BF7EE = 1;
    }

    for (s32 i = 0; i < 3; i++) {
        fn_801BEC2C(&tmp, &handMtx, i);
        lbl_804A74B8[i] = tmp;
    }

    fn_801BEC2C(&v8, &jointMtx, 3);

    lbl_804A74B8[3].x = v8.x;
    lbl_804A74B8[3].y = v8.y;
    lbl_804A74B8[3].z = v8.z;
    basis.m[0][0] = lbl_804A74B8[1].x;
    basis.m[1][0] = lbl_804A74B8[1].y;
    basis.m[2][0] = lbl_804A74B8[1].z;
    basis.m[0][1] = lbl_804A74B8[2].x;
    basis.m[1][1] = lbl_804A74B8[2].y;
    basis.m[2][1] = lbl_804A74B8[2].z;
    basis.m[0][2] = lbl_804A74B8[0].x;
    basis.m[1][2] = lbl_804A74B8[0].y;
    basis.m[2][2] = lbl_804A74B8[0].z;
    basis.m[0][3] = v8.x;
    basis.m[1][3] = v8.y;
    basis.m[2][3] = v8.z;

    fn_80258AC4(pObj, &basis, &jointMtx);

    pModel = pObj->mpUnk40->mpUnkA4;
    if (pModel->GetScnObj() != NULL) {
        pModel->GetScnObj()->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &jointMtx);
    }
    pModel->Calc();

    pObj->mJointMtx = jointMtx;

    ((RPSysKokeshi*)pObj->mpUnk40)->GetRightHandJointMtx(&handMtx2);
    fn_802588A0(pObj, &handMtx2, 0);

    pModel = fn_801C143C((RPSysKokeshi*)pObj->mpUnk40);
    if (pModel->GetScnObj() != NULL) {
        pModel->GetScnObj()->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &handMtx2);
    }
    pModel->Calc();
}

/**
 * @brief Copies the position of the model of this object
 */
extern "C" void fn_80269268(Unk80269268* pObj) {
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
