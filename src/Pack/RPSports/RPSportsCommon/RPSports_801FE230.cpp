#include <Pack/types_pack.h>
#include <Pack/RPSystem.h>
#include <Pack/RPKernel.h>
#include <Pack/RPAudio.h>
#include <Pack/RPUtility/RPUtlRandom.h>

#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPKernel/RPSysEffectCreator.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsButtonA.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801FE230.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPSystem/RPSysSaveDataMgr.h>

#include <egg/core.h>
#include <egg/gfxe/eggScreen.h>
#include <nw4r/lyt.h>

// Extern Functions
extern "C" void fn_801CFD64(UnkButtonA* pButton);
extern "C" void fn_801CFE90(UnkButtonA* pButton);
extern "C" void fn_801CFFE8(UnkButtonA* pButton);
extern "C" void fn_801D0044(UnkButtonA* pButton, void* pArg, u32 arg);
extern "C" void fn_801CE228(Unk801CDD90* pTable, RPSysLayout* pLayout);
extern "C" s32 fn_801CE31C(Unk801CDD90* pTable, s32 index, s32 mode,
                           RPSysLayout* pLayout);
extern "C" void* fn_801CE134(Unk801CDD90* pTable, s32 index);
extern "C" void fn_801CE28C(Unk801CDD90* pTable, Vec2 pos,
                            RPSysLayout* pLayout);
extern "C" void fn_801C9778(Unk801FE230Cursor* pCursor, u32 mode);
extern "C" void fn_801D6E40(void* pObj, u32 arg, u32 arg2, RPSysMessage* pMsg,
                            u32 id, u32 id2, ...);
extern "C" void fn_801D715C(void* pObj);
extern "C" void fn_801D6224(void* pObj, s32, s32, RPSysMessage* pMsg, u32 id,
                            u32 id2, ...);
extern "C" void fn_801FDDB0(Unk801FE230* pThis);
extern "C" void fn_801FDFB4(Unk801FE230* pThis, RPSysLayout* pLayout);
extern "C" void fn_801FDEA4(Unk801FE230* pThis, RPSysLayout* pLayout);
extern "C" void fn_801F90E0(void* pOut, void* pMgr, s32 index);
extern "C" void fn_801FF234(nw4r::math::VEC2* pOut, const Unk801FE230*,
                            const nw4r::math::VEC2* pIn)
    __attribute__((never_inline));
extern "C" u32 lbl_80388F90[];
extern "C" char lbl_80389028[];

// Extern Data
extern Unk801FE230Sys* lbl_804BF708;
extern Unk801FE230EffectRes* lbl_804BF720;
extern s32 sTVMode__Q23EGG6Screen;
extern u16 sTVModeWidths__Q23EGG6Screen[2];
extern u16 sTVModeHeights__Q23EGG6Screen[2];

/**
 * @brief Sets the object's cursor pane position
 *
 * @param pThis Training menu object
 * @param pPos New position
 */
extern "C" void fn_801FEE6C(Unk801FE230* pThis, const nw4r::math::VEC2* pPos) {
    pThis->mpPane->SetTranslate(nw4r::math::VEC3(pPos->x, pPos->y, 0.0f));
}

/**
 * @brief Tests whether the object's state is the third one
 *
 * @param pThis Training menu object
 */
extern "C" s32 fn_801FEEA0(Unk801FE230* pThis) {
    return pThis->mUnk04 == 3;
}

/**
 * @brief Tests whether the object's state is the first one
 *
 * @param pThis Training menu object
 */
extern "C" s32 fn_801FEEB4(Unk801FE230* pThis) {
    return pThis->mUnk04 == 1;
}

/**
 * @brief Clears the object's display state
 *
 * @param pThis Training menu object
 */
extern "C" void fn_801FEF64(Unk801FE230* pThis) {
    pThis->mpPane->SetVisible(false);
    fn_801CE228(pThis->mpUnk24, pThis->mpLayout);
    fn_801CE228(pThis->mpUnk64, pThis->mpLayout);
    fn_801C9778(&pThis->mCursor, 0);
}

/**
 * @brief Starts the training menu
 *
 * @param pThis Training menu object
 */
