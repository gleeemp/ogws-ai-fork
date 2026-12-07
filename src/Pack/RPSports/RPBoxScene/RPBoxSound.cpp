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

// Extern Data
// TODO(fork): mangled vtable kept: a class's vtable address has no C++ spelling outside the
// class's own constructor.
extern u8 __vt__19RPSndAudioActorBase[];
extern u8 lbl_803C954C[];
extern u8 sActorList__19RPSndAudioActorBase[];

/**
 * @brief Destroys the object
 *
 * @param pObj Object
 * @param deleteFlag Whether to free the object
 */
extern "C" u8* fn_802EE024(u8* pObj, s32 deleteFlag) {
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
                                  (void*)__dt__Q34nw4r3snd11SoundHandleFv, 4,
                                  0xC);
                }

                if (pObj + 0x10 != NULL) {
                    *(void**)(pObj + 0x10) = __vt__19RPSndAudioActorBase;
                    List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(
                        sActorList__19RPSndAudioActorBase, pObj + 0x10);
                    __dt__Q23EGG8DisposerFv((EGG::Disposer*)(pObj + 0x10), 0);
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
extern "C" u8* fn_802EE130(u8* pObj, s32 deleteFlag) {
    if (pObj != NULL) {
        if (pObj + 0x3C != NULL) {
            *(u32*)(pObj + 0x40) = 0;
            *(u32*)(pObj + 0x44) = 0;
            __destroy_arr(pObj + 0x48, (void*)__dt__Q34nw4r3snd11SoundHandleFv,
                          4, 0xC);
        }

        if (pObj != NULL) {
            *(void**)pObj = __vt__19RPSndAudioActorBase;
            List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(
                sActorList__19RPSndAudioActorBase, pObj);
            __dt__Q23EGG8DisposerFv((EGG::Disposer*)pObj, 0);
        }

        if (deleteFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}
