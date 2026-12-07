#include <Pack/RPAudio/RPSndUtility.h>
#include <Pack/types_pack.h>

#include <egg/core.h>

// Extern Functions
extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 elemSize,
                              u32 count);
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void __dt__Q23EGG8DisposerFv(EGG::Disposer* pObj, s32 freeFlag);
// TODO(fork): mangled ctor/dtor kept: this unit passes its address to __construct_array/
// __destroy_arr/__register_global_object, and a constructor's address has no C++ spelling.
extern "C" void __dt__Q34nw4r3snd11SoundHandleFv(void* pHandle);
extern "C" void List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(void* pList,
                                                          void* pObj);
// TODO(fork): mangled vtable kept: a class's vtable address has no C++ spelling outside the
// class's own constructor.
extern u8 __vt__19RPSndAudioActorBase[];
extern u8 lbl_803C954C[];
extern u8 sActorList__19RPSndAudioActorBase[];
extern "C" void fn_802EE024(void* pObj);
extern "C" void fn_802F0758(void* pObj);
extern "C" void fn_802EE8BC(void* pObj);
extern "C" void fn_802EE8C4(void* pObj);
extern "C" void fn_802EEA8C(void* pObj);
extern "C" void fn_802EE9FC(void* pObj);
extern "C" void fn_802EE94C(void* pObj);
extern "C" void fn_802EE8B4(void* pObj);
extern "C" void fn_802F0808(void* pObj);
extern "C" void fn_802F089C(void* pObj);

/**
 * @brief Object handled by this unit
 */
struct Unk802F1A74 {
    u8 pad_00[0x100]; // at 0x0
};

/**
 * @brief Destroys the object
 *
 * @param pObj Object
 * @param deleteFlag Whether to free the object
 */
extern "C" u8* fn_802F1A74(u8* pObj, s32 deleteFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            *(void**)(pObj + 0x88) = lbl_803C954C;
            *(void**)(pObj + 0x10) = lbl_803C954C + 8;
            *(void**)(pObj + 0x4C) = lbl_803C954C + 0x2C;

            for (u32 i = 0; i < RPSndUtility::getPlayer()->GetSoundPlayerCount();
                 i++) {
                RPSndUtility::getPlayer()->GetSoundPlayer(i).StopAllSound(0);
            }

            if (pObj != NULL) {
                if (pObj + 0x10 != NULL) {
                    if (pObj + 0x4C != NULL) {
                        *(u32*)(pObj + 0x50) = 0;
                        *(u32*)(pObj + 0x54) = 0;
                        __destroy_arr(pObj + 0x58,
                                      (void*)__dt__Q34nw4r3snd11SoundHandleFv,
                                      4, 0xC);
                    }

                    if (pObj + 0x10 != NULL) {
                        *(void**)(pObj + 0x10) = __vt__19RPSndAudioActorBase;
                        List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(
                            sActorList__19RPSndAudioActorBase, pObj + 0x10);
                        __dt__Q23EGG8DisposerFv((EGG::Disposer*)(pObj + 0x10),
                                                0);
                    }
                }
            }
        }

        if (deleteFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys the object
 *
 * @param pObj Object
 * @param deleteFlag Whether to free the object
 */
extern "C" u8* fn_802F1B84(u8* pObj, s32 deleteFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            if (pObj != NULL) {
                if (pObj + 0x3C != NULL) {
                    *(u32*)(pObj + 0x40) = 0;
                    *(u32*)(pObj + 0x44) = 0;
                    __destroy_arr(pObj + 0x48,
                                  (void*)__dt__Q34nw4r3snd11SoundHandleFv, 4,
                                  0x10);
                }

                if (pObj != NULL) {
                    *(void**)pObj = __vt__19RPSndAudioActorBase;
                    List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(
                        sActorList__19RPSndAudioActorBase, pObj);
                    __dt__Q23EGG8DisposerFv((EGG::Disposer*)pObj, 0);
                }
            }
        }

        if (deleteFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys the object
 *
 * @param pObj Object
 * @param deleteFlag Whether to free the object
 */
extern "C" EGG::Disposer* fn_802F1C38(EGG::Disposer* pObj, s32 deleteFlag) {
    // The destructive destructor rechecks the pointer it receives
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__Q23EGG8DisposerFv(pObj, 0);
        }

        if (deleteFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Adjusts the pointer and forwards to fn_802EE024
 *
 * @param pObj Object
 */
extern "C" void fn_802F1C94(void* pObj) {
    fn_802EE024(static_cast<u8*>(pObj) - 0x10);
}

/**
 * @brief Adjusts the pointer and forwards to fn_802F0758
 *
 * @param pObj Object
 */
extern "C" void fn_802F1C9C(void* pObj) {
    fn_802F0758(static_cast<u8*>(pObj) - 0x10);
}

/**
 * @brief Adjusts the pointer and forwards to fn_802EE8BC
 *
 * @param pObj Object
 */
extern "C" void fn_802F1CA4(void* pObj) {
    fn_802EE8BC(static_cast<u8*>(pObj) - 0x10);
}

/**
 * @brief Adjusts the pointer and forwards to fn_802EE8C4
 *
 * @param pObj Object
 */
extern "C" void fn_802F1CAC(void* pObj) {
    fn_802EE8C4(static_cast<u8*>(pObj) - 0x10);
}

/**
 * @brief Adjusts the pointer and forwards to fn_802EEA8C
 *
 * @param pObj Object
 */
extern "C" void fn_802F1CB4(void* pObj) {
    fn_802EEA8C(static_cast<u8*>(pObj) - 0x10);
}

/**
 * @brief Adjusts the pointer and forwards to fn_802EE9FC
 *
 * @param pObj Object
 */
extern "C" void fn_802F1CBC(void* pObj) {
    fn_802EE9FC(static_cast<u8*>(pObj) - 0x10);
}

/**
 * @brief Adjusts the pointer and forwards to fn_802EE94C
 *
 * @param pObj Object
 */
extern "C" void fn_802F1CC4(void* pObj) {
    fn_802EE94C(static_cast<u8*>(pObj) - 0x10);
}

/**
 * @brief Adjusts the pointer and forwards to fn_802EE8B4
 *
 * @param pObj Object
 */
extern "C" void fn_802F1CCC(void* pObj) {
    fn_802EE8B4(static_cast<u8*>(pObj) - 0x4C);
}

/**
 * @brief Adjusts the pointer and forwards to fn_802F1A74
 *
 * @param pObj Object
 * @param deleteFlag Whether to free the object
 */
extern "C" void fn_802F1CD4(void* pObj, int deleteFlag) {
    fn_802F1A74((u8*)pObj - 0x10, deleteFlag);
}

/**
 * @brief Adjusts the pointer and forwards to fn_802F0808
 *
 * @param pObj Object
 */
extern "C" void fn_802F1CDC(void* pObj) {
    fn_802F0808(static_cast<u8*>(pObj) - 0x10);
}

/**
 * @brief Adjusts the pointer and forwards to fn_802F089C
 *
 * @param pObj Object
 */
extern "C" void fn_802F1CE4(void* pObj) {
    fn_802F089C(static_cast<u8*>(pObj) - 0x3C);
}
