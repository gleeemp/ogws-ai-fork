#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_802C441C(void* pObj);
extern "C" void fn_80294A08(void* pMgr, void* pObj);
extern "C" void fn_802949EC(void* pMgr, void* pObj);
extern "C" void fn_802949D0(void* pMgr, void* pObj);
extern "C" void fn_802949B4(void* pMgr, void* pObj);
extern "C" void fn_8029B240(void* pMgr);
extern "C" void fn_8029BCFC();
extern "C" u8 fn_8029C178(void* pObj);
extern "C" void fn_8029C180(void* pObj);
extern "C" void fn_802B6A68(void* pObj);
extern "C" void fn_802B51D0(void* pObj, void* pArg);

/**
 * @brief Object with a virtual function table, as seen by this unit
 */
class UnkObj {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();

    u8 pad_04[0x48]; // at 0x4
    s32 unk4C;      // at 0x4C
    s32 unk50;      // at 0x50
};

/**
 * @brief Object with a deleting destructor in its second virtual slot
 */
class UnkObjDel {
public:
    virtual void v00(int arg);
};

/**
 * @brief Object at 0x18, whose slot at 0x18 takes an argument
 */
class UnkObj18 {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10(void* pArg);
};

/**
 * @brief Camera manager, as seen by this unit
 */
struct Unk804BF860 {
    u8 pad_00[0x8];   // at 0x0
    void* unk08;      // at 0x8
    void* unk0C;      // at 0xC
    u8 pad_10[0x4];   // at 0x10
    u32 unk14;        // at 0x14
    UnkObj* unk18;    // at 0x18
    UnkObj* unk1C;    // at 0x1C
    UnkObj* unk20;    // at 0x20
    UnkObj* unk24;    // at 0x24
    UnkObj* unk28;    // at 0x28
    UnkObj* unk2C;    // at 0x2C
    UnkObj* unk30;    // at 0x30
    UnkObj* unk34;    // at 0x34
    UnkObj* unk38;    // at 0x38
};

// Extern Data
extern Unk804BF860* lbl_804BF860;
extern void* lbl_804BF868;
extern void* lbl_804BF870;
extern void* lbl_804BF890;
extern void* lbl_804BF8D0;
extern f32 lbl_804C3EA8;
extern f32 lbl_804C3EAC;

#define sInstance lbl_804BF860

/**
 * @brief Calls the object's update when the active and stored objects match
 */
extern "C" void fn_8028EAE0(Unk804BF860* pMgr) {
    UnkObj* pObj = pMgr->unk24;

    if (pMgr->unk0C == pObj) {
        fn_802C441C(pObj);
    }
}

/**
 * @brief Tests whether the manager has a pending object
 */
extern "C" u8 fn_8028EAFC() {
    Unk804BF860* pMgr = sInstance;

    if (pMgr->unk0C != pMgr->unk18) {
        return 0;
    }
    return fn_8029C178(pMgr->unk18);
}

/**
 * @brief Updates the current object
 */
extern "C" void fn_8028EB20() {
    Unk804BF860* pMgr = sInstance;
    UnkObj* pObj = pMgr->unk18;

    if (pMgr->unk08 != NULL) {
        pObj->v10();
    } else {
        pObj->v0C();
    }

    if (pMgr->unk0C == pMgr->unk08) {
        pMgr->unk08 = pObj;
        pMgr->unk0C = pObj;
        fn_80294A08(lbl_804BF870, pObj);
    } else {
        pMgr->unk08 = pObj;
    }

    fn_8029B240(lbl_804BF890);
    fn_8029BCFC();
    pMgr->unk14 = 0;
}

/**
 * @brief Updates the current object and marks it active
 */
extern "C" void fn_8028EBCC() {
    Unk804BF860* pMgr = sInstance;
    UnkObj* pObj = pMgr->unk18;

    if (pMgr->unk08 != NULL) {
        pObj->v10();
    } else {
        pObj->v0C();
    }

    if (pMgr->unk0C == pMgr->unk08) {
        pMgr->unk08 = pObj;
        pMgr->unk0C = pObj;
        fn_80294A08(lbl_804BF870, pObj);
    } else {
        pMgr->unk08 = pObj;
    }

    fn_8029B240(lbl_804BF890);
    fn_8029BCFC();
    pMgr->unk14 = 0;
    *((u8*)pMgr->unk18 + 0x55) = 1;
}

/**
 * @brief Updates one of the manager's objects
 */
