#include <Pack/RPSports/RPBowScene/bowling.h>

// Declarations of functions defined in other units
extern "C" void fn_803154C4(void* pObj, int freeFlag);
extern "C" void fn_80315520(void* pObj, int freeFlag);
extern "C" void fn_803256C4(void* pObj, void* pBuf);
extern "C" void fn_80327558(void* pObj);
extern "C" void fn_80327858(void* pObj, int arg1, int arg2, void* pArg,
                            float fArg);
extern "C" void fn_80340304(void* pUnk);
extern "C" void fn_80340C48(void* pObj) __attribute__((never_inline));
extern "C" void fn_80340FEC(void* pObj) __attribute__((never_inline));
extern "C" void fn_80341504(void* pEntry);
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 elemSize, u32 count);
extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 elemSize,
                              u32 count);
extern "C" void __dt__18IRPSysHostIOSocketFv(IRPSysHostIOSocket* pSocket,
                                             int freeFlag);

namespace Bowling {

// Declarations of functions defined in other units
void fn_80325154(LaneContext* pLane);

/**
 * @brief Object destroyed by the last function of this unit
 */
struct Unk80340C34 {
    // total size: 0x1D60
    u8 pad_00[0x20];      // offset 0x0, size 0x20
    u8 arr_0x20[0xD98];   // offset 0x20, size 0xD98
    u8 arr_0xDB8[0xFA8];  // offset 0xDB8, size 0xFA8
};

/**
 * @brief Entry of the two arrays built by fn_80341390
 */
struct Unk80341504 {
    // total size: 0x524
    u8 pad_00[0x524];  // offset 0x0, size 0x524
};

/**
 * @brief Object built by fn_80341390
 */
struct Unk80341390 {
    // total size: 0x18
    Unk80341504* pArr_0x0;  // offset 0x0, size 0x4
    Unk80341504* pArr_0x4;  // offset 0x4, size 0x4
    u8* pRes;               // offset 0x8, size 0x4
    u8* pUnk_0xC;           // offset 0xC, size 0x4
    u8* pUnk_0x10;          // offset 0x10, size 0x4
    bool flag_0x14;         // offset 0x14, size 0x1
};

/**
 * @brief Returns the offset of the entry past the last lane BVH entry
 *
 * @param pLane Lane context
 */
extern "C" u32 fn_80340C34(LaneContext* pLane) {
    return pLane->pLaneBvhData->entryCount * 0x150 + 0x44;
}

/**
 * @brief One record copied by fn_80340C48 / fn_80340FEC
 */
struct Unk80340C48Record {
    u8 field_0x00;        // at 0x00
    u32 dataA[0x420 / 4]; // at 0x04
    u32 dataB[0xF4 / 4];  // at 0x424
    u32 field_0x518;     // at 0x518
    u8 field_0x51C;       // at 0x51C
    f32 field_0x520;      // at 0x520
};

/**
 * @brief The two record arrays of the lane configuration
 */
struct Unk80340C48 {
    Unk80340C48Record* pActive;  // at 0x0
    Unk80340C48Record* pSource;  // at 0x4
};

/**
 * @brief Copies the lane's first configuration into its active one
 *
 * @param pObj Lane configuration
 */
extern "C" void fn_80340C48(void* pObj) __attribute__((never_inline)) {
    Unk80340C48* pCfg = (Unk80340C48*)pObj;

    for (int i = 0; i < 48; i++) {
        pCfg->pActive[i] = pCfg->pSource[i];
    }
}

/**
 * @brief The two record arrays of the second lane configuration
 */
struct Unk80340FEC {
    Unk80340C48Record* pSource;  // at 0x0
    Unk80340C48Record* pActive;  // at 0x4
};

/**
 * @brief Copies the lane's second configuration into its active one
 *
 * @param pObj Lane configuration
 */
extern "C" void fn_80340FEC(void* pObj) __attribute__((never_inline)) {
    Unk80340FEC* pCfg = (Unk80340FEC*)pObj;

    for (int i = 0; i < 48; i++) {
        pCfg->pActive[i] = pCfg->pSource[i];
    }
}

/**
 * @brief Builds the two entry arrays of the manager
 *
 * @param pMgr Manager to build
 * @param pRes Resource the manager works with
 */
extern "C" void fn_80341390(Unk80341390* pMgr, u8* pRes) {
    pMgr->pRes = pRes;
    pMgr->pUnk_0xC = (u8*)(*(u32*)(pRes + 0x28) + (u32)pRes);
    pMgr->pUnk_0x10 = (u8*)(*(u32*)(pRes + 0x2C) + (u32)pRes);
    pMgr->flag_0x14 = false;

    pMgr->pArr_0x0 = (Unk80341504*)__construct_new_array(
        new u8[0xF6D0], (void*)fn_80341504, NULL, 0x524, 0x30);

    for (int i = 0; i < 0x30; i++) {
        pMgr->pArr_0x0[i].pad_00[0] = 0;
    }

    pMgr->pArr_0x4 = (Unk80341504*)__construct_new_array(
        new u8[0xF6D0], (void*)fn_80341504, NULL, 0x524, 0x30);
}

/**
 * @brief Sets up the lane and its context
 *
 * @param pLane Lane context
 */
extern "C" void fn_803415A4(LaneContext* pLane) {
    fn_80325154(pLane);
    fn_80340304(pLane->unkPtr_0x20C8);
}

/**
 * @brief Unused
 */
extern "C" void fn_80341CD4() {}

/**
 * @brief Passes the global bowling physics data to another function
 *
 * @param pLane Lane context
 */
extern "C" void fn_80342D00(LaneContext* pLane) {
    fn_803256C4(pLane, &gBowlingPhysicsData);
}

/**
 * @brief Resets the lane's shot state and clears its scratch buffer
 *
 * @param pLane Lane context
 */
extern "C" void fn_80342D0C(LaneContext* pLane) {
    fn_80327558(pLane);

    pLane->flag_0x20D0 = false;
    memset(&pLane->pad_0x20D1[0], 0, 0x30);
}

/**
 * @brief Copies the lane's first configuration into its active one
 *
 * @param pLane Lane context
 */
extern "C" void fn_80342D50(LaneContext* pLane) {
    fn_80340C48(pLane->unkPtr_0x20C8);
}

/**
 * @brief Copies the lane's second configuration into its active one
 *
 * @param pLane Lane context
 */
extern "C" void fn_80342D58(LaneContext* pLane) {
    fn_80340FEC(pLane->unkPtr_0x20C8);
}

/**
 * @brief Initializes the lane's ball physics parameters
 *
 * @param pLane Lane context
 * @param pArg Unknown argument
 */
extern "C" void fn_80342D60(LaneContext* pLane, void* pArg) {
    fn_80327858(pLane, 2, 10, pArg, 0.0f);

    pLane->field_0x2080 = 0.05f;
    pLane->field_0x2084 = 1.0f;
    pLane->field_0x2088 = 0.9f;
    pLane->field_0x208C = 0.9f;
    pLane->field_0x2090 = 8.0f;
    pLane->field_0x2094 = 0.5f;
    pLane->field_0x20B0 = 1.0f;
    pLane->field_0x20A8 = 0.05f;
    pLane->field_0x20B4 = 5.0f;
    pLane->field_0x20AC = 0.1f;
    pLane->field_0x2098 = 1.0f;
    pLane->field_0x20A0 = 0.8f;
    pLane->field_0x209C = 5.0f;
    pLane->field_0x20A4 = 0.2f;
    pLane->field_0x20B8 = 0.2f;
    pLane->field_0x20BC = 0.5f;
    pLane->field_0x20C0 = 0.6f;
    pLane->field_0x20C4 = 1.0f;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" Unk80340C34* fn_80342E0C(Unk80340C34* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The destructive destructor double checks the pointer it receives
        if (pObj != NULL) {
            __destroy_arr(pObj->arr_0xDB8, (void*)fn_803154C4, 0x108, 0xF);
            __destroy_arr(pObj->arr_0x20, (void*)fn_80315520, 0xE8, 0xF);
            __dt__18IRPSysHostIOSocketFv((IRPSysHostIOSocket*)pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

} // namespace Bowling
