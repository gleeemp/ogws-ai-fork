#include <Pack/RPSports/RPGolScene/RPGolMapObjBase.h>
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPSports/RPGolScene/RPGolCamera.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayerModel.h>
#include <Pack/RPSports/RPGolScene/RPGolResourceManager.h>

#include <egg/math/eggMatrix.h>
#include <revolution/MTX.h>

// Extern Functions
// TODO(fork): mangled base-ctor kept: the derived class this constructor belongs to is not
// declared, so only its own constructor gives the base call plus retail's vtable store.
extern "C" void __ct__15RP_DEBUG_STUB_1Fv(void* pObj);
// TODO(fork): mangled ctor kept: retail also sets a third argument here
// (r5 = lbl_803C77B4), which the class's declared constructor does not take.
extern "C" void __ct__12RPSysKokeshiFPC19RPSysKokeshiGenInfo(
    void* pObj, void* pGenInfo, void* pVtable);
extern "C" void* fn_801FFE98();
extern "C" void fn_8029064C(void* pModel, void* pAnm, const char* pName);
extern "C" void fn_80295CB0(void* pRemote, s32 id);
extern "C" void setRemote__13RPSndAudioMgrFUl(void* pMgr, u32 remoteBit);

extern "C" void fn_801FFD00(void* pObj);
extern "C" s32 fn_8028EAFC();
extern "C" s32 fn_8028ED9C();
extern "C" void fn_802902CC(void* pObj);
extern "C" void fn_802904BC(void* pObj);
extern "C" void fn_80290580(void* pObj);
extern "C" void fn_80291720(s32 arg0, void* pObj, s32 arg2);
extern "C" f32 fn_8029683C(f32 value, f32 min, f32 max);
extern "C" f32 fn_8029BE40(void* pThis, void* pVec);
extern "C" void fn_802A9840(void* pObj, Vec vec);
extern "C" void fn_802A9854(void* pObj, u8 value);
extern "C" void fn_801FFE90(void* pObj, void* pArg);

// Extern Data
extern void* lbl_804BF860;
extern void* lbl_804BF900;
extern f32 lbl_804C461C;
extern f32 lbl_804C4620;
extern f32 lbl_804C4624;
extern f32 lbl_804C4628;
extern f32 lbl_804C462C;
extern f32 lbl_804C4630;
extern f32 lbl_804C4634;
extern f32 lbl_804C4638;
u16 lbl_804BF928;
u16 lbl_804BF92A;
u16 lbl_804BF92C;
extern char lbl_8038ECF8[];
extern const char* lbl_803C8098[];
extern void* lbl_803C77B4;
extern char lbl_803C80C8[];
extern Unk8029C180Root* lbl_804BF8D0;

/**
 * @brief Object that dispatches an id lookup through the table at 0x44
 */
struct Unk802B0E94 {
    u8 pad_00[0x44]; // at 0x0  // fabricated: contents unknown

    virtual void unk08();       // at 0x8
    virtual void unk0C();       // at 0xC
    virtual void unk10();       // at 0x10
    virtual void unk14();       // at 0x14
    virtual void unk18();       // at 0x18
    virtual void unk1C();       // at 0x1C
    virtual void unk20();       // at 0x20
    virtual void unk24();       // at 0x24
    virtual void unk28();       // at 0x28
    virtual void unk2C();       // at 0x2C
    virtual void unk30();       // at 0x30
    virtual void unk34();       // at 0x34
    virtual void unk38();       // at 0x38
    virtual void unk3C();       // at 0x3C
    virtual void unk40();       // at 0x40
    virtual s32 unk44(u16 id);  // at 0x44
};

/**
 * @brief Camera root, as seen by this unit
 */
struct Unk804BF870T2313 {
    u8 pad_00[0x1C]; // at 0x0
    s32 unk1C;       // at 0x1C
};

extern Unk804BF870T2313* lbl_804BF870;

/**
 * @brief Model transform object, as seen by this unit
 */
struct Unk802B0F94Model {
    void* pVtbl;   // at 0x0
    void* pModel;  // at 0x4
    u8 pad_08[4];  // at 0x8
    f32 mtx[4][3]; // at 0xC
    f32 unk3C;     // at 0x3C
    f32 unk40;     // at 0x40
    f32 unk44;     // at 0x44
    u8 pad_48[8];  // at 0x48
};

/**
 * @brief Drawing state of a model, as seen by this unit
 */
