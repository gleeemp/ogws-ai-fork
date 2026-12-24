#include <Pack/types_pack.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801F9150.h>
#include <Pack/RPSports/RPSportsCommon/Unk801F6EBC.h>
#include <Pack/RPSports/RPSportsCommon/Unk80206A70.h>
#include <Pack/RPSystem.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPSportsCommon/Unk801CBB00.h>
#include <Pack/RPSystem/RPSysQueuedScene.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>
#include <egg/gfxe.h>
#include <nw4r/lyt.h>
#include <nw4r/math.h>
#include <types.h>

// Forward declarations
class Unk801F94C8;

// Extern Functions
extern "C" const wchar_t* fn_801F72D4(f32 value);

extern "C" Unk801F6EBC_Entry* fn_801F6F1C(Unk801F6EBC* pObj, s32 idx);
extern "C" Unk801F6EBC_Entry* fn_801F6F2C(Unk801F6EBC* pObj, s32 idx);
extern "C" Unk801F6EBC* fn_801F704C(Unk801F6EBC* pObj);
extern "C" void fn_801F803C(Unk801F6EBC_Entry* pEntry);

// Extern Data
extern "C" u32 lbl_803C2E58[];

extern "C" u32 lbl_80388608[];
extern "C" Unk801F94C8* lbl_804BF740;

/**
 * @brief Holds the player tables and the entry the layouts read from
 * @details 0xC bytes, created by fn_801F94C8 and held by lbl_804BF740; its
 * vtable is lbl_803C2E58.
 * TODO(fork): placeholder name, taken from the constructor; the binary does
 * not name the class.
 */
class Unk801F94C8 {
public:
    //! Destructor
    virtual ~Unk801F94C8(); // at 0x8

public:
    //! Tables the entry getters below read from
    Unk801F6EBC* mpTable04; // at 0x4
    //! Entry the layouts use when nothing selects another one
    u32 mUnk08; // at 0x8
};

// Extern Functions
extern "C" void fn_801F7B80(Unk801F6EBC_Entry* pObj, Unk80206A70* pEntry);

extern "C" void fn_801F7D58(Unk80206A70* pOut, Unk801F6EBC_Entry* pEntry);
extern "C" void fn_80206AE8(Unk80206A70* pObj);
extern "C" void* fn_80206A30(Unk80206A70* pObj, s32 freeFlag);

extern "C" s32 fn_80206670(Unk80206A70* pA, Unk80206A70* pB,
                           Unk80206A70* pOut);

extern "C" s32 fn_80206E1C(const Unk80206A70* pObj);
extern "C" u8 fn_801F7FE4(Unk801F6EBC_Entry* pEntry);
extern "C" void fn_801F7FD4(Unk801F6EBC_Entry* pEntry, u8 value);

// Extern Data
extern "C" u32 lbl_803C34D8[];

// Declarations of this unit's functions, in address order
extern "C" s32 fn_801F99C0(Unk801F9150Obj* pObj, nw4r::math::VEC2 pos)
    DECOMP_DONT_INLINE;
extern "C" s32 fn_801F9784(Unk801F9150Obj* pObj) DECOMP_DONT_INLINE;
extern "C" void fn_801F9710(nw4r::math::VEC2* pOut, u32 unused,
                            const nw4r::math::VEC2* pIn) DECOMP_DONT_INLINE;
extern "C" void fn_801F9A00(Unk801F9150Obj* pObj, RPSysLayout* pLayout);
extern "C" void fn_801FA014(Unk801F9150Obj* pObj);

// Declarations of functions defined in other units
extern "C" s32 fn_801CE28C(void* pObj, void* pPos, RPSysLayout* pLayout);

extern "C" void fn_801F9BA0(Unk801F9150Obj* pObj, RPSysLayout* pLayout, s16 frame,
                            RPSysLytAnmObj* pAnm);

extern "C" u8* spActiveController__19RPSysCoreController;

/**
 * @brief Message of one text box
 */
struct MessageId {
    u32 group; // at 0x0
    u32 index; // at 0x4
};

static const MessageId sTextBoxMessages[] = {
    {29900, 0},
    {29901, 0},
    {29902, 0},
    {29903, 0},
    {29904, 0},
    {29910, 0},
    {29911, 0},
    {409, 0},
};

extern "C" void fn_801FA420(Unk801F9150Obj* pObj);
extern "C" void fn_801D79F0(void* p);
extern "C" void fn_801D6AE4(void* p1, s32 a, RPSysMessage* pMsg, s32 c, s32 d, ...);
extern "C" void fn_801C8A08(void* p, void* arg);

/**
 * @brief Controller state copied by fn_801F9784
 */
struct Unk801F9784Ctrl {
    u32 pad_00[0x17];   // at 0x0
    u8 pad_5C[0x2];     // at 0x5C
    s8 field5E;         // at 0x5E
    u8 pad_5F[0x84 - 0x5F]; // at 0x5F
};

/**
 * @brief View of the audio manager up to the stream handle
 */
struct UnkAudioMgrView {
    u8 pad_00[0x924];                     // at 0x0
    nw4r::snd::SoundHandle mHandleStream; // at 0x924
};

extern "C" void fn_801C8330(nw4r::math::VEC2* pOut, void* pCursor);
extern "C" void fn_801C9778(void* pCursor, s32 enable);
extern "C" u8 fn_801CDE0C(void* pCounter);
extern "C" s32 fn_801CE040(void* pMgr, s32 index);
extern "C" s32 fn_801CE134(void* pMgr, s32 index);

