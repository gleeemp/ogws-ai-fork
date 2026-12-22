#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPGraphics/IRPGrpModelCallback.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023D650.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023D998.h>

#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

#include <nw4r/math.h>

// Extern Data
extern "C" u8 lbl_8038BA80[];    // Names of the animation files
extern "C" void* lbl_803C4A90[]; // Virtual function tables
extern "C" f32 lbl_804A4794[3];  // Reference direction
extern "C" u8* lbl_804BF768;     // Message holder

// Extern Functions
extern "C" void fn_801BE444(Unk803C17E8* pObj);
extern "C" void fn_801BE3CC(void* pObj, u16 id, const char* pName, s32 arg3,
                           s32 arg4, s32 arg5, u32 arg6);
extern "C" void fn_8023E834(void);
extern "C" int sprintf(char* pDst, const char* pFormat, ...);
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 elemSize, u32 count);
extern "C" f32 FrSqrt__Q24nw4r4mathFf(f32 x);
extern "C" s32 fn_80223F7C(void* pObj, f32* pVec, f32 a, f32 b);
extern "C" void fn_80216C9C(void* pObj, void* pArg, s32 arg);
extern "C" void fn_8023D998(void* pObj, void* pArg);
extern "C" void fn_801BE098(nw4r::math::MTX34* pDst, f32* pPos, f32* pRot);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* pStub, int freeFlag);

extern "C" Unk803C4A90* fn_8023E4C8(Unk803C4A90* pObj) DECOMP_DONT_INLINE;
extern "C" Unk803C4A90* fn_8023E094(Unk803C4A90* pObj, int freeFlag)
    DECOMP_DONT_INLINE;

/**
 * @brief Object tested by fn_8023DE04
 */
struct Unk8023DE04View {
    u8 pad_00[0x8];
    s32 field_0x8;  // at 0x8
    f32 field_0xC;  // at 0xC
    f32 field_0x10; // at 0x10
    f32 field_0x14; // at 0x14
};

/**
 * @brief Object updated by fn_8023DE04
 */
struct Unk8023DE04Arg {
    u8 pad_00[0x8];
    f32 field_0x8;    // at 0x8
    f32 field_0xC;    // at 0xC
    f32 field_0x10;   // at 0x10
    u8 pad_14[0x1C8];
    u32 field_0x1DC;  // at 0x1DC
    u32 pad_1E0;
    u32 field_0x1E4;  // at 0x1E4
    u32 field_0x1E8;  // at 0x1E8
};

/**
 * @brief Two-dimensional vector
 */
struct UnkVec2 {
    f32 x; // at 0x0
    f32 y; // at 0x4

    UnkVec2(f32 ax, f32 ay) {
        x = ax;
        y = ay;
    }

    f32 LengthSq() const {
        return y * y + x * x;
    }
};

/**
 * @brief Constructs the object
 *
 * @param pObj Object
 */
extern "C" Unk803C4A90* fn_8023E4C8(Unk803C4A90* pObj) {
    fn_801BE444(pObj);

    *(void**)pObj = lbl_803C4A90;
    pObj->mpVtbl2 = &lbl_803C4A90[3];

    return pObj;
}

/**
 * @brief Copies the matrices of the animations into the entries of the object
 *
 * @param pObj Object
 * @param pModel Model whose world matrices are read
 */
// TODO(fork): 87.71% scheduling: the matrix copy's float loads and stores are
// ordered differently from retail's
extern "C" void fn_8023E0F0(Unk803C4A90* pObj, RPGrpModel* pModel) {
    Unk8023D998Entry* pEntry;

    switch (pObj->mUnk50) {
    case 0:
        pEntry = &pObj->mpEntries[pObj->mCount - 1];
        do {
            nw4r::math::MTX34* pMtx = pModel->ReferWorldMtx(pEntry->id);

            pEntry->pos = nw4r::math::VEC3(pMtx->_03, pMtx->_13, pMtx->_23);

            nw4r::math::MTX33 rot;
            rot._00 = pMtx->_00;
            rot._01 = pMtx->_10;
            rot._02 = pMtx->_20;
            rot._10 = pMtx->_01;
            rot._11 = pMtx->_11;
            rot._12 = pMtx->_21;
            rot._20 = pMtx->_02;
            rot._21 = pMtx->_12;
            rot._22 = pMtx->_22;
            pEntry->rot = rot;

            pEntry--;
        } while (pEntry >= pObj->mpEntries);
        break;

    case 1:
        pEntry = &pObj->mpEntries[pObj->mCount - 1];
        do {
            nw4r::math::MTX34* pMtx = pModel->ReferWorldMtx(pEntry->id);

            fn_801BE098(pMtx, &pEntry->pos.x, pEntry->rot.a);

            pEntry--;
        } while (pEntry >= pObj->mpEntries);
        break;
    }
}

/**
 * @brief Builds the entries of the object and its model animations
 *
 * @param pAnim Animation object
 * @param pName Animation file name
 */
