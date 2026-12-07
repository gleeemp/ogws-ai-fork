#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysKokeshi.h>

#include <egg/math/eggMatrix.h>
#include <revolution/MTX.h>

// Extern Functions
// TODO(fork): mangled base-ctor kept: the derived class this constructor belongs to is not
// declared, so only its own constructor gives the base call plus retail's vtable store.
extern "C" void __ct__15RP_DEBUG_STUB_1Fv(void* pObj);
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, s32 freeFlag);
// TODO(fork): mangled ctor kept: retail also sets a third argument here
// (r5 = lbl_803C77B4), which the class's declared constructor does not take.
extern "C" void __ct__12RPSysKokeshiFPC19RPSysKokeshiGenInfo(
    void* pObj, void* pGenInfo, void* pVtable);
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void __dt__12RPSysKokeshiFv(void* pObj, s32 freeFlag);
extern "C" void* fn_801FFE98();
extern "C" void fn_8029064C(void* pModel, void* pAnm, const char* pName);
extern "C" void* fn_80290A48();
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
extern u16 lbl_804BF92A;
extern u16 lbl_804BF92C;
extern void* lbl_803C77B4;
extern char lbl_803C80C8[];
extern void* lbl_804BF8D0;
extern void* spInstance__13RPSndAudioMgr;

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
 * @brief Sound object, as seen by this unit
 */
struct Unk802B1290Sound {
    void** pVtbl;  // at 0x0
    u8 pad_04[0x80]; // at 0x4
    s32 unk84;     // at 0x84
};

/**
 * @brief Audio manager, as seen by this unit
 */
struct Unk802B1290Mgr {
    void** pVtbl; // at 0x0
};

/**
 * @brief Global sound data, as seen by this unit
 */