extern "C" void fn_8028EC84(Unk804BF860* pMgr) {
    UnkObj* pObj = pMgr->unk2C;

    if (pMgr->unk08 != NULL) {
        ((UnkObj18*)pObj)->v10(pMgr->unk08);
    } else {
        pObj->v0C();
    }

    if (pMgr->unk0C == pMgr->unk08) {
        pMgr->unk08 = pObj;
        pMgr->unk0C = pObj;
        fn_80294A08(lbl_804BF870, pObj);
    } else {
        pMgr->unk08 = pObj;
    }

    fn_8029B240(lbl_804BF890);
    fn_8029BCFC();
    pMgr->unk14 = 0;
}

/**
 * @brief Tests whether the object has more entries
 */
extern "C" s32 fn_8028ED30(Unk804BF860* pMgr) {
    UnkObj* pObj = pMgr->unk2C;

    return pMgr->unk0C == pObj && pObj->unk4C < pObj->unk50;
}

/**
 * @brief Returns the current field of view
 */
extern "C" f32 fn_8028ED60() {
    Unk804BF860* pMgr = sInstance;
    UnkObj* pCur = (UnkObj*)pMgr->unk0C;

    if (*(s32*)((u8*)pCur + 4) != 1) {
        return lbl_804C3EA8;
    }
    return lbl_804C3EAC - *(f32*)((u8*)pMgr->unk18 + 0x50);
}

/**
 * @brief Returns one of the manager's objects
 */
extern "C" UnkObj* fn_8028ED90() {
    return sInstance->unk30;
}

/**
 * @brief Tests whether the current object is in a valid state
 */
extern "C" s32 fn_8028ED9C() {
    s32 state = *(s32*)((u8*)sInstance->unk0C + 4);

    if (state == 1 || state == 2 || state == 5) {
        return 1;
    }
    return 0;
}

/**
 * @brief Tests whether the current object is in state 1
 */
extern "C" s32 fn_8028EDDC() {
    return *(s32*)((u8*)sInstance->unk0C + 4) == 1;
}

/**
 * @brief Clears the current object's flag
 */
extern "C" void fn_8028EDF8() {
    *((u8*)sInstance->unk18 + 0x54) = 0;
}

/**
 * @brief Initializes the current object
 */
extern "C" void fn_8028EE0C() {
    fn_8029C180(sInstance->unk18);
}

/**
 * @brief Updates the current object
 */
extern "C" void fn_8028EE18(Unk804BF860* pMgr) {
    UnkObj* pObj = pMgr->unk20;

    if (pMgr->unk08 != NULL) {
        ((UnkObj18*)pObj)->v10(pMgr->unk08);
    } else {
        pObj->v0C();
    }

    if (pMgr->unk0C == pMgr->unk08) {
        pMgr->unk08 = pObj;
        pMgr->unk0C = pObj;
        fn_80294A08(lbl_804BF870, pObj);
    } else {
        pMgr->unk08 = pObj;
    }

    fn_8029B240(lbl_804BF890);
    fn_8029BCFC();
    pMgr->unk14 = 0;
}

/**
 * @brief Forwards the manager's object to a callee
 */
extern "C" void fn_8028EEC4(Unk804BF860* pMgr) {
    fn_802B6A68(pMgr->unk2C);
}

/**
 * @brief Does nothing
 */
extern "C" void fn_8028EECC() {}

/**
 * @brief Updates the current object and forwards an argument
 */
extern "C" void fn_8028EED0(Unk804BF860* pMgr, void* pArg) {
    UnkObj* pObj = pMgr->unk18;

    if (pMgr->unk08 != NULL) {
        ((UnkObj18*)pObj)->v10(pMgr->unk08);
    } else {
        pObj->v0C();
    }

    if (pMgr->unk0C == pMgr->unk08) {
        pMgr->unk08 = pObj;
        pMgr->unk0C = pObj;
        fn_80294A08(lbl_804BF870, pObj);
    } else {
        pMgr->unk08 = pObj;
    }

    fn_8029B240(lbl_804BF890);
    fn_8029BCFC();
    pMgr->unk14 = 0;
    fn_802B51D0(pMgr->unk30, pArg);
}

// Extern Functions (camera manager object)
extern "C" void __ct__15RP_DEBUG_STUB_1Fv(void* pObj);
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int freeFlag);
extern "C" void* fn_8029C998(void* pObj);
extern "C" void* fn_802A7930(void* pObj);
extern "C" void* fn_802C75B4(void* pObj);
extern "C" void* fn_802C5830(void* pObj);
extern "C" void* fn_802C6800(void* pObj);
extern "C" void* fn_802B6B20(void* pObj);
extern "C" void* fn_802B54A0(void* pObj);
extern "C" void* fn_802B8478(void* pObj);
extern "C" void* fn_802B83D0(void* pObj);

// Extern Data (camera manager object)
extern u8 lbl_803C77DC[];
extern u8 lbl_803C77D0[];

