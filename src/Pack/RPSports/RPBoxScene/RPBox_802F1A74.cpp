#include <Pack/RPAudio/RPSndUtility.h>
#include <Pack/RPSports/RPBoxScene/RPBoxSndActor.h>
#include <Pack/types_pack.h>

#include <egg/core.h>

// Extern Functions
extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 elemSize,
                              u32 count);
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%; remeasured here on
// fn_802F1C38, same 84.30%), and `delete` passes 1.
extern "C" void __dt__Q23EGG8DisposerFv(EGG::Disposer* pObj, s32 freeFlag);
// TODO(fork): mangled dtor kept: the destructor of a handle array is a function
// address, which a hand-written `__destroy_arr` call has no C++ spelling for.
extern "C" void __dt__Q34nw4r3snd11SoundHandleFv(void* pHandle);
// TODO(fork): mangled vtable kept: a class's vtable address has no C++ spelling outside the
// class's own constructor.
extern u8 __vt__19RPSndAudioActorBase[];
extern u8 lbl_803C954C[];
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
 * @brief Destroys the boxing sound actor and frees it
 *
 * @param pObj Boxing sound actor, a twelve-handle actor (Unk802EEB1CObj)
 * @param deleteFlag Whether to free the object
 */
extern "C" Unk802EEB1CObj* fn_802F1A74(Unk802EEB1CObj* pObj, s32 deleteFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            pObj->mVtable = lbl_803C954C;
            pObj->mpBaseVtable = lbl_803C954C + 8;
            // TODO(fork): R4 kept, the handle sub-object's vtable pointer (at 0x4C) is
            // what the compiler's inlined destructor stores in retail, and a polymorphic
            // member's vptr has no C++ spelling.
            *(void**)((u8*)pObj + 0x4C) = lbl_803C954C + 0x2C;

            for (u32 i = 0; i < RPSndUtility::getPlayer()->GetSoundPlayerCount();
                 i++) {
                RPSndUtility::getPlayer()->GetSoundPlayer(i).StopAllSound(0);
            }

            if (pObj != NULL) {
                if (&pObj->mpBaseVtable != NULL) {
                    if (&pObj->mHandles != NULL) {
                        pObj->mHandles.mHandleCount = 0;
                        pObj->mHandles.unkC = 0;
                        __destroy_arr(
                            pObj->mHandles.mSoundHandles,
                            (void*)__dt__Q34nw4r3snd11SoundHandleFv, 4, 0xC);
                    }

                    if (&pObj->mpBaseVtable != NULL) {
                        pObj->mpBaseVtable = __vt__19RPSndAudioActorBase;
                        nw4r::ut::List_Remove(
                            &RPSndAudioActorBase::getActorList(),
                            &pObj->mpBaseVtable);
                        __dt__Q23EGG8DisposerFv(
                            reinterpret_cast<EGG::Disposer*>(&pObj->mpBaseVtable),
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
 * @brief Destroys the sixteen-handle sound actor and frees it
 *
 * @param pObj Sound actor (Unk802F0D0CObj)
 * @param deleteFlag Whether to free the object
 */
extern "C" Unk802F0D0CObj* fn_802F1B84(Unk802F0D0CObj* pObj, s32 deleteFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            if (pObj != NULL) {
                if (&pObj->mHandles != NULL) {
                    pObj->mHandles.mHandleCount = 0;
                    pObj->mHandles.unkC = 0;
                    __destroy_arr(pObj->mHandles.mSoundHandles,
                                  (void*)__dt__Q34nw4r3snd11SoundHandleFv, 4,
                                  0x10);
                }

                if (pObj != NULL) {
                    pObj->mVtable = __vt__19RPSndAudioActorBase;
                    nw4r::ut::List_Remove(&RPSndAudioActorBase::getActorList(),
                                          pObj);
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
    fn_802F1A74(
        reinterpret_cast<Unk802EEB1CObj*>(static_cast<u8*>(pObj) - 0x10),
        deleteFlag);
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
