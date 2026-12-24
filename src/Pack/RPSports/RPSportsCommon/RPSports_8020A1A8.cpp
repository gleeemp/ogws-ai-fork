#include <types.h>
#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <Pack/RPSystem.h>
#include <Pack/RPKernel.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>
#include <Pack/RPUtility/RPUtlRandom.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsPackTitleScene/RPSportsPackTitleScene.h>
#include <Pack/RPSports/RPSportsCommon/Unk8020A110.h>
#include <Pack/RPSports/RPSportsCommon.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_8020AF18.h>
#include <Pack/RPSystem/RPSysProjectLocal.h>

// Declarations of data defined in other units
extern "C" u8 lbl_804BF615;

extern "C" s32 lbl_804BDC0C;
extern "C" RPSportsPackTitleScene* lbl_804BF718;
extern "C" f32 lbl_804A4770[];
extern "C" f32 lbl_804A47AC[];

// Declarations of functions defined in other units
extern "C" void fn_801BE098(nw4r::math::MTX34* pMtx,
                            const nw4r::math::VEC3* pPos,
                            const nw4r::math::MTX33* pRot);

extern "C" void fn_801AE1B4(RPGrpModelManager* pManager, u8 index, void* p1,
                            void* p2, void* p3, void* p4);

extern "C" void fn_801AF454(RPGrpRenderer* pRenderer);

extern "C" void fn_801AF58C(RPGrpRenderer* pRenderer, u8 viewNo,
                            RPGrpScreen* pScreen);

extern "C" void fn_801AF628(RPGrpRenderer* pRenderer, u8 viewNo,
                            RPGrpCamera* pCamera, RPGrpScreen* pScreen);

extern "C" void fn_801BE514(u32 drawGroup);

/**
 * @brief Part of the title background seen by fn_8020A1D8
 */
struct Unk8020A1D8_Sub {
    u8 unk00[0xC];                // at 0x0
    f32 field_0xC;                // at 0xC
    u8 unk10[0x28 - 0x10];         // at 0x10
    nw4r::math::VEC3 mScale;       // at 0x28
};

/**
 * @brief Title background object used by fn_8020A1D8
 */
struct Unk8020A1D8_Obj {
    u8 pad_00[0x4];                  // at 0x0
    RPGrpCamera* pCamera;            // at 0x4
    Unk8020A1D8_Sub* pScreen;         // at 0x8
};

/**
 * @brief Title background object
 */
class Unk803C3508 : public RP_DEBUG_STUB_2 {
public:
    Unk803C3508();
    virtual ~Unk803C3508(); // at 0x8

    RPGrpCamera* pCamera;  // at 0x4
    RPGrpScreen* pScreen;  // at 0x8
};

// Declarations of data used by fn_8020A5F0
extern "C" const char lbl_8038A624[];

// TODO(fork): 97.90% registers: every block, call and constant is retail's (the two
// flag chains, the third chain's obj14 rebinding, the sound section with the name
// passed on to the slot at 0xBC); what is left is the callee-saved colouring, which
// keeps the object in r28 against retail's r29 and the fourth flag in r29 against
// retail's r26 (retail reuses r26 for the sound name after the flag dies), so the
// tail's layout load is hoisted over the 0x44 store. Declaration order, scope and
// type of the four flags do not move it. After the join mwcc_locals shows the flags
// taking r31/r30/r29 ahead of the object (r28); retail's object at r29 has one value
// coloured ahead of it.

/**
 * @brief Sound manager view used by fn_8020A5F0 (fabricated)
 */
struct Unk8020A5F0Snd {
    char unk000[0x100];                  // at 0x0
    nw4r::snd::SoundArchive* mpArchive;  // at 0x100
    char unk104[0x928 - 0x104];          // at 0x104
    u8 mHandle928[4];                    // at 0x928
    char unk92C[0x970 - 0x92C];          // at 0x92C
    bool mIsDisableFanfare;              // at 0x970
};

// Declarations of data used by fn_8020ADBC
extern "C" const char* lbl_8038A5F0[];

extern "C" const char* lbl_8038A608[];
extern "C" const char* lbl_804C2294;

/**
 * @brief Six-name table
 */
struct Unk8020ADBCPtrs6 {
    const char* p[6];
};

/**
 * @brief Seven-name table
 */
struct Unk8020ADBCPtrs7 {
    const char* p[7];
};

// Declarations of functions defined below
extern "C" void fn_8020A5F0(Unk8020A5F0* pObj);

