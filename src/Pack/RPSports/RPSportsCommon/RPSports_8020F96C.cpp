#include <Pack/types_pack.h>
#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>
#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsButtonA.h>
#include <Pack/RPSports/RPSportsCommon/Unk801CBB00.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801F8268.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_8020B340.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_8020F96C.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPKernel/RPSysEffectCreator.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_80213E14.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>

// Extern Functions
extern "C" s32 fn_801CE28C(void* pObj, void* pVec, void* pLayout);
extern "C" void fn_80211B60(Unk80213E14Socket* pObj, void* pArg, s32 a, s32 b,
                            s32 c, s32 d);

/** @todo Unknown class constructed at fn_8020B900 */
extern "C" void* fn_8020B900(void* pMem);

/** @todo Unknown class constructed at fn_8020F530 */
extern "C" void* fn_8020F530(void* pMem, s32 arg);

/** @todo Unknown class constructed at fn_801CE024 */
extern "C" void* fn_801CE024(void* pMem);

extern "C" void fn_8021442C(void);
extern "C" void fn_801D017C(Vec2* pDst, const Vec2* pSrc);
extern "C" bool fn_801CEAC8(void* pObj, s32 playerNo);
extern "C" void fn_801CEA9C(void* pObj, s32 playerNo);
extern "C" void fn_802131C8(Unk80213E14Socket* pObj, s32* pRing, void* pArg,
                            s32 a, s32 b, s32 c, void* pMode,
                            const void* pArg2);
extern "C" void fn_80213E14(void* pObj, s32* pRing, void* pArg, s32 mode,
                            void* pMode, s32 flag);
extern "C" void fn_80213B60(void* pObj, s32* pRing, void* pArg, s32 a,
                            void* pMode, s32 flag);
extern "C" RPSysKokeshiIcon* fn_801F84B8(Unk801F8268* pObj);
extern "C" void fn_801CDDFC(void* pCounter, s32 value);
extern "C" void fn_801CDD90(void* pCounter, s32 level);
extern "C" void* fn_801CE528(void* pObj);
extern "C" void* fn_801CBB00(void* pObj);
extern "C" void fn_801CB57C(Unk801CBB00* pObj, s32 index,
                            RPSysLytAnmObj* pAnm);
extern "C" void fn_801CB524(Unk801CBB00* pObj, s32 index, u32 value);
extern "C" void fn_8020FB5C(Unk803C36C8* pObj, RPSysLayout* pLayout);
extern "C" void fn_8020F96C(Unk803C36C8* pObj, RPSysLayout* pLayout);
extern "C" void fn_8020F030(void* pObj, RPSysLayout* pLayout);
extern "C" void fn_8020B6DC(void* pObj);
extern "C" void fn_8020B340(void* pObj);
extern "C" void fn_8020B6CC(void* pObj, void* pArg);
extern "C" void fn_801CFFE8(void* pObj);
extern "C" void fn_801CB504(void* pObj, s32 arg);
extern "C" void fn_8020EB6C(void* pObj, void* pArg);
extern "C" u32 fn_8020E994(void* pObj);
extern "C" void fn_8020C78C(void* pObj);
extern "C" void fn_8020E3F8(void* pObj);
extern "C" void fn_8020EEA4(void* pObj);
extern "C" void fn_8020F718(void* pObj, nw4r::math::VEC2 pos);
extern "C" void fn_801CE31C(void* pMgr, s32 index, s32 mode,
                            RPSysLayout* pLayout);
extern "C" void fn_801CBA0C(void* pObj, RPSysLayout* pLayout);
extern "C" s32 fn_801CE040(void* pMgr, s32 index);
extern "C" RPSysLytBounding* fn_801CE134(void* pMgr, s32 index);
extern "C" void fn_801C8A08(void* pCursor, RPSysLytBounding* pBounding);
extern "C" void fn_801C9778(void* pCursor, s32 flag);
extern "C" void fn_801C8330(nw4r::math::VEC2* pOut, void* pCursor);
extern "C" s32 fn_801CB52C(void* pObj);
extern "C" bool fn_801CFCD4(UnkButtonA* pButton);
extern "C" void fn_801CFCE8(UnkButtonA* pButton);
extern "C" void fn_801CFD64(UnkButtonA* pButton, nw4r::lyt::Pane* pPane,
                            f32 x, f32 y);
extern "C" u32 fn_801D0120(s32 playerNo);
extern "C" nw4r::math::VEC2 fn_801D01F0(nw4r::lyt::Pane* pPane);
extern "C" bool fn_802095C8(void);
extern "C" void* lbl_804BF5A0;

// Extern Data
/**
 * @brief Mode object at lbl_804BF708, as seen by this unit
 *
 * TODO(fork): placeholder name; RPGolConfig.cpp declares the same global as
 * GolSys, with an extra member at 0xAC.
 */
struct Unk8020F96CMode {
    char unk00[0x8]; // at 0x0
    s32 mUnk08;      // at 0x8
    s32 mUnk0C;      // at 0xC
};

extern "C" Unk8020F96CMode* lbl_804BF708;

struct Unk80211CB4RecordArg {
    char unk00[0x8];
    u8 mUnk08; // at 0x8
};

struct Unk80211CB4Record {
    s32 mRankNew;  // at 0x0
    s32 mRankPrev; // at 0x4
    char unk08[0x10 - 0x8];
    Unk80211CB4RecordArg* mpArg0; // at 0x10
};

extern "C" void fn_8020B89C(void* pObj, void* pArg);
extern "C" void fn_801D0044(void* pObj, void* pArg, int arg);
extern "C" void fn_80214320(void* pObj, void* pArg, int arg);

extern "C" const char lbl_8038AB50[];
extern "C" const char* lbl_804BDDC0;
extern "C" const char* lbl_804BDDA8;
extern "C" const char* lbl_804BDDB0[2];
extern "C" const char* lbl_804BDDB8[2];
extern "C" void* lbl_804BF728;
extern "C" void* lbl_804BF760;

/**
 * @brief Effect creator holder at lbl_804BF728, as seen by this unit
 */
struct Unk804BF728 {
    char unk00[0x34];            // at 0x0
    RPSysEffectCreator* mpCreator; // at 0x34
};

extern "C" void fn_801CB574(void* pObj, nw4r::lyt::Pane* pPane);
extern "C" void fn_801CB56C(void* pObj, nw4r::lyt::Pane* pPane);
extern "C" void fn_801CE404(void* pObj, s32 index, void* pAnm);
extern "C" void fn_801CE228(void* pObj, RPSysLayout* pLayout);
extern "C" void fn_8020EF88(void* pObj, nw4r::lyt::Pane* pPane0,
                            nw4r::lyt::Pane* pPane1,
                            nw4r::lyt::Pane* pPane2);
extern "C" const char* lbl_803C35F8[];

/**
 * @brief Animation object flags, as seen by this unit
 */
