#include <Pack/RPSports/RPGolScene.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytBounding.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsButtonA.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>
#include <Pack/RPUtility/RPUtlLytBase.h>

/**
 * @brief One course select entry slot
 */
struct UnkCourseSelectEntry {
    s32 unk00;              // at 0x0
    s32 unk04;              // at 0x4
    RPSysLytAnmObj* pAnm08; // at 0x8
    RPSysLytAnmObj* pAnm0C; // at 0xC
    RPSysLytBounding* pBounding10; // at 0x10
    nw4r::lyt::Pane* pPane14; // at 0x14
};

/**
 * @brief Object operated on by this unit
 */
struct UnkCourseSelect {
    u8 pad_00[0x44];                 // offset 0x0, size 0x44
    void* pUnk44;                    // offset 0x44, size 0x4
    u8 field_0x48;                   // offset 0x48, size 0x1
    u8 pad_49[0x3];                  // offset 0x49, size 0x3
    RPSysLayout* pLayout4C;          // offset 0x4C, size 0x4
    RPSysLytResAccessor* pAccessor50; // offset 0x50, size 0x4
    RPSysLytAnmObj* pAnm54;          // offset 0x54, size 0x4
    RPSysLytAnmObj* pAnm58;          // offset 0x58, size 0x4
    s32 unk5C;                       // offset 0x5C, size 0x4
    nw4r::lyt::Pane* pPane60;        // offset 0x60, size 0x4
    UnkCourseSelectEntry entries[4]; // offset 0x64, size 0x60
    u8 unkC4;                        // offset 0xC4, size 0x1
    u8 pad_C5[0x3];                  // offset 0xC5, size 0x3
    s32 unkC8;                       // offset 0xC8, size 0x4
    s32 unkCC;                       // offset 0xCC, size 0x4
    RPUtlLytBase* pObjD0;            // offset 0xD0, size 0x4
    UnkButton* pObjD4;               // offset 0xD4, size 0x4
    s32 unkD8;                       // offset 0xD8, size 0x4
    u8 unkDC;                        // offset 0xDC, size 0x1
    u8 pad_DD[0x3];                  // offset 0xDD, size 0x3
    s32 unkE0;                       // offset 0xE0, size 0x4
};

// Declarations of functions defined in other units
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void __dt__Q23EGG5SceneFv(void* pObj, int freeFlag);
extern "C" void fn_802AEA24(void* pObj) DECOMP_DONT_INLINE;
extern "C" u32 fn_801CEA8C();
extern "C" s32 fn_801CEA94();
extern "C" void fn_801AF58C(RPGrpRenderer* pRenderer, int, RPGrpScreen* pScreen);
extern "C" void fn_801AF454(RPGrpRenderer* pRenderer);
extern "C" void* fn_801C9C8C(void* pObj);
extern "C" void* fn_801D13BC(void* pObj, int value);
extern "C" void fn_801E72D0(void* pObj);
extern "C" void fn_801C970C(void* pObj, int value);
extern "C" void fn_801C4034(void* pArchive, const char* pName,
                          RPSysLytResAccessor* pAccessor);
extern "C" void fn_801C8A08(RPUtlLytBase* pCursor,
                          RPSysLytBounding* pBounding);
extern "C" void fn_801C9778(RPUtlLytBase* pCursor, u8 flag);
extern "C" void fn_801D0D24(UnkButton* pButton);
extern "C" void fn_801D0D44(UnkButton* pButton);
extern "C" void fn_801D0D5C(UnkButton* pButton, u32 player);
extern "C" void fn_801D0D78(UnkButton* pButton);
extern "C" s32 fn_801D0D90(UnkButton* pButton);
extern "C" s32 fn_801D0DB4(UnkButton* pButton, const EGG::Vector2f* pPos);
extern "C" s32 fn_801D0E44(UnkButton* pButton);

/**
 * @brief Mode object pointed to by lbl_804BF708
 */
struct UnkGolModeObj {
    u8 pad_00[0x8];          // at 0x0
    s32 unk08;               // at 0x8
    s32 unk0C;               // at 0xC
    s32 unk10;               // at 0x10
    char unk14[0xAC - 0x14]; // at 0x14
    s32 unkAC;               // at 0xAC
};

// Extern Data
extern "C" UnkGolModeObj* lbl_804BF708;

/**
 * @brief Draws the course select scene while it is idle
 *
 * @param pObj Object
 */
