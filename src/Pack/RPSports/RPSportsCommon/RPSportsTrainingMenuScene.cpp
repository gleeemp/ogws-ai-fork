#include <Pack/types_pack.h>
#include <decomp/decomp.h>
#include <Pack/RPSystem/RPSysSaveDataMgr.h>

// Extern Functions
extern "C" void __dl__FPv(void* pBlock);
extern "C" void __dt__Q23EGG5SceneFv(void* pObj, s32 freeFlag);
extern "C" void fn_801EC3C4(void* pObj) DECOMP_DONT_INLINE;
extern "C" void* fn_801ECB90(void* pObj, s32 freeFlag) DECOMP_DONT_INLINE;
extern "C" u8 fn_801CEA8C();
extern "C" s32 fn_801CEA94();
extern "C" void draw__11RPSysLayoutFv(void* pLayout);
extern "C" void fn_801D57E4(void* pObj);
extern "C" void fn_801D7960(void* pOut, void* pObj);
extern "C" void fn_801EA7CC(void* pObj, void* pPos);
extern "C" void fn_801EA7EC(void* pObj);
extern "C" void calc__11RPSysLayoutFv(void* pLayout);
extern "C" void fn_801EC034(void* pObj);

// Extern Data
extern s32 sTVMode__Q23EGG6Screen;
extern u8* lbl_804BF708;

/**
 * @brief Unknown function
 */
extern "C" void fn_801EC3C0() {}

/**
 * @brief Gets the current TV mode
 *
 * @return TV mode
 */
extern "C" s32 fn_801EC6D4() {
    return sTVMode__Q23EGG6Screen;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_801ECB90(void* pObj, s32 freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__Q23EGG5SceneFv(pObj, 0);
        }

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Virtual object, as seen by this unit
 */
struct UnkVirtual {
    virtual void VF_08(); // at 0x8
    virtual void VF_0C(); // at 0xC
    virtual void VF_10(); // at 0x10
    virtual void VF_14(); // at 0x14
    virtual void VF_18(); // at 0x18
};

/**
 * @brief Object operated on by this unit
 */
struct Unk801EC474 {
    u8 pad_000[0x60]; // at 0x0
    void* field_060;  // at 0x60
    void* field_064;  // at 0x64
    void* field_068;  // at 0x68
    void* field_06C;  // at 0x6C
    void* field_070;  // at 0x70
    void* field_074;  // at 0x74
};

/**
 * @brief Updates the training menu scene
 *
 * @param pObj Unknown object
 */
extern "C" void fn_801EC474(Unk801EC474* pObj) {
    u8 pos[0x10];

    fn_801D57E4(pObj->field_064);
    fn_801D7960(pos, pObj->field_060);
    fn_801EA7CC(pObj->field_070, pos);
    fn_801EA7EC(pObj->field_070);
    calc__11RPSysLayoutFv(pObj->field_074);
    fn_801EC034(pObj);
    ((UnkVirtual*)pObj->field_068)->VF_14();
    ((UnkVirtual*)pObj->field_06C)->VF_14();
    ((UnkVirtual*)pObj->field_060)->VF_10();
}

/**
 * @brief Draws the training menu scene
 *
 * @param pArg Unknown object
 */
extern "C" void fn_801EC3C4(void* pArg) {
    Unk801EC474* pObj = (Unk801EC474*)pArg;

    if (fn_801CEA8C() != 1) {
        return;
    }
    if (fn_801CEA94() != 5) {
        return;
    }

    draw__11RPSysLayoutFv(pObj->field_074);
    ((UnkVirtual*)pObj->field_068)->VF_18();
    ((UnkVirtual*)pObj->field_06C)->VF_18();
    ((UnkVirtual*)pObj->field_060)->VF_14();
    ((UnkVirtual*)((u8*)pObj->field_06C + 0xC8))->VF_14();
    ((UnkVirtual*)((u8*)pObj->field_068 + 0x98))->VF_14();
}

/**
 * @brief Opens the training games in the save data
 */
extern "C" void fn_801ECA7C() {
    u8* pConfig = lbl_804BF708;

    if (*(s32*)(pConfig + 8) != 0) {
        return;
    }

    RPSysSaveDataMgr* pSaveDataMgr = RPSysSaveDataMgr::instance();
    s32 mode = *(s32*)(pConfig + 4);
    s32 index = *(s32*)(pConfig + 0xC);
    RPSportsSystemData systemData = pSaveDataMgr->getSportsSystemData();

    switch (mode) {
    case 0:
        mode = 1;
        break;
    case 1:
        mode = 0;
        break;
    case 2:
        mode = 3;
        break;
    case 3:
        mode = 4;
        break;
    case 4:
        mode = 2;
        break;
    }

    if (index != 2) {
        index++;
    }

    index += mode * 3;

    for (s32 i = 0; i < 15; i++) {
        if (i == index) {
            systemData.setGameOpen(index, 1);
        } else {
            systemData.setGameOpen(i, 0);
        }
    }

    pSaveDataMgr->setSportsSystemData(systemData);
}

//! @brief Adjustor thunk
extern "C" void fn_801ECBEC(void* pObj) {
    return fn_801EC3C4((u8*)pObj - 0x24);
}

//! @brief Adjustor thunk
extern "C" void* fn_801ECBF4(void* pObj, s32 freeFlag) {
    return fn_801ECB90((u8*)pObj - 0x24, freeFlag);
}