struct RPSportsAnmFlags {
    u8 pad_00[0xB4]; // at 0x0
    u8 field_B4;     // at 0xB4
    u8 field_B5;     // at 0xB5
};

/**
 * @brief Sets up a sports-common entry and forwards it
 *
 * @param pObj Object
 * @param pArg Argument
 */
extern "C" void fn_80212000(Unk803C36C8* pObj, u8* pArg) {
    Unk8020F96CMode* pSys = lbl_804BF708;
    s32 a;

    if (RPSysSceneCreator::instance()->getSportID() == 0) {
        a = 1;
    } else if (RPSysSceneCreator::instance()->getSportID() == 1) {
        a = 0;
    } else if (RPSysSceneCreator::instance()->getSportID() == 2) {
        a = 3;
    } else if (RPSysSceneCreator::instance()->getSportID() == 3) {
        a = 4;
    } else if (RPSysSceneCreator::instance()->getSportID() == 4) {
        a = 2;
    }

    s32 b;
    s32 c;

    if (pArg == NULL) {
        b = 2;
    } else {
        if (pSys->mUnk08 == 2) {
            b = 0;
        }
        if (pSys->mUnk08 == 0) {
            b = 1;
        }

        if (a == 0) {
            if (pSys->mUnk0C == 0) {
                c = 2;
            }
            if (pSys->mUnk0C == 1) {
                c = 1;
            }
            if (pSys->mUnk0C == 2) {
                c = 0;
            }
        } else {
            if (pSys->mUnk0C == 0) {
                c = 0;
            }
            if (pSys->mUnk0C == 1) {
                c = 1;
            }
            if (pSys->mUnk0C == 2) {
                c = 2;
            }
        }
    }

    fn_80211B60((Unk80213E14Socket*)pObj, pArg, a, b, c, 0);
}

/**
 * @brief Appends one event of a completed physical test to the socket ring
 */
extern "C" void fn_80211CB4(Unk80213E14Socket* pObj,
                            const Unk80211CB4Record* pRecord) {
    Unk80211CB4RecordArg* pArg0 = pRecord->mpArg0;
    pObj->mCount = 0;
    pObj->mUnk14 = 0;
    u8 player = pArg0->mUnk08;

    if (!fn_801CEAC8(pObj->mpNwc24Mgr, player)) {
        pObj->mEntries[pObj->mCount].mUnk00 = 0;
        pObj->mEntries[pObj->mCount].mUnk02 = 0;
        pObj->mEntries[pObj->mCount].mUnk04 = 0;
        pObj->mEntries[pObj->mCount].mUnk08 = 0;
        pObj->mEntries[pObj->mCount].mUnk0C = 0;
        pObj->mCount++;
        fn_801CEA9C(pObj->mpNwc24Mgr, player);
    }

    s32 diff = pRecord->mRankNew - pRecord->mRankPrev;
    if (diff < -9) {
        pObj->mEntries[pObj->mCount].mUnk00 = 0;
        pObj->mEntries[pObj->mCount].mUnk02 = 0;
        pObj->mEntries[pObj->mCount].mUnk04 = 30;
        pObj->mEntries[pObj->mCount].mUnk08 = -1;
        pObj->mEntries[pObj->mCount].mUnk0C = 0x2A;
        pObj->mCount++;
    } else if (diff < 0) {
        pObj->mEntries[pObj->mCount].mUnk00 = 0;
        pObj->mEntries[pObj->mCount].mUnk02 = 0;
        pObj->mEntries[pObj->mCount].mUnk04 = 30;
        pObj->mEntries[pObj->mCount].mUnk08 = -1;
        pObj->mEntries[pObj->mCount].mUnk0C = 0x2B;
        pObj->mCount++;
    } else if (diff > 9) {
        pObj->mEntries[pObj->mCount].mUnk00 = 0;
        pObj->mEntries[pObj->mCount].mUnk02 = 0;
        pObj->mEntries[pObj->mCount].mUnk04 = 30;
        pObj->mEntries[pObj->mCount].mUnk08 = -1;
        pObj->mEntries[pObj->mCount].mUnk0C = 0x2D;
        pObj->mCount++;
    } else if (diff > 0) {
        pObj->mEntries[pObj->mCount].mUnk00 = 0;
        pObj->mEntries[pObj->mCount].mUnk02 = 0;
        pObj->mEntries[pObj->mCount].mUnk04 = 30;
        pObj->mEntries[pObj->mCount].mUnk08 = -1;
        pObj->mEntries[pObj->mCount].mUnk0C = 0x2C;
        pObj->mCount++;
    } else {
        pObj->mEntries[pObj->mCount].mUnk00 = 0;
        pObj->mEntries[pObj->mCount].mUnk02 = 0;
        pObj->mEntries[pObj->mCount].mUnk04 = 30;
        pObj->mEntries[pObj->mCount].mUnk08 = -1;
        pObj->mEntries[pObj->mCount].mUnk0C = 0x2E;
        pObj->mCount++;
    }

    fn_802131C8(pObj, &pObj->mCount, 0, 0, 2, 0, 0, pRecord);
}

/**
 * @brief Fills the socket's ring and dispatches it to the sport logic
 *
 * @param pSocket Object
 * @param pArg Player object
 * @param a Mode argument
 * @param b Ring kind
 * @param c Dispatch argument
 * @param d Force flag
 */
extern "C" void fn_80211B60(Unk80213E14Socket* pSocket, void* pArg, s32 a, s32 b,
                           s32 c, s32 d) {
    Unk8020F96CMode* pMode = lbl_804BF708;
    s32 playerNo;
    Unk801F8268* pPlayer = (Unk801F8268*)pArg;
    RPSysKokeshiIcon* pIcon = fn_801F84B8(pPlayer);

    pSocket->mCount = 0;
    pSocket->mUnk14 = 0;

    playerNo = pIcon->GetGenInfo().GetPlayerNo();

    if (!fn_801CEAC8(pSocket->mpNwc24Mgr, playerNo) || d != 0) {
        pSocket->mEntries[pSocket->mCount].mUnk00 = 0;
        pSocket->mEntries[pSocket->mCount].mUnk02 = 0;
        pSocket->mEntries[pSocket->mCount].mUnk04 = 0;
        pSocket->mEntries[pSocket->mCount].mUnk08 = 0;
        pSocket->mEntries[pSocket->mCount].mUnk0C = 0;
        pSocket->mCount++;
        if (d == 0) {
            fn_801CEA9C(pSocket->mpNwc24Mgr, playerNo);
        }
    }

    if (b == 0) {
        fn_80213E14(pSocket, &pSocket->mCount, pPlayer, a, pMode, d);
    }
    if (b == 1) {
        fn_80213B60(pSocket, &pSocket->mCount, pPlayer, a, pMode, d);
    }

    fn_802131C8(pSocket, &pSocket->mCount, pPlayer, a, b, c, pMode, NULL);
}

/**
 * @brief Creates the object's layout, sound and Mii resources
 *
 * @param pObj Object
 */