struct Unk802B1290Data {
    u8 pad_000[0x334];             // at 0x0
    Unk802B1290Sound* pSound;      // at 0x334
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
 * @brief 48-byte value copied by fn_802B0F10
 */
struct Unk802B0F10 {
    u32 unk0;  // at 0x0
    u32 unk4;  // at 0x4
    u32 unk8;  // at 0x8
    u32 unkC;  // at 0xC
    u32 unk10; // at 0x10
    u32 unk14; // at 0x14
    u32 unk18; // at 0x18
    u32 unk1C; // at 0x1C
    u32 unk20; // at 0x20
    u32 unk24; // at 0x24
    u32 unk28; // at 0x28
    u32 unk2C; // at 0x2C
};

/**
 * @brief Sets the remote of two sounds from the ids stored in this unit
 *
 * @param pObj Object to update
 * @param pSound Sound object
 */
// TODO(fork): 93.39% registers: retail recomputes pObj + 0xD0 for each
// call, ours hoists the address into a callee-saved register.
extern "C" void fn_802B0E94(void* pObj, Unk802B0E94* pSound) {
    fn_80295CB0((u8*)pObj + 0xD0, pSound->unk44(lbl_804BF92A));
    fn_80295CB0((u8*)pObj + 0xD0, pSound->unk44(lbl_804BF92C));
}

/**
 * @brief Stores a 48-byte value at an offset of the object
 *
 * @param pObj Object to update
 * @param value Value to copy
 */
static void SetValue802B0F10(void* pObj, Unk802B0F10 value) {
    *(Unk802B0F10*)((u8*)pObj + 0xD0) = value;
}

/**
 * @brief Copies a 48-byte value into the object
 *
 * @param pObj Object to update
 * @param pSrc Source value
 */
extern "C" void fn_802B0F10(void* pObj, Unk802B0F10* pSrc) {
    SetValue802B0F10(pObj, *pSrc);
}

/**
 * @brief Enables or disables two sound remotes
 *
 * @param id Sound id
 */
static void EnableRemote(s32 id) {
    Unk802B1290Mgr* pMgr = (Unk802B1290Mgr*)spInstance__13RPSndAudioMgr;
    Unk802B1290Sound* pSound = ((Unk802B1290Data*)lbl_804BF8D0)->pSound;

    if (((s32(*)(Unk802B1290Mgr*, void*, s32, Unk802B1290Sound*, s32))
             pMgr->pVtbl[0xB8 / 4])(pMgr, (u8*)pMgr + 0x928, id, pSound, 1) != 0) {
        setRemote__13RPSndAudioMgrFUl(pMgr, 1 << pSound->unk84);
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
 * @param pObj Object to construct
 * @param pGenInfo Generation info
 * @return Constructed object
 */
extern "C" void* fn_802B18B4(void* pObj, void* pGenInfo) {
    void* pModel;

    __ct__15RP_DEBUG_STUB_1Fv(pObj);
    *(void**)pObj = &lbl_803C77B4;
    __ct__12RPSysKokeshiFPC19RPSysKokeshiGenInfo((u8*)pObj + 4, pGenInfo,
                                                 &lbl_803C77B4);

    *(void**)pObj = lbl_803C80C8;
    *(void**)((u8*)pObj + 4) = lbl_803C80C8 + 0xC;
    *(void**)((u8*)pObj + 0xB8) = lbl_803C80C8 + 0x20;

    pModel = ::operator new(0x50);
    if (pModel != NULL) {
        pModel = fn_80290A48();
    }
    *(void**)((u8*)pObj + 0xBC) = pModel;

    pModel = ::operator new(0x50);
    if (pModel != NULL) {
        pModel = fn_80290A48();
    }
    *(void**)((u8*)pObj + 0xC0) = pModel;

    pModel = ::operator new(0x50);
    if (pModel != NULL) {
        pModel = fn_80290A48();
    }
    *(void**)((u8*)pObj + 0xC4) = pModel;

    pModel = ::operator new(0x14);
    if (pModel != NULL) {
        pModel = fn_801FFE98();
    }
    *(void**)((u8*)pObj + 0xC8) = pModel;

    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_802B1984(void* pObj, s32 freeFlag) {
    if (pObj != NULL) {
        __dt__12RPSysKokeshiFv((u8*)pObj + 4, 0);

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
 * @brief Destroys the object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 */
extern "C" void fn_802B19F4(void* pObj, s32 freeFlag) {
    void* (*pDtor)(void*, s32) = fn_802B1984;
    pDtor((u8*)pObj - 4, freeFlag);
}

/**
 * @brief Sets the sound remotes
 *
 * @param pObj Object to update
 * @param pSound Sound object
 */
extern "C" void fn_802B19FC(void* pObj, Unk802B0E94* pSound) {
    void (*pFn)(void*, Unk802B0E94*) = fn_802B0E94;
    pFn((u8*)pObj - 0xB8, pSound);
}

/**
 * @brief Destroys the object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 */
extern "C" void fn_802B1A04(void* pObj, s32 freeFlag) {
    void* (*pDtor)(void*, s32) = fn_802B1984;
    pDtor((u8*)pObj - 0xB8, freeFlag);
}

/**
 * @brief Copies the joint matrices into the avatar models
 *
 * @param pThis Object to update
 * @param pDst Destination model
 * @param flag Whether to mirror the matrices
 */
extern "C" void fn_802B0F94(u8* pThis, Unk802B0F94Model* pDst, u8 flag) {
    fn_802904BC(*(Unk802B0F94Model**)(pThis + 0xBC));
    fn_80291720(0, (*(Unk802B0F94Model**)(pThis + 0xBC))->pModel, 0);
    fn_802902CC(*(Unk802B0F94Model**)(pThis + 0xBC));

    EGG::Matrix34f mtx;
    ((RPSysKokeshi*)(pThis + 4))->GetHeadJointMtx(&mtx);

    if (flag != 0) {
        mtx.m[0][2] = -mtx.m[0][2];
        mtx.m[1][2] = -mtx.m[1][2];
        mtx.m[2][2] = -mtx.m[2][2];
    }

    Unk802B0F94Model* pModel = *(Unk802B0F94Model**)(pThis + 0xC0);
    f32 a, b, c;

    c = mtx.m[2][0];
    b = mtx.m[1][0];
    a = mtx.m[0][0];
    pModel->mtx[0][2] = c;
    pModel->mtx[0][1] = b;
    pModel->mtx[0][0] = a;
    c = mtx.m[2][1];
    b = mtx.m[1][1];
    a = mtx.m[0][1];
    pModel->mtx[1][2] = c;
    pModel->mtx[1][1] = b;
    pModel->mtx[1][0] = a;
    c = mtx.m[2][2];
    b = mtx.m[1][2];
    a = mtx.m[0][2];
    pModel->mtx[2][2] = c;
    pModel->mtx[2][1] = b;
    pModel->mtx[2][0] = a;
    c = mtx.m[2][3];
    b = mtx.m[1][3];
    a = mtx.m[0][3];
    pModel->mtx[3][2] = c;
    pModel->mtx[3][1] = b;
    pModel->mtx[3][0] = a;

    fn_802904BC(pModel);
    fn_80291720(0, pModel->pModel, 0);
    fn_802902CC(pModel);

    ((RPSysKokeshi*)(pThis + 4))->GetLeftHandJointMtx(&mtx);

    if (flag != 0) {
        mtx.m[0][0] = -mtx.m[0][0];
        mtx.m[1][0] = -mtx.m[1][0];
        mtx.m[2][0] = -mtx.m[2][0];
    }

    pModel = *(Unk802B0F94Model**)(pThis + 0xC4);

    c = mtx.m[2][0];
    b = mtx.m[1][0];
    a = mtx.m[0][0];
    pModel->mtx[0][2] = c;
    pModel->mtx[0][1] = b;
    pModel->mtx[0][0] = a;
    c = mtx.m[2][1];
    b = mtx.m[1][1];
    a = mtx.m[0][1];
    pModel->mtx[1][2] = c;
    pModel->mtx[1][1] = b;
    pModel->mtx[1][0] = a;
    c = mtx.m[2][2];
    b = mtx.m[1][2];
    a = mtx.m[0][2];
    pModel->mtx[2][2] = c;
    pModel->mtx[2][1] = b;
    pModel->mtx[2][0] = a;
    c = mtx.m[2][3];
    b = mtx.m[1][3];
    a = mtx.m[0][3];
    pModel->mtx[3][2] = c;
    pModel->mtx[3][1] = b;
    pModel->mtx[3][0] = a;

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


    c = mtx.m[2][0];
    b = mtx.m[1][0];
    a = mtx.m[0][0];
    pDst->mtx[0][2] = c;
    pDst->mtx[0][1] = b;
    pDst->mtx[0][0] = a;
    c = mtx.m[2][1];
    b = mtx.m[1][1];
    a = mtx.m[0][1];
    pDst->mtx[1][2] = c;
    pDst->mtx[1][1] = b;
    pDst->mtx[1][0] = a;
    c = mtx.m[2][2];
    b = mtx.m[1][2];
    a = mtx.m[0][2];
    pDst->mtx[2][2] = c;
    pDst->mtx[2][1] = b;
    pDst->mtx[2][0] = a;
    c = mtx.m[2][3];
    b = mtx.m[1][3];
    a = mtx.m[0][3];
    pDst->mtx[3][2] = c;
    pDst->mtx[3][1] = b;
    pDst->mtx[3][0] = a;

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


/**
 * @brief Copies a camera matrix into the avatar models and updates the tilt
 *
 * @param pThis Object to update
 * @param pMtx Source matrix
 * @param flag Whether to update the camera limit
 */
// TODO(fork): 99.72% registers: the tilt block keeps root in f4 where retail
// uses f2; every instruction matches otherwise.
extern "C" void fn_802B1408(Unk802B0F94Model* pThis, const f32 (*pMtx)[3],
                            u8 flag) {
    fn_801FFD00(*(void**)((u8*)pThis + 0xC8));

    f32 (*pDst)[3] = (*(Unk802B0F94Model**)((u8*)pThis + 0xBC))->mtx;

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

    fn_80290580(*(Unk802B0F94Model**)((u8*)pThis + 0xBC));

    *(u8*)((u8*)(*(Unk802B0F94Model**)((u8*)pThis + 0xBC))->pModel + 2) = 2;
    *(u8*)((u8*)(*(Unk802B0F94Model**)((u8*)pThis + 0xC0))->pModel + 2) = 2;
    *(u8*)((u8*)(*(Unk802B0F94Model**)((u8*)pThis + 0xC4))->pModel + 2) = 2;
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

        *(u8*)((u8*)(*(Unk802B0F94Model**)((u8*)pThis + 0xBC))->pModel + 2) =
            1;
        *(u8*)((u8*)(*(Unk802B0F94Model**)((u8*)pThis + 0xC0))->pModel + 2) =
            1;
        *(u8*)((u8*)(*(Unk802B0F94Model**)((u8*)pThis + 0xC4))->pModel + 2) =
            1;
        fn_802A9854(lbl_804BF900, 1);
    }

    f32 dist = fn_8029BE40(*(void**)((u8*)lbl_804BF860 + 0xC),
                           (u8*)(const void*)pMtx + 0x24);
    if (dist < lbl_804C4624) {
        f32 root;
        f32 tilt;

        if (dist <= 0.0f) {
            root = 0.0f;
        } else {
            root = dist * nw4r::math::FrSqrt(dist);
        }
        if (lbl_804C461C == lbl_804C4628 - lbl_804C4634) {
            tilt = lbl_804C462C;
        } else {
            tilt = lbl_804C4630 * (root - lbl_804C4634) /
                       (lbl_804C4628 - lbl_804C4634) +
                   lbl_804C462C;
        }

        tilt = fn_8029683C(tilt, lbl_804C462C, lbl_804C4638);
        if ((s32)tilt < lbl_804BF870->unk1C) {
            lbl_804BF870->unk1C = (s32)tilt;
        }

        *(u8*)((u8*)(*(Unk802B0F94Model**)((u8*)pThis + 0xBC))->pModel + 2) =
            1;
        *(u8*)((u8*)(*(Unk802B0F94Model**)((u8*)pThis + 0xC0))->pModel + 2) =
            1;
        *(u8*)((u8*)(*(Unk802B0F94Model**)((u8*)pThis + 0xC4))->pModel + 2) =
            1;
        fn_802A9854(lbl_804BF900, 1);
    }
}