extern "C" void fn_801FEFC0(Unk801FE230* pThis) {
    fn_801FDDB0(pThis);
    if (pThis->mUnk33C != -1) {
        pThis->mUnk20 = 3;
    } else {
        pThis->mUnk20 = 5;
    }
    pThis->mUnk04 = 2;

    RPSysLytAnmObj* pAnmObj = pThis->mpAnmObj;
    s32 frameNum =
        pAnmObj->mFrameCtrl.mEndFrame - pAnmObj->mFrameCtrl.mStartFrame;
    f32 rate = pAnmObj->mFrameCtrl.mUpdateRate;
    pThis->mUnk84 = (s32)((f32)frameNum / rate);
    pAnmObj->restart();

    pThis->mpPane->SetVisible(true);
    fn_801D715C(pThis->mpUnkC0);
    fn_801D6E40(pThis->mpUnkC0, 0, 1, pThis->mpCourseMsg, lbl_80388F90[2],
                lbl_80388F90[3], 0);
}

/**
 * @brief Positions the object's layout cursor
 *
 * @param pThis Training menu object
 * @param pPos Cursor position
 */
extern "C" void fn_801FF1F4(Unk801FE230* pThis, const Vec2* pPos) {
    fn_801CE28C(pThis->mpUnk24, *pPos, pThis->mpLayout);
}

/**
 * @brief Converts a cursor position into normalized screen coordinates
 *
 * @param pOut Normalized position
 * @param pThis Training menu object (unused)
 * @param pIn Cursor position
 */
extern "C" void fn_801FF234(nw4r::math::VEC2* pOut, const Unk801FE230*,
                            const nw4r::math::VEC2* pIn)
    __attribute__((never_inline)) {
    pOut->x = pIn->x / (f32)(u16)((u32)sTVModeWidths__Q23EGG6Screen
                                      [sTVMode__Q23EGG6Screen] >>
                                  1);
    pOut->y = pIn->y / (f32)(u16)((u32)sTVModeHeights__Q23EGG6Screen
                                      [sTVMode__Q23EGG6Screen] >>
                                  1);
}

/**
 * @brief Updates the cursor position
 *
 * @param pThis Training menu object
 * @return Whether the cursor is on screen
 */
extern "C" s32 fn_801FF2A8(Unk801FE230* pThis) {
    EGG::CoreStatus status = *RPSysCoreController::getActiveController()
                                  ->getCoreStatus();

    pThis->mCursorPos.x = -5000.0f;
    pThis->mCursorPos.y = -5000.0f;
    if (status.dpd_valid_fg > 0) {
        const nw4r::math::VEC2& rPos =
            RPSysCursorDrawMgr::instance()->getActiveCursorPos();
        pThis->mCursorPos.x = rPos.x;
        pThis->mCursorPos.y = rPos.y;
        nw4r::math::VEC2 pos = pThis->mCursorPos;
        nw4r::math::VEC2 norm;
        fn_801FF234(&norm, pThis, &pos);
        pThis->mCursorNorm.x = norm.x;
        pThis->mCursorNorm.y = norm.y;
        return 1;
    }
    return 0;
}

/**
 * @brief Opens the training games in the save data
 *
 * @param pThis Training menu object
 */
extern "C" void fn_801FF36C(Unk801FE230* pThis) {
    pThis->mpSaveDataMgr = NULL;
    pThis->mpSaveDataMgr = RPSysSaveDataMgr::instance();

    RPSportsSystemData data = pThis->mpSaveDataMgr->getSportsSystemData();

    s32 selected = 0;
    for (s32 i = 0; i < 15; i++) {
        if (data.isGameOpen(i)) {
            if (i % 3 != 0) {
                selected = i;
            }
        }
    }

    if (data.isGameOpenDemo(selected) != 1) {
        if (selected % 3 != 0) {
            data.setGameOpenDemo(selected, true);
            pThis->mUnk33C = selected;
        }
    } else {
        pThis->mUnk33C = -1;
    }

    for (s32 row = 0; row < 5; row++) {
        for (s32 col = 0; col < 3; col++) {
            s32 idx = col + row * 3;
            if (col == 0) {
                pThis->mGameOpen[idx] = 1;
                data.setGameOpenDemo(idx, true);
            } else if (data.isGameOpenDemo(idx) == 1) {
                pThis->mGameOpen[idx] = 1;
            } else {
                pThis->mGameOpen[idx] = 0;
            }
        }
    }

    for (s32 i = 0; i < 15; i++) {
        data.setGameOpen(i, false);
    }

    pThis->mpSaveDataMgr->setSportsSystemData(data);
    pThis->mpSaveDataMgr->saveAsync();
}

/**
 * @brief Initializes the selected training game from the global state
 *
 * @param pThis Training menu object
 */
