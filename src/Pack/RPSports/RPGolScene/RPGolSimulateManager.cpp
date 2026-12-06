#include <Pack/RPSports/RPGolScene.h>

// Forward declarations
struct RPGolSimulateManager;
struct RPGolSimulateManagerObj;
struct RPGolSimulateManagerItem;

// Extern Functions
extern "C" void fn_80299890(RPGolSimulateManagerObj* pObj, int flag);
extern "C" int fn_8028ED9C();
extern "C" void fn_80290A48(RPGolSimulateManagerItem* pObj);
extern "C" void fn_8029A038();
extern "C" void fn_8029BACC(RPGolSimulateManager* pThis);
extern "C" RPGolSimulateManagerItem* fn_8029BA28(
    RPGolSimulateManagerItem* pThis, int freeFlag);
extern "C" RPGolSimulateManagerItem* fn_8029BA88(
    RPGolSimulateManagerItem* pThis);
extern "C" void fn_8029ADBC();
extern "C" void fn_8029B050(RPGolSimulateManager* pObj);
extern "C" void* __nw__FUl(u32 size);
extern "C" void* __nwa__FUl(u32 size);
extern "C" void __ct__15RP_DEBUG_STUB_1Fv(void* pObj);
extern "C" void __construct_array(void* pArray, void* pCtor, void* pDtor,
                                  u32 size, u32 count);
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 size, u32 count);
extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 size, u32 count);
extern "C" void __dl__FPv(void* pBlock);
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int freeFlag);
extern "C" void fn_80296FD8(RPGolSimulateManagerObj* pObj);
extern "C" void fn_8029A724(RPGolSimulateManagerObj* pObj);
extern "C" void fn_8029A898(RPGolSimulateManagerObj* pObj);
extern "C" void fn_8029AA00(RPGolSimulateManagerObj* pObj, int idx);
extern "C" void fn_8029AB78(RPGolSimulateManager* pThis, int param);
extern "C" void fn_802B020C(RPGolSimulateManagerItem* pItem);
extern "C" void fn_802B02F8(RPGolSimulateManagerItem* pItem);
extern "C" void fn_802B02A8(RPGolSimulateManagerItem* pItem, int flag);
extern "C" void fn_802B0798(RPGolSimulateManagerItem* pItem, int idx);

// Extern Data
extern "C" u8* lbl_804BF8D0;
extern "C" u8 lbl_803C8068[];

/**
 * @brief Object of the four-element array owned by the manager
 */
struct RPGolSimulateManagerObj {
    // total size: 0x1AC
    u8 pad_00[0x5C];            // at 0x0
    u8 field_5C;                // at 0x5C
    u8 pad_5D[0x138 - 0x5D];    // at 0x5D
    u32 field_138;              // at 0x138
    u8 pad_13C[0x1AC - 0x13C];  // at 0x13C
};

/**
 * @brief Item of the four-element array owned by the manager
 */
struct RPGolSimulateManagerItem {
    // total size: 0x60
    u8 pad_00[0x60]; // at 0x0
};

/**
 * @brief Golf simulation manager
 */
struct RPGolSimulateManager {
    // total size: 0x6BC
    u8 pad_00[0x4];                    // at 0x0
    RPGolSimulateManagerObj objects[4]; // at 0x4
    RPGolSimulateManagerObj* pCurrent;  // at 0x6B4
    RPGolSimulateManagerItem* pItems;   // at 0x6B8
};

/**
 * @brief Object whose destructor is called through its vtable
 */
struct RPGolSimulateManagerBase {
public:
    /**
     * @brief Destructor
     */
    virtual ~RPGolSimulateManagerBase();
};

//! Instance of the golf simulation manager
extern "C" RPGolSimulateManagerBase* lbl_804BF890;

//! Vtable of the golf simulation manager
extern "C" u8 lbl_803C7A50[];

/**
 * @brief Creates the instance of the manager
 */
extern "C" void fn_8029BB18() {
    RPGolSimulateManager* pThis =
        static_cast<RPGolSimulateManager*>(__nw__FUl(0x6BC));

    if (pThis != NULL) {
        __ct__15RP_DEBUG_STUB_1Fv(pThis);
        *reinterpret_cast<u8**>(pThis) = lbl_803C7A50;
        __construct_array(&pThis->objects[0], reinterpret_cast<void*>(fn_8029BACC),
                          reinterpret_cast<void*>(fn_8029B050),
                          sizeof(RPGolSimulateManagerObj), 4);
        fn_8029ADBC();
        fn_8029A038();
        pThis->pItems = static_cast<RPGolSimulateManagerItem*>(
            __construct_new_array(__nwa__FUl(0x190),
                                  reinterpret_cast<void*>(fn_8029BA88),
                                  reinterpret_cast<void*>(fn_8029BA28),
                                  sizeof(RPGolSimulateManagerItem), 4));
    }

    lbl_804BF890 = reinterpret_cast<RPGolSimulateManagerBase*>(pThis);
}

