#include <Pack/RPAudio/RPSndFxSetup.h>
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPBsbScene/RPBsbEnvironment.h>
#include <Pack/RPSports/RPBsbScene/RPBsbScene.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8027A510.h>
#include <Pack/RPUtility/RPUtlShadowDrawer.h>

#include <egg/audio/eggAudioFxMgr.h>
#include <egg/core/eggDisposer.h>
#include <egg/core/eggScene.h>
#include <nw4r/snd.h>

// Extern Functions
extern "C" void fn_801BFAF0();
extern "C" void fn_801BFB4C();
extern "C" int fn_801BFBA8();
extern "C" void fn_801BFC5C();
extern "C" void fn_801BFCB0(void* pArg);
extern "C" void fn_801BFD00(void* pRoot, void* pArg);
extern "C" void fn_801BFD48(void* pObj, u32 mask, int value);
extern "C" void* fn_801C15D4(void* pObj, const char* pName, int arg);
extern "C" void fn_801BFAE4();
extern "C" void fn_801C16CC();
extern "C" void fn_80285634();
extern "C" void fn_801C161C(void* pObj);
extern "C" void fn_801C1654(void* pObj);
extern "C" void fn_80284870(u8* pDst, RPBsbEnvironment* pSrc);

extern "C" void fn_801BFD44(void* pObj, const char* pName);
extern "C" void fn_80285678();
extern "C" void fn_801C1710();

// Extern Data
extern RPUtlShadowDrawer lbl_804A4508;
extern RPBsbEnvironment* lbl_804BF840;
extern void* lbl_804BF698;

static const char* sBreffName = "effect/sports_baseball.breff";
static const char* sBreftName = "effect/sports_baseball.breft";

/**
 * @brief Callback object registered in lbl_804BF840, camera matrices at 0xB0
 */
struct Unk8024E3F0Callback {
    u8 pad00[0xB0];              // at 0x00
    nw4r::math::MTX34* mpMtx0;   // at 0xB0
    nw4r::math::MTX34* mpMtx1;   // at 0xB4
};

/**
 * @brief Audio manager view, camera count at 0x850
 */
struct Unk8024E3F0Mgr {
    u8 pad00[0x850];  // at 0x00
    s32 mCameraCount; // at 0x850
};

/**
 * @brief Updates the objects and sets the audio listener matrices
 */
static inline void SetAudioListenerMatrix(RPSndAudioMgr* pMgr, s32 camNum,
                                          const nw4r::math::MTX34& rMtx) {
    if (((Unk8024E3F0Mgr*)pMgr)->mCameraCount > camNum) {
        pMgr->setListenerMatrix(camNum, rMtx);
    }
}

/**
 * @brief Sound range and effects of the baseball scene
 */
class RPBsbSndFxSetup : public RPSndFxSetup {
public:
    virtual void setFx(s32 type); // at 0xC
};

/**
 * @brief Destroys the scene and frees it when requested
 *
 * The deleting destructor the compiler writes for the class: the body is its
 * base classes', and the wrapper frees the object when the flag asks for it.
 */
RPBsbScene::~RPBsbScene() {}

/**
 * @brief Sets the 3D sound range and the effects
 *
 * @param type Effect set
 */
void RPBsbSndFxSetup::setFx(s32 type) {
    switch (type) {
    case 0: {
        RPSndAudioMgr* pAudio = mpAudioMgr;

        EGG::TAudioSound3DMgr<WPAD_MAX_CONTROLLERS>::TAudioSound3DMgrArg
            sndArg;
        sndArg.maxPrioReduction = 0x20;
        sndArg.interiorSize = 1000.0f;
        sndArg.maxVolumeDistance = 100.0f;
        sndArg.unitDistance = 440.0f;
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

/**
 * @brief Creates the callback and sets up the sound and effects
 */
void RPBsbScene::OnConfigure() {
    fn_80285678();
    lbl_804BF840->create();

    mpUnk9C = new Unk803C17F8();
    fn_801BFD44(mpUnk9C, "root ( RPBsbScene )");

    mpUnkA0 = new Unk8027A510Obj();
    mpUnkA0->create();

    fn_801C1710();
    RPSndAudioMgr::instance()->configureMiniGame(1);

    RPBsbSndFxSetup* pFx = new RPBsbSndFxSetup();
    mpUnkA4 = pFx;
    pFx->setFx(0);
}

// TODO(fork): 95.69% registers: pObj and the sound manager hold r29/r31 in retail,
// the other way round here; the loads that precede the first call are ordered differently.
/**
 * @brief Initializes the sound and effect resources of the match
 */
void RPBsbScene::OnLoadResource() {
    void* pSndMgr = lbl_804BF698;

    fn_801C1654(pSndMgr);
    fn_801C161C(pSndMgr);
    RPSndAudioMgr::instance()->attachArchive("rp_Bsb_sound.brsar", false, NULL);
    RPSndAudioMgr::instance()->loadGroup(0u, NULL, 0);
    lbl_804BF840->init();
    mpUnkA0->init();
    getEffectCreator()->setEffectResource(fn_801C15D4(pSndMgr, sBreffName, 0),
                                          fn_801C15D4(pSndMgr, sBreftName, 0));
}

/**
 * @brief Updates the field and its shadow
 */
void RPBsbScene::OnReset() {
    u8 sp8[0x20];

    fn_801BFD00(this, mpUnk9C);
    RPBsbEnvironment* pEnv = lbl_804BF840;
    fn_80284870(sp8, pEnv);
    fn_801BFCB0(sp8);
    fn_801BFC5C();
    mpUnkA0->reset();
    fn_801BFD48(mpUnkA0, 0x4000, 0);
    pEnv->reset();
    fn_801BFD48(&static_cast<Unk803C17F8&>(*pEnv), 0x3FFD, 0);
}

void RPBsbScene::OnCalculate() {
    fn_801BFBA8();

    Unk8024E3F0Callback* pCallback = (Unk8024E3F0Callback*)lbl_804BF840;

    SetAudioListenerMatrix(RPSndAudioMgr::instance(), 0, *((Unk8024E3F0Callback*)lbl_804BF840)->mpMtx0);
    SetAudioListenerMatrix(RPSndAudioMgr::instance(), 1, *pCallback->mpMtx1);
}

/**
 * @brief Initializes the shadow matrix
 */
void RPBsbScene::OnUserDraw() {
    lbl_804A4508.initMtx();
    fn_801BFB4C();
}

/**
 * @brief Initializes the shadow matrix
 */
void RPBsbScene::OnDebugDraw() {
    lbl_804A4508.initMtx();
    fn_801BFAF0();
}

/**
 * @brief Leaves the match scene and hands control back to the menu
 */
void RPBsbScene::OnExit() {
    RPSndAudioMgr::instance()->changeScene();
    mpUnkA0->VF_0x24();
    lbl_804BF840->VF_0x24();
    fn_80285634();
    fn_801C16CC();
    fn_801BFAE4();
}