struct Unk802B1408State {
    u8 pad_00[2]; // at 0x0
    u8 unk2;      // at 0x2
};

/**
 * @brief Avatar object, as seen by this unit
 */
struct Unk802B1408Avatar {
    u8 pad_00[4];                 // at 0x0
    u8 mKokeshi[0xBC - 4];        // at 0x4 (RPSysKokeshi)
    Unk802B0F94Model* mpModel[3]; // at 0xBC
    void* unkC8;                  // at 0xC8
};

/**
 * @brief Object behind lbl_804BF860, as seen by this unit
 */
struct Unk804BF860 {
    u8 pad_00[0xC]; // at 0x0
    void* unkC;     // at 0xC
};

/**
 * @brief Sets the remote of two sounds from the ids stored in this unit
 *
 * @param pObj Object to update
 * @param pSound Sound object
 */
extern "C" void fn_802B0E94(RPGolPlayerModel* pObj, Unk802B0E94* pSound) {
    fn_80295CB0(pObj->mUnkD0.mtx, pSound->unk44(lbl_804BF92A));
    fn_80295CB0(pObj->mUnkD0.mtx, pSound->unk44(lbl_804BF92C));
}

/**
 * @brief Copies a 48-byte value into the object
 *
 * @param pObj Object to update
 * @param pSrc Source value
 */
extern "C" void fn_802B0F10(RPGolPlayerModel* pObj,
                            const nw4r::math::_MTX34* pSrc) {
    pObj->mUnkD0 = *pSrc;
}

/**
 * @brief Enables or disables two sound remotes
 *
 * @param id Sound id
 */
static void EnableRemote(unsigned int id) {
    RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
    u32 remoteBit = 1 << lbl_804BF8D0->pContext->field_0x84;

    if (pMgr->startSound(pMgr->getSystemSeHandle(), id)) {
        pMgr->setRemote(remoteBit);
    }
}

/**
 * @brief Enables the two sound remotes of this unit
 */
extern "C" void fn_802B1290() {
    EnableRemote(0x1D);
    EnableRemote(0x1E);
}

/**
 * @brief Enables the two sound remotes of this unit
 */
extern "C" void fn_802B134C() {
    EnableRemote(0x1B);
    EnableRemote(0x1C);
}

/**
 * @brief Constructs the object
 *
 * @param pThis Object to construct
 */
// TODO(fork): 99.71% registers: pModel at the end lands in r28 where retail
// reuses r30; every instruction is otherwise the same.
extern "C" void fn_802B1648(RPGolPlayerModel* pThis) {
    RPSysKokeshiOverloadInfo info;
    info.SetClothesType(5);

    pThis->LoadResource(&info);
    pThis->ApplyLightTexture(0);

    fn_8029064C(pThis->mpUnkBC, pThis->GetBodyModel(), lbl_8038ECF8 + 0xB4);
    fn_8029064C(pThis->mpUnkC0, pThis->GetNigaoeModel(), lbl_8038ECF8 + 0xC0);
    fn_8029064C(pThis->mpUnkC4, pThis->GetLeftHandModel(),
                lbl_8038ECF8 + 0xCC);

    pThis->mpUnkBC->mpModel->CreateBoundingInfo(1);
    pThis->mpUnkC0->mpModel->CreateBoundingInfo(1);
    pThis->mpUnkC4->mpModel->CreateBoundingInfo(1);

    fn_801FFE90(pThis->mpUnkC8, pThis->mpUnkC0->mpModel);

    RPGrpHandle modelIdx = RPGolResourceManager::createModel(
        lbl_8038ECF8 + 0xD8, RPGolResourceManager::EArchive_GameCommon);

    RPGrpModelAnm* pAnm = pThis->mpUnkBC->mpModel->GetModelAnm();
    pAnm->CreateBuffer(RPGrpModelAnm::Anm_Chr, 0xC);

    for (RPGrpModelAnm::AnmIdx i = 0; i < 0xC; i++) {
        pAnm->RegistFromResFile(RPGrpModelAnm::Anm_Chr, i, modelIdx,
                                lbl_803C8098[i], 0);
        pAnm->Start(RPGrpModelAnm::Anm_Chr, i, 1.0f);

        if (i <= 2 || (i >= 6 && i <= 8)) {
            pAnm->SetUpdateRate(RPGrpModelAnm::Anm_Chr, i, 1.0f);
        } else {
            pAnm->SetUpdateRate(RPGrpModelAnm::Anm_Chr, i, 0.0f);
        }
    }

    RPGrpModel* pModel = pThis->mpUnkBC->mpModel;
    pModel->SetCallback(pThis);

    lbl_804BF928 = pModel->GetJointIndex(lbl_8038ECF8 + 0xED);
    lbl_804BF92A = pModel->GetJointIndex(lbl_8038ECF8 + 0xF5);
    lbl_804BF92C = pModel->GetJointIndex(lbl_8038ECF8 + 0xFD);
}