extern "C" void fn_80211A80(Unk803C36C8* pObj) {
    pObj->mpResAccessor = RPSysLytResAccessor::create(NULL);

    void* pMem = ::operator new(0x98);
    if (pMem != NULL) {
        pMem = fn_8020B900(pMem);
    }
    pObj->mpUnk310 = pMem;

    pMem = ::operator new(0x19F8);
    if (pMem != NULL) {
        pMem = fn_8020F530(pMem, 1);
    }
    pObj->mpUnk314 = (Unk803C36C8Sound*)pMem;

    pObj->mpButton = new UnkButtonA;

    pMem = ::operator new(0x18);
    if (pMem != NULL) {
        pMem = fn_801CE024(pMem);
    }
    pObj->mpUnk338 = pMem;

    {
        RPSysKokeshiGenInfo info;
        info.SetGenType(RPSysKokeshiManager::GenType_Player);
        info.SetPlayerNo(0);
        info.SetIconView(RPSysKokeshiManager::IconView_CloseUp);
        info.SetIconWidth(0x60);
        info.SetIconHeight(0x60);

        pObj->mpIcon = new RPSysKokeshiIcon(&info);
    }

    fn_8021442C();
}

/**
 * @brief Loads the menu's layouts, animations, message and effects
 *
 * @param pObj Object
 * @param pCommon Common archive
 * @param pLocal Local archive
 * @param pStaticLocal Static local archive
 */
extern "C" void fn_80211834(Unk803C36C8* pObj, EGG::Archive* pCommon,
                            EGG::Archive* pLocal, EGG::Archive* pStaticLocal) {
    pObj->mpCommonFile =
        RPSysResourceManager::GetFileFromArchive(pCommon, lbl_804BDDC0);
    pObj->mpResAccessor->mountArchive(
        RPSysResourceManager::GetFileFromArchive(pLocal, lbl_8038AB50 + 0x555),
        NULL);

    pObj->mpLayout =
        RPSysLayout::create(NULL, pObj->mpResAccessor, lbl_8038AB50 + 0x561);
    pObj->mpUnk94 =
        RPSysLayout::create(NULL, pObj->mpResAccessor, lbl_8038AB50 + 0x572);

    pObj->mpAnm9C = pObj->mpLayout->createAnmObj(
        NULL, pObj->mpResAccessor, lbl_8038AB50 + 0x583);
    pObj->mpAnm9C->mFrameCtrl.setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    pObj->mpLayout->bindAnmObjToPane(pObj->mpAnm9C, lbl_8038AB50 + 0x130,
                                    true);

    pObj->mAnmFrameRange = pObj->mpAnm9C->getFrameCtrl().mEndFrame -
                           pObj->mpAnm9C->getFrameCtrl().mStartFrame;

    pObj->mpAnmA0 = pObj->mpUnk94->createAnmObj(
        NULL, pObj->mpResAccessor, lbl_8038AB50 + 0x59A);
    pObj->mpAnmA0->mFrameCtrl.setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    pObj->mpUnk94->bindAnmObjToPane(pObj->mpAnmA0, lbl_8038AB50 + 0x130,
                                   true);

    fn_8020FB5C(pObj, pObj->mpLayout);
    pObj->mCursor.create(pStaticLocal);
    fn_8020B89C(pObj->mpUnk310, pStaticLocal);

    void* pMsg = RPSysResourceManager::GetMessageResource(lbl_8038AB50 + 0x5B1);
    pObj->mpMessage = new RPSysMessage(pMsg, NULL);
    pObj->mpLayout->calc();
    pObj->mpPane = pObj->mpLayout->findPane(lbl_804BDDA8);
    pObj->mpIcon->LoadResource(NULL);
    fn_801D0044(pObj->mpButton, pStaticLocal, 0);

    void* pFile1 =
        RPSysResourceManager::GetFileFromArchive(pCommon, lbl_8038AB50 + 0x5C4);
    void* pFile2 =
        RPSysResourceManager::GetFileFromArchive(pCommon, lbl_8038AB50 + 0x5E1);
    ((Unk804BF728*)lbl_804BF728)->mpCreator->setEffectResource(pFile1, pFile2);

    pObj->mpEffect340 = new RPSysEffect(lbl_8038AB50 + 0x5FE, 5, 0);
    pObj->mpEffect33C = new RPSysEffect(lbl_8038AB50 + 0x60E, 5, 0);

    fn_80214320(lbl_804BF760, pObj->mpMessage, 0);
}

/**
 * @brief Resets the object's text, layout and sound state
 *
 * @param pObj Object
 * @param pScreen Screen the object belongs to
 */
extern "C" void fn_80211710(Unk803C36C8* pObj, RPGrpScreen* pScreen) {
    pObj->mUnk68 = 0;
    RPSysLayout* pLayout = pObj->mpLayout;
    pObj->mUnk6C = 0;
    pObj->mUnk60 = 0;

    fn_8020F96C(pObj, pLayout);

    pObj->mUnk71 = 0;
    pObj->mUnk70 = 1;

    pObj->mCursor.reset();

    pObj->mpUnk78 = NULL;
    pObj->mState = 2;
    pObj->mUnk72 = 0;
    pObj->mpUnk308 = lbl_804BF5A0;

    fn_8020F030(pObj->mpUnk314, pObj->mpLayout);

    Unk803C36C8Sound* pMgr;
    u32 value330;
    u32 value310;
    value310 = (u32)pObj->mpUnk310;
    value330 = (u32)pObj->mpCommonFile;
    pMgr = (Unk803C36C8Sound*)pObj->mpUnk314;

    pMgr->mUnk1974 = (u32)pScreen;
    pMgr->mUnk1970 = value330;
    pMgr->mUnk1978 = value310;

    pObj->mpScreen = pScreen;

    Unk8020B340* pText;
    RPSysLayout* p94 = pObj->mpUnk94;
    pText = (Unk8020B340*)pObj->mpUnk310;
    pText->mpLayout = pObj->mpLayout;
    pText->mpUnk94 = p94;

    fn_8020B6DC(pObj->mpUnk310);
    fn_8020B340(pObj->mpUnk310);
    fn_8020B6CC(pObj->mpUnk310, (u8*)pObj->mpIcon + 0x68);
    fn_801CFFE8(pObj->mpButton);

    pObj->mUnk74 = 0;

    fn_801CB504(pObj->mpUnk20[1], 0);
    fn_801CB504(pObj->mpUnk20[6], 0);
    fn_801CB504(pObj->mpUnk20[5], 0);

    fn_8020EB6C(pObj->mpUnk314, pObj->mpIcon);
}

/**
 * @brief Moves the object's cursor position to the active cursor
 *
 * @param pObj Object
 * @return Whether the cursor is valid
 */