// TODO(fork): 98.03% registers: the local animation pointer lands in r28 where
// retail keeps it in r27
extern "C" void fn_8023E284(Unk803C4A90* pAnim, const char* pName) {
    void* pFile =
        RPUtlGameResourceMgr::instance()->getFile((const char*)(lbl_8038BA80 + 0x42), 0);
    RPGrpHandle handle = RPGrpModelResManager::GetCurrent()->CreateData(
        RPGrpModelResManager::Type_ResFile, pFile);

    fn_801BE3CC(pAnim, handle, pName, 2, -1, 0, 0x204);

    int jointNum = pAnim->mpModel->GetJointNum();

    if (jointNum == 1) {
        pAnim->mCount = 1;
        pAnim->mpEntries = new Unk8023D998Entry;
        pAnim->mpEntries[0].id = 0;

        RPGrpModelAnm* pAnm = pAnim->mpModel->GetModelAnm();
        pAnm->CreateBuffer(RPGrpModelAnm::Anm_Clr, 1);
        pAnm->RegistFromResFile(RPGrpModelAnm::Anm_Clr, 0, handle, pName);
    } else {
        pAnim->mCount = jointNum - 1;
        pAnim->mpEntries = (Unk8023D998Entry*)__construct_new_array(
            ::operator new[](pAnim->mCount * 0x4C + 0x10), (void*)fn_8023E834,
            NULL, 0x4C, pAnim->mCount);

        int i = pAnim->mCount - 1;
        do {
            char buf[0x10];

            sprintf(buf, (const char*)(lbl_8038BA80 + 0x55), i + 1);
            pAnim->mpEntries[i].id = pAnim->mpModel->GetJointIndex(buf);
        } while (--i >= 0);

        RPGrpModelAnm* pAnm = pAnim->mpModel->GetModelAnm();
        pAnm->CreateBuffer(RPGrpModelAnm::Anm_Clr, 1);
        pAnm->RegistFromResFile(RPGrpModelAnm::Anm_Clr, 0, handle, pName);
        pAnm->Start(RPGrpModelAnm::Anm_Clr, 0, 0.0f);
        pAnm->SetUpdateRate(RPGrpModelAnm::Anm_Clr, 0, 0.0f);
    }

    // TODO(fork): the callback base is at 0x44; the class should inherit it
    IRPGrpModelCallback* pCallback =
        pAnim != NULL ? (IRPGrpModelCallback*)&pAnim->mpVtbl2 : NULL;
    pAnim->mpModel->SetCallback(pCallback);
    pAnim->mpModel->GetMaterialIndex((const char*)lbl_8038BA80);
}

/**
 * @brief Destroys and optionally frees the object
 *
 * @param pObj Object
 * @param freeFlag Whether the object should be freed
 */
extern "C" Unk803C4A90* fn_8023E094(Unk803C4A90* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Creates the animation array of the object
 *
 * @param pItem Object
 */
extern "C" Unk8023D650Item* fn_8023E038(Unk8023D650Item* pItem) {
    pItem->mpScene = NULL;
    pItem->mpAnimArray = (Unk803C4A90*)__construct_new_array(
        ::operator new[](0x10C), (void*)fn_8023E4C8, (void*)fn_8023E094, 0x54, 3);

    return pItem;
}

/**
 * @brief Loads the three animations of the object
 *
 * @param pItem Object
 */
extern "C" void fn_8023DFD4(Unk8023D650Item* pItem) {
    fn_8023E284(&pItem->mpAnimArray[0], (const char*)(lbl_8038BA80 + 0x21));
    fn_8023E284(&pItem->mpAnimArray[1], (const char*)(lbl_8038BA80 + 0x2C));
    fn_8023E284(&pItem->mpAnimArray[2], (const char*)(lbl_8038BA80 + 0x37));
}

// TODO(fork): 90.16% registers: delta's stack slots and the register order of
// the length checks are left
extern "C" void fn_8023DE04(Unk8023DE04View* pView, Unk8023DE04Arg* pArg,
                            int flag) {
    if (!((pView->field_0x8 == 0) | (pView->field_0x8 == 1))) {
        return;
    }

    f32 f30 = *(f32*)(*(u8**)(lbl_804BF768 + 0x1C) + 0xC);
    f32 f29 = 1.0f + pView->field_0x14;

    if (pArg->field_0x10 >= f29 + f30) {
        return;
    }

    UnkVec2 delta(pArg->field_0xC - pView->field_0x10,
                 pArg->field_0x8 - pView->field_0xC);
    f32 f31 = delta.LengthSq();
    f32 f2 = 0.0f;

    if (!(f31 <= 0.0f)) {
        f2 = f31 * FrSqrt__Q24nw4r4mathFf(f31);
    } else {
        f2 = 0.0f;
    }

    if (f2 >= 17.0f + f30) {
        return;
    }

    f32 f1 = f2 - 17.0f;
    f32 f0 = pArg->field_0x10 - f29;

    if (!(f1 <= 0.0f)) {
        return;
    }

    if (!(f0 >= f1)) {
        return;
    }

    f32 sp8 = lbl_804A4794[0];
    f32 spC = lbl_804A4794[1];
    f32 sp10 = lbl_804A4794[2];

    if (fn_80223F7C(pArg, &sp8, f30 - f0, 0.8f) == 0) {
        return;
    }

    pArg->field_0x1DC = 0;
    pArg->field_0x1E4 |= 0x10;
    pArg->field_0x1E8 |= 0x10;

    if (flag == 0) {
        return;
    }

    fn_8023D998(pView, pArg);
    fn_80216C9C(*(u8**)(*(u8**)(lbl_804BF768 + 0x24) + 0x188), pArg, 0xB);
}