/**
 * @brief Constructs the object
 *
 * @param pObj Object to construct
 * @param pGenInfo Generation info
 * @return Constructed object
 */
extern "C" void* fn_802B18B4(void* pObj, void* pGenInfo) {
    __ct__15RP_DEBUG_STUB_1Fv(pObj);
    *(void**)pObj = &lbl_803C77B4;
    __ct__12RPSysKokeshiFPC19RPSysKokeshiGenInfo((u8*)pObj + 4, pGenInfo,
                                                 &lbl_803C77B4);

    *(void**)pObj = lbl_803C80C8;
    *(void**)((u8*)pObj + 4) = lbl_803C80C8 + 0xC;
    *(void**)((u8*)pObj + 0xB8) = lbl_803C80C8 + 0x20;

    *(RPGolMapObjBase**)((u8*)pObj + 0xBC) = new RPGolMapObjBase();

    *(RPGolMapObjBase**)((u8*)pObj + 0xC0) = new RPGolMapObjBase();

    *(RPGolMapObjBase**)((u8*)pObj + 0xC4) = new RPGolMapObjBase();

    void* pModel = ::operator new(0x14);
    if (pModel != NULL) {
        pModel = fn_801FFE98();
    }
    *(void**)((u8*)pObj + 0xC8) = pModel;

    return pObj;
}

/**
 * @brief Destructor
 */
RPGolPlayerModel::~RPGolPlayerModel() {}

/**
 * @brief Sets the sound remotes
 *
 * @param pObj Object to update
 * @param pSound Sound object
 */
extern "C" void fn_802B19FC(IRPGrpModelCallback* pObj, Unk802B0E94* pSound) {
    void (*pFn)(RPGolPlayerModel*, Unk802B0E94*) = fn_802B0E94;
    pFn((RPGolPlayerModel*)((u8*)pObj - 0xB8), pSound);
}

//! Stores three values as one row of a model matrix
static inline void SetRow(f32* pOut, f32 x, f32 y, f32 z) {
    pOut[0] = x;
    pOut[1] = y;
    pOut[2] = z;
}

//! Copies the columns of a matrix to the rows of a model matrix
static inline void SetRows(Unk802B0F94Model* pOut,
                           const EGG::Matrix34f& rMtx) {
    SetRow(pOut->mtx[0], rMtx.m[0][0], rMtx.m[1][0], rMtx.m[2][0]);
    SetRow(pOut->mtx[1], rMtx.m[0][1], rMtx.m[1][1], rMtx.m[2][1]);
    SetRow(pOut->mtx[2], rMtx.m[0][2], rMtx.m[1][2], rMtx.m[2][2]);
    SetRow(pOut->mtx[3], rMtx.m[0][3], rMtx.m[1][3], rMtx.m[2][3]);
}

/**
 * @brief Copies the joint matrices into the avatar models
 *
 * @param pThis Object to update
 * @param pDst Destination model
 * @param flag Whether to mirror the matrices
 */