extern "C" u32 fn_80211650(Unk803C36C8* pObj) DECOMP_DONT_INLINE {
    RPSysCoreController* pCtrl = RPSysCoreController::getActiveController();
    EGG::CoreStatus status = *pCtrl->getCoreStatus();

    pObj->mUnk7C.x = -5000.0f;
    pObj->mUnk7C.y = -5000.0f;

    if (status.getDPDValidFlag() > 0) {
        const EGG::Vector2f& rPos =
            RPSysCursorDrawMgr::instance()->getActiveCursorPos();

        pObj->mUnk7C.x = rPos.x;
        pObj->mUnk7C.y = rPos.y;

        nw4r::math::VEC2 pos = pObj->mUnk7C;
        Vec2 out;
        fn_801D017C(&out, (const Vec2*)&pos);

        pObj->mUnk84.x = out.x;
        pObj->mUnk84.y = out.y;

        return 1;
    }

    return 0;
}

/**
 * @brief Forwards a position to the object's entries
 *
 * @param pObj Object
 * @param pPos Position
 * @return Index of the entry that took the position, or -1
 */
extern "C" s32 fn_80211610(Unk803C36C8* pObj, const Vec2* pPos) DECOMP_DONT_INLINE {
    Vec2 pos = *pPos;

    return fn_801CE28C(pObj->mpUnk10, &pos, pObj->mpLayout);
}

/**
 * @brief Updates the controller selection state
 *
 * @param pObj Object
 * @param arg Value returned when no input is active
 */
extern "C" u32 fn_80211550(Unk803C36C8* pObj, u32 arg) DECOMP_DONT_INLINE {
    if (pObj->mUnk71 == 1) {
        RPSysCoreController* pCtrl = RPSysCoreController::getActiveController();
        s32 v = pObj->mUnk68;
        u32 trig = pCtrl->getCoreStatus()->getTrigger();

        if ((trig & (EGG::cCORE_BUTTON_UP | EGG::cCORE_FSSTICK_UP)) && v == 0) {
            v++;
        } else if ((trig & (EGG::cCORE_BUTTON_DOWN | EGG::cCORE_FSSTICK_DOWN)) &&
                   v == 1) {
            v--;
        }

        v = v % 2;
        pObj->mUnk68 = v;

        return v;
    }

    RPSysCoreController* pCtrl = RPSysCoreController::getActiveController();
    u32 trig = pCtrl->getCoreStatus()->getTrigger();

    if ((trig & (EGG::cCORE_BUTTON_UP | EGG::cCORE_FSSTICK_UP)) ||
        (trig & (EGG::cCORE_BUTTON_DOWN | EGG::cCORE_FSSTICK_DOWN)) ||
        (trig & (EGG::cCORE_BUTTON_LEFT | EGG::cCORE_FSSTICK_LEFT)) ||
        (trig & (EGG::cCORE_BUTTON_RIGHT | EGG::cCORE_FSSTICK_RIGHT))) {
        pObj->mUnk71 = 1;
        pObj->mUnk68 = pObj->mUnk60;

        return pObj->mUnk68;
    }

    return arg;
}

// TODO(fork): 98.94% registers: the zero constant and the animation pointer
// take swapped scratch registers (r7/r8); every source shape tried gives the
// same allocation.
/**
 * @brief Restarts the object's animations and resets its state
 *
 * @param pObj Object
 */
extern "C" void fn_80211480(Unk803C36C8* pObj) {
    pObj->mUnk0C = 0;
    pObj->mState = 2;
    RPSysLytAnmObj* p1 = pObj->mpAnm9C;
    pObj->mAnmFrameRange = p1->getFrameCtrl().mEndFrame - p1->getFrameCtrl().mStartFrame;
    p1->mFrameCtrl.mFrame = p1->getFrameCtrl().mStartFrame;
    p1->mFrameCtrl.mFlags = 0;
    p1->mFrameCtrl.mIsEnabled = 1;
    RPSysLytAnmObj* p2 = pObj->mpAnmA0;
    p2->mFrameCtrl.mFrame = p2->getFrameCtrl().mStartFrame;
    p2->mFrameCtrl.mFlags = 0;
    p2->mFrameCtrl.mIsEnabled = 1;
    pObj->mpUnk58->SetVisible(false);
    fn_801CDDFC(pObj->mpUnk338, pObj->mAnmFrameRange + 2);
    fn_801CDD90(pObj->mpUnk338, 2);
}

/**
 * @brief Tests whether the object's state is 3
 *
 * @param pObj Object
 */
extern "C" u32 fn_8021146C(Unk803C36C8* pObj) {
    return pObj->mState == 3;
}

// TODO(fork): 99.44% registers, layout: the VEC2 temporaries' stack-slot order
// and the cursor-state register map still differ; the frame timer test is
// spelled >= 1.
/**
 * @brief Updates the sports common menu state machine and cursor
 *
 * @param pObj Object
 */
