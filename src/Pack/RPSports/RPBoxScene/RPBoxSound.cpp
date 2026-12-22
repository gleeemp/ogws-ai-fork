#include <Pack/RPAudio/RPSndUtility.h>
#include <Pack/RPSports/RPBoxScene/RPBoxSndActor.h>
#include <Pack/types_pack.h>

#include <egg/core.h>

// Extern Functions
extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 elemSize,
                              u32 count);
// TODO(fork): mangled dtor kept: `pObj->~RPSndAudioActorBase()` calls the
// virtual destructor through the vtable and passes freeFlag -1 where retail
// passes 0 (fn_802EE130 measured 100% -> 83.60%), and `delete` passes 1. 0 is
// only produced inside a destructor body, and these two functions are not
// destructor bodies: retail stores each sub-object's vtable pointer itself,
// before its own statements.
extern "C" void __dt__Q23EGG8DisposerFv(EGG::Disposer* pObj, s32 freeFlag);
// TODO(fork): mangled ctor/dtor kept: this unit passes its address to
// __destroy_arr, and a destructor's address has no C++ spelling.
extern "C" void __dt__Q34nw4r3snd11SoundHandleFv(void* pHandle);

// Extern Data
// TODO(fork): mangled vtable kept: a class's vtable address has no C++ spelling
// outside the class's own constructor.
extern u8 __vt__19RPSndAudioActorBase[];
extern u8 lbl_803C954C[];

/**
 * @brief Destroys the object
 *
 * @param pObj Object
 * @param deleteFlag Whether to free the object
 */
extern "C" Unk802EE130Obj* fn_802EE130(Unk802EE130Obj* pObj, s32 deleteFlag) {
    if (pObj != NULL) {
        if (&pObj->mHandles != NULL) {
            pObj->mHandles.mHandleCount = 0;
            pObj->mHandles.unkC = 0;
            __destroy_arr(pObj->mHandles.mSoundHandles,
                          (void*)__dt__Q34nw4r3snd11SoundHandleFv, 4, 0xC);
        }

        if (pObj != NULL) {
            pObj->mpBaseVtable = __vt__19RPSndAudioActorBase;
            nw4r::ut::List_Remove(&RPSndAudioActorBase::getActorList(), pObj);
            __dt__Q23EGG8DisposerFv(reinterpret_cast<EGG::Disposer*>(pObj), 0);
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
extern "C" Unk802EEB1CObj* fn_802EE024(Unk802EEB1CObj* pObj, s32 deleteFlag) {
    if (pObj != NULL) {
        pObj->mVtable = lbl_803C954C;
        pObj->mpBaseVtable = lbl_803C954C + 8;
        // TODO(fork): R4 kept, the handle set's own vtable pointer (at 0x4C) is
        // what the compiler's inlined destructor stores in retail, and a
        // polymorphic base's vptr has no C++ spelling.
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
                    __destroy_arr(pObj->mHandles.mSoundHandles,
                                  (void*)__dt__Q34nw4r3snd11SoundHandleFv, 4,
                                  0xC);
                }

                if (&pObj->mpBaseVtable != NULL) {
                    pObj->mpBaseVtable = __vt__19RPSndAudioActorBase;
                    nw4r::ut::List_Remove(&RPSndAudioActorBase::getActorList(),
                                          &pObj->mpBaseVtable);
                    __dt__Q23EGG8DisposerFv(
                        reinterpret_cast<EGG::Disposer*>(&pObj->mpBaseVtable),
                        0);
                }
            }
        }

        if (deleteFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}