extern "C" void fn_802B0F94(Unk802B1408Avatar* pThis, Unk802B0F94Model* pDst, u8 flag) {
    fn_802904BC(pThis->mpModel[0]);
    fn_80291720(0, pThis->mpModel[0]->pModel, 0);
    fn_802902CC(pThis->mpModel[0]);

    EGG::Matrix34f mtx;
    ((RPSysKokeshi*)pThis->mKokeshi)->GetHeadJointMtx(&mtx);

    if (flag != 0) {
        mtx.m[0][2] = -mtx.m[0][2];
        mtx.m[1][2] = -mtx.m[1][2];
        mtx.m[2][2] = -mtx.m[2][2];
    }

    Unk802B0F94Model* pModel = pThis->mpModel[1];

    SetRows(pModel, mtx);

    fn_802904BC(pModel);
    fn_80291720(0, pModel->pModel, 0);
    fn_802902CC(pModel);

    ((RPSysKokeshi*)pThis->mKokeshi)->GetLeftHandJointMtx(&mtx);

    if (flag != 0) {
        mtx.m[0][0] = -mtx.m[0][0];
        mtx.m[1][0] = -mtx.m[1][0];
        mtx.m[2][0] = -mtx.m[2][0];
    }

    pModel = pThis->mpModel[2];

    SetRows(pModel, mtx);

    fn_802904BC(pModel);
    fn_80291720(0, pModel->pModel, 0);
    fn_802902CC(pModel);

    if (flag != 0) {
        mtx.m[0][0] = -mtx.m[0][0];
        mtx.m[1][0] = -mtx.m[1][0];
        mtx.m[2][0] = -mtx.m[2][0];
        mtx.m[0][2] = -mtx.m[0][2];
        mtx.m[1][2] = -mtx.m[1][2];
        mtx.m[2][2] = -mtx.m[2][2];
    }


    SetRows(pDst, mtx);

    fn_802904BC(pDst);
    fn_80291720(0, pDst->pModel, 0);
    fn_802902CC(pDst);

    Vec vec;
    vec.x = lbl_804C461C;
    vec.y = lbl_804C4620;
    vec.z = lbl_804C461C;
    PSMTXMultVec((const f32(*)[4])&mtx, &vec, &vec);

    fn_802A9840(lbl_804BF900, vec);
}

//! Moves a value from one range to another
static inline f32 RemapTilt(f32 outLow, f32 outHigh, f32 inLow, f32 inHigh,
                            f32 value) {
    f32 zero = 0.0f;
    inHigh -= inLow;
    if (zero == inHigh) {
        return outLow;
    }
    return outLow + (outHigh - outLow) * (value - inLow) / inHigh;
}

//! Sets the drawing state of the three avatar models
static inline void SetModelState(Unk802B1408Avatar* pThis, u8 state) {
    ((Unk802B1408State*)pThis->mpModel[0]->pModel)->unk2 = state;
    ((Unk802B1408State*)pThis->mpModel[1]->pModel)->unk2 = state;
    ((Unk802B1408State*)pThis->mpModel[2]->pModel)->unk2 = state;
}

/**
 * @brief Copies a camera matrix into the avatar models and updates the tilt
 *
 * @param pThis Object to update
 * @param pMtx Source matrix
 * @param flag Whether to update the camera limit
 */
extern "C" void fn_802B1408(Unk802B1408Avatar* pThis, const f32 (*pMtx)[3],
                            u8 flag) {
    fn_801FFD00(pThis->unkC8);

    f32(*pDst)[3] = pThis->mpModel[0]->mtx;

    pDst[0][0] = pMtx[0][0];
    pDst[0][1] = pMtx[0][1];
    pDst[0][2] = pMtx[0][2];
    pDst[1][0] = pMtx[1][0];
    pDst[1][1] = pMtx[1][1];
    pDst[1][2] = pMtx[1][2];
    pDst[2][0] = pMtx[2][0];
    pDst[2][1] = pMtx[2][1];
    pDst[2][2] = pMtx[2][2];
    pDst[3][0] = pMtx[3][0];
    pDst[3][1] = pMtx[3][1];
    pDst[3][2] = pMtx[3][2];

    fn_80290580(pThis->mpModel[0]);

    SetModelState(pThis, 2);
    fn_802A9854(lbl_804BF900, 2);

    if (fn_8028ED9C() == 0) {
        return;
    }
    if (fn_8028EAFC() != 0) {
        return;
    }

    if (flag != 0) {
        if (lbl_804BF870->unk1C > 0x80) {
            lbl_804BF870->unk1C = 0x80;
        }

        SetModelState(pThis, 1);
        fn_802A9854(lbl_804BF900, 1);
    }

    f32 dist = fn_8029BE40(((Unk804BF860*)lbl_804BF860)->unkC, (u8*)pMtx[3]);
    if (dist < lbl_804C4624) {
        f32 tilt = fn_8029683C(
            RemapTilt(8.0f, 255.0f, 15.0f, 30.0f, nw4r::math::FSqrt(dist)),
            8.0f, 255.0f);
        if ((s32)tilt < lbl_804BF870->unk1C) {
            lbl_804BF870->unk1C = (s32)tilt;
        }

        SetModelState(pThis, 1);
        fn_802A9854(lbl_804BF900, 1);
    }
}