/**
 * @brief Destructor that optionally frees the object
 */
extern "C" void* fn_8028F3E0(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_8028F420(void) {}

/**
 * @brief Destructor that optionally frees the object
 */
extern "C" void* fn_8028F77C(void* pObj, int freeFlag) {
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
 * @brief Constructor
 */
extern "C" void* fn_8028F7D8(void* pThis) {
    u8* p = (u8*)pThis;

    __ct__15RP_DEBUG_STUB_1Fv(pThis);
    *(void**)p = lbl_803C77DC;

    void* pStub = ::operator new(4);
    if (pStub != NULL) {
        __ct__15RP_DEBUG_STUB_1Fv(pStub);
        *(void**)pStub = lbl_803C77D0;
    }
    *(void**)(p + 0x4) = pStub;
    *(u32*)(p + 0x8) = 0;
    *(u32*)(p + 0xC) = 0;

    void* pObj;
    pObj = ::operator new(0x58);
    if (pObj != NULL) {
        pObj = fn_8029C998(pObj);
    }
    *(void**)(p + 0x18) = pObj;

    pObj = ::operator new(0x68);
    if (pObj != NULL) {
        pObj = fn_802A7930(pObj);
    }
    *(void**)(p + 0x1C) = pObj;

    pObj = ::operator new(0x48);
    if (pObj != NULL) {
        pObj = fn_802C75B4(pObj);
    }
    *(void**)(p + 0x20) = pObj;

    pObj = ::operator new(0x80);
    if (pObj != NULL) {
        pObj = fn_802C5830(pObj);
    }
    *(void**)(p + 0x24) = pObj;

    pObj = ::operator new(0xB8);
    if (pObj != NULL) {
        pObj = fn_802C6800(pObj);
    }
    *(void**)(p + 0x28) = pObj;

    pObj = ::operator new(0x54);
    if (pObj != NULL) {
        pObj = fn_802B6B20(pObj);
    }
    *(void**)(p + 0x2C) = pObj;

    pObj = ::operator new(0x60);
    if (pObj != NULL) {
        pObj = fn_802B54A0(pObj);
    }
    *(void**)(p + 0x30) = pObj;

    pObj = ::operator new(0x48);
    if (pObj != NULL) {
        pObj = fn_802B8478(pObj);
    }
    *(void**)(p + 0x34) = pObj;

    pObj = ::operator new(0x48);
    if (pObj != NULL) {
        pObj = fn_802B83D0(pObj);
    }
    *(void**)(p + 0x38) = pObj;

    return pThis;
}

/**
 * @brief Deletes the global camera manager
 */
extern "C" void fn_8028F928(void) {
    Unk804BF860* pObj = lbl_804BF860;

    if (pObj != NULL) {
        ((UnkObjDel*)pObj)->v00(1);
    }
    lbl_804BF860 = NULL;
}

/**
 * @brief Creates the global camera manager
 */
extern "C" void fn_8028F96C(void) {
    Unk804BF860* pObj = (Unk804BF860*)::operator new(0x3C);
    if (pObj != NULL) {
        pObj = (Unk804BF860*)fn_8028F7D8(pObj);
    }
    lbl_804BF860 = pObj;
}

/**
 * @brief Destructor that optionally frees the object
 */
extern "C" void* fn_8028F9A0(void* pObj, int freeFlag) {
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
 * @brief Updates every object of the manager and resets the state
 *
 * @param pMgr Camera manager
 */
extern "C" void fn_8028EF98(Unk804BF860* pMgr) {
    UnkObj* pObj;

    pMgr->unk18->v08();
    pMgr->unk1C->v08();
    pMgr->unk20->v08();
    pMgr->unk24->v08();
    pMgr->unk28->v08();
    pMgr->unk2C->v08();
    fn_802949EC(lbl_804BF870, pMgr->unk30);
    fn_802949D0(lbl_804BF870, pMgr->unk34);
    pMgr->unk38->v08();
    fn_802949B4(lbl_804BF870, pMgr->unk38);

    pObj = pMgr->unk18;
    pMgr->unk08 = NULL;
    pMgr->unk0C = NULL;

    if (pMgr->unk08 != NULL) {
        pObj->v10();
    } else {
        pObj->v0C();
    }

    if (pMgr->unk0C == pMgr->unk08) {
        pMgr->unk08 = pObj;
        pMgr->unk0C = pObj;
        fn_80294A08(lbl_804BF870, pObj);
    } else {
        pMgr->unk08 = pObj;
    }

    fn_8029B240(lbl_804BF890);
    fn_8029BCFC();
    pMgr->unk14 = 0;
}
