#include <Pack/types_pack.h>

// Extern Functions
extern "C" void __dl__FPv(void* pBlock);
extern "C" void* __nw__FUl(u32 size);
extern "C" void __ct__15RP_DEBUG_STUB_1Fv(void* pObj);
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, s32 freeFlag);
extern "C" void __ct__12RPSysKokeshiFPC19RPSysKokeshiGenInfo(
    void* pObj, void* pGenInfo, void* pVtable);
extern "C" void __dt__12RPSysKokeshiFv(void* pObj, s32 freeFlag);
extern "C" void* fn_801FFE98();
extern "C" void fn_8029064C(void* pModel, void* pAnm, const char* pName);
extern "C" void* fn_80290A48();
extern "C" void fn_80295CB0(void* pRemote, s32 id);
extern "C" void setRemote__13RPSndAudioMgrFUl(void* pMgr, u32 remoteBit);

// Extern Data
extern u16 lbl_804BF92A;
extern u16 lbl_804BF92C;
extern void* lbl_803C77B4;
extern char lbl_803C80C8[];
extern void* lbl_804BF8D0;
extern void* spInstance__13RPSndAudioMgr;

/**
 * @brief Object with a virtual function table, as seen by this unit
 */
struct Unk802B0E94Vtbl {
    void** pVtbl;        // at 0x0
    u8 pad_04[0x40];     // at 0x4
    void* pfn44;         // at 0x44
};

/**
 * @brief Object passed to the functions of this unit
 */
struct Unk802B0E94 {
    u8 pad_00[0x44];          // at 0x0
    Unk802B0E94Vtbl* unk44;   // at 0x44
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
extern "C" void fn_802B0E94(void* pObj, Unk802B0E94* pSound) {
    fn_80295CB0((u8*)pObj + 0xD0,
                ((s32(*)(Unk802B0E94*, u16))pSound->unk44->pfn44)(
                    pSound, lbl_804BF92A));
    fn_80295CB0((u8*)pObj + 0xD0,
                ((s32(*)(Unk802B0E94*, u16))pSound->unk44->pfn44)(
                    pSound, lbl_804BF92C));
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

    pModel = __nw__FUl(0x50);
    if (pModel != NULL) {
        pModel = fn_80290A48();
    }
    *(void**)((u8*)pObj + 0xBC) = pModel;

    pModel = __nw__FUl(0x50);
    if (pModel != NULL) {
        pModel = fn_80290A48();
    }
    *(void**)((u8*)pObj + 0xC0) = pModel;

    pModel = __nw__FUl(0x50);
    if (pModel != NULL) {
        pModel = fn_80290A48();
    }
    *(void**)((u8*)pObj + 0xC4) = pModel;

    pModel = __nw__FUl(0x14);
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
            __dl__FPv(pObj);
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