extern "C" void fn_801CE31C(void* pMgr, s32 index, s32 mode,
                            RPSysLayout* pLayout);

extern "C" u32 fn_801D0120(s32 playerNo);
extern "C" s32 fn_801F9848(Unk801F9150Obj* pObj, s32 index);

extern "C" void fn_801F95A0(Unk801F9150Obj* pObj, s32 index,
                            nw4r::math::VEC2 pos) DECOMP_DONT_INLINE;

extern "C" void fn_801F9E48(Unk801F9150Obj* pObj, s32 index);

static const char* sItemPaneNames[][3] = {
    {"P_button_00", "B_button_00", "\?\?\?\?\?\?\?"},
    {"P_button_01", "B_button_01", "\?\?\?\?\?\?\?"},
    {"P_button_02", "B_button_02", "\?\?\?\?\?\?\?"},
    {"P_button_03", "B_button_03", "\?\?\?\?\?\?\?"},
    {"P_button_04", "B_button_04", "\?\?\?\?\?\?\?"},
    {"P_buttonS_00", "B_buttonS_00", "\?\?\?\?\?\?\?"},
    {"P_buttonS_01", "B_buttonS_01", "\?\?\?\?\?\?\?"},
};

static const char* sButtonAnmNames[] = {
    "sportsTop_00_activeButton_00.brlan",
    "sportsTop_00_activeButton_00.brlan",
    "sportsTop_00_pushButton_00.brlan",
};

static const char* sSmallButtonAnmNames[] = {
    "sportsTop_00_activeButtonS_00.brlan",
    "sportsTop_00_activeButtonS_00.brlan",
    "sportsTop_00_pushButtonS_00.brlan",
};

static const char* sPanelButtonAnmNames[] = {
    "sportsTop_00_activeButtonP_00.brlan",
    "sportsTop_00_activeButtonP_00.brlan",
    "sportsTop_00_pushButtonP_00.brlan",
};

static const char* sCursorAnmNames[] = {
    "sportsTop_00_tevFrame_00.brlan",
    "sportsTop_00_tpa_43_00.brlan",
    "sportsTop_00_tpa_169_00.brlan",
    "sportsTop_00_titleBg_00.brlan",
};

static const char* sCursorPaneNames[] = {
    "P_tevLine_00", "P_image43_00", "P_image169_00", "W_textBg_00",
};

static const char* sTextBoxNames[] = {
    "T_bName_00", "T_bName_01", "T_bName_02", "T_bName_03",
    "T_bName_04", "T_title_00", "T_title_01", "\?\?\?\?\?\?",
};

extern "C" void* fn_801CBB00(void* pObj);
extern "C" void* fn_801CE528(void* pObj);
extern "C" void fn_801CB51C(Unk801CBB00* pObj, s32 index, u32 value);
extern "C" void fn_801CB524(Unk801CBB00* pObj, s32 index, u32 value);
extern "C" void fn_801CB56C(Unk801CBB00* pObj, nw4r::lyt::Pane* pPane);
extern "C" void fn_801CB574(Unk801CBB00* pObj, nw4r::lyt::Pane* pPane);

extern "C" void fn_801CB57C(Unk801CBB00* pObj, s32 index,
                            RPSysLytAnmObj* pAnm);

extern "C" void fn_801CDD90(void* pCounter, s32 level);
extern "C" void fn_801CDDFC(void* pCounter, s32 value);
extern "C" void fn_801CE228(void* pObj, RPSysLayout* pLayout);
extern "C" void fn_801CE404(void* pObj, u32 key, void* pValue);
extern "C" s32 fn_801EC6D4();

/**
 * @brief Plays a button's push animation and waits for it to end
 *
 * @param pObj Cursor object
 * @param index Button
 */
static inline void PushButton(Unk801F9150Obj* pObj, s32 index) {
    fn_801CE31C(pObj->mpUnk98, index, 3, pObj->mpLayout);
    pObj->mUnkC0 = fn_801CE040(pObj->mpUnk98, index);
}

/**
 * @brief Plays a sound where the cursor is
 *
 * @param pObj Cursor object
 * @param pName Sound name
 */
static inline void PlayCursorSe(Unk801F9150Obj* pObj, const char* pName) {
    if (pObj->mUnkD5 == 1) {
        nw4r::math::VEC2 dpdPos;
        fn_801C8330(&dpdPos, &pObj->mUnkF8);
        RPSndAudioMgr::instance()->startPointCursorSe(
            pName, dpdPos, 0.5f,
            fn_801D0120(RPSysCoreController::getActiveController()->mPlayerNo));
    } else {
        RPSndAudioMgr::instance()->startPointCursorSe(
            pName, pObj->mScreenPos, 0.5f,
            fn_801D0120(RPSysCoreController::getActiveController()->mPlayerNo));
    }
}

/**
 * @brief Frees an object when a size is given
 */
