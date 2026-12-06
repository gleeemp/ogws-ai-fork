#include <types.h>

// Data left in the retail binary, not yet reproduced from source
extern u8 __vt__19RPSndAudioActorBase[];         // Virtual function table
extern u8 sActorList__19RPSndAudioActorBase[];   // Actor list

// Declarations of the library functions this unit calls
extern "C" void List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(void* pList,
                                                          void* pObject);
extern "C" void __dt__Q23EGG8DisposerFv(void* pDisposer, s32 flag);
extern "C" void __dl__FPv(void* pBlock);

/**
 * @brief Object operated on by this unit
 */
struct Unk19RPSndAudioActorBase {
    void** ppVtbl; // offset 0x0, size 0x4
};

/**
 * @brief Sound handle, as seen by this unit
 */
struct Unk34nw4r3snd11SoundHandle {
    void* mpSound; // offset 0x0, size 0x4
};

/**
 * @brief Destroys an audio actor
 *
 * @param pActor Audio actor
 * @param flag Destruction flag
 */
extern "C" Unk19RPSndAudioActorBase* fn_80214D64(
    Unk19RPSndAudioActorBase* pActor, s32 flag) {

    if (pActor != NULL) {
        pActor->ppVtbl = (void**)__vt__19RPSndAudioActorBase;
        List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(
            sActorList__19RPSndAudioActorBase, pActor);
        __dt__Q23EGG8DisposerFv(pActor, 0);

        if (flag > 0) {
            __dl__FPv(pActor);
        }
    }

    return pActor;
}

/**
 * @brief Destroys a base audio actor
 *
 * @param pActor Audio actor
 * @param flag Destruction flag
 */
extern "C" Unk19RPSndAudioActorBase* fn_80214DDC(
    Unk19RPSndAudioActorBase* pActor, s32 flag) {

    if (pActor != NULL) {
        __dt__Q23EGG8DisposerFv(pActor, 0);

        if (flag > 0) {
            __dl__FPv(pActor);
        }
    }

    return pActor;
}

/**
 * @brief Constructor
 *
 * @param pHandle Sound handle
 */
extern "C" Unk34nw4r3snd11SoundHandle* __ct__Q34nw4r3snd11SoundHandleFv(
    Unk34nw4r3snd11SoundHandle* pHandle) {

    pHandle->mpSound = NULL;

    return pHandle;
}
