#include <Pack/RPSports/RPTnsScene.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80214F44.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022C4A4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232118.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023F968.h>
#include <Pack/RPSports/RPSportsCommon/Unk803C3860.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

// Declarations of functions defined in other units
extern "C" void fn_80216B64();
extern "C" void* fn_80240404(void* pObj);
extern "C" void* fn_80221664(void* pObj);
extern "C" Unk803C43E4* fn_8022D0EC(Unk803C43E4* pObj);
extern "C" u8* fn_80234488(u8* pThis);
extern "C" void* fn_80233274(void* pObj);

extern "C" void* lbl_804BF770;

/**
 * @brief Sound hook object created by this unit
 */
class Unk80214B64FxHook : public Unk803C3860 {
public:
    Unk80214B64FxHook() {
        mpAudioMgr = RPSndAudioMgr::instance();
        mUnk10 = -1;
    }

    virtual void vf0C(s32) {}

public:
    s32 mUnk10;                // at 0x10
    RPSndAudioMgr* mpAudioMgr; // at 0x14
};

/**
 * @brief Sound actor constructed by this unit
 */
class Unk8021633CSndActor : public RPSndAudioActorBase,
                            public TRPSndAudioHandles<6> {
public:
    Unk8021633CSndActor(u32 arg0)
        : RPSndAudioActorBase(arg0), TRPSndAudioHandles<6>() {}

    virtual void stopSound(u32, int) {}
    virtual void stopSound(unsigned int, int) {}
    virtual void stopSound(const char*, int) {}
    virtual void stopAllSound(int) {}
    virtual void setActorVolume(f32, int) {}
    virtual void update() {}

public:
    u32 mRemoteFlag; // at 0x60
};

/**
 * @brief Initializes the tennis scene context
 *
 * @param pObj Context object
 */
// TODO(fork): 94.83% inlining: retail keeps the base vtable store before the
// hook fields and uses r0 for the handle count constant; ours drops the store.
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

    Unk80214B64FxHook* pFx = new Unk80214B64FxHook();
    pObj->mpUnk38 = pFx;
    pFx->vf0C(0);

    Unk8021633CSndActor* pSndActor = new Unk8021633CSndActor(1);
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

    f32 value = 0.97f;
    pObj->mUnk08 = 0;
    pObj->mUnk04 = value;
    pObj->mUnk0C = 0;
}