extern "C" void* fn_801FAB2C(void* pObj, s32 size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Creates the layout resource accessor
 */
extern "C" void fn_801FAAF8(Unk801F9150Obj* pObj) {
    pObj->mpAccessor = RPSysLytResAccessor::create(NULL);
}

/**
 * @brief Builds the button layout, animation and messages
 */
extern "C" void fn_801FA9B8(Unk801F9150Obj* pObj, EGG::Archive* pArchive,
                            s32 arg2) {
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pArchive, "sportsTop.arc", NULL);
    pObj->mpAccessor->mountArchive(pFile, NULL);

    pObj->mpLayout = RPSysLayout::create(NULL, pObj->mpAccessor, "sportsTop_00.brlyt");
    pObj->mpAnm = pObj->mpLayout->createAnmObj(NULL, pObj->mpAccessor, "sportsTop_00_inFrame_00.brlan");
    pObj->mpAnm->mFrameCtrl.mPlayMode = 0;
    pObj->mpLayout->bindAnmObjToPane(pObj->mpAnm, "N_scene_00", true);

    s16 startFrame = pObj->mpAnm->getFrameCtrl().mStartFrame;
    pObj->mUnkC0 = pObj->mpAnm->getFrameCtrl().mEndFrame - startFrame;
    fn_801F9BA0(pObj, pObj->mpLayout, startFrame, pObj->mpAnm);

    pObj->mUnkF8.mUnk08(arg2);

    void* pMessage = RPSysResourceManager::GetMessageResource("sports_message.bmg");
    pObj->mpMessageB = new RPSysMessage(pMessage, NULL);

    pMessage = RPSysResourceManager::GetMessageResource("common_message.bmg");
    pObj->mpMessageA = new RPSysMessage(pMessage, NULL);
}

/**
 * @brief Binds the text boxes to their messages
 *
 * @param pObj Cursor object
 */
static inline void SetTexts(Unk801F9150Obj* pObj) {
    for (s32 i = 0; i < 7; i++) {
        pObj->mpTextBoxes[i] = pObj->mpLayout->findTextBox(sTextBoxNames[i]);
        pObj->mpTextBoxes[i]->setMessage(
            pObj->mpMessageB, sTextBoxMessages[i].group,
            sTextBoxMessages[i].index, 0);
    }
}

/**
 * @brief Initializes the cursor screen
 * @details Winds the cursor animation to its first frame, binds the text boxes
 * to their messages and starts the screen's stream.
 *
 * @param pObj Cursor object
 * @param pUnk5B0 Callback the cursor is drawn through
 */
extern "C" void fn_801FA6D8(Unk801F9150Obj* pObj, Unk801FA5B8Vt* pUnk5B0) {
    RPSysLytAnmObj* pAnm = pObj->mpAnm;

    pObj->mUnkC0 = pAnm->getFrameCtrl().mEndFrame - pAnm->getFrameCtrl().mStartFrame;
    pAnm->mFrameCtrl.mFrame = (f32)pAnm->getFrameCtrl().mStartFrame;
    pAnm->mFrameCtrl.mFlags = 0;
    pAnm->mFrameCtrl.mIsEnabled = 1;

    pObj->mUnk04 = 0;
    pObj->mpUnk5B0 = pUnk5B0;

    // TODO(fork): what 0xC8 selects is not recovered; the cases are the scene
    // IDs the table in the retail listing covers.
    s32 mode;

    switch (RPSysQueuedScene::instance()->getNextSceneID()) {
    case RPSysSceneCreator::ESceneID_RPTnsScene:
        mode = 0;
        break;
    case RPSysSceneCreator::ESceneID_RPBsbScene:
        mode = 1;
        break;
    case RPSysSceneCreator::ESceneID_RPBowScene:
        mode = 2;
        break;
    case RPSysSceneCreator::ESceneID_RPGolScene:
    case RPSysSceneCreator::ESceneID_RPGolCourseSelectScene:
        mode = 3;
        break;
    case RPSysSceneCreator::ESceneID_RPBoxScene:
        mode = 4;
        break;
    case RPSysSceneCreator::ESceneID_RPSportsTrainingMenuScene:
        mode = 5;
        break;
    case RPSysSceneCreator::ESceneID_RPSportsPhysicalMenuScene:
    case RPSysSceneCreator::ESceneID_RPSportsPhysicalPreviewScene:
    case RPSysSceneCreator::ESceneID_RPSportsPhysicalResultScene:
        mode = 6;
        break;
    default:
        mode = 0;
        break;
    }

    pObj->mUnkC8 = mode;
    pObj->mUnkCC = mode;
    pObj->mUnkD0 = 0;
    pObj->mUnkC4 = 0;

    fn_801F9A00(pObj, pObj->mpLayout);

    pObj->mpUnkDC = NULL;
    pObj->mUnkD4 = 1;
    pObj->mUnkD5 = 0;

    pObj->mUnkF8.mUnk0C();
    pObj->mpUnk5B0->mUnk0C();

    pObj->mUnkD8 = 0x14;

    fn_801CE228(pObj->mpUnk98, pObj->mpLayout);

    SetTexts(pObj);

    pObj->mUnkD6 = 0;

    pObj->mCursorPos.x = 0.0f;
    pObj->mCursorPos.y = 0.0f;
    pObj->mScreenPos.x = 0.0f;
    pObj->mScreenPos.y = 0.0f;

    fn_801CDDFC(pObj->unk5B4, 0x28);
    fn_801CDD90(pObj->unk5B4, 2);

    RPSndAudioMgr::instance()->startStream("STRM_SportsPackSelect");
}