extern "C" void fn_802AEA24(void* pObjV) DECOMP_DONT_INLINE;

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 */
extern "C" void* fn_802AF87C(void* pObj, int freeFlag) DECOMP_DONT_INLINE;

/**
 * @brief Adjustor thunk for fn_802AF87C
 *
 * @param pObj Sub-object
 * @param freeFlag Whether the object should be freed
 */
extern "C" void fn_802AF8E0(void* pObj, int freeFlag) {
    fn_802AF87C((u8*)pObj - 0x24, freeFlag);
}

/**
 * @brief Adjustor thunk for fn_802AEA24
 *
 * @param pObj Sub-object
 */
extern "C" void fn_802AF8D8(void* pObj) {
    fn_802AEA24((u8*)pObj - 0x24);
}

extern "C" void* fn_802AF87C(void* pObj, int freeFlag) {
    // The destructive destructor rechecks the pointer it receives
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__Q23EGG5SceneFv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Creates the objects used by the course select scene
 *
 * @param pObj Object
 */
extern "C" void fn_802AF790(UnkCourseSelect* pObj) {
    RPGrpRenderer* pRenderer;
    RPGrpScreen* pScreen;
    RPUtlLytBase* pCursor;
    UnkButton* pDpd;

    pObj->pAccessor50 = RPSysLytResAccessor::create(NULL);

    pRenderer = RPGrpRenderer::GetCurrent();
    pScreen = new RPGrpScreen();

    pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);

    fn_801AF58C(pRenderer, 0, pScreen);
    fn_801AF454(pRenderer);

    pCursor = (RPUtlLytBase*)::operator new(0x258);
    if (pCursor != NULL) {
        pCursor = (RPUtlLytBase*)fn_801C9C8C(pCursor);
    }
    pObj->pObjD0 = pCursor;

    pDpd = (UnkButton*)::operator new(0x30);
    if (pDpd != NULL) {
        pDpd = (UnkButton*)fn_801D13BC(pDpd, 1);
    }
    pObj->pObjD4 = pDpd;

    RPSndAudioMgr::instance()->configureMiniGame(1);
}

/**
 * @brief Loads the course select resources and creates the layout objects
 *
 * @param pObj Object
 */
extern "C" void fn_802AF4C0(UnkCourseSelect* pObj) {
    char name[0x40];

    void* pArchive =
        RPSysResourceManager::LoadGameLocalArchive();

    fn_801C4034(pArchive, "golf.arc", pObj->pAccessor50);

    pObj->pLayout4C = RPSysLayout::create(NULL, pObj->pAccessor50, "glfSelectCourse_00.brlyt");
    pObj->pAnm54 = pObj->pLayout4C->createAnmObj(NULL, pObj->pAccessor50, "glfSelectCourse_00_in_00.brlan");
    pObj->pAnm58 = pObj->pLayout4C->createAnmObj(NULL, pObj->pAccessor50, "glfSelectCourse_00_BG_00.brlan");
    pObj->pPane60 = pObj->pLayout4C->findPane("N_BG_00");

    UnkCourseSelectEntry* pEntry = pObj->entries;
    for (int i = 0; i < 4; i++) {
        pEntry->pAnm08 =
            pObj->pLayout4C->createAnmObj(NULL, pObj->pAccessor50, "glfSelectCourse_00_active_00.brlan");
        pEntry->pAnm0C =
            pObj->pLayout4C->createAnmObj(NULL, pObj->pAccessor50, "glfSelectCourse_00_push_00.brlan");

        sprintf(name, "B_coButton_%02d", i);
        pEntry->pBounding10 = pObj->pLayout4C->findBounding(name);

        sprintf(name, "P_coButton_%02d", i);
        pEntry->pPane14 = pObj->pLayout4C->findPane(name);

        pEntry++;
    }

    void* pMessageRes = RPSysResourceManager::GetMessageResource("sports_message.bmg");
    RPSysMessage* pMessage = new RPSysMessage(pMessageRes, NULL);

    pObj->pLayout4C->findTextBox("T_seCo_00")->setMessage(pMessage, 0x5A3C, 0, 0);
    pObj->pLayout4C->findTextBox("T_seCo_01")->setMessage(pMessage, 0x5A3C, 0, 0);
    pObj->pLayout4C->findTextBox("T_course_00")->setMessage(pMessage, 0x5A3D, 0, 0);
    pObj->pLayout4C->findTextBox("T_course_01")->setMessage(pMessage, 0x5A3F, 0, 0);
    pObj->pLayout4C->findTextBox("T_course_02")->setMessage(pMessage, 0x5A40, 0, 0);
    pObj->pLayout4C->findTextBox("T_course_03")->setMessage(pMessage, 0x5A41, 0, 0);
    pObj->pLayout4C->findTextBox("T_3hole_00")->setMessage(pMessage, 0x5A3E, 0, 0);

    pObj->pObjD0->create(RPSysResourceManager::instance()->mpStaticLocalArchive);
    pObj->pObjD4->create(pArchive);

    RPSndAudioMgr::instance()->attachArchive("rp_Gol_sound.brsar", false, NULL);
    RPSndAudioMgr::instance()->loadGroup(0u);
}

