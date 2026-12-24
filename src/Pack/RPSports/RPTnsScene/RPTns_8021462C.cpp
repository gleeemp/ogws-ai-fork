// The order of these two matters: the vtables come out in reverse order of
// their classes, and retail has the setup's before RPSndAudioActorBase's
#include <Pack/RPSports/RPTnsScene/RPTns_80214F44.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80234488.h>
#include <Pack/RPSports/RPTnsScene/RPTnsSndFxSetup.h>

#include <Pack/RPSports/RPTnsScene.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80221664.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022C4A4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232118.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023F968.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPKernel/RPSysEffectCreator.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

#include <egg/audio.h>
#include <egg/core/eggController.h>
#include <nw4r/snd.h>

//! @brief The context object of the running tennis scene
Unk803C3870* lbl_804BF768;

// Declarations of functions defined in other units
extern "C" void fn_8023F660(void* pObj);
extern "C" void fn_80231C54(void* pObj);
extern "C" void fn_80232E70(void* pObj);
extern "C" void fn_8022CBB0(void* pObj);
extern "C" void fn_80220E44(void* pObj);
extern "C" void fn_8024037C(void* pObj);
extern "C" void fn_80234278(void* pObj);
extern "C" void fn_8022CC68(void* pObj);
extern "C" void fn_80220E98(void* pObj);
extern "C" void fn_80232EF4(void* pObj);
extern "C" void fn_802320C0(void* pObj);
extern "C" void fn_802331B4(void* pObj);
extern "C" void fn_8022CECC(void* pObj);
extern "C" void fn_802342C4(void* pObj);
extern "C" void fn_80220F88(void* pObj);
extern "C" void fn_8023F870(void* pObj);
extern "C" void fn_801C8138(void* pObj);
extern "C" void fn_80232248(void* pObj);
extern "C" void fn_802210D0(void* pObj);
extern "C" void fn_8022D08C(void* pObj);
extern "C" void fn_80233218(void* pObj);
extern "C" void fn_8023F8EC(void* pObj);
extern "C" void fn_80232118(void* pObj);
extern "C" void fn_80234280(void* pObj);
extern "C" void fn_80232088(void* pObj);
extern "C" void fn_8023F7F4(void* pObj);
extern "C" void fn_80232F78(void* pObj);
extern "C" void fn_8022CCF0(void* pObj);
extern "C" void fn_80220EEC(void* pObj);
extern "C" void fn_8023F778(void* pObj);
extern "C" void fn_80232D68(void* pObj);
extern "C" void fn_8022CB50(void* pObj);
extern "C" void fn_80220DF0(void* pObj);
extern "C" void fn_80232050(void* pObj);
extern "C" void fn_80232DEC(void* pObj);
extern "C" void fn_80216810(Unk803C38C8* pState);
extern "C" void fn_80216B20();
extern "C" void fn_80216B64();
extern "C" void* fn_80240404(void* pObj);
extern "C" Unk803C43E4* fn_8022D0EC(Unk803C43E4* pObj);

extern "C" u32 OSGetTick();
extern "C" u32 lbl_804BF678;
extern "C" u32 lbl_804BF67C;
extern "C" RPSportsBaseScene* lbl_804BF730;
extern "C" Unk803C38C8* lbl_804BF770;

static const char* sMessageName = "sports_message.bmg";

/**
 * @brief Sound actor of the tennis scene, six handles
 */
class RPTnsSoundActor : public TRPSndActor<4, 2> {
public:
    RPTnsSoundActor() : TRPSndActor<4, 2>(1) {}
    virtual ~RPTnsSoundActor() {} // at 0x8
};

/**
 * @brief Creates the context object of the tennis scene
 */
extern "C" void fn_80215000() {
    lbl_804BF768 = new Unk803C3870();
}

/**
 * @brief Destroys the context object of the tennis scene
 */
extern "C" void fn_80214FBC() {
    delete lbl_804BF768;
    lbl_804BF768 = NULL;
}

/**
 * @brief Deletes the context object of the tennis scene
 *
 * RPSndAudioMgr tears the scene's archive down before the game resources go, and
 * fn_80216B20 releases the object the scene manages; RP_DEBUG_STUB_2's destructor
 * runs last, as the base class's.
 */
Unk803C3870::~Unk803C3870() {
    RPSndAudioMgr::instance()->changeScene();
    RPUtlGameResourceMgr::destroy();
    fn_80216B20();
}

/**
 * @brief Configures the 3D sound range and the audio effects
 *
 * @param type Effect set
 */
