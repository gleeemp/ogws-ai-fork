// Behaviour-equivalent tier: releases a baseball sound object whose sound actor
// owns an array of eight sound handles. It points the object's vtables at the
// actor's classes, stops the sounds of every sound player of the archive
// player, destroys the handle array, unlinks the actor from the sound actor
// list, runs the disposer, and frees the object when asked to.
#include <types.h>

extern "C" void StopAllSound__Q34nw4r3snd11SoundPlayerFi(void* pPlayer,
                                                        int arg);
extern "C" void* GetSoundPlayer__Q34nw4r3snd18SoundArchivePlayerFUl(void* pPlayer,
                                                                    u32 idx);
extern "C" void __destroy_arr(void* pArray, void* pDtor, int size, int count);
extern "C" void __dt__Q34nw4r3snd11SoundHandleFv(void* pHandle, int freeFlag);
extern "C" void __dt__Q23EGG8DisposerFv(void* pObj, int freeFlag);
extern "C" void List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(void* pList,
                                                          void* pObj);

extern "C" u8 lbl_803C3E14[];
extern "C" u8 __vt__19RPSndAudioActorBase[];
extern "C" u8 sActorList__19RPSndAudioActorBase[];
extern "C" void* spSoundArchivePlayer__12RPSndUtility;

/**
 * @brief Handle array embedded in the sound actor
 */
struct Unk80256264Handles {
    void* mVtbl;       // at 0x0
    u32 mCount;        // at 0x4
    u32 mUnkC;         // at 0x8
    u8 mHandles[0x20]; // at 0xC
};

/**
 * @brief Sound actor embedded in the object
 */
struct Unk80256264Actor {
    void* mVtbl;                 // at 0x0
    u8 pad_04[0x38];             // at 0x4
    Unk80256264Handles mHandles; // at 0x3C
};

/**
 * @brief Object of this unit, with the sound actor at 0x10
 */
struct Unk80256264 {
    u8 pad_00[0x10];      // at 0x0
    Unk80256264Actor mActor; // at 0x10
    void* mVtbl;             // at 0x78
};

/**
 * @brief Destroys and optionally frees the sound object
 *
 * @param pArg Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_80256264(void* pArg, int freeFlag) {
    Unk80256264* pObj = (Unk80256264*)pArg;

    if (pObj != NULL) {
        pObj->mVtbl = lbl_803C3E14;
        pObj->mActor.mVtbl = lbl_803C3E14 + 8;
        pObj->mActor.mHandles.mVtbl = lbl_803C3E14 + 0x2C;

        for (u32 i = 0;
             i < *(u32*)((u8*)spSoundArchivePlayer__12RPSndUtility + 0x30);
             i++) {
            StopAllSound__Q34nw4r3snd11SoundPlayerFi(
                GetSoundPlayer__Q34nw4r3snd18SoundArchivePlayerFUl(
                    spSoundArchivePlayer__12RPSndUtility, i),
                0);
        }

        pObj->mActor.mHandles.mCount = 0;
        pObj->mActor.mHandles.mUnkC = 0;
        __destroy_arr(pObj->mActor.mHandles.mHandles,
                      (void*)__dt__Q34nw4r3snd11SoundHandleFv, 4, 8);

        pObj->mActor.mVtbl = __vt__19RPSndAudioActorBase;
        List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(sActorList__19RPSndAudioActorBase,
                                                  &pObj->mActor);
        __dt__Q23EGG8DisposerFv(&pObj->mActor, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pArg;
}