/**
 * @brief Resets the course select scene
 *
 * @param pObj Object
 */
extern "C" void fn_802AF37C(UnkCourseSelect* pObj) {
    pObj->pUnk44 = NULL;

    UnkGolModeObj* pMode = lbl_804BF708;

    fn_801E72D0(pMode);
    pMode->unk08 = 2;

    pObj->pLayout4C->reset();

    pObj->field_0x48 = 0;
    pObj->unk5C = 0;
    pObj->unkC4 = 0;
    pObj->unkC8 = 1;
    pObj->unkCC = 1;
    pObj->unkE0 = 0;

    RPSysCursorDrawMgr::instance()->startDpdCheck();
    RPSysCursorDrawMgr::instance()->createActiveCursor();

    pObj->pObjD0->reset();
    fn_801C970C(pObj->pObjD0, 0);
    pObj->pObjD4->reset();

    pObj->unkD8 = 0;
    pObj->unkDC = 0;

    RPSndAudioMgr::instance()->startStreamUnsigned(0x6B);
}

// fabricated name: the match needs an inline helper at this assignment, its real name is unknown
static inline void SetAnmObj(RPSysLytAnmObj*& out, RPSysLytAnmObj* in) {
    out = in;
}

/**
 * @brief Updates the course select scene
 *
 * @param pObj Object
 */