extern "C" void fn_801FA610(Unk801F9150Obj* pObj) {
    fn_801FA420(pObj);
    s32 count = pObj->mUnkD8;
    if (count == 0) {
        fn_801D79F0(pObj->mpUnk5B0);
        fn_801D6AE4(pObj->mpUnk5B0, 0, pObj->mpMessageA, sTextBoxMessages[7].group,
                    sTextBoxMessages[7].index, 0);
        pObj->mUnkD8 = pObj->mUnkD8 - 1;
    } else if (count > 0) {
        pObj->mUnkD8 = count - 1;
    }
    pObj->mpLayout->calc();
    if (pObj->mpUnkDC != 0) {
        fn_801C8A08(&pObj->mUnkF8, (void*)pObj->mpUnkDC);
    }
    pObj->mUnkF8.mUnk10();
    pObj->mpUnk5B0->mUnk10();
}

/**
 * @brief Draws the layout and its sub objects
 */
extern "C" void fn_801FA5B8(Unk801F9150Obj* pObj) {
    pObj->mpLayout->draw();
    pObj->mpUnk5B0->mUnk14();
    pObj->mUnkF8.mUnk14();
}

/**
 * @brief Empty stub
 */
extern "C" void fn_801FA5B4() {}

/**
 * @brief Moves the cursor while the mode it is in is counting down
 * @details In mode 0 the cursor runs down the frames of the item it points at
 * before it picks up a new one; mode 1 only refreshes the selection.
 *
 * @param pObj Cursor object
 */
extern "C" void fn_801FA420(Unk801F9150Obj* pObj) {

    pObj->mUnkD4 = fn_801F9784(pObj);

    switch (pObj->mUnk04) {
    case 0:
        if (pObj->mUnkC0 < 0) {
            pObj->mUnk04 = 1;
            pObj->mUnkD4 = 0;
            pObj->mUnkD5 = 1;
            pObj->mUnkD0 = -1;
            pObj->mUnkCC = pObj->mUnkC8;
            pObj->mUnkD6 = 0;
            fn_801CDD90(pObj->unk5B4, 2);

            fn_801F9784(pObj);

            s32 index = fn_801F99C0(pObj, pObj->mCursorPos);

            if (index == -1) {
                if (pObj->mUnkD0 != index) {
                    if (pObj->mUnkD0 != -1) {
                        fn_801CE31C(pObj->mpUnk98, pObj->mUnkD0, 2,
                                    pObj->mpLayout);
                    }

                    if (index != -1) {
                        fn_801CE31C(pObj->mpUnk98, index, 1, pObj->mpLayout);
                        pObj->mpUnkDC =
                            (void*)fn_801CE134(pObj->mpUnk98, index);

                        if (pObj->mpUnkDC != NULL) {
                            fn_801C8A08(&pObj->mUnkF8, pObj->mpUnkDC);
                        }
                    }

                    fn_801F9E48(pObj, index);
                }
            }

            if (index != -1) {
                pObj->mUnkD5 = 1;
                fn_801FA014(pObj);
                fn_801F95A0(pObj, index, pObj->mScreenPos);
                fn_801C9778(&pObj->mUnkF8, 0);
            }
        } else {
            pObj->mUnkC0 = pObj->mUnkC0 - 1;
        }
        break;
    case 1:
        fn_801FA014(pObj);
        break;
    case 2:
        break;
    }
}

/**
 * @brief Updates the cursor selection of the object
 */
extern "C" void fn_801FA014(Unk801F9150Obj* pObj) {
    if (pObj->mState == 4) {
        if (--pObj->mUnkC0 < 0) {
            pObj->mUnk04 = 2;
        }
        return;
    }

    fn_801C9778(&pObj->mUnkF8, 0);

    if ((RPSysCoreController::getActiveController()->mCoreStatus[0].trig &
         0x800) != 0 &&
        pObj->mUnkD0 != -1) {
        PlayCursorSe(pObj, "RP_COMMON_SE_KEY_A_02_CTSP");
        PlayCursorSe(pObj, "RP_COMMON_SE_KEY_A_02_TVSP");

        pObj->mState = 4;
        PushButton(pObj, pObj->mUnkD0);

        if (pObj->mUnkD0 == 6) {
            if (((UnkAudioMgrView*)RPSndAudioMgr::instance())
                    ->mHandleStream.IsAttachedSound()) {
                ((UnkAudioMgrView*)RPSndAudioMgr::instance())
                    ->mHandleStream.Stop(30);
            }
        } else if (pObj->mUnkD0 == 5) {
            if (((UnkAudioMgrView*)RPSndAudioMgr::instance())
                    ->mHandleStream.IsAttachedSound()) {
                ((UnkAudioMgrView*)RPSndAudioMgr::instance())
                    ->mHandleStream.Stop(30);
            }
        }

        return;
    }

    s32 index = fn_801F99C0(pObj, pObj->mCursorPos);

    if (index != -1) {
        if (index != pObj->mUnkD0 || pObj->mUnkD5 == 1) {
            RPSysCoreController::getActiveController()->rumble(
                RPSysCoreController::ERumblePattern_Cursor);
            fn_801F95A0(pObj, index, pObj->mScreenPos);
        }

        pObj->mUnkD5 = 0;

        if (pObj->mUnkD0 != index) {
            if (pObj->mUnkD0 != -1) {
                fn_801CE31C(pObj->mpUnk98, pObj->mUnkD0, 2, pObj->mpLayout);
            }

            if (index != -1) {
                fn_801CE31C(pObj->mpUnk98, index, 1, pObj->mpLayout);
                pObj->mpUnkDC = (void*)fn_801CE134(pObj->mpUnk98, index);

                if (pObj->mpUnkDC != NULL) {
                    fn_801C8A08(&pObj->mUnkF8, pObj->mpUnkDC);
                }
            }

            fn_801F9E48(pObj, index);
        }
    } else if (index == -1) {
        index = fn_801F9848(pObj, index);

        if (pObj->mUnkD5 == 1) {
            fn_801C9778(&pObj->mUnkF8, 1);
        }

        if (pObj->mUnkD0 != index) {
            if (pObj->mUnkD0 != -1) {
                fn_801CE31C(pObj->mpUnk98, pObj->mUnkD0, 2, pObj->mpLayout);
            }

            if (index != -1) {
                fn_801CE31C(pObj->mpUnk98, index, 1, pObj->mpLayout);
                pObj->mpUnkDC = (void*)fn_801CE134(pObj->mpUnk98, index);

                if (pObj->mpUnkDC != NULL) {
                    fn_801C8A08(&pObj->mUnkF8, pObj->mpUnkDC);
                }
            }

            fn_801F9E48(pObj, index);
        }

        if (index != pObj->mUnkD0 && index != -1) {
            nw4r::math::VEC2 dpdPos;
            fn_801C8330(&dpdPos, &pObj->mUnkF8);
            fn_801F95A0(pObj, index, dpdPos);
        }
    }

    pObj->mUnkD0 = index;

    if (index != -1) {
        pObj->mUnkC4 = index;
    }

    for (s32 i = 0; i < 4; i++) {
        u8 alpha = fn_801CDE0C(pObj->unk5B4);
        pObj->mpPanes[i]->SetAlpha(alpha);
    }
}