extern "C" void fn_8020AF18(Unk8020B120* pObj, RPSysLytResAccessor* pAccessor);
extern "C" void fn_8020ADBC(Unk8020A5F0* pObj, RPSysLytResAccessor* pAccessor);

// Declarations of data defined in other units
extern "C" const char* lbl_8038A5E0[];
extern "C" const char* lbl_804C2290;

/**
 * @brief Destructor
 */
Unk8020B294::~Unk8020B294() {}

/**
 * @brief Constructor
 */
Unk8020B294::Unk8020B294() {
    mpUnk04 = new Unk8020B120;
    mpUnk08 = new Unk8020A5F0;
}

/**
 * @brief Loads the layout resources
 *
 * @param pObj Object
 */
extern "C" void fn_8020B218(Unk8020B294* pObj) {
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    void* pFile =
        RPUtlGameResourceMgr::instance()->getFile(lbl_8038A624 + 0x178, 1);
    pAccessor->mountArchive(pFile, NULL);
    fn_8020AF18(pObj->mpUnk04, pAccessor);
    fn_8020ADBC(pObj->mpUnk08, pAccessor);
}

/**
 * @brief Unbinds and resets the animation object
 *
 * @param pObj Object
 */
extern "C" void fn_8020B19C(Unk8020B294* pObj) {
    Unk8020B120* pHolder = pObj->mpUnk04;
    pHolder->mpLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(pHolder->mpAnmObj[0], pHolder->mpPanes[0], true);
    pHolder->mpAnmObj[0]->mFrameCtrl.mFrame = 0.0f;
    pHolder->mpAnmObj[0]->mFrameCtrl.mUpdateRate = 0.0f;
    Unk8020A5F0* pHolder2 = pObj->mpUnk08;
    pHolder2->mState = 0;
    pHolder2->field_0x40 = NULL;
    pHolder2->field_0x44 = NULL;
    pHolder2->field_0x48 = NULL;
    pHolder2->field_0x4C = NULL;
}

/**
 * @brief Calculates both layouts
 *
 * @param pObj Object
 */
extern "C" void fn_8020B160(Unk8020B294* pObj) {
    pObj->mpUnk04->mpLayout->calc();
    fn_8020A5F0(pObj->mpUnk08);
}

/**
 * @brief Draws both layouts
 *
 * @param pObj Object
 */
extern "C" void fn_8020B120(Unk8020B294* pObj) DECOMP_DONT_INLINE;
extern "C" void fn_8020B120(Unk8020B294* pObj) {
    pObj->mpUnk04->mpLayout->draw();
    pObj->mpUnk08->mpLayout->draw();
}

/**
 * @brief Resets and binds the animation object
 *
 * @param pObj Object
 */
extern "C" void fn_8020B09C(Unk8020B294* pObj) {
    Unk8020B120* pHolder = pObj->mpUnk04;
    RPSysLytAnmObj* pAnmObj = pHolder->mpAnmObj[0];
    pAnmObj->mFrameCtrl.mFrame = (f32)pAnmObj->mFrameCtrl.mStartFrame;
    pAnmObj->mFrameCtrl.mFlags = 0;
    pAnmObj->mFrameCtrl.mIsEnabled = 1;
    pHolder->mpAnmObj[0]->mFrameCtrl.mUpdateRate = 1.0f;
    pHolder->mpLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(pHolder->mpAnmObj[0], pHolder->mpPanes[0], true);
}

/**
 * @brief Resets the animation object
 *
 * @param pObj Object
 */
extern "C" void fn_8020B044(Unk8020B294* pObj) {
    Unk8020A5F0* pHolder = pObj->mpUnk08;
    RPSysLytAnmObj* pAnmObj = pHolder->mpAnmObj[0];
    pAnmObj->mFrameCtrl.mFrame = (f32)pAnmObj->mFrameCtrl.mStartFrame;
    pAnmObj->mFrameCtrl.mFlags = 0;
    pAnmObj->mFrameCtrl.mIsEnabled = 1;
    pHolder->mpAnmObj[0]->mFrameCtrl.mUpdateRate = 1.0f;
    pHolder->mState = 1;
}

// TODO(fork): 99.31% registers: the pane loop's two walkers take each other's
// colour (retail keeps the name array in r29 and the pane walker in r30), and
// the animation loop's name and walker follow it in r30/r29. Naming the pane
// walker gained the first 0.24; an initialiser list instead of the name copy,
// a named name pointer, a named animation walker, one counter for both loops
// and every declaration order tried here are byte-flat or worse. The join left
// the frame and the colouring unchanged; writing the name walk out
// (`*ppNameIt--` instead of `names[i]`) measures 96.31.
/**
 * @brief Creates the layout, its animation object and the three panes it holds
 *
 * @param pObj Layout group
 * @param pAccessor Layout resource accessor to create them from
 */
