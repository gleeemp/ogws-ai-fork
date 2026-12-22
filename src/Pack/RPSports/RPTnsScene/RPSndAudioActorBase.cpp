#include <types.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndFxSetup.h>

#include <egg/audio.h>
#include <nw4r/snd.h>

// Data left in the retail binary, not yet reproduced from source
// TODO(fork): mangled vtable kept: a class's vtable address has no C++ spelling outside
// the class's own constructor.
extern u8 __vt__19RPSndAudioActorBase[];         // Virtual function table
extern u8 sActorList__19RPSndAudioActorBase[];   // Actor list

// Declarations of the library functions this unit calls
extern "C" void List_Remove__Q24nw4r2utFPQ34nw4r2ut4ListPv(void* pList,
                                                          void* pObject);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__Q23EGG8DisposerFv(void* pDisposer, s32 flag);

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
 * @brief Configures the audio effects of the object's audio manager
 *
 * @param pObj Object
 * @param arg Effect set index
 */
extern "C" void fn_80214E40(Unk80214E40Obj* pObj, s32 arg) {
    switch (arg) {
    case 0: {
        RPSndAudioMgr* pAudio = pObj->mpAudioMgr;

        EGG::TAudioSound3DMgr<WPAD_MAX_CONTROLLERS>::TAudioSound3DMgrArg
            sndArg;
        sndArg.maxPrioReduction = 0x20;
        sndArg.interiorSize = 700.0f;
        sndArg.maxVolumeDistance = 60.0f;
        sndArg.unitDistance = 310.0f;
        pAudio->setParam3D(&sndArg);

        const nw4r::snd::FxReverbHi::ReverbHiParam* pReverb =
            EGG::AudioFxMgr::getDefaultFxReverbHi();

        pAudio = pObj->mpAudioMgr;
        if (nw4r::snd::detail::AxManager::GetInstance().GetOutputMode() ==
            nw4r::snd::OUTPUT_MODE_DPL2) {
            pAudio->setFxReverbHiDpl2(
                nw4r::snd::AUX_A,
                (const nw4r::snd::FxReverbHiDpl2::ReverbHiDpl2Param*)pReverb);
        } else {
            pAudio->setFxReverbHi(nw4r::snd::AUX_A, pReverb);
        }
        EGG::AudioFxMgr& rFx = *pObj->mpAudioMgr;
        const nw4r::snd::FxChorus::ChorusParam* pChorus =
            EGG::AudioFxMgr::getDefaultFxChorus();
        rFx.setFxChorus(nw4r::snd::AUX_B, pChorus);
        break;
    }
    default:
        return;
    }
}

/**
 * @brief Constructor
 *
 * @param pHandle Sound handle
 */
// TODO(fork): the constructor of nw4r::snd::SoundHandle is inline in its header, so
// the out-of-line copy retail keeps in this unit has no C++ spelling that pairs.
extern "C" Unk34nw4r3snd11SoundHandle* __ct__Q34nw4r3snd11SoundHandleFv(
    Unk34nw4r3snd11SoundHandle* pHandle) {

    pHandle->mpSound = NULL;

    return pHandle;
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
        // TODO(fork): R13 kept: this is the out-of-line copy of the base class's
        // inline destructor; only the compiler's own destructor body calls the base
        // destructor with flag 0, while a written base-destructor call passes -1.
        __dt__Q23EGG8DisposerFv(pActor, 0);

        if (flag > 0) {
            ::operator delete(pActor);
        }
    }

    return pActor;
}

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
        // TODO(fork): R13 kept: this is the out-of-line copy of RPSndAudioActorBase's
        // inline destructor; only the compiler's own destructor body calls the base
        // destructor with flag 0, while a written base-destructor call passes -1.
        __dt__Q23EGG8DisposerFv(pActor, 0);

        if (flag > 0) {
            ::operator delete(pActor);
        }
    }

    return pActor;
}
