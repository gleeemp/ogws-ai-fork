// Behaviour-equivalent tier: the golfer's construction routine, written from
// the disassembly; certified by equiv_test, not by bytes.
#include <types.h>

#include <Pack/RPAudio/RPSndMoveParam.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayer.h>

extern "C" void __ct__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pThis);
extern "C" void __ct__Q23EGG8DisposerFv(void* pThis);
extern "C" RPGolPlayerAction* fn_802B4D48(RPGolPlayerAction* pThis);

//! @brief The virtuals the unit's symbol map does not name, laid out as
//! `.data` so it is read at its own address (see the TODO on the actor)
struct FakeVtbl {
    void* entries[0x10 / 4];
};

extern "C" FakeVtbl lbl_803C7DA0_stub;
extern "C" FakeVtbl lbl_803C7D90_stub;
extern "C" FakeVtbl lbl_803C7D28_stub;

extern "C" nw4r::ut::List sActorList__19RPSndAudioActorBase;

extern "C" RPGolPlayer* fn_802A0CB8(RPGolPlayer* pThis) {
    __ct__15RP_DEBUG_STUB_1Fv(pThis);
    *(void**)pThis = (u8*)lbl_803C7DA0_stub.entries;

    RPGolPlayerAction* pAction = (RPGolPlayerAction*)::operator new(0x1C0);
    if (pAction != NULL) {
        pAction = fn_802B4D48(pAction);
    }
    pThis->mpUnk8C = (RPGolPlayerUnk8C*)pAction;


    // TODO(fork): the actor's two vtables. The unit's data source gives each
    // every-virtual-the-same entry (its class has no destructor), so they are
    // named `lbl_803C7D90` / `lbl_803C7D28` there and the harness places the
    // candidate's own copy of that object; as `__vt__...` it is a different
    // object of other bytes, and an `asm(".set ...")` alias is not compiled.
    RPGolPlayerSoundActor* pActor =
        (RPGolPlayerSoundActor*)::operator new(0x74);
    if (pActor != NULL) {
        __ct__Q23EGG8DisposerFv(pActor);
        *(void**)pActor = (u8*)lbl_803C7D90_stub.entries;
        new (&pActor->mVolume) RPSndMoveValueF32();
        pActor->mIsSilenced = false;
        pActor->WORD_0x14 = 1;
        nw4r::ut::List_Append(&sActorList__19RPSndAudioActorBase, pActor);

        *(void**)((u8*)pActor + 0x3C) = (u8*)lbl_803C7D90_stub.entries;
        nw4r::snd::SoundHandle* pHandle =
            (nw4r::snd::SoundHandle*)pActor->mHandles.mSoundHandles;
        for (int i = 0; i < 10; i++) {
            new (&pHandle[i]) nw4r::snd::SoundHandle();
        }
        pActor->getHandleCount() = 10;
        pActor->getHandleUnkC() = 10;
        *(void**)pActor = (u8*)lbl_803C7D28_stub.entries;
        *(void**)((u8*)pActor + 0x3C) = (u8*)lbl_803C7D28_stub.entries + 0x24;
    }
    pThis->mpUnkC4 = (RPGolPlayerAction*)pActor;

    *((u8*)pThis + 0xC8) = false;
    return pThis;
}