/**
 * @brief Switches the cursor from one item to another
 * @details Hides the pane of the item the cursor leaves, shows the pane of the
 * item it enters and rewrites that item's text box and animation frame.
 *
 * @param pObj Cursor object
 * @param index Item the cursor points at
 */
extern "C" void fn_801F9E48(Unk801F9150Obj* pObj, s32 index) {
    s32 lastPane = -1;
    s32 pane = -1;
    s32 frame = 0;

    if (pObj->mUnkD0 != -1) {
        if (pObj->mUnkD0 < 5) {
            if (fn_801EC6D4() == 0) {
                lastPane = 1;
            } else {
                lastPane = 2;
            }
        } else if (pObj->mUnkD0 < 7) {
            lastPane = 3;
        }
    }

    if (index != -1) {
        if (index < 5) {
            if (fn_801EC6D4() == 0) {
                pane = 1;
            } else {
                pane = 2;
            }
        } else if (index < 7) {
            pane = 3;

            if (fn_801EC6D4() == 0) {
                frame = (index - 5) * 10;
            } else {
                frame = (index - 5) * 10 + 20;
            }
        }
    }

    if (lastPane != -1) {
        pObj->mpPanes[lastPane]->SetVisible(false);
    }

    if (index != pObj->mUnkD0) {
        fn_801CDD90(pObj->unk5B4, 2);
    }

    if (pane != -1) {
        RPSysLytAnmObj* pAnm = pObj->mpAnims[pane];

        pObj->mpPanes[pane]->SetVisible(true);

        if (pane < 3) {
            pAnm->mFrameCtrl.mIsEnabled = 0;
            pAnm->mFrameCtrl.mFrame = (f32)(index * 10);
        } else {
            pObj->mpTextBoxes[index]->setMessage(
                pObj->mpMessageB, sTextBoxMessages[index].group,
                sTextBoxMessages[index].index, 0);

            pAnm->mFrameCtrl.mIsEnabled = 0;
            pAnm->mFrameCtrl.mFrame = (f32)frame;
        }
    }
}

/**
 * @brief Creates the cursor items and their animation objects
 *
 * @param pObj Cursor object
 * @param pLayout Layout the cursor belongs to
 * @param frame First frame of the cursor animation (unused)
 * @param pAnm Cursor animation (unused)
 */
