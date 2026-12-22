// Behaviour-equivalent tier: builds the tennis scene's sound context - the
// sound objects of the players, the audio hook, the sound actor and the menu
// and resource holders - then clears the context's counters; written from the
// disassembly, certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80214F44.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022C4A4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232118.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023F968.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

// Functions of other units this routine calls.
extern "C" void fn_80216B64();
extern "C" void* fn_80240404(void* pObj);
extern "C" void* fn_80221664(void* pObj);
extern "C" Unk803C43E4* fn_8022D0EC(Unk803C43E4* pObj);
extern "C" u8* fn_80234488(u8* pThis);
extern "C" void* fn_80233274(void* pObj);

extern "C" void* lbl_804BF770;
extern "C" const f32 lbl_804C2338;

// The vtables the constructors store, named as the binary's map names them.
extern "C" char __vt__11Unk803C3860[];
extern "C" char lbl_803C3850[];
extern "C" char __vt__19RPSndAudioActorBase[];
extern "C" char lbl_803C3818[];
extern "C" char lbl_803C37B0[];

// Out-of-line members whose definitions live in other units. SoundHandle's
// constructor and destructor are inline in today's SDK header, so they are
// declared here only to pass retail's out-of-line addresses to
// __construct_array; the inline bodies are never emitted.
extern "C" void __ct__Q23EGG8DisposerFv(void* pObj);
extern "C" void __ct__Q34nw4r3snd11SoundHandleFv(
    nw4r::snd::SoundHandle* pHandle);
extern "C" void __dt__Q34nw4r3snd11SoundHandleFv(
    nw4r::snd::SoundHandle* pHandle);
extern "C" void __construct_array(void* pArray, void* pCtor, void* pDtor,
                                  s32 size, s32 count);

//! The 0x18-byte audio hook: a disposer object with this unit's two fields
struct Unk80214B64FxHook {
    void* mpVtable;            // at 0x0
    char unk04[0x10 - 0x04];    // at 0x4
    s32 mUnk10;                // at 0x10
    RPSndAudioMgr* mpAudioMgr; // at 0x14
};

//! The hook's vtable: the one slot this routine calls is its virtual at 0xC
struct Unk80214B64FxHookVtbl {
    char unk00[0xC];                             // at 0x0
    void (*vf0C)(Unk80214B64FxHook*, s32);       // at 0xC
};

//! The 0x64-byte sound actor: RPSndAudioActorBase and six sound handles
struct Unk8021633CSndActor {
    void* mpVtable;                    // at 0x0
    char unk04[0x10 - 0x04];            // at 0x4
    u8 mIsSilenced;                    // at 0x10
    char unk11[0x14 - 0x11];            // at 0x11
    u32 mWord14;                       // at 0x14
    char unk18[0x20 - 0x18];            // at 0x18
    RPSndMoveValueF32 mVolume;          // at 0x20
    void* mpVtable3C;                  // at 0x3C
    s32 mHandleCount;                  // at 0x40
    s32 mHandleUnkC;                   // at 0x44
    nw4r::snd::SoundHandle mHandles[6]; // at 0x48
    u32 mRemoteFlag;                   // at 0x60
};

/**
 * @brief Initializes the tennis scene context
 *
 * @param pObj Context object
 */
extern "C" void fn_80214B64(Unk803C3870* pObj) {
    fn_80216B64();
    pObj->mpUnk20 = lbl_804BF770;

    pObj->mpUnk30 = new Unk803C4B30();
    pObj->mpUnk14 = new Unk803C4658();

    void* pObj2C = ::operator new(0x34);
    if (pObj2C != NULL) {
        pObj2C = fn_80240404(pObj2C);
    }
    pObj->mpUnk2C = pObj2C;

    void* pObj18 = ::operator new(0x304);
    if (pObj18 != NULL) {
        pObj18 = fn_80221664(pObj18);
    }
    pObj->mppSndObject = (RPTnsSndObject**)pObj18;

    Unk803C43E4* pObj1C = (Unk803C43E4*)::operator new(0x28);
    if (pObj1C != NULL) {
        pObj1C = fn_8022D0EC(pObj1C);
    }
    pObj->mpUnk1C = pObj1C;

    RPSndAudioMgr::instance()->configureMiniGame(2);

    Unk80214B64FxHook* pFx = (Unk80214B64FxHook*)::operator new(0x18);
    if (pFx != NULL) {
        __ct__Q23EGG8DisposerFv(pFx);
        pFx->mpVtable = __vt__11Unk803C3860;
        pFx->mpAudioMgr = RPSndAudioMgr::instance();
        pFx->mUnk10 = -1;
        pFx->mpVtable = lbl_803C3850;
    }
    pObj->mpUnk38 = pFx;

    ((Unk80214B64FxHookVtbl*)pFx->mpVtable)->vf0C(pFx, 0);

    Unk8021633CSndActor* pSndActor =
        (Unk8021633CSndActor*)::operator new(0x64);
    if (pSndActor != NULL) {
        __ct__Q23EGG8DisposerFv(pSndActor);
        pSndActor->mpVtable = __vt__19RPSndAudioActorBase;
        new (&pSndActor->mVolume) RPSndMoveValueF32();
        pSndActor->mIsSilenced = false;
        pSndActor->mWord14 = 1;
        nw4r::ut::List_Append(&RPSndAudioActorBase::getActorList(), pSndActor);

        pSndActor->mpVtable3C = lbl_803C3818;
        __construct_array(&pSndActor->mHandles[0],
                          (void*)__ct__Q34nw4r3snd11SoundHandleFv,
                          (void*)__dt__Q34nw4r3snd11SoundHandleFv, 4, 6);
        pSndActor->mHandleCount = 6;
        pSndActor->mHandleUnkC = 6;
        pSndActor->mpVtable = lbl_803C37B0;
        pSndActor->mpVtable3C = lbl_803C37B0 + 0x24;
    }
    pObj->mpUnk3C = pSndActor;

    u8* pObj24 = (u8*)::operator new(0x1b8);
    if (pObj24 != NULL) {
        pObj24 = fn_80234488(pObj24);
    }
    pObj->mpInfoHolder = (RPTnsSndInfoHolder*)pObj24;

    void* pObj28 = ::operator new(0x50);
    if (pObj28 != NULL) {
        pObj28 = fn_80233274(pObj28);
    }
    pObj->mpUnk28 = pObj28;

    RPUtlGameResourceMgr::create();

    f32 value = lbl_804C2338;
    pObj->mUnk08 = 0;
    pObj->mUnk04 = value;
    pObj->mUnk0C = 0;
}