extern "C" void fn_8020AF18(Unk8020B120* pObj,
                            RPSysLytResAccessor* pAccessor) {
    pObj->mpLayout =
        RPSysLayout::create(NULL, pAccessor, lbl_8038A624 + 0x167);

    const char** ppName = lbl_8038A5E0;
    const char* names[3];
    names[0] = *ppName++;
    names[1] = *ppName++;
    names[2] = *ppName;
    nw4r::lyt::Pane** ppPane = &pObj->mpPanes[2];
    for (s32 i = 2; i >= 0; i--) {
        *ppPane-- = pObj->mpLayout->findPane(names[i]);
    }

    s32 i = 0;
    const char* name = lbl_804C2290;
    do {
        pObj->mpAnmObj[i] = pObj->mpLayout->createAnmObj(NULL, pAccessor, name);
    } while (--i >= 0);

    pObj->mpPanes[0]->SetVisible(true);
    if (RPSysProjectLocal::instance()->getRegion() ==
        RPSysProjectLocal::ERegion_NTSC_J) {
        pObj->mpPanes[2]->SetVisible(true);
        pObj->mpPanes[1]->SetVisible(false);
    } else {
        pObj->mpPanes[2]->SetVisible(false);
        pObj->mpPanes[1]->SetVisible(true);
    }
}

/**
 * @brief Creates the title background layout and its panes
 *
 * @param pObj Object
 * @param pAccessor Resource accessor
 */
// TODO(fork): 99.66% registers: in the text-box block the name pointer takes r27 where retail
// takes r31 (the accessor's register) and the walk cursor takes r31 where retail takes r29; the
// two loops above it match. Declaring the name first, last, at the top, in its own block, or
// inline in the call moves the pair by one register band at most, never onto retail's pair.
// After the join mwcc_locals shows pObj r30, pAccessor r31, i r27, pName r27 (i's register reused).
extern "C" void fn_8020ADBC(Unk8020A5F0* pObj, RPSysLytResAccessor* pAccessor) {
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, lbl_8038A624 + 0x156);

    Unk8020ADBCPtrs6 names6 = *(Unk8020ADBCPtrs6*)lbl_8038A5F0;
    for (s32 i = 5; i >= 0; i--) {
        pObj->mpPane[i] = pObj->mpLayout->findPane(names6.p[i]);
    }

    Unk8020ADBCPtrs7 names7 = *(Unk8020ADBCPtrs7*)lbl_8038A608;
    for (s32 i = 6; i >= 0; i--) {
        pObj->mpAnmObj[i] =
            pObj->mpLayout->createAnmObj(NULL, pAccessor, names7.p[i]);
    }

    const char* pName = lbl_804C2294;
    s32 i = 0;
    do {
        pObj->mpTextBox[i] = pObj->mpLayout->findTextBox(pName);
    } while (--i >= 0);

    pObj->mpTextBox[0]->setMessage(lbl_804BF718->mpMessage88, 0x74EA, 0, 0);
}