extern "C" void fn_801F9BA0(Unk801F9150Obj* pObj, RPSysLayout* pLayout,
                            s16 frame, RPSysLytAnmObj* pAnm) {
    void* p;

    (void)frame;
    (void)pAnm;

    p = ::operator new(0x324);
    if (p != NULL) {
        p = fn_801CE528(p);
    }
    pObj->mpUnk98 = p;

    for (s32 i = 0; i < 7; i++) {
        p = ::operator new(0xBC);
        if (p != NULL) {
            p = fn_801CBB00(p);
        }
        pObj->mpUnk9C[i] = (Unk801CBB00*)p;

        if (i < 5) {
            fn_801CB57C(pObj->mpUnk9C[i], 2,
                        pLayout->createAnmObj(NULL, pObj->mpAccessor,
                                              sButtonAnmNames[0]));
            fn_801CB57C(pObj->mpUnk9C[i], 1,
                        pLayout->createAnmObj(NULL, pObj->mpAccessor,
                                              sButtonAnmNames[1]));
            fn_801CB57C(pObj->mpUnk9C[i], 3,
                        pLayout->createAnmObj(NULL, pObj->mpAccessor,
                                              sButtonAnmNames[2]));

            fn_801CB524(pObj->mpUnk9C[i], 1, 2);
            fn_801CB51C(pObj->mpUnk9C[i], 2, 2);

            pObj->mpUnk9C[i]->mUnkB6 = 1;
        } else if (i < 7) {
            if (i == 5) {
                fn_801CB57C(
                    pObj->mpUnk9C[i], 2,
                    pLayout->createAnmObj(NULL, pObj->mpAccessor,
                                          sSmallButtonAnmNames[0]));
                fn_801CB57C(
                    pObj->mpUnk9C[i], 1,
                    pLayout->createAnmObj(NULL, pObj->mpAccessor,
                                          sSmallButtonAnmNames[1]));
                fn_801CB57C(
                    pObj->mpUnk9C[i], 3,
                    pLayout->createAnmObj(NULL, pObj->mpAccessor,
                                          sSmallButtonAnmNames[2]));

                fn_801CB524(pObj->mpUnk9C[i], 1, 2);
                fn_801CB51C(pObj->mpUnk9C[i], 2, 2);

                pObj->mpUnk9C[i]->mUnkB5 = 0;
                pObj->mpUnk9C[i]->mUnkB6 = 1;
            } else {
                fn_801CB57C(
                    pObj->mpUnk9C[i], 2,
                    pLayout->createAnmObj(NULL, pObj->mpAccessor,
                                          sPanelButtonAnmNames[0]));
                fn_801CB57C(
                    pObj->mpUnk9C[i], 1,
                    pLayout->createAnmObj(NULL, pObj->mpAccessor,
                                          sPanelButtonAnmNames[1]));
                fn_801CB57C(
                    pObj->mpUnk9C[i], 3,
                    pLayout->createAnmObj(NULL, pObj->mpAccessor,
                                          sPanelButtonAnmNames[2]));

                fn_801CB524(pObj->mpUnk9C[i], 1, 2);
                fn_801CB51C(pObj->mpUnk9C[i], 2, 2);

                pObj->mpUnk9C[i]->mUnkB5 = 0;
            }
        }
    }

    for (s32 i = 0; i < 4; i++) {
        pObj->mpAnims[i] = pLayout->createAnmObj(
            NULL, pObj->mpAccessor, sCursorAnmNames[i]);
    }
}

extern "C" void fn_801F9A00(Unk801F9150Obj* pObj, RPSysLayout* pLayout) {
    pObj->mState = 0;

    for (s32 i = 0; i < 7; i++) {
        fn_801CB574(pObj->mpUnk9C[i],
                    pLayout->findPane(sItemPaneNames[i][0]));
        fn_801CB56C(pObj->mpUnk9C[i],
                    pLayout->findPane(sItemPaneNames[i][1]));
        fn_801CE404(pObj->mpUnk98, i, pObj->mpUnk9C[i]);
    }

    for (s32 i = 0; i < 4; i++) {
        pObj->mpPanes[i] = pLayout->findPane(sCursorPaneNames[i]);
        pLayout->bindAnmObjToPane(pObj->mpAnims[i], pObj->mpPanes[i], true);
        pObj->mpPanes[i]->SetVisible(false);
    }

    pObj->mpPanes[0]->SetVisible(true);

    pObj->mpAnims[0]->restart();
    pObj->mpAnims[0]->setPlayMode(RPSysFrameCtrl::EPlayMode_Loop);

    for (s32 i = 0; i < 3; i++) {
        if (i == 0 && pObj->mUnkC8 < 5) {
            pObj->mUnk80[i] = pObj->mUnkC8;
        } else {
            pObj->mUnk80[i] = 0;
        }
    }

    pObj->mUnk8C[0] = 5;
    pObj->mUnk8C[1] = 1;
    pObj->mUnk8C[2] = 1;
}

/**
 * @brief Finds the button under a position
 *
 * @param pObj Cursor object
 * @param pos Position to test
 */
extern "C" s32 fn_801F99C0(Unk801F9150Obj* pObj, nw4r::math::VEC2 pos)
    DECOMP_DONT_INLINE {
    EGG::Vector2f copy(pos);
    return fn_801CE28C(pObj->mpUnk98, &copy, pObj->mpLayout);
}

/**
 * @brief Walks the cursor along the item grid from the held buttons
 * @details The cursor only moves along one of the three columns of the item
 * grid at a time: the held direction picks the column, and the item index is
 * wrapped into the item count of that column.
 *
 * @param pObj Cursor object
 * @param index Item the cursor points at
 * @return Item the cursor points at after this frame
 */
extern "C" s32 fn_801F9848(Unk801F9150Obj* pObj, s32 index) {
    s32 dx = 0;
    s32 dy = 0;

    if (pObj->mUnkD5 == 1) {
        s32 item = pObj->mUnkCC;

        if (item < 5) {
            dx = 0;
            dy = 0;
        } else if (item < 7) {
            dx = item - 4;
            dy = 0;
        }

        u32 hold = RPSysCoreController::getActiveController()->mCursorHold;

        if (hold & 0x10008) {
            dy = dy - 1;
        }
        if (hold & 0x40001) {
            dx = dx - 1;
        }
        if (hold & 0x80002) {
            dx++;
        }
        if (hold & 0x20004) {
            dy++;
        }

        s32 count = pObj->mUnk8C[(dx + 3) % 3];
        s32 row = pObj->mUnk80[(dx + 3) % 3];
        s32 next = (row + (dy + pObj->mUnk8C[(dx + 3) % 3])) % count;

        s32 wrapped = dx + 3;
        if ((wrapped % 3) == 0) {
            pObj->mUnkCC = next;
            pObj->mUnk80[0] = next;
        } else if ((wrapped % 3) < 3) {
            pObj->mUnkCC = (wrapped % 3) + 4;
            pObj->mUnk80[1] = 0;
            pObj->mUnk80[2] = 0;
        }

        return pObj->mUnkCC;
    }

    u32 hold = RPSysCoreController::getActiveController()->mCursorHold;

    if ((hold & 0x10008) || (hold & 0x20004) || (hold & 0x40001) ||
        (hold & 0x80002)) {
        s32 item = pObj->mUnkC4;

        pObj->mUnkD5 = 1;
        pObj->mUnkCC = item;

        if (item < 5) {
            pObj->mUnk80[0] = item;
        } else if (item < 7) {
            pObj->mUnk80[1] = 0;
            pObj->mUnk80[2] = 0;
        }

        return item;
    }

    return index;
}