extern "C" void fn_801FF500(Unk801FE230* pThis) {
    Unk801FE230Sys* pSys = lbl_804BF708;
    s32 mode = pSys->mState;
    s32 state = pSys->mMode;
    s32 offset = pSys->mOffset;

    pThis->mUnk33C = -1;
    pThis->mGameOpen[0] = 1;
    pThis->mGameOpen[1] = 1;
    pThis->mGameOpen[2] = 1;
    pThis->mGameOpen[3] = 1;
    pThis->mGameOpen[4] = 1;
    pThis->mGameOpen[5] = 1;
    pThis->mGameOpen[6] = 1;
    pThis->mGameOpen[7] = 1;
    pThis->mGameOpen[8] = 1;
    pThis->mGameOpen[9] = 1;
    pThis->mGameOpen[10] = 1;
    pThis->mGameOpen[11] = 1;
    pThis->mGameOpen[12] = 1;
    pThis->mGameOpen[13] = 1;
    pThis->mGameOpen[14] = 1;

    switch (state) {
    case 0:
        state = 1;
        break;
    case 1:
        state = 0;
        break;
    case 2:
        state = 3;
        break;
    case 3:
        state = 4;
        break;
    case 4:
        state = 2;
        break;
    }

    if (mode == 2) {
        pThis->mUnk88 = 0;
        return;
    }
    pThis->mUnk88 = offset + state * 3;
}

/**
 * @brief Creates the training menu layout and its resources
 *
 * @param pThis Training menu object
 * @param pArchive Local game archive
 * @param pHeap Heap to create the layout objects in
 * @param pEffectArchive Common archive that holds the effect resources
 */
extern "C" void fn_801FF6F0(Unk801FE230* pThis, EGG::Archive* pArchive,
                            EGG::Heap* pHeap, EGG::Archive* pEffectArchive) {
    void* pFile = RPSysResourceManager::GetFileFromArchive(pArchive,
                                                          lbl_80389028 + 0x4C3,
                                                          NULL);
    pThis->mpAccessor->mountArchive(pFile, NULL);

    pThis->mpLayout = RPSysLayout::create(NULL, pThis->mpAccessor,
                                          lbl_80389028 + 0x4D0);

    pThis->mpAnmObj = pThis->mpLayout->createAnmObj(
        NULL, pThis->mpAccessor, lbl_80389028 + 0x4E2);
    pThis->mpAnmObj->mFrameCtrl.mPlayMode = 0;
    pThis->mpLayout->bindAnmObjToPane(pThis->mpAnmObj, lbl_80389028 + 0x3C8,
                                      true);

    s32 frameNum = pThis->mpAnmObj->mFrameCtrl.mEndFrame -
                   pThis->mpAnmObj->mFrameCtrl.mStartFrame;
    f32 rate = pThis->mpAnmObj->mFrameCtrl.mUpdateRate;
    pThis->mUnk84 = (s32)((f32)frameNum / rate);

    pThis->mCursor.create(pHeap);

    void* pMsgRes = RPSysResourceManager::GetMessageResource(lbl_80389028 + 0x4FF);
    pThis->mpTitleMsg = new RPSysMessage(pMsgRes, NULL);

    fn_801FDFB4(pThis, pThis->mpLayout);

    void* pMsgRes2 =
        RPSysResourceManager::GetMessageResource(lbl_80389028 + 0x512);
    pThis->mpCourseMsg = new RPSysMessage(pMsgRes2, NULL);

    void* pRes1 = RPSysResourceManager::GetFileFromArchive(
        pEffectArchive, lbl_80389028 + 0x525, NULL);
    void* pRes2 = RPSysResourceManager::GetFileFromArchive(
        pEffectArchive, lbl_80389028 + 0x542, NULL);
    RPSysEffectCreator* pCreator = lbl_804BF720->mpCreator;
    pCreator->setEffectResource(pRes1, pRes2);

    if (sTVMode__Q23EGG6Screen == EGG::Screen::TV_MODE_WIDE) {
        pThis->mpEffect = new RPSysEffect(lbl_80389028 + 0x55F, 2, 0);
    } else {
        pThis->mpEffect = new RPSysEffect(lbl_80389028 + 0x56E, 2, 0);
    }
}

/**
 * @brief Initializes the object's layout accessor and cursor counters
 *
 * @param pThis Training menu object
 */
