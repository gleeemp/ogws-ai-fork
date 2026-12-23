#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPTnsSndObject.h>
#include <Pack/RPGraphics/IRPGrpModelCallback.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023D650.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023D998.h>

#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

#include <nw4r/math.h>
#include <revolution/MTX.h>

// Extern Data
extern "C" u8 lbl_8038BA80[];     // Names of the animation files
extern "C" void* lbl_803C4A90[];  // Virtual function tables
extern "C" f32 lbl_804A477C[3];   // Fallback direction
extern "C" f32 lbl_804A4794[3];   // Reference direction
extern "C" f32 lbl_804A610C[3];   // Effect light position
extern "C" u8* lbl_804BF768;      // Message holder

// Extern Functions
extern "C" void fn_801BE444(Unk803C17E8* pObj);
extern "C" void fn_801BE3CC(void* pObj, u16 id, const char* pName, s32 arg3,
                           s32 arg4, s32 arg5, u32 arg6);
extern "C" void fn_8023E834(void);
extern "C" void fn_8023E50C(Unk8023D998Entry* pEntry, RPTnsSndEntry* pEntry2);
extern "C" int sprintf(char* pDst, const char* pFormat, ...);
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 elemSize, u32 count);
extern "C" f32 FrSqrt__Q24nw4r4mathFf(f32 x);
extern "C" s32 fn_80223F7C(void* pObj, nw4r::math::VEC3* pVec, f32 a, f32 b,
                           f32 c);
extern "C" void fn_80216C9C(void* pObj, void* pArg, s32 arg);
extern "C" void fn_8023D998(Unk8023D650Item* pItem, struct Unk8023DE04Arg* pArg);
extern "C" void fn_801BE098(nw4r::math::MTX34* pDst, f32* pPos, f32* pRot);
extern "C" void fn_801BDF7C(nw4r::math::MTX34* pDst,
                            const nw4r::math::MTX34* pSrc);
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
    nw4r::math::VEC3 mPos; // at 0x8
    u8 pad_14[0x1B4 - 0x14];
    TRPSndObject<4>* mpSound; // at 0x1B4
    u8 pad_1B8[0x1DC - 0x1B8];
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

// TODO(fork): 92.89% registers: delta and the reference vector sit in each
// other's stack slots, the vec copy swaps two float registers, and retail's
// unreachable branch pair before the call is left
extern "C" void fn_8023DE04(Unk8023DE04View* pView, Unk8023DE04Arg* pArg,
                            int flag) {
    if (!((pView->field_0x8 == 0) | (pView->field_0x8 == 1))) {
        return;
    }

    f32 f30 = *(f32*)(*(u8**)(lbl_804BF768 + 0x1C) + 0xC);
    f32 f29 = 1.0f + pView->field_0x14;

    if (pArg->mPos.z >= f29 + f30) {
        return;
    }

    nw4r::math::VEC3 vec;

    UnkVec2 delta(pArg->mPos.y - pView->field_0x10,
                 pArg->mPos.x - pView->field_0xC);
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
    f32 f0 = pArg->mPos.z - f29;

    if (!(f1 <= 0.0f)) {
        return;
    }

    if (!(f0 >= f1)) {
        return;
    }

    vec.x = lbl_804A4794[0];
    vec.y = lbl_804A4794[1];
    vec.z = lbl_804A4794[2];

    if (fn_80223F7C(pArg, &vec, f30 - f0, 0.0f, 0.8f) == 0) {
        return;
    }

    pArg->field_0x1DC = 0;
    pArg->field_0x1E4 |= 0x10;
    pArg->field_0x1E8 |= 0x10;

    if (flag == 0) {
        return;
    }

    fn_8023D998((Unk8023D650Item*)pView, pArg);
    fn_80216C9C(*(u8**)(*(u8**)(lbl_804BF768 + 0x24) + 0x188), pArg, 0xB);
}

/**
 * @brief Places the selected animation of the item and spawns its hit effects
 *
 * @param pItem Item
 * @param pArg Target object
 */
