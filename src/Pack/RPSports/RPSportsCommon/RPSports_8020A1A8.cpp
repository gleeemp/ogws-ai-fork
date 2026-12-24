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
extern "C" void fn_8020B120(void* pArg);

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
 * @brief Empty function
 */
extern "C" void fn_8020A2F4() {}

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
 * @brief Destructor
 */
Unk803C3508::~Unk803C3508() {}

/**
 * @brief Object passed to fn_8020A5F0 (fabricated)
 */
struct Unk8020A5F0 {
    RPSysLayout* mpLayout;          // at 0x0
    RPSysLytAnmObj* mpAnmObj04;     // at 0x4
    RPSysLytAnmObj* mpAnmObj08;     // at 0x8
    RPSysLytAnmObj* mpAnmObj0C;     // at 0xC
    RPSysLytAnmObj* mpAnmObj10;     // at 0x10
    RPSysLytAnmObj* mpAnmObj14;     // at 0x14
    RPSysLytAnmObj* mpAnmObj18;     // at 0x18
    RPSysLytAnmObj* mpAnmObj1C;     // at 0x1C
    nw4r::lyt::Pane* mpPane20;      // at 0x20
    nw4r::lyt::Pane* mpPane24;      // at 0x24
    nw4r::lyt::Pane* mpPane28;      // at 0x28
    nw4r::lyt::Pane* mpPane2C;      // at 0x2C
    nw4r::lyt::Pane* mpPane30;      // at 0x30
    nw4r::lyt::Pane* mpPane34;      // at 0x34
    char unk38[0x3C - 0x38];        // at 0x38
    s32 mState;                     // at 0x3C
    void* field_0x40;               // at 0x40
    void* field_0x44;               // at 0x44
    void* field_0x48;               // at 0x48
    void* field_0x4C;               // at 0x4C
};

// Declarations of data used by fn_8020A5F0
extern "C" const char lbl_8038A624[];

// TODO(fork): 97.90% registers: every block, call and constant is retail's (the two
// flag chains, the third chain's obj14 rebinding, the sound section with the name
// passed on to the slot at 0xBC); what is left is the callee-saved colouring, which
// keeps the object in r28 against retail's r29 and the fourth flag in r29 against
// retail's r26 (retail reuses r26 for the sound name after the flag dies), so the
// tail's layout load is hoisted over the 0x44 store. Declaration order, scope and
// type of the four flags do not move it.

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

extern "C" void fn_8020A5F0(Unk8020A5F0* pObj) {
    switch (pObj->mState) {
    case 0: {
        pObj->mpLayout->unbindAllAnmObj();
        RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj04, pObj->mpPane20, true);
        pObj->mpAnmObj04->mFrameCtrl.mFrame = 0.0f;
        pObj->mpAnmObj04->mFrameCtrl.mUpdateRate = 0.0f;
        break;
    }
    case 1: {
        if ((pObj->mpAnmObj04->mFrameCtrl.mFlags & 1) != 0) {
            pObj->mState = 2;
            pObj->mpLayout->unbindAllAnmObj();
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj08, pObj->mpPane24,
                                          true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj0C, pObj->mpPane28,
                                          true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj0C, pObj->mpPane30,
                                          true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj10, pObj->mpPane2C,
                                          true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj10, pObj->mpPane34,
                                          true);
            pObj->mpAnmObj08->mFrameCtrl.restart();
            pObj->mpAnmObj0C->mFrameCtrl.restart();
            pObj->mpAnmObj10->mFrameCtrl.restart();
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
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj0C, pObj->mpPane28,
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj0C, pObj->mpPane30,
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj18, pObj->mpPane28,
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj18, pObj->mpPane30,
                                            true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj18, pObj->mpPane28,
                                          true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj18, pObj->mpPane30,
                                          true);
            pObj->mpAnmObj18->mFrameCtrl.restart();
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj14, pObj->mpPane24,
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj08, pObj->mpPane24,
                                            true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj14, pObj->mpPane24,
                                          true);
            pObj->mpAnmObj14->mFrameCtrl.restart();
            pObj->mpAnmObj14->mFrameCtrl.setRate(1.0f);
        } else if (flagB != 0) {
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj0C, pObj->mpPane28,
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj0C, pObj->mpPane30,
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj18, pObj->mpPane28,
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj18, pObj->mpPane30,
                                            true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj0C, pObj->mpPane28,
                                          true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj0C, pObj->mpPane30,
                                          true);
            pObj->mpAnmObj0C->mFrameCtrl.restart();
        }

        if (flagC != 0) {
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj10, pObj->mpPane2C,
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj10, pObj->mpPane34,
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj1C, pObj->mpPane2C,
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj1C, pObj->mpPane34,
                                            true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj1C, pObj->mpPane2C,
                                          true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj1C, pObj->mpPane34,
                                          true);
            pObj->mpAnmObj1C->mFrameCtrl.restart();
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj14, pObj->mpPane24,
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj08, pObj->mpPane24,
                                            true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj14, pObj->mpPane24,
                                          true);
            pObj->mpAnmObj14->mFrameCtrl.restart();
            pObj->mpAnmObj14->mFrameCtrl.setRate(1.0f);
        } else if (flagD != 0) {
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj10, pObj->mpPane2C,
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj10, pObj->mpPane34,
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj1C, pObj->mpPane2C,
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj1C, pObj->mpPane34,
                                            true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj10, pObj->mpPane2C,
                                          true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj10, pObj->mpPane34,
                                          true);
            pObj->mpAnmObj10->mFrameCtrl.restart();
        }

        if ((pObj->mpAnmObj14->mFrameCtrl.mFlags & 1) != 0) {
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj14, pObj->mpPane24,
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj08, pObj->mpPane24,
                                            true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj08, pObj->mpPane24,
                                          true);
            pObj->mpAnmObj08->mFrameCtrl.restart();
            pObj->mpAnmObj14->mFrameCtrl.mFrame = 0.0f;
            pObj->mpAnmObj14->mFrameCtrl.mUpdateRate = 0.0f;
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

// Declarations of data used by fn_8020ADBC
extern "C" const char* lbl_8038A5F0[];
extern "C" const char* lbl_8038A608[];
extern "C" const u32 lbl_804C2294;

/**
 * @brief Members initialized by fn_8020ADBC
 *
 * fabricated: name and body; the object is unnamed in the binary.
 */
struct Unk8020ADBC {
    RPSysLayout* mpLayout;         // at 0x0
    RPSysLytAnmObj* mpAnmObj[7];   // at 0x4
    nw4r::lyt::Pane* mpPane[6];     // at 0x20
    RPSysLytTextBox* mpTextBox[1];  // at 0x38
};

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
extern "C" void fn_8020ADBC(Unk8020ADBC* pObj, RPSysLytResAccessor* pAccessor) {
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

    const char* pName = (const char*)lbl_804C2294;
    s32 i = 0;
    do {
        pObj->mpTextBox[i] = pObj->mpLayout->findTextBox(pName);
    } while (--i >= 0);

    pObj->mpTextBox[0]->setMessage(lbl_804BF718->mpMessage88, 0x74EA, 0, 0);
}