void RPTnsSndFxSetup::setFx(s32 type) {
    switch (type) {
    case 0: {
        RPSndAudioMgr* pAudio = mpAudioMgr;

        EGG::TAudioSound3DMgr<WPAD_MAX_CONTROLLERS>::TAudioSound3DMgrArg
            sndArg;
        sndArg.maxPrioReduction = 0x20;
        sndArg.interiorSize = 700.0f;
        sndArg.maxVolumeDistance = 60.0f;
        sndArg.unitDistance = 310.0f;
        pAudio->setParam3D(&sndArg);

        const nw4r::snd::FxReverbHi::ReverbHiParam* pReverb =
            EGG::AudioFxMgr::getDefaultFxReverbHi();

        pAudio = mpAudioMgr;
        if (nw4r::snd::detail::AxManager::GetInstance().GetOutputMode() ==
            nw4r::snd::OUTPUT_MODE_DPL2) {
            pAudio->setFxReverbHiDpl2(
                nw4r::snd::AUX_A,
                (const nw4r::snd::FxReverbHiDpl2::ReverbHiDpl2Param*)pReverb);
        } else {
            pAudio->setFxReverbHi(nw4r::snd::AUX_A, pReverb);
        }
        EGG::AudioFxMgr& rFx = *mpAudioMgr;
        const nw4r::snd::FxChorus::ChorusParam* pChorus =
            EGG::AudioFxMgr::getDefaultFxChorus();
        rFx.setFxChorus(nw4r::snd::AUX_B, pChorus);
        break;
    }
    default:
        return;
    }
}

// TODO(fork): the unit is identical to retail except for the place of 1.0f in
// .sdata2: retail's pool has it between 0.97f and setFx's 700.0f, so retail uses
// it here or in a function the linker dropped after this one.
/**
 * @brief Initializes the tennis scene context
 *
 * @param pObj Context object
 */
extern "C" void fn_80214B64(Unk803C3870* pObj) {
    fn_80216B64();
    pObj->mpState = lbl_804BF770;

    pObj->mpUnk30 = new Unk803C4B30();
    pObj->mpUnk14 = new Unk803C4658();

    void* pObj2C = ::operator new(0x34);
    if (pObj2C != NULL) {
        pObj2C = fn_80240404(pObj2C);
    }
    pObj->mpUnk2C = pObj2C;

    pObj->mppSndObject = (RPTnsSndObject**)new Unk803C40A8();

    Unk803C43E4* pObj1C = (Unk803C43E4*)::operator new(0x28);
    if (pObj1C != NULL) {
        pObj1C = fn_8022D0EC(pObj1C);
    }
    pObj->mpUnk1C = pObj1C;

    RPSndAudioMgr::instance()->configureMiniGame(2);

    RPTnsSndFxSetup* pFx = new RPTnsSndFxSetup();
    pObj->mpUnk38 = pFx;
    pFx->setFx(0);

    RPTnsSoundActor* pSndActor = new RPTnsSoundActor();
    pObj->mpUnk3C = pSndActor;

    Unk803C475C* pStateMgr = new Unk803C475C();
    pObj->mpInfoHolder = (RPTnsSndInfoHolder*)pStateMgr;

    Unk803C46B0* pObj28 = new Unk803C46B0();
    pObj->mpUnk28 = pObj28;

    RPUtlGameResourceMgr::create();

    f32 value = 0.97f;
    pObj->mUnk08 = 0;
    pObj->mUnk04 = value;
    pObj->mUnk0C = 0;
}

/**
 * @brief Object holding two listener matrix sources
 */
struct Unk8021463CMtx {
    u8 pad_00[0x8];           // at 0x0
    nw4r::math::MTX34* mpMtx; // at 0x8
};

struct Unk8021463CHolder {
    u8 pad_00[0x18];        // at 0x0
    Unk8021463CMtx* mpMtx0; // at 0x18
    Unk8021463CMtx* mpMtx1; // at 0x1C
};

/**
 * @brief Sets one audio listener matrix if its camera slot is live
 */
static inline void SetListenerMatrix(RPSndAudioMgr* pMgr, s32 camNum,
                                     const nw4r::math::MTX34& rMtx) {
    if (pMgr->mCameraCount > camNum) {
        pMgr->setListenerMatrix(camNum, rMtx);
    }
}

/**
 * @brief Initializes the sound system
 *
 * @param pObj Object
 */
extern "C" void fn_80214AC8(Unk803C3870* pObj) {
    const char* pName;
    switch (pObj->mpState->mUnk20) {
    case 1:
        pName = "tns_Field_b.carc";
        break;
    case 0:
        pName = "tns_Field_a.carc";
        break;
    }
    RPUtlGameResourceMgr::instance()->init(pName);
    RPSndAudioMgr::instance()->attachArchive("rp_Tns_sound.brsar", false, NULL);
    RPSndAudioMgr::instance()->loadGroup(0u);
}

/**
 * @brief Loads the effect resources
 *
 * @param pObj Object
 */