extern "C" void fn_8021013C(Unk803C36C8* pObj) {
    const char* pName;
    u32 playerFlag;
    nw4r::math::VEC2 cursorPos;

    pObj->mUnk70 = fn_80211650(pObj);

    if (pObj->mState != 2) {
        return;
    }

    if (pObj->mUnk0C == 0xE) {
        if (--pObj->mAnmFrameRange < 0) {
            pObj->mState = 3;
        }
    } else if (pObj->mUnk0C == 0) {
        if (--pObj->mAnmFrameRange < 0) {
            pObj->mUnk0C = 1;
        }
    } else if (pObj->mUnk0C == 1) {
        if (fn_8020E994(pObj->mpUnk314) != 0) {
            pObj->mpUnk50->SetVisible(true);
            pObj->mpUnk54->SetVisible(false);
            pObj->mAnmFrameRange = 0x136;
            fn_801CE31C(pObj->mpUnk1C, 4, 1, pObj->mpLayout);
            fn_801CB504(pObj->mpUnk20[4], 1);
            fn_8020C78C(pObj->mpUnk314);
            pName = lbl_8038AB50 + 0x3DC;
            RPSndAudioMgr::instance()->startSystemSe(pName);
            pObj->mUnk0C = 2;
        }
    } else if (pObj->mUnk0C == 2) {
        if (pObj->mAnmFrameRange < 0) {
            pObj->mUnk0C = 3;
            fn_801CB504(pObj->mpUnk20[6], 1);
            fn_801CB504(pObj->mpUnk20[5], 1);
            fn_801CE31C(pObj->mpUnk1C, 6, 1, pObj->mpLayout);
            fn_801CE31C(pObj->mpUnk1C, 5, 1, pObj->mpLayout);
            fn_801CE31C(pObj->mpUnk1C, 7, 1, pObj->mpLayout);
            fn_801CBA0C(pObj->mpUnk20[0], pObj->mpLayout);
            pName = lbl_8038AB50 + 0x3FC;
            RPSndAudioMgr::instance()->startSystemSe(pName);
            if (pObj->mpUnk314->mUnk19E0 != 0) {
                pObj->mAnmFrameRange = 0xB4;
            } else {
                pObj->mAnmFrameRange = 0xF0;
            }
        } else {
            if (pObj->mAnmFrameRange == 250 ||
                (pObj->mAnmFrameRange < 250 &&
                 pObj->mAnmFrameRange % 50 == 0 &&
                 pObj->mAnmFrameRange >= 1)) {
                fn_801CE31C(pObj->mpUnk1C, 0, 1, pObj->mpLayout);
                pName = lbl_8038AB50 + 0x414;
            RPSndAudioMgr::instance()->startSystemSe(pName);
            }
            pObj->mAnmFrameRange--;
        }
    } else if (pObj->mUnk0C == 3) {
        if (pObj->mAnmFrameRange < 0) {
            if (pObj->mpUnk314->mUnk19E0 != 0) {
                fn_801CE31C(pObj->mpUnk1C, 5, 5, pObj->mpLayout);
                pObj->mUnk0C = 4;
                pObj->mAnmFrameRange = 0xA5;
                pName = lbl_8038AB50 + 0x434;
            RPSndAudioMgr::instance()->startSystemSe(pName);
            } else {
                fn_801CE31C(pObj->mpUnk1C, 6, 0, pObj->mpLayout);
                fn_801CE31C(pObj->mpUnk1C, 5, 0, pObj->mpLayout);
                fn_801CE31C(pObj->mpUnk1C, 7, 0, pObj->mpLayout);
                pObj->mUnk0C = 7;
                pObj->mAnmFrameRange = 0x28;
            }
        } else {
            if ((pObj->mpUnk314->mUnk19E0 != 0 &&
                 pObj->mAnmFrameRange == 0xAA) ||
                (pObj->mpUnk314->mUnk19E0 == 0 &&
                 pObj->mAnmFrameRange == 0xE6)) {
                pObj->mpEffect33C->create();
                pObj->mpEffect33C->setDisableCalcDraw(false);
                {
                    nw4r::math::VEC2 pos = fn_801D01F0(
                        pObj->mpUnk94->findPane(lbl_8038AB50 + 0x3A4));
                    pObj->mpEffect33C->setPos(
                        nw4r::math::VEC3(pos.x, pos.y, -120.0f));
                }
            } else if (pObj->mpUnk314->mUnk19E0 == 0 &&
                       pObj->mAnmFrameRange == 0x91) {
                RPSndAudioMgr::instance()->startStream(lbl_8038AB50 + 0x450);
            }
            pObj->mAnmFrameRange--;
        }
        pObj->mUnk344++;
    } else if (pObj->mUnk0C == 4) {
        if (--pObj->mAnmFrameRange < 0) {
            pObj->mpEffect340->create();
            pObj->mpEffect340->setDisableCalcDraw(false);
            {
                nw4r::math::VEC2 pos = fn_801D01F0(
                    pObj->mpUnk94->findPane(lbl_8038AB50 + 0x3A4));
                pObj->mpEffect340->setPos(
                    nw4r::math::VEC3(pos.x, pos.y, -120.0f));
            }
            pName = lbl_8038AB50 + 0x468;
            RPSndAudioMgr::instance()->startSystemSe(pName);
            pName = lbl_8038AB50 + 0x481;
            RPSndAudioMgr::instance()->startSystemSe(pName);
            pObj->mUnk0C = 5;
            pObj->mAnmFrameRange = 0xA0;
        }
    } else if (pObj->mUnk0C == 5) {
        if (--pObj->mAnmFrameRange < 0) {
            fn_801CE31C(pObj->mpUnk1C, 6, 0, pObj->mpLayout);
            fn_801CE31C(pObj->mpUnk1C, 5, 4, pObj->mpLayout);
            fn_801CE31C(pObj->mpUnk1C, 7, 0, pObj->mpLayout);
            pObj->mUnk0C = 6;
            pObj->mAnmFrameRange = 0x28;
        } else if (pObj->mAnmFrameRange == 0x41) {
            RPSndAudioMgr::instance()->startStream(lbl_8038AB50 + 0x450);
        }
    } else if (pObj->mUnk0C == 6) {
        if (--pObj->mAnmFrameRange < 0) {
            pObj->mUnk0C = 8;
            pObj->mpUnk50->SetVisible(false);
            pObj->mpUnk54->SetVisible(true);
            fn_801CB504(pObj->mpUnk20[5], 0);
            fn_801CB504(pObj->mpUnk20[6], 0);
            pObj->mAnmFrameRange = 0x3C;
            fn_801CB504(pObj->mpUnk20[1], 1);
            fn_801CE31C(pObj->mpUnk1C, 1, 1, pObj->mpLayout);
            fn_801CE31C(pObj->mpUnk1C, 2, 1, pObj->mpLayout);
            fn_801CE31C(pObj->mpUnk1C, 3, 1, pObj->mpLayout);
            fn_801CFD64(pObj->mpButton,
                        pObj->mpLayout->findPane(lbl_8038AB50 + 0x3CB),
                        0.0f, 0.0f);
            fn_8020E3F8(pObj->mpUnk314);
            pObj->mpUnk314->mUnk1994 = 1;
            pName = lbl_8038AB50 + 0x499;
            RPSndAudioMgr::instance()->startSystemSe(pName);
        }
    } else if (pObj->mUnk0C == 7) {
        if (--pObj->mAnmFrameRange < 0) {
            pObj->mUnk0C = 8;
            pObj->mpUnk50->SetVisible(false);
            pObj->mpUnk54->SetVisible(true);
            fn_801CB504(pObj->mpUnk20[5], 0);
            fn_801CB504(pObj->mpUnk20[6], 0);
            pObj->mAnmFrameRange = 0x3C;
            fn_801CB504(pObj->mpUnk20[1], 1);
            fn_801CE31C(pObj->mpUnk1C, 1, 1, pObj->mpLayout);
            fn_801CE31C(pObj->mpUnk1C, 2, 1, pObj->mpLayout);
            fn_801CE31C(pObj->mpUnk1C, 3, 1, pObj->mpLayout);
            fn_801CFD64(pObj->mpButton,
                        pObj->mpLayout->findPane(lbl_8038AB50 + 0x3CB),
                        0.0f, 0.0f);
            fn_8020E3F8(pObj->mpUnk314);
            pObj->mpUnk314->mUnk1994 = 1;
            pName = lbl_8038AB50 + 0x499;
            RPSndAudioMgr::instance()->startSystemSe(pName);
        }
    } else if (pObj->mUnk0C == 8) {
        if (pObj->mAnmFrameRange == 0) {
            pObj->mAnmFrameRange--;
        } else if (pObj->mAnmFrameRange < 0) {
            if ((RPSysCoreController::getActiveController()
                     ->getCoreStatus()
                     ->getTrigger() &
                 EGG::cCORE_BUTTON_A) &&
                fn_801CFCD4(pObj->mpButton)) {
                pObj->mUnk0C = 0xC;
                pObj->mpUnk58->SetVisible(true);
                fn_801CE31C(pObj->mpUnk10, 0, 0, pObj->mpLayout);
                fn_801CE31C(pObj->mpUnk10, 1, 0, pObj->mpLayout);
                fn_801CBA0C(pObj->mpUnk20[1], pObj->mpLayout);
                fn_801CE31C(pObj->mpUnk1C, 2, 2, pObj->mpLayout);
                fn_801CB504(pObj->mpUnk20[1], 0);
                pObj->mAnmFrameRange = fn_801CB52C(pObj->mpUnk20[2]);
                fn_801CFCE8(pObj->mpButton);
                playerFlag = fn_801D0120(
                    RPSysCoreController::getActiveController()->mPlayerNo);
                pName = lbl_8038AB50 + 0x4B1;
                RPSndAudioMgr::instance()->startSystemSeWithRemote(
                    pName, playerFlag);
                playerFlag = fn_801D0120(
                    RPSysCoreController::getActiveController()->mPlayerNo);
                pName = lbl_8038AB50 + 0x4CD;
                RPSndAudioMgr::instance()->startSystemSeWithRemote(
                    pName, playerFlag);
            }
        } else {
            pObj->mAnmFrameRange--;
        }
    } else if (pObj->mUnk0C == 0xC) {
        if (pObj->mAnmFrameRange < 0) {
            s32 sel;
            s32 prev;
            pObj->mpUnk54->SetVisible(false);
            pObj->mUnk0C = 0xA;
            pObj->mUnk70 = 0;
            pObj->mUnk71 = 1;
            pObj->mUnk6C = -1;
            pObj->mUnk68 = 0;
            pObj->mUnk08 = 2;
            pObj->mUnk72 = 0;
            fn_80211650(pObj);

            nw4r::math::VEC2 pos = pObj->mUnk7C;
            sel = fn_80211610(pObj, (const Vec2*)&pos);

            if (sel == -1) {
                prev = pObj->mUnk68;
                if (pObj->mUnk6C != prev) {
                    if (pObj->mUnk6C != -1) {
                        fn_801CE31C(pObj->mpUnk10, pObj->mUnk6C, 2,
                                    pObj->mpLayout);
                    }
                    if (prev != -1) {
                        fn_801CE31C(pObj->mpUnk10, prev, 1, pObj->mpLayout);
                        pObj->mpUnk78 = fn_801CE134(pObj->mpUnk10, prev);
                        if (pObj->mpUnk78 != NULL) {
                            fn_801C8A08(&pObj->mCursor, pObj->mpUnk78);
                        }
                    }
                }
                sel = pObj->mUnk68;
            } else if (sel != 1) {
                if (pObj->mUnk6C != sel) {
                    if (pObj->mUnk6C != -1) {
                        fn_801CE31C(pObj->mpUnk10, pObj->mUnk6C, 2,
                                    pObj->mpLayout);
                    }
                    if (sel != -1) {
                        fn_801CE31C(pObj->mpUnk10, sel, 1, pObj->mpLayout);
                        pObj->mpUnk78 = fn_801CE134(pObj->mpUnk10, sel);
                        if (pObj->mpUnk78 != NULL) {
                            fn_801C8A08(&pObj->mCursor, pObj->mpUnk78);
                        }
                    }
                }
                fn_801C9778(&pObj->mCursor, 0);
            }

            pObj->mUnk6C = sel;
            if (sel != -1) {
                pObj->mUnk60 = sel;
            }
            fn_801CDD90(pObj->mpUnk338, 0);
        } else {
            pObj->mAnmFrameRange--;
        }
    } else if (pObj->mUnk0C == 0xD) {
        if (fn_802095C8()) {
            RPSysSceneCreator::instance()->changeSceneAfterFade(0xC, false);
        }
    } else {
        u32 trig;
        s32 sel;

        fn_801C9778(&pObj->mCursor, 0);

        RPSysCoreController* pCtrl = RPSysCoreController::getActiveController();
        trig = pCtrl->getCoreStatus()->getTrigger();

        if ((trig & EGG::cCORE_BUTTON_A) && pObj->mUnk6C != -1) {
            if (pObj->mUnk6C == 0) {
                pName = lbl_8038AB50 + 0x4E9;
                if (pObj->mUnk71 == 1) {
                    nw4r::math::VEC2 dpdPos;
                    fn_801C8330(&dpdPos, &pObj->mCursor);
                    RPSndAudioMgr::instance()->startPointCursorSe(
                        pName, dpdPos, 0.5f,
                        fn_801D0120(RPSysCoreController::getActiveController()
                                        ->mPlayerNo));
                } else {
                    RPSndAudioMgr::instance()->startPointCursorSe(
                        pName, pObj->mUnk84, 0.5f,
                        fn_801D0120(RPSysCoreController::getActiveController()
                                        ->mPlayerNo));
                }
                pName = lbl_8038AB50 + 0x504;
                if (pObj->mUnk71 == 1) {
                    nw4r::math::VEC2 dpdPos;
                    fn_801C8330(&dpdPos, &pObj->mCursor);
                    RPSndAudioMgr::instance()->startPointCursorSe(
                        pName, dpdPos, 0.5f,
                        fn_801D0120(RPSysCoreController::getActiveController()
                                        ->mPlayerNo));
                } else {
                    RPSndAudioMgr::instance()->startPointCursorSe(
                        pName, pObj->mUnk84, 0.5f,
                        fn_801D0120(RPSysCoreController::getActiveController()
                                        ->mPlayerNo));
                }

                pObj->mUnk0C = 0xE;
                fn_801CE31C(pObj->mpUnk10, pObj->mUnk6C, 3, pObj->mpLayout);
                pObj->mAnmFrameRange = fn_801CE040(pObj->mpUnk10, pObj->mUnk6C);
                if (RPSndAudioMgr::instance()
                        ->getStreamHandle()
                        ->IsAttachedSound()) {
                    RPSndAudioMgr::instance()->getStreamHandle()->Stop(0x3C);
                }
            } else {
                pName = lbl_8038AB50 + 0x51F;
                if (pObj->mUnk71 == 1) {
                    nw4r::math::VEC2 dpdPos;
                    fn_801C8330(&dpdPos, &pObj->mCursor);
                    RPSndAudioMgr::instance()->startPointCursorSe(
                        pName, dpdPos, 0.5f,
                        fn_801D0120(RPSysCoreController::getActiveController()
                                        ->mPlayerNo));
                } else {
                    RPSndAudioMgr::instance()->startPointCursorSe(
                        pName, pObj->mUnk84, 0.5f,
                        fn_801D0120(RPSysCoreController::getActiveController()
                                        ->mPlayerNo));
                }
                pName = lbl_8038AB50 + 0x53A;
                if (pObj->mUnk71 == 1) {
                    nw4r::math::VEC2 dpdPos;
                    fn_801C8330(&dpdPos, &pObj->mCursor);
                    RPSndAudioMgr::instance()->startPointCursorSe(
                        pName, dpdPos, 0.5f,
                        fn_801D0120(RPSysCoreController::getActiveController()
                                        ->mPlayerNo));
                } else {
                    RPSndAudioMgr::instance()->startPointCursorSe(
                        pName, pObj->mUnk84, 0.5f,
                        fn_801D0120(RPSysCoreController::getActiveController()
                                        ->mPlayerNo));
                }

                s32 sel = pObj->mUnk6C;
                fn_801CE31C(pObj->mpUnk10, sel, 1, pObj->mpLayout);
                fn_801CE31C(pObj->mpUnk10, sel, 3, pObj->mpLayout);
                pObj->mAnmFrameRange = fn_801CE040(pObj->mpUnk10, sel);
                fn_8020EEA4(pObj->mpUnk314);
            }
        }

        nw4r::math::VEC2 pos = pObj->mUnk7C;
        sel = fn_80211610(pObj, (const Vec2*)&pos);

        if (sel != -1) {
            if (sel != pObj->mUnk6C || pObj->mUnk71 == 1) {
                RPSysCoreController::getActiveController()->rumble(
                    RPSysCoreController::ERumblePattern_Cursor);
                fn_8020F718(pObj, pObj->mUnk84);
            }
            pObj->mUnk71 = 0;
            pObj->mUnk08 = 2;
            if (pObj->mUnk6C != sel) {
                if (pObj->mUnk6C != -1) {
                    fn_801CE31C(pObj->mpUnk10, pObj->mUnk6C, 2,
                                pObj->mpLayout);
                }
                if (sel != -1) {
                    fn_801CE31C(pObj->mpUnk10, sel, 1, pObj->mpLayout);
                    pObj->mpUnk78 = fn_801CE134(pObj->mpUnk10, sel);
                    if (pObj->mpUnk78 != NULL) {
                        fn_801C8A08(&pObj->mCursor, pObj->mpUnk78);
                    }
                }
            }
        } else if (sel == -1) {
            pObj->mUnk08 = 2;
            sel = fn_80211550(pObj, sel);
            if (pObj->mUnk71 == 1) {
                fn_801C9778(&pObj->mCursor, 1);
            }
            if (pObj->mUnk6C != sel) {
                if (pObj->mUnk6C != -1) {
                    fn_801CE31C(pObj->mpUnk10, pObj->mUnk6C, 2,
                                pObj->mpLayout);
                }
                if (sel != -1) {
                    fn_801CE31C(pObj->mpUnk10, sel, 1, pObj->mpLayout);
                    pObj->mpUnk78 = fn_801CE134(pObj->mpUnk10, sel);
                    if (pObj->mpUnk78 != NULL) {
                        fn_801C8A08(&pObj->mCursor, pObj->mpUnk78);
                    }
                }
            }
            if (sel != pObj->mUnk6C) {
                if (sel != -1) {
                    fn_801C8330(&cursorPos, &pObj->mCursor);
                    fn_8020F718(pObj, cursorPos);
                }
            }
        }

        pObj->mUnk6C = sel;
        if (sel != -1) {
            pObj->mUnk60 = sel;
        }
    }
}

