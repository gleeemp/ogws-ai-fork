#include <types.h>

#include <Pack/RPSystem.h>

// Declarations of data defined in this unit
extern "C" u32 lbl_803C2E28[];

// Declarations of functions defined in other units
extern "C" void fn_801F7558(void* pEntry, void* pPlayer, s32 idx);
extern "C" void fn_801F8684(void* pEntry);
extern "C" void fn_801F86C4(void* pEntry);
extern "C" void __dl__FPv(void* pMem);
extern "C" void* __nwa__FUl(u32 size);
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 elemSize, u32 count);

/**
 * @brief Entry of the two arrays held by this unit's object
 */
class Unk801F6EBC_Entry {
public:
    virtual void mUnk08(); // at 0x8
    virtual void mUnk0C(); // at 0xC
    virtual void mUnk10(); // at 0x10

public:
    u32 mUnkValue;       // at 0x4
    u8 pad_08[0x3C - 0x8]; // at 0x8
};

/**
 * @brief Object driven by this unit
 */
struct Unk801F6EBC {
    u32* mpVtbl;                    // at 0x0
    u32 mUnk04;                     // at 0x4
    Unk801F6EBC_Entry* mpEntry08;   // at 0x8
    Unk801F6EBC_Entry* mpEntry0C;   // at 0xC
    u8 pad_10[0x1C - 0x10];          // at 0x10
    void* mpUnk1C;                  // at 0x1C
    u8 pad_20[0x34 - 0x20];          // at 0x20
    u8 mUnk34[5];                   // at 0x34
};

/**
 * @brief Tests whether the save data manager finished its async work
 */
extern "C" bool fn_801F6EBC() {
    return RPSysSaveDataMgr::instance()->isAsyncFinish();
}

/**
 * @brief Saves the save data asynchronously
 */
extern "C" bool fn_801F6EC4() {
    return RPSysSaveDataMgr::instance()->saveAsync();
}

/**
 * @brief Saves all player data
 */
extern "C" void fn_801F6ECC() {
    RPSysPlayerMgr::instance()->saveAllData();
}

/**
 * @brief Sets a value in every entry of both arrays
 *
 * @param pObj Object to set up
 * @param value Value to write
 */
extern "C" void fn_801F6ED4(Unk801F6EBC* pObj, u32 value) {
    pObj->mUnk04 = value;

    pObj->mpEntry08[0].mUnkValue = value;
    pObj->mpEntry0C[0].mUnkValue = value;
    pObj->mpEntry08[1].mUnkValue = value;
    pObj->mpEntry0C[1].mUnkValue = value;
    pObj->mpEntry08[2].mUnkValue = value;
    pObj->mpEntry0C[2].mUnkValue = value;
    pObj->mpEntry08[3].mUnkValue = value;
    pObj->mpEntry0C[3].mUnkValue = value;
}

/**
 * @brief Gets an entry of the second array
 *
 * @param pObj Object holding the array
 * @param idx Entry index
 */
extern "C" Unk801F6EBC_Entry* fn_801F6F1C(Unk801F6EBC* pObj, s32 idx) {
    return &pObj->mpEntry0C[idx];
}

/**
 * @brief Gets an entry of the first array
 *
 * @param pObj Object holding the array
 * @param idx Entry index
 */
extern "C" Unk801F6EBC_Entry* fn_801F6F2C(Unk801F6EBC* pObj, s32 idx) {
    return &pObj->mpEntry08[idx];
}

/**
 * @brief Calls a function on every entry of the first array
 *
 * @param pObj Object holding the array
 */
extern "C" void fn_801F6F3C(Unk801F6EBC* pObj) {
    for (int i = 0; i < 4; i++) {
        pObj->mpEntry08[i].mUnk10();
    }
}

/**
 * @brief Calls a function on every entry of the first array
 *
 * @param pObj Object holding the array
 */
extern "C" void fn_801F6FA4(Unk801F6EBC* pObj) {
    for (int i = 0; i < 4; i++) {
        pObj->mpEntry08[i].mUnk0C();
    }
}

/**
 * @brief Frees an object if requested
 *
 * @param pObj Object to free
 * @param freeFlag Whether to free the object
 * @return Freed object
 */
extern "C" void* fn_801F700C(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        __dl__FPv(pObj);
    }

    return pObj;
}

/**
 * @brief Constructs this unit's object
 *
 * @param pObj Object to construct
 */
extern "C" Unk801F6EBC* fn_801F704C(Unk801F6EBC* pObj) {
    pObj->mUnk04 = 0;
    pObj->mpVtbl = lbl_803C2E28;
    pObj->mpEntry08 = NULL;
    pObj->mpEntry0C = NULL;

    pObj->mpEntry08 = (Unk801F6EBC_Entry*)__construct_new_array(
        new u8[0x100], (void*)fn_801F86C4, (void*)fn_801F8684, 0x3C, 4);

    pObj->mpEntry0C = (Unk801F6EBC_Entry*)__construct_new_array(
        new u8[0x100], (void*)fn_801F86C4, (void*)fn_801F8684, 0x3C, 4);

    RPSysPlayerMgr* pMgr = RPSysPlayerMgr::instance();
    s32 playerNum = pMgr->getPlayerNum();

    for (s32 i = 0; i < 4; i++) {
        if (i < playerNum) {
            fn_801F7558(&pObj->mpEntry08[i], (void*)&pMgr->getPlayer(i), i);
        } else {
            fn_801F7558(&pObj->mpEntry08[i], NULL, i);
        }

        fn_801F7558(&pObj->mpEntry0C[i], NULL, i);
    }

    return pObj;
}