extern "C" void fn_8020A5F0(Unk8020A5F0* pObj) {
    switch (pObj->mState) {
    case 0: {
        pObj->mpLayout->unbindAllAnmObj();
        RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj[0], pObj->mpPane[0], true);
        pObj->mpAnmObj[0]->mFrameCtrl.mFrame = 0.0f;
        pObj->mpAnmObj[0]->mFrameCtrl.mUpdateRate = 0.0f;
        break;
    }
    case 1: {
        if ((pObj->mpAnmObj[0]->mFrameCtrl.mFlags & 1) != 0) {
            pObj->mState = 2;
            pObj->mpLayout->unbindAllAnmObj();
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj[1], pObj->mpPane[1],
                                          true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj[2], pObj->mpPane[2],
                                          true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj[2], pObj->mpPane[4],
                                          true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj[3], pObj->mpPane[3],
                                          true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj[3], pObj->mpPane[5],
                                          true);
            pObj->mpAnmObj[1]->mFrameCtrl.restart();
            pObj->mpAnmObj[2]->mFrameCtrl.restart();
            pObj->mpAnmObj[3]->mFrameCtrl.restart();
            pObj->field_0x40 = pObj->field_0x48;
            pObj->field_0x44 = pObj->field_0x4C;
        }
        break;
    }
    case 2: {
        s32 flagA;
        s32 flagB;
        s32 flagC;
        s32 flagD;

        flagA = 0;
        if (pObj->field_0x48 != NULL && pObj->field_0x40 == NULL) {
            flagA = 1;
        }
        flagB = 0;
        if (pObj->field_0x48 == NULL && pObj->field_0x40 != NULL) {
            flagB = 1;
        }
        flagC = 0;
        if (pObj->field_0x4C != NULL && pObj->field_0x44 == NULL) {
            flagC = 1;
        }
        flagD = 0;
        if (pObj->field_0x4C == NULL && pObj->field_0x44 != NULL) {
            flagD = 1;
        }

        if (flagA != 0) {
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj[2], pObj->mpPane[2],
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj[2], pObj->mpPane[4],
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj[5], pObj->mpPane[2],
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj[5], pObj->mpPane[4],
                                            true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj[5], pObj->mpPane[2],
                                          true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj[5], pObj->mpPane[4],
                                          true);
            pObj->mpAnmObj[5]->mFrameCtrl.restart();
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj[4], pObj->mpPane[1],
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj[1], pObj->mpPane[1],
                                            true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj[4], pObj->mpPane[1],
                                          true);
            pObj->mpAnmObj[4]->mFrameCtrl.restart();
            pObj->mpAnmObj[4]->mFrameCtrl.setRate(1.0f);
        } else if (flagB != 0) {
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj[2], pObj->mpPane[2],
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj[2], pObj->mpPane[4],
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj[5], pObj->mpPane[2],
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj[5], pObj->mpPane[4],
                                            true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj[2], pObj->mpPane[2],
                                          true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj[2], pObj->mpPane[4],
                                          true);
            pObj->mpAnmObj[2]->mFrameCtrl.restart();
        }

        if (flagC != 0) {
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj[3], pObj->mpPane[3],
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj[3], pObj->mpPane[5],
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj[6], pObj->mpPane[3],
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj[6], pObj->mpPane[5],
                                            true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj[6], pObj->mpPane[3],
                                          true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj[6], pObj->mpPane[5],
                                          true);
            pObj->mpAnmObj[6]->mFrameCtrl.restart();
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj[4], pObj->mpPane[1],
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj[1], pObj->mpPane[1],
                                            true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj[4], pObj->mpPane[1],
                                          true);
            pObj->mpAnmObj[4]->mFrameCtrl.restart();
            pObj->mpAnmObj[4]->mFrameCtrl.setRate(1.0f);
        } else if (flagD != 0) {
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj[3], pObj->mpPane[3],
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj[3], pObj->mpPane[5],
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj[6], pObj->mpPane[3],
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj[6], pObj->mpPane[5],
                                            true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj[3], pObj->mpPane[3],
                                          true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj[3], pObj->mpPane[5],
                                          true);
            pObj->mpAnmObj[3]->mFrameCtrl.restart();
        }

        if ((pObj->mpAnmObj[4]->mFrameCtrl.mFlags & 1) != 0) {
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj[4], pObj->mpPane[1],
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj[1], pObj->mpPane[1],
                                            true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj[1], pObj->mpPane[1],
                                          true);
            pObj->mpAnmObj[1]->mFrameCtrl.restart();
            pObj->mpAnmObj[4]->mFrameCtrl.mFrame = 0.0f;
            pObj->mpAnmObj[4]->mFrameCtrl.mUpdateRate = 0.0f;
        }

        if ((pObj->field_0x48 != NULL && flagC != 0)
            || (flagA != 0 && pObj->field_0x4C != NULL)) {
            pObj->mState = 3;
            const char* pName = lbl_8038A624 + 0xE4;
            Unk8020A5F0Snd* pMgr = (Unk8020A5F0Snd*)RPSndAudioMgr::instance();
            if (((RPSndAudioMgrVt*)pMgr)
                    ->V43(pMgr->mHandle928,
                          ((RPSndAudioMgr*)pMgr)->changeNameToIdRP(pName))) {
                ((RPSndAudioMgr*)pMgr)->setRemote(0xF);
            }
            pMgr = (Unk8020A5F0Snd*)RPSndAudioMgr::instance();
            pName = lbl_8038A624 + 0x100;
            if (((RPSndAudioMgrVt*)pMgr)
                    ->V43(pMgr->mHandle928,
                          ((RPSndAudioMgr*)pMgr)->changeNameToIdRP(pName))) {
                ((RPSndAudioMgr*)pMgr)->setRemote(1);
            }
        } else if (flagA != 0 && pObj->field_0x4C == NULL) {
            Unk8020A5F0Snd* pMgr = (Unk8020A5F0Snd*)RPSndAudioMgr::instance();
            const char* pName = lbl_8038A624 + 0x11C;
            if (!(pMgr->mIsDisableFanfare && pName[7] == 'B'
                  && pName[8] == 'G' && pName[9] == 'M')) {
                ((RPSndAudioMgrVt*)pMgr)->V45(pMgr->mHandle928, pName);
            }
        } else if (flagC != 0 && pObj->field_0x48 == NULL) {
            Unk8020A5F0Snd* pMgr = (Unk8020A5F0Snd*)RPSndAudioMgr::instance();
            const char* pName = lbl_8038A624 + 0x139;
            if (!(pMgr->mIsDisableFanfare && pName[7] == 'B'
                  && pName[8] == 'G' && pName[9] == 'M')) {
                ((RPSndAudioMgrVt*)pMgr)->V45(pMgr->mHandle928, pName);
            }
        }
        break;
    }
    default:
        break;
    }

    pObj->field_0x40 = pObj->field_0x48;
    pObj->field_0x44 = pObj->field_0x4C;
    pObj->mpLayout->calc();
}