/**
 * @brief Gets a width for the specified layout kind
 *
 * @param kind Layout kind
 */
extern "C" u32 fn_8021010C(int kind) {
    u32 width = 0x136;

    switch (kind) {
    case 0:
        width = 0x226;
        break;
    case 1:
        width = 0x32F;
        break;
    }

    return width + 0x28;
}

// TODO(fork): 96.78% registers: retail materialises four `pNames + k` group bases
// (and so keeps pNames in r31 and the walk pointers in r29/r30). This MWCC folds
// every spelling tried into the table's own base register: a local const char**
// per group, a pointer for the loop, the table indexed directly (much worse, the
// loop loses its walk pointer), and const element types. The body and score stand.
/**
 * @brief Creates the layout animation objects used by the sports common screen
 *
 * @param pObj Object
 * @param pLayout Layout the animations belong to
 */
extern "C" void fn_8020FB5C(Unk803C36C8* pObj, RPSysLayout* pLayout) {
    const char** pNames = lbl_803C35F8;
    void* p;

    p = ::operator new(0x324);
    if (p != NULL) {
        p = fn_801CE528(p);
    }
    pObj->mpUnk10 = p;

    p = ::operator new(0xBC);
    if (p != NULL) {
        p = fn_801CBB00(p);
    }
    pObj->mpUnk14[0] = (Unk801CBB00*)p;

    fn_801CB57C(pObj->mpUnk14[0], 2,
                pLayout->createAnmObj(NULL, pObj->mpResAccessor,
                                      pNames[36]));
    fn_801CB57C(pObj->mpUnk14[0], 1,
                pLayout->createAnmObj(NULL, pObj->mpResAccessor,
                                      pNames[36]));
    fn_801CB57C(pObj->mpUnk14[0], 3,
                pLayout->createAnmObj(NULL, pObj->mpResAccessor,
                                      pNames[38]));
    fn_801CB57C(pObj->mpUnk14[0], 0,
                pLayout->createAnmObj(NULL, pObj->mpResAccessor,
                                      pNames[39]));

    pObj->mpUnk14[0]->mUnkB6 = 1;
    pObj->mpUnk14[0]->mUnkB5 = 0;
    pObj->mpUnk14[0]->mUnkB4 = 0;

    p = ::operator new(0xBC);
    if (p != NULL) {
        p = fn_801CBB00(p);
    }
    pObj->mpUnk14[1] = (Unk801CBB00*)p;

    fn_801CB57C(pObj->mpUnk14[1], 2,
                pLayout->createAnmObj(NULL, pObj->mpResAccessor,
                                      pNames[40]));
    fn_801CB57C(pObj->mpUnk14[1], 1,
                pLayout->createAnmObj(NULL, pObj->mpResAccessor,
                                      pNames[40]));
    fn_801CB57C(pObj->mpUnk14[1], 3,
                pLayout->createAnmObj(NULL, pObj->mpResAccessor,
                                      pNames[41]));
    fn_801CB57C(pObj->mpUnk14[1], 0,
                pLayout->createAnmObj(NULL, pObj->mpResAccessor,
                                      pNames[42]));

    pObj->mpUnk14[1]->mUnkB5 = 0;
    pObj->mpUnk14[1]->mUnkB4 = 0;
    pObj->mpUnk14[1]->mUnkB6 = 1;

    p = ::operator new(0x324);
    if (p != NULL) {
        p = fn_801CE528(p);
    }
    pObj->mpUnk1C = p;

    for (s32 i = 0; i < 4; i++) {
        p = ::operator new(0xBC);
        if (p != NULL) {
            p = fn_801CBB00(p);
        }
        pObj->mpUnk20[i] = (Unk801CBB00*)p;

        if (i == 0) {
            RPSysLytAnmObj* pAnm = pLayout->createAnmObj(
                NULL, pObj->mpResAccessor, pNames[43 + i]);
            pAnm->setRate((f32)(pAnm->getFrameCtrl().mEndFrame -
                                pAnm->getFrameCtrl().mStartFrame) /
                          50.0f);
            fn_801CB57C(pObj->mpUnk20[i], 2,
                        pLayout->createAnmObj(NULL, pObj->mpResAccessor,
                                              pNames[43 + i]));
            fn_801CB57C(pObj->mpUnk20[i], 1, pAnm);
        } else {
            fn_801CB57C(pObj->mpUnk20[i], 2,
                        pLayout->createAnmObj(NULL, pObj->mpResAccessor,
                                              pNames[43 + i]));
            fn_801CB57C(pObj->mpUnk20[i], 1,
                        pLayout->createAnmObj(NULL, pObj->mpResAccessor,
                                              pNames[43 + i]));
        }

        if (i == 0 || i == 1) {
            fn_801CB524(pObj->mpUnk20[i], 1, 0);
        }
        pObj->mpUnk20[i]->mUnkB5 = 0;
        pObj->mpUnk20[i]->mUnkB4 = 0;
        if (i == 0) {
            pObj->mpUnk20[i]->mUnkB8 = 0x1E;
        } else if (i == 1) {
            pObj->mpUnk20[i]->mUnkB8 = 0xF;
        }
    }

    p = ::operator new(0xBC);
    if (p != NULL) {
        p = fn_801CBB00(p);
    }
    pObj->mpUnk20[4] = (Unk801CBB00*)p;

    fn_801CB57C(pObj->mpUnk20[4], 2,
                pObj->mpUnk94->createAnmObj(NULL, pObj->mpResAccessor,
                                            pNames[47]));
    fn_801CB57C(pObj->mpUnk20[4], 1,
                pObj->mpUnk94->createAnmObj(NULL, pObj->mpResAccessor,
                                            pNames[47]));
    pObj->mpUnk20[4]->mUnkB5 = 0;
    pObj->mpUnk20[4]->mUnkB4 = 0;

    p = ::operator new(0xBC);
    if (p != NULL) {
        p = fn_801CBB00(p);
    }
    pObj->mpUnk20[5] = (Unk801CBB00*)p;

    fn_801CB57C(pObj->mpUnk20[5], 0,
                pObj->mpUnk94->createAnmObj(NULL, pObj->mpResAccessor,
                                            pNames[49]));
    fn_801CB57C(pObj->mpUnk20[5], 1,
                pObj->mpUnk94->createAnmObj(NULL, pObj->mpResAccessor,
                                            pNames[48]));
    fn_801CB57C(pObj->mpUnk20[5], 4,
                pObj->mpUnk94->createAnmObj(NULL, pObj->mpResAccessor,
                                            pNames[51]));
    fn_801CB57C(pObj->mpUnk20[5], 5,
                pObj->mpUnk94->createAnmObj(NULL, pObj->mpResAccessor,
                                            pNames[50]));
    pObj->mpUnk20[5]->mUnkB5 = 0;
    pObj->mpUnk20[5]->mUnkB4 = 0;

    p = ::operator new(0xBC);
    if (p != NULL) {
        p = fn_801CBB00(p);
    }
    pObj->mpUnk20[6] = (Unk801CBB00*)p;

    fn_801CB57C(pObj->mpUnk20[6], 0,
                pObj->mpUnk94->createAnmObj(NULL, pObj->mpResAccessor,
                                            lbl_804BDDB0[1]));
    fn_801CB57C(pObj->mpUnk20[6], 1,
                pObj->mpUnk94->createAnmObj(NULL, pObj->mpResAccessor,
                                            lbl_804BDDB0[0]));
    pObj->mpUnk20[6]->mUnkB5 = 0;
    pObj->mpUnk20[6]->mUnkB4 = 0;

    p = ::operator new(0xBC);
    if (p != NULL) {
        p = fn_801CBB00(p);
    }
    pObj->mpUnk20[7] = (Unk801CBB00*)p;

    fn_801CB57C(pObj->mpUnk20[7], 0,
                pObj->mpUnk94->createAnmObj(NULL, pObj->mpResAccessor,
                                            lbl_804BDDB8[1]));
    fn_801CB57C(pObj->mpUnk20[7], 1,
                pObj->mpUnk94->createAnmObj(NULL, pObj->mpResAccessor,
                                            lbl_804BDDB8[0]));
    pObj->mpUnk20[7]->mUnkB5 = 0;
    pObj->mpUnk20[7]->mUnkB4 = 0;
}

