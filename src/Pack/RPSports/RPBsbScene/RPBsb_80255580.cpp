#include <types.h>

// Extern Functions
extern "C" void __dl__FPv(void* pBlock);
extern "C" void* fn_80256264(void* pObj, int freeFlag);
extern "C" void* fn_80254D38(void* pObj, int freeFlag);
extern "C" void fn_801C178C(void* pObj);
extern "C" void fn_801C177C(void* pObj);
extern "C" void fn_801C1784(void* pObj);
extern "C" void fn_801C1838(void* pObj, u32 arg1, u32 arg2, s32 arg3, s32 arg4,
                           s32 arg5);
extern "C" void __register_global_object(void* pObj, void* pDtor, void* pArg);

// Extern Data
extern "C" u8 lbl_804BDE70;
extern "C" u8 lbl_804BDE71;
extern "C" u8 lbl_804BDE72;
extern "C" u8 lbl_804BDE73;
extern "C" u8 lbl_804BF780;
extern "C" u8 lbl_804BF781;
extern "C" u8 lbl_804BF782;
extern "C" u8 lbl_804BF783;
extern "C" u8 lbl_804A649C[];
extern "C" u8 lbl_804A6490[];
extern "C" void __destroy_arr(void* pArray, void* pDtor, int count, int size);
extern "C" void __dt__Q34nw4r3snd11SoundHandleFv(void* pHandle, int freeFlag);
extern "C" void __dt__Q23EGG8DisposerFv(void* pObj, int freeFlag);
extern "C" void List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(void* pList, void* pObj);

// Extern Data
extern "C" u8 __vt__19RPSndAudioActorBase[];
extern "C" u8 sActorList__19RPSndAudioActorBase[];

/**
 * @brief Destroys and optionally frees the specified sound actor
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_80256374(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            if (pObj != NULL) {
                if ((u8*)pObj + 0x3C != NULL) {
                    *(u32*)((u8*)pObj + 0x40) = 0;
                    *(u32*)((u8*)pObj + 0x44) = 0;
                    __destroy_arr((u8*)pObj + 0x48, (void*)__dt__Q34nw4r3snd11SoundHandleFv, 4,
                                  8);
                }

                if (pObj != NULL) {
                    *(void**)pObj = __vt__19RPSndAudioActorBase;
                    List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(
                        sActorList__19RPSndAudioActorBase, pObj);
                    __dt__Q23EGG8DisposerFv(pObj, 0);
                }
            }
        }

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_80256464(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        __dl__FPv(pObj);
    }

    return pObj;
}

/**
 * @brief Thunk to the function at a negative offset
 */
extern "C" void* fn_802564A4(void* pObj, int freeFlag) {
    return fn_80256264((u8*)pObj - 0x10, freeFlag);
}

/**
 * @brief Thunk to the function at a negative offset
 */
extern "C" void* fn_802564AC(void* pObj, int freeFlag) {
    return fn_80254D38((u8*)pObj - 0x3C, freeFlag);
}

/**
 * @brief Releases the resources of this object
 */
extern "C" void fn_802564B4(void* pObj) {
    if (*(u8*)((u8*)pObj + 0x8) != 0) {
        fn_801C178C(pObj);
        fn_801C177C(pObj);
    }
}

/**
 * @brief Tail call to the function that releases this object
 */
extern "C" void fn_802564F4(void* pObj) {
    fn_801C1784(pObj);
}

/**
 * @brief Unused stub
 */
extern "C" void fn_802564F8() {}

/**
 * @brief Configures the object at offset 0x4
 */
extern "C" void fn_802564FC(void* pObj, u32 arg1, u32 arg2) {
    fn_801C1838(pObj, arg1, arg2, 2, 0, 0);

    u8* pUnk = *(u8**)((u8*)pObj + 0x4);
    pUnk[0x2] = 2;
    pUnk[0x3] = 4;
    pUnk[0x4] = 4;
}

/**
 * @brief Static initializer for a global object
 */
extern "C" void fn_80256428() {
    lbl_804BF780 = lbl_804BDE70;
    lbl_804BF781 = lbl_804BDE71;
    lbl_804BF782 = lbl_804BDE72;
    lbl_804BF783 = lbl_804BDE73;
    __register_global_object(lbl_804A649C, (void*)fn_80256464, lbl_804A6490);
}