/**
 * @brief Projects the active cursor position to screen coordinates
 */
extern "C" s32 fn_801F9784(Unk801F9150Obj* pObj) DECOMP_DONT_INLINE {
    Unk801F9784Ctrl ctrl =
        *(Unk801F9784Ctrl*)(spActiveController__19RPSysCoreController + 0x14);

    pObj->mCursorPos.x = -5000.0f;
    pObj->mCursorPos.y = -5000.0f;

    if (ctrl.field5E > 0) {
        const EGG::Vector2f& rCursor =
            RPSysCursorDrawMgr::instance()->getActiveCursorPos();
        pObj->mCursorPos.x = rCursor.x;
        pObj->mCursorPos.y = rCursor.y;

        nw4r::math::VEC2 pos = pObj->mCursorPos;
        nw4r::math::VEC2 screen;

        fn_801F9710(&screen, (u32)pObj, &pos);

        pObj->mScreenPos.x = screen.x;
        pObj->mScreenPos.y = screen.y;

        return 1;
    }

    return 0;
}

/**
 * @brief Converts a position to normalized screen coordinates
 */
extern "C" void fn_801F9710(nw4r::math::VEC2* pOut, u32 unused,
                            const nw4r::math::VEC2* pIn) DECOMP_DONT_INLINE {
    (void)unused;
    pOut->x = pIn->x / (f32)(u16)((u32)EGG::Screen::GetSizeXMax() >> 1);
    pOut->y = pIn->y / (f32)(u16)((u32)EGG::Screen::GetSizeYMax() >> 1);
}

/**
 * @brief Tests whether this object is in state 2
 *
 * @param pObj Object
 */
extern "C" u32 fn_801F96FC(Unk801F9150Obj* pObj) {
    return pObj->mUnk04 == 2;
}

/**
 * @brief Applies the selected queued scene
 *
 * @param pObj Object
 */
extern "C" u32 fn_801F96BC(Unk801F9150Obj* pObj) {
    s32 idx = pObj->mUnkD0;
    // @bug Never true: the index cannot be both negative and at least 7
    if (idx < 0 && idx >= 7) {
        pObj->mUnkD0 = 0;
    }
    RPSysQueuedScene::instance()->setNextSceneID(lbl_80388608[pObj->mUnkD0]);
    return 1;
}

/**
 * @brief Sets the screen this object draws on
 *
 * @param pObj Object
 * @param pScreen Screen
 */
extern "C" void fn_801F96B4(Unk801F9150Obj* pObj, RPGrpScreen* pScreen) {
    pObj->mpUnk5A0 = pScreen;
}

/**
 * @brief Plays the cursor sound of the selected index
 *
 * @param pObj Object
 * @param index Selected index
 * @param pos Cursor position (copied, not used)
 */
extern "C" void fn_801F95A0(Unk801F9150Obj* pObj, s32 index,
                            nw4r::math::VEC2 pos) {
    EGG::Vector2f copy(pos);

    if (pObj->mUnkD6 == 1) {
        if (index >= 5 || (index < 5 && pObj->mUnkD0 >= 5) ||
            pObj->mUnkC4 >= 5) {
            const char* pName = "RP_COMMON_SE_KEY_CURSOR_02";
            RPSndAudioMgr::instance()->startSystemSe(pName);
        } else {
            const char* pName = "RP_COMMON_SE_KEY_CURSOR_01";
            RPSndAudioMgr::instance()->startSystemSe(pName);
        }
    } else {
        pObj->mUnkD6 = 1;
    }
}

/**
 * @brief Maps the queued scene's state to a scene index
 */
extern "C" u32 fn_801F9534() {
    switch (RPSysQueuedScene::instance()->getNextSceneID()) {
    case 6:
        return 0;
    case 3:
        return 1;
    case 4:
        return 2;
    case 5:
    case 14:
        return 3;
    case 7:
        return 4;
    case 10:
        return 5;
    case 11:
    case 12:
    case 13:
        return 6;
    default:
        return 0;
    }
}

/**
 * @brief Creates the player table object
 */
extern "C" void fn_801F94C8() {
    Unk801F94C8* pObj = (Unk801F94C8*)::operator new(sizeof(Unk801F94C8));

    if (pObj != NULL) {
        // TODO(fork): the constructor is not recovered yet, so its vtable is
        // stored by hand.
        *(void**)pObj = lbl_803C2E58;
        pObj->mpTable04 = NULL;
        pObj->mUnk08 = 0;

        Unk801F6EBC* pTable =
            (Unk801F6EBC*)::operator new(sizeof(Unk801F6EBC));
        if (pTable != NULL) {
            pTable = fn_801F704C(pTable);
        }
        pObj->mpTable04 = pTable;
    }
    lbl_804BF740 = pObj;
}