// TODO(fork): 96.35% registers: the duplicated fn_801CB574 calls now match,
// but pObj/pLayout/pNames pick the next callee-saved registers and the
// pNames+30 base pointer instruction is missing.
/**
 * @brief Binds the menu's panes and animation objects
 *
 * @param pObj Object
 * @param pLayout Layout the panes belong to
 */
extern "C" void fn_8020F96C(Unk803C36C8* pObj, RPSysLayout* pLayout) {
    const char** pNames = lbl_803C35F8;

    pObj->mUnk0C = 9;

    for (s32 i = 0; i < 2; i++) {
        ((RPSportsAnmFlags*)pObj->mpUnk14[i])->field_B4 = 0;
        ((RPSportsAnmFlags*)pObj->mpUnk14[i])->field_B5 = 0;
        fn_801CB574(pObj->mpUnk14[i],
                    pLayout->findPane(pNames[i * 3]));
        fn_801CB56C(pObj->mpUnk14[i],
                    pLayout->findPane(pNames[i * 3 + 1]));
        fn_801CE404(pObj->mpUnk10, i, pObj->mpUnk14[i]);
    }

    for (s32 i = 0; i < 8; i++) {
        if (i < 4) {
            fn_801CB574(pObj->mpUnk20[i],
                        pLayout->findPane(pNames[6 + i * 3]));
        } else {
            fn_801CB574(pObj->mpUnk20[i],
                        pObj->mpUnk94->findPane(pNames[6 + i * 3]));
        }
        fn_801CE404(pObj->mpUnk1C, i, pObj->mpUnk20[i]);
    }

    fn_801CE228(pObj->mpUnk1C, pObj->mpLayout);

    pObj->mpUnk44 = pLayout->findPane(pNames[30]);
    pObj->mpUnk44->SetVisible(true);
    pObj->mpUnk48 = pLayout->findPane(pNames[31]);
    pObj->mpUnk48->SetVisible(false);
    pObj->mpUnk4C = pLayout->findPane(pNames[32]);
    pObj->mpUnk4C->SetVisible(false);

    fn_8020EF88(pObj->mpUnk314, pObj->mpUnk44, pObj->mpUnk48,
                pObj->mpUnk4C);

    pObj->mpUnk50 = pLayout->findPane(pNames[33]);
    pObj->mpUnk50->SetVisible(false);
    pObj->mpUnk54 = pLayout->findPane(pNames[34]);
    pObj->mpUnk54->SetVisible(false);
    pObj->mpUnk58 = pLayout->findPane(pNames[35]);
    pObj->mpUnk58->SetVisible(true);
}
