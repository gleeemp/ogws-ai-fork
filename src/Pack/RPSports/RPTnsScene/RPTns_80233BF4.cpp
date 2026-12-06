#include <Pack/types_pack.h>

#include <egg/core.h>

// Declarations of functions defined in other units
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* pObj, int freeFlag);
extern "C" s32 fn_801F93FC(void* pArg);
extern "C" void fn_80220A2C(void* pObj, s32 arg);
extern "C" void fn_80220B9C(void* pObj, s32 index, s32 arg);
extern "C" void fn_80220C80(void* pObj, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern "C" void fn_80231E30(void* pObj, s32 arg);
extern "C" BOOL fn_80234128(void* pObj, s32 arg);
extern "C" BOOL fn_802341BC(void* pObj, s32 arg);
extern "C" void fn_80240074(void* pObj);

// Declarations of data defined in other units
extern "C" u8* lbl_804BF740;
extern "C" u8* lbl_804BF768;
extern "C" u8* lbl_804BF770;
extern "C" u8* lbl_804BDDF0;
extern "C" u8* lbl_804BDDF8;
extern "C" u8 lbl_803C4418[];
extern "C" u8 lbl_804A60C0[];

/**
 * @brief Sets up the tennis scene's player animations and depth of field
 */
extern "C" void fn_80233BF4(void) {
    u8* pObj = lbl_804BF768;
    u8* pOther = lbl_804BF770;
    void* pAnim = *(void**)(pObj + 0x18);
    s32 count = fn_801F93FC(lbl_804BF740);

    if (fn_802341BC(*(void**)(lbl_804BF768 + 0x24), 0x6D)) {
        fn_80231E30(*(void**)(pObj + 0x14), 0);

        lbl_804BDDF8 = lbl_804A60C0;
        lbl_804BDDF0 = lbl_803C4418;

        fn_80220C80(pAnim, 0, count + 1, 1, 1);
        fn_80220C80(pAnim, 1, 0x11, 2, 2);

        fn_80220B9C(pAnim, 2, 0);
        fn_80220B9C(pAnim, 3, 0);

        fn_80240074(*(void**)(*(u8**)(pObj + 0x30) + 0xC));
        fn_80220A2C(pAnim, 4);
    }

    if (*(s32*)(pOther + 0x1C) != 0) {
        fn_80234128(*(void**)(lbl_804BF768 + 0x24), 5);
    } else {
        fn_80234128(*(void**)(lbl_804BF768 + 0x24), 3);
    }
}

/**
 * @brief Destructor of the first object of the unit
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_80233D1C(void* pObj, int freeFlag) {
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
 * @brief Destructor of the second object of the unit
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_80233D78(void* pObj, int freeFlag) {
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
 * @brief Destructor of the third object of the unit
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_80233DD4(void* pObj, int freeFlag) {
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
 * @brief Destructor of the fourth object of the unit
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_80233E30(void* pObj, int freeFlag) {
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
 * @brief Destructor of the fifth object of the unit
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_80233E8C(void* pObj, int freeFlag) {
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
 * @brief Looks for the highest pad channel holding any of the given buttons
 *
 * @param buttons Button mask
 * @param pChannel Channel of the pad that was found
 *
 * @return Whether a pad was found
 */
extern "C" s32 fn_80233EE8(void*, u32 buttons, u32* pChannel) {
    s32 channel = *(s32*)(lbl_804BF770 + 0x24);

    while (--channel >= 0) {
        EGG::CoreController* pController =
            EGG::CoreControllerMgr::instance()->getNthController(channel);

        if (buttons & pController->getCoreStatus()->getTrigger()) {
            if (pChannel != NULL) {
                *pChannel = channel;
            }

            return 1;
        }
    }

    return 0;
}