extern "C" void fn_80214A08(Unk803C3870* pObj) {
    RPUtlGameResourceMgr* pMgr = RPUtlGameResourceMgr::instance();
    void* pRes1 = pMgr->getFile("effect/sports_tennis.breff", 0);
    void* pRes2 = pMgr->getFile("effect/sports_tennis.breft", 0);
    lbl_804BF730->getEffectCreator()->setEffectResource(pRes1, pRes2);
    pObj->mpMessage = lbl_804BF730->mpMessage;
    fn_80232248(pObj->mpUnk14);
    fn_802210D0(pObj->mppSndObject);
    fn_8022D08C(pObj->mpUnk1C);
    fn_80233218(pObj->mpUnk28);
    fn_8023F8EC(pObj->mpUnk30);
    fn_80232118(pObj->mpUnk14);
}

/**
 * @brief Initializes the random seed and all sub objects
 *
 * @param pObj Object
 */
extern "C" void fn_80214978(Unk803C3870* pObj) {
    u32 tick;
    do {
        tick = OSGetTick();
        lbl_804BF678 = tick;
    } while (tick == 0);
    do {
        tick = OSGetTick();
        lbl_804BF67C = tick;
    } while (tick == 0);
    pObj->mUnk10 = 0;
    fn_80216810(pObj->mpState);
    fn_802320C0(pObj->mpUnk14);
    fn_802331B4(pObj->mpUnk28);
    fn_8022CECC(pObj->mpUnk1C);
    fn_802342C4(pObj->mpInfoHolder);
    fn_80220F88(pObj->mppSndObject);
    fn_8023F870(pObj->mpUnk30);
    fn_801C8138(pObj->mpUnk2C);
}

/**
 * @brief Feeds the generator from the held buttons and steps this object's timers and sub objects
 *
 * @param pObj Object
 */
extern "C" void fn_80214884(Unk803C3870* pObj) {
    int i = 3;

    do {
        u32 hold = EGG::CoreControllerMgr::instance()
                       ->getNthController(i)
                       ->getCoreStatus()
                       ->getHold();
        if ((hold & 0xF0F) != 0) {
            lbl_804BF678 = lbl_804BF678 * 0x41C64E6D + 0x3039;
            if ((lbl_804BF67C & 1) != 0) {
                lbl_804BF67C ^= 0x11020;
            }
            lbl_804BF67C >>= 1;
        }
    } while (--i >= 0);

    fn_80234280(pObj->mpInfoHolder);
    fn_80232088(pObj->mpUnk14);

    if (pObj->mUnk0C > 0) {
        pObj->mUnk08 = pObj->mUnk0C + 1;
        pObj->mUnk0C = 0;
    }

    if (--pObj->mUnk08 <= 0) {
        pObj->mUnk08 = 0;
        fn_8023F7F4(pObj->mpUnk30);
        fn_80232F78(pObj->mpUnk28);
        fn_8022CCF0(pObj->mpUnk1C);
        fn_80220EEC(pObj->mppSndObject);
    }
}

/**
 * @brief Releases this object's resources when its counter runs out
 *
 * @param pObj Object
 */
extern "C" void fn_80214838(Unk803C3870* pObj) {
    if (pObj->mUnk08 <= 0) {
        fn_8022CC68(pObj->mpUnk1C);
        fn_80220E98(pObj->mppSndObject);
        fn_80232EF4(pObj->mpUnk28);
    }
}

/**
 * @brief Releases this object's resources when its counter runs out
 *
 * @param pObj Object
 */
extern "C" void fn_802147DC(Unk803C3870* pObj) {
    if (pObj->mUnk08 <= 0) {
        fn_80232E70(pObj->mpUnk28);
        fn_8022CBB0(pObj->mpUnk1C);
        fn_80220E44(pObj->mppSndObject);
        fn_8024037C(pObj->mpUnk2C);
        fn_80234278(pObj->mpInfoHolder);
    }
}

extern "C" void fn_8021463C(Unk803C3870* pObj) {
    fn_8023F778(pObj->mpUnk30);
    fn_80232D68(pObj->mpUnk28);
    fn_8022CB50(pObj->mpUnk1C);
    fn_80220DF0(pObj->mppSndObject);
    fn_80232050(pObj->mpUnk14);
    fn_80232DEC(pObj->mpUnk28);

    SetListenerMatrix(RPSndAudioMgr::instance(), 0,
                      *((Unk8021463CHolder*)pObj->mpUnk14)->mpMtx0->mpMtx);
    SetListenerMatrix(RPSndAudioMgr::instance(), 1,
                      *((Unk8021463CHolder*)pObj->mpUnk14)->mpMtx1->mpMtx);
}

/**
 * @brief Forwards the object at offset 0x14 to its handler
 *
 * @param pObj Object
 */
extern "C" void fn_80214634(Unk803C3870* pObj) {
    fn_80231C54(pObj->mpUnk14);
}

/**
 * @brief Forwards the object at offset 0x30 to its handler
 *
 * @param pObj Object
 */
extern "C" void fn_8021462C(Unk803C3870* pObj) {
    fn_8023F660(pObj->mpUnk30);
}
