#include <types.h>

#include <egg/audio.h>
#include <nw4r/snd.h>

// Data left in the retail binary, not yet reproduced from source
// TODO(fork): mangled vtable kept: a class's vtable address has no C++ spelling outside
// the class's own constructor.
extern u8 __vt__19RPSndAudioActorBase[];         // Virtual function table
extern u8 sActorList__19RPSndAudioActorBase[];   // Actor list
extern "C" const f32 lbl_804C2340;
extern "C" const f32 lbl_804C2344;
extern "C" const f32 lbl_804C2348;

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
            ::operator delete(pActor);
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
            ::operator delete(pActor);
        }
    }

    return pActor;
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
 * @brief Light value given to each of the audio manager's effect slots
 */
struct UnkTnsLightValue { // fabricated
    s32 m00; // offset 0x0, size 0x4
    f32 m04; // offset 0x4, size 0x4
    f32 m08; // offset 0x8, size 0x4
    f32 m0C; // offset 0xC, size 0x4
};

/**
 * @brief Configures the audio effects of the object's audio manager
 *
 * @param pObj Object
 * @param arg Effect set index
 */
extern "C" void fn_80214E40(u8* pObj, s32 arg) {
    switch (arg) {
    case 0: {
        u8* pAudio = *(u8**)(pObj + 0x14);

        UnkTnsLightValue value;
        value.m00 = 0x20;
        value.m04 = lbl_804C2340;
        value.m08 = lbl_804C2344;
        value.m0C = lbl_804C2348;

        *(s32*)(pAudio + 0x6C8) = value.m00;
        *(f32*)(pAudio + 0x788) = value.m04;
        *(f32*)(pAudio + 0x78C) = value.m08;
        *(f32*)(pAudio + 0x790) = value.m0C;
        *(s32*)(pAudio + 0x6F0) = value.m00;
        *(f32*)(pAudio + 0x7C4) = value.m04;
        *(f32*)(pAudio + 0x7C8) = value.m08;
        *(f32*)(pAudio + 0x7CC) = value.m0C;
        *(s32*)(pAudio + 0x718) = value.m00;
        *(f32*)(pAudio + 0x800) = value.m04;
        *(f32*)(pAudio + 0x804) = value.m08;
        *(f32*)(pAudio + 0x808) = value.m0C;
        *(s32*)(pAudio + 0x740) = value.m00;
        *(f32*)(pAudio + 0x83C) = value.m04;
        *(f32*)(pAudio + 0x840) = value.m08;
        *(f32*)(pAudio + 0x844) = value.m0C;

        u8* pAudio2;
        const nw4r::snd::FxReverbHi::ReverbHiParam* pReverb =
            EGG::AudioFxMgr::getDefaultFxReverbHi();
        pAudio2 = *(u8**)(pObj + 0x14);

        if (nw4r::snd::detail::AxManager::GetInstance().GetOutputMode() ==
            nw4r::snd::OUTPUT_MODE_DPL2) {
            ((EGG::AudioFxMgr*)(pAudio2 + 0x854))
                ->setFxReverbHiDpl2(
                    nw4r::snd::AUX_A,
                    (const nw4r::snd::FxReverbHiDpl2::ReverbHiDpl2Param*)
                        pReverb);
        } else {
            ((EGG::AudioFxMgr*)(pAudio2 + 0x854))
                ->setFxReverbHi(nw4r::snd::AUX_A, pReverb);
        }
        EGG::AudioFxMgr* pFx = (EGG::AudioFxMgr*)(*(u8**)(pObj + 0x14) + 0x854);
        const nw4r::snd::FxChorus::ChorusParam* pChorus =
            EGG::AudioFxMgr::getDefaultFxChorus();
        pFx->setFxChorus(nw4r::snd::AUX_B, pChorus);
        break;
    }
    default:
        return;
    }
}