/**
 * @brief Releases the player table object
 */
extern "C" void fn_801F9484() {
    delete lbl_804BF740;
    lbl_804BF740 = NULL;
}

/**
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Free flag
 */
extern "C" void* fn_801F9444(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Clears every entry of this object's tables
 *
 * @param pObj Object
 */
extern "C" void fn_801F9430(Unk801F94C8* pObj) {
    pObj->mpTable04->VF_0x0C();
}

/**
 * @brief Updates every entry of this object's tables
 *
 * @param pObj Object
 */
extern "C" void fn_801F941C(Unk801F94C8* pObj) {
    pObj->mpTable04->VF_0x10();
}

/**
 * @brief Gets the number of active players
 */
extern "C" s32 fn_801F9410() {
    return RPSysPlayerMgr::instance()->getPlayerNum();
}

/**
 * @brief Gets the number of connected controllers
 */
extern "C" s32 fn_801F9404() {
    return RPSysPlayerMgr::instance()->getRemoteNum();
}

/**
 * @brief Gets the entry this object currently holds
 *
 * @param pObj Object
 */
extern "C" u32 fn_801F93FC(Unk801F94C8* pObj) {
    return pObj->mUnk08;
}

/**
 * @brief Gets the controller channel of the specified player
 *
 * @param player Player index
 */
extern "C" u32 fn_801F93C4(void*, int player) {
    RPSysPlayerMgr* pMgr = RPSysPlayerMgr::instance();

    if (pMgr->getPlayerNum() <= player) {
        player = 0;
    }
    return pMgr->getChannel(player);
}

/**
 * @brief Gets the entry at the specified index, clamped
 *
 * @param pObj Object
 * @param index Entry index
 */
extern "C" void* fn_801F9390(Unk801F94C8* pObj, int index) {
    if (index < 0) {
        return fn_801F6F2C(pObj->mpTable04, pObj->mUnk08);
    }
    if (RPSysPlayerMgr::instance()->getPlayerNum() <= index) {
        index = 0;
    }
    return fn_801F6F2C(pObj->mpTable04, index);
}

/**
 * @brief Formats a value as a message
 *
 * @param value Value to test
 */
extern "C" const wchar_t* fn_801F938C(f32 value) {
    return fn_801F72D4(value);
}

/**
 * @brief Hands the current entry to fn_801F803C
 *
 * @param pObj Object
 */
extern "C" void fn_801F935C(Unk801F94C8* pObj) {
    fn_801F803C(fn_801F6F2C(pObj->mpTable04, pObj->mUnk08));
}

/**
 * @brief Gets the score entry of a player, falling back to the current one
 */
static inline Unk801F6EBC_Entry* GetScoreEntry(Unk801F94C8* pObj, s32 index) {
    if (index < 0) {
        return fn_801F6F1C(pObj->mpTable04, pObj->mUnk08);
    }

    if (RPSysPlayerMgr::instance()->getPlayerNum() <= index) {
        index = 0;
    }

    return fn_801F6F1C(pObj->mpTable04, index);
}

/**
 * @brief Gets the best entry of a player, falling back to the current one
 */
static inline Unk801F6EBC_Entry* GetBestEntry(Unk801F94C8* pObj, s32 index) {
    if (index < 0) {
        return fn_801F6F2C(pObj->mpTable04, pObj->mUnk08);
    }

    if (RPSysPlayerMgr::instance()->getPlayerNum() <= index) {
        index = 0;
    }

    return fn_801F6F2C(pObj->mpTable04, index);
}

/**
 * @brief Updates a player entry against a sort key
 *
 * @param pObj Object holding the entry arrays
 * @param pEntry Entry key to compare against
 * @param index Player index, or a negative value for the current player
 */
extern "C" void fn_801F9150(Unk801F94C8* pObj, const Unk80206A70* pEntry,
                            s32 index) {
    Unk801F6EBC_Entry* pEntry1;
    Unk801F6EBC_Entry* pEntry2;
    Unk80206A70 tmp74;
    Unk80206A70 tmp50;
    Unk80206A70 tmp2C;
    Unk80206A70 tmp08;

    pEntry1 = GetScoreEntry(pObj, index);
    pEntry2 = GetBestEntry(pObj, index);

    tmp74.mpVtbl = lbl_803C34D8;
    tmp74.mKey = pEntry->mKey;
    fn_801F7B80(pEntry1, &tmp74);

    fn_80206AE8(&tmp50);

    fn_801F7D58(&tmp08, pEntry2);
    tmp50.mKey = tmp08.mKey;
    fn_80206A30(&tmp08, -1);

    fn_80206AE8(&tmp2C);

    pEntry2->mUnk29 = (u8)fn_80206670(&tmp50, &tmp74, &tmp2C);
    fn_801F7B80(pEntry2, &tmp2C);

    s32 count = fn_80206E1C(&tmp2C);
    u8 medal = fn_801F7FE4(pEntry2);
    if (count > medal) {
        pEntry2->mUnk28 = 1;
        fn_801F7FD4(pEntry2, count & 0xFF);
    } else {
        pEntry2->mUnk28 = 0;
    }

    fn_80206A30(&tmp2C, -1);
    fn_80206A30(&tmp50, -1);
    fn_80206A30(&tmp74, -1);
}