extern "C" void fn_801FF904(Unk801FE230* pThis) {
    pThis->mpAccessor = RPSysLytResAccessor::create(NULL);
    pThis->mUnk90 = 0;
    pThis->mUnk94 = 0;
    pThis->mUnk88 = 0;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_801FF948() {}

/**
 * @brief Sets the visible flag of the part's button
 *
 * @param pThis Menu part
 * @param value New flag
 */
extern "C" void fn_801FF94C(Unk801FE230Part* pThis, u8 value) {
    pThis->mpButton->unk21 = value;
}

/**
 * @brief Sets one of four flags, or a flag at an index
 *
 * @param pThis Menu part
 * @param index Flag index
 */
extern "C" void fn_801FF958(u8* pObj, s32 index) {
    if (index < 0) {
        pObj[0xF] = 1;
        pObj[0xE] = 1;
        pObj[0xD] = 1;
        pObj[0xC] = 1;
    } else {
        pObj[index + 0xC] = 1;
    }
}

/**
 * @brief Clears four flags
 *
 * @param pThis Menu part
 */
extern "C" void fn_801FF988(u8* pObj) {
    pObj[0xF] = 0;
    pObj[0xE] = 0;
    pObj[0xD] = 0;
    pObj[0xC] = 0;
}

/**
 * @brief Tests whether the part's state is zero
 *
 * @param pThis Menu part
 */
extern "C" u32 fn_801FF9A0(s32* pObj) {
    return pObj[2] == 0;
}

/**
 * @brief Tests whether the part's state is zero or three
 *
 * @param pThis Menu part
 */
extern "C" s32 fn_801FF9B0(s32* pObj) {
    s32 value = pObj[2];
    s32 result = 1;
    if (value != 0 && value != 3) {
        result = 0;
    }
    return result;
}

/**
 * @brief Attaches one of the part's panes to its button
 *
 * @param pThis Menu part
 * @param value Pane index
 */
extern "C" void fn_801FF9D0(Unk801FE230Part* pThis, u32, u32 value) {
    fn_801CFD64(pThis->mpButton);
    pThis->mUnk00 = value;
    pThis->mState = 1;
}

/**
 * @brief Draws the part's button
 *
 * @param pThis Menu part
 */
extern "C" void fn_801FFA18(Unk801FE230Part* pThis) {
    fn_801CFE90(pThis->mpButton);
}

/**
 * @brief Releases the part's button and clears its state
 *
 * @param pThis Menu part
 */
extern "C" void fn_801FFC74(Unk801FE230Part* pThis) {
    fn_801CFFE8(pThis->mpButton);
    pThis->mState = 0;
}

/**
 * @brief Creates the part's button
 *
 * @param pThis Menu part
 * @param pArg Heap or archive the button is created from
 */
extern "C" void fn_801FFCAC(Unk801FE230Part* pThis, void* pArg) {
    // TODO(fork): retail allocates 0x24 bytes; UnkButtonA is declared 0x30.
    UnkButtonA* pButton = static_cast<UnkButtonA*>(::operator new(0x24));
    pThis->mpButton = pButton;
    fn_801D0044(pButton, pArg, 0);
}

/**
 * @brief Sets the expression switcher's interval
 *
 * @param pThis Expression switcher
 * @param value New interval
 */
extern "C" void fn_801FFCF8(Unk801FE230Expression* pThis, f32 value) {
    pThis->mInterval = value;
}

/**
 * @brief Sets a word of the expression switcher
 *
 * @param pThis Expression switcher
 * @param value New value
 */
extern "C" void fn_801FFE88(Unk801FE230Expression* pThis, u32 value) {
    pThis->mUnk04 = value;
}

/**
 * @brief Sets the expression switcher's model
 *
 * @param pThis Expression switcher
 * @param pModel New model
 */
extern "C" void fn_801FFE90(Unk801FE230Expression* pThis, RPGrpModel* pModel) {
    pThis->mpModel = pModel;
}

/**
 * @brief Initializes the expression switcher
 *
 * @param pThis Expression switcher
 */
extern "C" void fn_801FFE98(Unk801FE230Expression* pThis) {
    pThis->mpModel = NULL;
    pThis->mUnk04 = 0;
    pThis->mTimer = 0.0f;
    pThis->mInterval = 1.0f;
    pThis->mState = 0;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_801FFEBC() {}

/**
 * @brief Resets the medal's counters
 *
 * @param pThis Medal object
 */
extern "C" void fn_801FFEC0(Unk801FE230Medal* pThis) {
    u32 flags = pThis->mUnk6C;
    pThis->mUnk18 = 0;
    pThis->mUnk6C = flags | 1;
    pThis->mUnk84 = 0x3C;
}

/**
 * @brief Copies a parameter block onto a game icon
 *
 * @param pIcon Game icon
 * @param pParams Parameter block
 */
extern "C" void fn_802005BC(Unk801FE230Icon* pIcon,
                            const Unk801FE230IconParams* pParams) {
    pIcon->mData = pParams->mData;
}