// TODO(fork): 99.70% registers: pLoopAnim lands in r27 where retail keeps it
// in r31, and pMat/pEffectMtx swap r27/r28.
extern "C" void fn_8023D998(Unk8023D650Item* pItem, Unk8023DE04Arg* pArg) {
    pArg->mpSound->startSound((u32)0, (u32)0);

    RPSndAudioMgr::instance()->startSystemSe((unsigned int)0x3B);

    pItem->mState = 2;
    pItem->mPos.z -= 0.01f;
    pItem->mUnk18 = 0x14;

    nw4r::math::VEC3 delta;
    delta.x = pArg->mPos.x - pItem->mPos.x;
    delta.y = pArg->mPos.y - pItem->mPos.y;
    delta.z = 0.0f;

    f32 lenSq = delta.x * delta.x + delta.y * delta.y;
    f32 len = 0.0f;
    if (!(lenSq <= 0.0f)) {
        len = lenSq * FrSqrt__Q24nw4r4mathFf(lenSq);
    } else {
        len = 0.0f;
    }

    nw4r::math::MTX33 rot;
    if (len == 0.0f) {
        rot._00 = lbl_804A477C[0];
        rot._01 = lbl_804A477C[1];
        rot._02 = lbl_804A477C[2];
    } else {
        f32 inv = 1.0f / len;
        rot._00 = delta.x * inv;
        rot._01 = delta.y * inv;
        rot._02 = 0.0f;
    }

    rot._20 = lbl_804A4794[0];
    rot._21 = lbl_804A4794[1];
    rot._22 = lbl_804A4794[2];
    PSVECCrossProduct((const Vec*)&rot._20, (const Vec*)&rot._00,
                      (Vec*)&rot._10);

    if (len <= 4.25f) {
        pItem->mpAnim = &pItem->mpAnimArray[1];
    } else {
        pItem->mpAnim = &pItem->mpAnimArray[2];
    }

    pItem->mpAnim->mpModel->GetModelAnm()->SetFrame(
        RPGrpModelAnm::Anm_Clr, 0, 0.0f);

    Unk803C4A90* pAnim = pItem->mpAnim;
    pAnim->mPos.x = pItem->mPos.x;
    pAnim->mPos.y = pItem->mPos.y;
    pAnim->mPos.z = pItem->mPos.z;
    *(Unk8023E50CMtx*)&pAnim->mRot = *(Unk8023E50CMtx*)&rot;
    pAnim->mUnk50 = 0;

    nw4r::math::MTX34 mtx;
    nw4r::math::MTX34 mtx3;
    nw4r::math::MTX34 mtx2;
    nw4r::math::MTX34 lightMtx;

    fn_801BE098(&mtx, &pAnim->mPos.x, pAnim->mRot.a);
    if (pAnim->mpModel->GetScnObj() != NULL) {
        pAnim->mpModel->GetScnObj()->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL,
                                           &mtx);
    }

    pAnim->mpModel->Calc();
    pAnim->mUnk50 = 1;

    RPGrpModelMaterial* pMat =
        pAnim->mpModel->GetMaterial((const char*)lbl_8038BA80);
    nw4r::math::MTX34* pEffectMtx = pMat->mpEffectMtx[1];

    C_MTXLightOrtho((f32(*)[4])&lightMtx, 0.9f, -0.9f, -0.9f, 0.9f, 1.0f, 1.0f,
                    0.5f, 0.5f);
    fn_801BE098(&mtx2, lbl_804A610C, pAnim->mRot.a);
    fn_801BDF7C(&mtx3, &mtx2);
    PSMTXConcat((const f32(*)[4])&lightMtx, (const f32(*)[4])&mtx3,
                (f32(*)[4])pEffectMtx);
    pMat->mSyncFlags |= RPGrpModelMaterial::ESyncFlag_EffectMtx;

    if (pAnim->mCount == 1) {
        pAnim->mpModel->GetModelAnm()->Start(RPGrpModelAnm::Anm_Clr, 0, 0.0f);
    }

    pAnim->mpModel->unk4 = 8;

    {
        Unk803C4A90* pLoopAnim = pItem->mpAnim;
        Unk8023D998Entry* pEntry =
            &pLoopAnim->mpEntries[pLoopAnim->mCount - 1];
        do {
            fn_8023E50C(pEntry, (RPTnsSndEntry*)pArg);
            pEntry--;
        } while (pEntry >= pLoopAnim->mpEntries);

        pLoopAnim->mpModel->unk4 = 9;
    }

    nw4r::math::VEC3 pos = pArg->mPos;
    pos.z = 2.0f;

    RPSysEffect effect1((const char*)(lbl_8038BA80 + 5), 0, 0);
    effect1.create();
    effect1.setPos(pos);
    effect1.update();

    RPSysEffect effect2((const char*)(lbl_8038BA80 + 0x12), 0, 0);
    effect2.create();
    effect2.setPos(*(const nw4r::math::VEC3*)&pItem->mPos);
    effect2.update();
}