extern "C" void fn_802AEAA0(UnkCourseSelect* pObj) {
    s32 playerNo =
        RPSysCoreController::getActiveController()->getPlayerNo();
    u32 playerFlag = 0;

    if (playerNo == 0) {
        playerFlag = 1;
    }
    if (playerNo == 1) {
        playerFlag = 2;
    }
    if (playerNo == 2) {
        playerFlag = 4;
    }
    if (playerNo == 3) {
        playerFlag = 8;
    }

    if (pObj->field_0x48 != 0) {
        return;
    }

    if (pObj->unk5C == 0) {
        pObj->pLayout4C->unbindAllAnmObj();
        pObj->pLayout4C->bindAnmObj(pObj->pAnm54);
        pObj->unk5C = 1;
        pObj->pAnm54->restart();
        RPSysLayout::bindAnmObjToPane(pObj->pAnm58, pObj->pPane60, true);
        pObj->pAnm58->restart();

        for (int i = 0; i < 4; i++) {
            pObj->entries[i].unk00 = 1;
            pObj->entries[i].unk04 = -1;
        }
    }

    if (pObj->unk5C == 1 && pObj->pAnm54->isFinished()) {
        pObj->unk5C = 2;
    }

    bool pressed = false;
    if ((pObj->unkD8 == 2 || pObj->unkD8 == 3) && pObj->unkC4 == 0 &&
        pObj->unkE0 > 10 &&
        RPSysCoreController::getActiveController()->downTrigger(
            EGG::cCORE_BUTTON_B | EGG::cCORE_BUTTON_MINUS)) {
        pressed = true;
        pObj->unkC4 = 1;
        pObj->unkDC = 1;
        pObj->unkD8 = 4;
        fn_801D0D24(pObj->pObjD4);
        for (int i = 0; i < 4; i++) {
            pObj->entries[i].unk00 = 1;
        }
        RPSysCursorDrawMgr::instance()->fadeActiveCursor();
        RPSysCursorDrawMgr::instance()->finishDpdCheck();
    }

    switch (pObj->unkD8) {
    case 0:
        fn_801D0D78(pObj->pObjD4);
        pObj->unkD8 = 1;
        break;
    case 1:
        if (fn_801D0E44(pObj->pObjD4) != 0) {
            pObj->unkD8 = 2;
        }
        break;
    case 2:
        if (fn_801D0DB4(pObj->pObjD4,
                        &RPSysCursorDrawMgr::instance()->getActiveCursorPos()) !=
            0) {
            fn_801D0D5C(pObj->pObjD4,
                        RPSysCoreController::getActiveController()
                            ->getPlayerNo());
            pObj->unkD8 = 3;
        } else {
            fn_801D0D44(pObj->pObjD4);
        }
        break;
    case 3:
        if (fn_801D0DB4(pObj->pObjD4,
                        &RPSysCursorDrawMgr::instance()->getActiveCursorPos()) ==
            0) {
            fn_801D0D44(pObj->pObjD4);
            pObj->unkD8 = 2;
        } else {
            fn_801D0D5C(pObj->pObjD4,
                        RPSysCoreController::getActiveController()
                            ->getPlayerNo());
        }
        pObj->unkC8 = -1;
        if (RPSysCoreController::getActiveController()->downTrigger(
                EGG::cCORE_BUTTON_A)) {
            pObj->unkC4 = 1;
            pObj->unkDC = 1;
            pObj->unkD8 = 4;
            fn_801D0D24(pObj->pObjD4);
        }
        break;
    case 4:
        if (fn_801D0D90(pObj->pObjD4) != 0 && !pressed) {
            pObj->unkD8 = 5;
        }
        break;
    case 5:
    default:
        break;
    }

    bool hovered = false;
    UnkCourseSelectEntry* pEntry;
    RPSysLytAnmObj* pAnm;
    if (pObj->unkC4 == 0) {
        pEntry = pObj->entries;
        for (int i = 0; i < 4; i++, pEntry++) {
            pEntry->unk04 = pEntry->unk00;

            bool inside = false;
            if (pEntry->pBounding10->isInsideBounding(
                    *pObj->pLayout4C->getDrawInfo(),
                    RPSysCursorDrawMgr::instance()->getActiveCursorPos())) {
                inside = true;
            }

            if (inside) {
                pObj->unkC8 = -1;
                hovered = true;
                pEntry->unk00 = 0;
                pObj->unkCC = i;
            } else {
                pEntry->unk00 = 1;
                if (pObj->unkC8 >= 0 && pObj->unkC8 == i) {
                    pEntry->unk00 = 0;
                }
            }
        }
    }

    if (pObj->unkC4 == 0 && pObj->unkE0 > 10 &&
        RPSysCoreController::getActiveController()->downTrigger(
            EGG::cCORE_BUTTON_A)) {
        pEntry = pObj->entries;
        for (int i = 0; i < 4; i++, pEntry++) {
            if (pEntry->unk00 == 0) {
                pEntry->unk00 = 2;
                pObj->unkC4 = 1;
                RPSysCursorDrawMgr::instance()->fadeActiveCursor();
                RPSysCursorDrawMgr::instance()->finishDpdCheck();
                RPSndAudioMgr* pAudio = RPSndAudioMgr::instance();
                if (pAudio->getStreamHandle()->IsAttachedSound()) {
                    pAudio->getStreamHandle()->Stop(0x28);
                }
                break;
            }
        }
    }

    if (pObj->unkC4 == 0) {
        u32 up = RPSysCoreController::getActiveController()->mCursorHold &
                 (EGG::cCORE_FSSTICK_UP | EGG::cCORE_BUTTON_UP);
        if (up ||
            (RPSysCoreController::getActiveController()->mCursorHold &
             (EGG::cCORE_FSSTICK_DOWN | EGG::cCORE_BUTTON_DOWN)) ||
            (RPSysCoreController::getActiveController()->mCursorHold &
             (EGG::cCORE_FSSTICK_LEFT | EGG::cCORE_BUTTON_LEFT)) ||
            (RPSysCoreController::getActiveController()->mCursorHold &
             (EGG::cCORE_FSSTICK_RIGHT | EGG::cCORE_BUTTON_RIGHT))) {
            if (pObj->unkC8 == -1) {
                if (!hovered) {
                    pObj->unkC8 = pObj->unkCC;
                }
            } else {
                if (up) {
                    pObj->unkC8--;
                }
                if (RPSysCoreController::getActiveController()->mCursorHold &
                    (EGG::cCORE_FSSTICK_DOWN | EGG::cCORE_BUTTON_DOWN)) {
                    pObj->unkC8++;
                }
                if (pObj->unkC8 < 0) {
                    pObj->unkC8 = 3;
                }
                if (pObj->unkC8 >= 4) {
                    pObj->unkC8 = 0;
                }
                pObj->unkCC = pObj->unkC8;
            }

            if (pObj->unkC8 >= 0) {
                pObj->entries[pObj->unkC8].unk00 = 0;
            }
        }
    }

    pEntry = pObj->entries;
    for (int i = 0; i < 4; i++) {
        if (pEntry[i].unk04 != pEntry[i].unk00) {
            pObj->pLayout4C->unbindAnmObj(pEntry[i].pAnm08);
            pObj->pLayout4C->unbindAnmObj(pEntry[i].pAnm0C);

            if (pEntry[i].unk00 == 0) {
                RPSysLayout::forceBindAnmObjToPane(pEntry[i].pAnm08,
                                                   pEntry[i].pPane14, true);
                pEntry[i].pAnm08->restart();
                pEntry[i].pAnm08->setRate(1.0f);

                if (pObj->unkE0 != 0) {
                    RPSndAudioMgr::instance()->startSystemSeWithRemote(
                        0x4D, playerFlag);
                }

                if (pObj->unkC8 == -1) {
                    RPSysCoreController::getActiveController()->rumble(
                        RPSysCoreController::ERumblePattern_Cursor);
                }
            }

            if (pEntry[i].unk00 == 1) {
                RPSysLayout::forceBindAnmObjToPane(pEntry[i].pAnm08,
                                                   pEntry[i].pPane14, true);
                SetAnmObj(pAnm, pEntry[i].pAnm08);
                pAnm->play((s16)(pAnm->getFrameMax() - 1.0f));
                pEntry[i].pAnm08->setRate(-1.0f);
            }

            if (pEntry[i].unk00 == 2) {
                RPSysLayout::forceBindAnmObjToPane(pEntry[i].pAnm0C,
                                                   pEntry[i].pPane14, true);
                pEntry[i].pAnm0C->restart();
                RPSndAudioMgr::instance()->startSystemSeWithRemote(
                    0x98, playerFlag);
                RPSndAudioMgr::instance()->startSystemSeWithRemote(
                    0x99, playerFlag);
            }

            pEntry[i].unk04 = pEntry[i].unk00;
        }
    }

    if (pObj->unkC4 != 0) {
        if (pObj->unkDC != 0) {
            if (pObj->unkD8 == 5) {
                RPSysSceneCreator::instance()->changeSceneAfterFade(
                    RPSysSceneCreator::ESceneID_RPSportsMainScene, false);
            }
        } else {
            for (int i = 0; i < 4; i++) {
                if (pEntry[i].unk00 == 2 &&
                    pEntry[i].pAnm0C->isFinished()) {
                    if (i == 0) {
                        lbl_804BF708->unkAC = 0;
                    }
                    if (i == 1) {
                        lbl_804BF708->unkAC = 1;
                    }
                    if (i == 2) {
                        lbl_804BF708->unkAC = 2;
                    }
                    if (i == 3) {
                        lbl_804BF708->unkAC = 3;
                    }
                    lbl_804BF708->unk10 = 0;
                    RPSysSceneCreator::instance()->changeSceneAfterFade(
                        RPSysSceneCreator::ESceneID_RPGolScene, false);
                    break;
                }
            }
        }
    }

    if (pObj->unkC8 >= 0 && pObj->unkC4 == 0) {
        fn_801C8A08(pObj->pObjD0, pObj->entries[pObj->unkC8].pBounding10);
        if (pObj->entries[pObj->unkC8].unk00 == 2) {
            fn_801C9778(pObj->pObjD0, 0);
        } else {
            fn_801C9778(pObj->pObjD0, 1);
        }
    } else {
        fn_801C9778(pObj->pObjD0, 0);
    }

    pObj->pObjD0->calc();
    pObj->pObjD4->calc();
    pObj->pLayout4C->calc();
    pObj->unkE0++;
}

extern "C" void fn_802AEA24(void* pObjV) {
    UnkCourseSelect* pObj = (UnkCourseSelect*)pObjV;

    if (!(u8)fn_801CEA8C() && fn_801CEA94() == 5 && pObj->field_0x48 == 0) {
        pObj->pLayout4C->draw();
        pObj->pObjD4->draw();
        pObj->pObjD0->draw();
    }
}

/**
 * @brief Leaves the course select scene
 *
 * @param pObj Object
 */
extern "C" void fn_802AE9EC(UnkCourseSelect* pObj) {
    pObj->pObjD4->unk18();
    RPSndAudioMgr::instance()->changeScene();
}