/**
 * @brief Destructor of the manager
 *
 * @param pThis Manager to destroy
 * @param freeFlag Whether to free the memory of the manager
 * @return The destroyed manager
 */
extern "C" void* fn_8029B9AC(RPGolSimulateManager* pThis, int freeFlag) {
    if (pThis != NULL) {
        __destroy_arr(&pThis->objects[0], (void*)fn_8029B050,
                      sizeof(RPGolSimulateManagerObj), 4);

        if (pThis != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pThis, 0);
        }

        if (freeFlag > 0) {
            __dl__FPv(pThis);
        }
    }

    return pThis;
}

/**
 * @brief Destructor of one item of the item array
 *
 * @param pThis Item to destroy
 * @param freeFlag Whether to free the memory of the item
 * @return The destroyed item
 */
extern "C" RPGolSimulateManagerItem* fn_8029BA28(
    RPGolSimulateManagerItem* pThis, int freeFlag) {
    if (pThis != NULL) {
        if (pThis != NULL) {
            if (pThis != NULL) {
                __dt__15RP_DEBUG_STUB_1Fv(pThis, 0);
            }
        }

        if (freeFlag > 0) {
            __dl__FPv(pThis);
        }
    }

    return pThis;
}

/**
 * @brief Constructs one item of the item array
 *
 * @param pThis Item to construct
 */
extern "C" RPGolSimulateManagerItem* fn_8029BA88(
    RPGolSimulateManagerItem* pThis) {
    fn_80290A48(pThis);

    *(u8**)pThis = lbl_803C8068;
    *(u8**)((u8*)pThis + 0x50) = lbl_803C8068 + 0xC;

    return pThis;
}

/**
 * @brief Requests the end of the simulation
 *
 * @param pThis Manager
 */
extern "C" void fn_8029BACC(RPGolSimulateManager* pThis) {
    fn_8029AB78(pThis, 0);
}

/**
 * @brief Destroys the instance of the manager, if any
 */
extern "C" void fn_8029BAD4() {
    delete lbl_804BF890;
    lbl_804BF890 = NULL;
}

/**
 * @brief Initializes every object and item for a new round
 *
 * @param pThis Manager
 */
extern "C" void fn_8029B7F0(RPGolSimulateManager* pThis) {
    for (s32 i = 0; i < 4; i++) {
        fn_80296FD8(&pThis->objects[i]);
    }

    RPGolSimulateManagerObj* pObj =
        &pThis->objects[(*(s32*)(lbl_804BF8D0 + 0x334) - (s32)(lbl_804BF8D0 + 4)) /
                        204];

    pThis->pCurrent = pObj;
    fn_8029A724(pObj);

    for (s32 i = 0; i < 4; i++) {
        fn_802B02F8(&pThis->pItems[i]);
        fn_802B02A8(&pThis->pItems[i], FALSE);
    }
}

/**
 * @brief Ends the simulation of every item
 *
 * @param pThis Manager
 */
extern "C" void fn_8029B240(RPGolSimulateManager* pThis) {
    for (s32 i = 0; i < 4; i++) {
        fn_802B020C(&pThis->pItems[i]);
    }
}

/**
 * @brief Resets every item with the given flag
 *
 * @param pThis Manager
 */
extern "C" void fn_8029B29C(RPGolSimulateManager* pThis) {
    for (s32 i = 0; i < 4; i++) {
        fn_802B02A8(&pThis->pItems[i], FALSE);
    }
}

/**
 * @brief Restarts the current object when it is idle
 *
 * @param pThis Manager
 */
extern "C" void fn_8029B554(RPGolSimulateManager* pThis) {
    RPGolSimulateManagerObj* pObj = pThis->pCurrent;

    if (!pObj->field_5C) {
        return;
    }

    if (pObj->field_138 != 0) {
        return;
    }

    fn_80299890(pObj, 0);
}

/**
 * @brief Initializes every object and selects the first one
 *
 * @param pThis Manager
 */
extern "C" void fn_8029B8BC(RPGolSimulateManager* pThis) {
    for (s32 i = 0; i < 4; i++) {
        fn_8029A898(&pThis->objects[i]);
    }

    pThis->pCurrent = &pThis->objects[0];
}

/**
 * @brief Prepares every object and every item for a round
 *
 * @param pThis Manager
 */
extern "C" void fn_8029B91C(RPGolSimulateManager* pThis) {
    for (s32 i = 0; i < 4; i++) {
        fn_8029AA00(&pThis->objects[i], i);
    }

    for (s32 i = 0; i < *(s32*)(lbl_804BF8D0 + 0x338); i++) {
        fn_802B0798(&pThis->pItems[i], i);
    }
}