/**
 * @brief Destructor
 */
Unk803C3508::~Unk803C3508() {}

Unk803C3508::Unk803C3508() {
    RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();
    RPGrpModelManager* pModelMgr = RPGrpModelManager::GetCurrent();

    fn_801BE514(0);

    u16 width = EGG::Screen::GetSizeXMax();
    u16 height = EGG::Screen::GetSizeYMax();
    s32 halfW = width >> 1;
    s32 halfH = height >> 1;

    RPGrpScreen* pScreen1 = new RPGrpScreen(0.0f, 0.0f,
                                            (f32)width, (f32)height);
    pScreen1->SetCanvasMode(EGG::Frustum::CANVAS_CC);

    RPGrpScreen* pScreen2 =
        new RPGrpScreen((f32)(s16)-halfW, (f32)halfH, (f32)width, (f32)height,
                        pScreen1);
    pScreen2->SetCanvasMode(EGG::Frustum::CANVAS_CC);

    RPGrpScreen* pScreen3 =
        new RPGrpScreen((f32)(s16)-halfW, (f32)halfH, (f32)width, (f32)height,
                        pScreen1);
    pScreen = pScreen3;
    pScreen3->SetCanvasMode(EGG::Frustum::CANVAS_CC);

    fn_801AE1B4(pModelMgr, 0, NULL, (void*)1, NULL, NULL);

    RPGrpCamera* pCamera = new RPGrpCamera();
    this->pCamera = pCamera;
    pCamera->SetCameraType(RPGrpCamera::ECameraType_Direct);

    fn_801AF628(pRenderer, 0, this->pCamera, pScreen);
    pRenderer->GetView(0)->SetProjType(RPGrpView::EProjType_Ortho);
    fn_801AF58C(pRenderer, 1, pScreen2);
    fn_801AF454(pRenderer);

    RPGrpModelResManager::GetCurrent()->CreateResourceList(0x80);
}

/**
 * @brief Empty function
 */
extern "C" void fn_8020A2F4() {}

/**
 * @brief Sets up the title background's camera and screen scale
 *
 * @param pObj Title background object
 */
extern "C" void fn_8020A1D8(Unk8020A1D8_Obj* pObj) {
    nw4r::math::VEC3 trans = *(nw4r::math::VEC3*)lbl_804A4770;
    nw4r::math::MTX33 rot = *(nw4r::math::MTX33*)lbl_804A47AC;
    nw4r::math::MTX34 mtx;
    trans.z = 100.0f;

    fn_801BE098(&mtx, &trans, &rot);

    PSMTXCopy((const f32 (*)[4])mtx, (f32 (*)[4])pObj->pCamera->mDirectWorldMtx);
    pObj->pCamera->CalcMatrix();

    f32 scale = 45.6f / (f32)(u16)(s32)pObj->pScreen->field_0xC;
    pObj->pScreen->mScale = nw4r::math::VEC3(scale, scale, scale);
}

/**
 * @brief Checks the title screen state
 */
extern "C" void fn_8020A1A8() {
    switch (lbl_804BF615) {
    case 1:
        if (lbl_804BDC0C == 5) {
            fn_8020B120(lbl_804BF718->mpUnk94);
        }
        return;
    case 0:
    default:
        return;
    }
}
