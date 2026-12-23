#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPSports/RPSportsCommon/Unk801CBB00.h>
#include <Pack/RPUtility/RPUtlLytBase.h>
#include <Pack/types_pack.h>
#include <Pack/RPSystem.h>
#include <Pack/RPKernel.h>
#include <Pack/RPAudio.h>
#include <Pack/RPUtility/RPUtlRandom.h>
#include <Pack/RPKernel/RPSysEffectCreator.h>
#include <Pack/RPKernel/RPSysKokeshiManager.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsButtonA.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801FE230.h>
#include <Pack/RPSystem/RPSysSaveDataMgr.h>
#include <egg/core.h>
#include <egg/gfxe/eggScreen.h>
#include <nw4r/lyt.h>

// Forward declarations
struct Unk801CDD90;

// Declarations of functions defined in other units
extern "C" void fn_801CBA0C(void* pObj, RPSysLayout* pLayout);
extern "C" void fn_801CB574(void* pObj, nw4r::lyt::Pane* pPane);
extern "C" void fn_801CB57C(void* pObj, s32 index, void* pAnm);
extern "C" void fn_801CE404(void* pMgr, s32 index, void* pObj);
extern "C" void* fn_801CBB00(void* pObj);
extern "C" void* fn_801CE528(void* pObj);
extern "C" const u8 lbl_80388DF8[];
extern "C" const char lbl_80389028[];
extern "C" bool fn_801D71E0(RPSysLytMenuFrame* pObj);
extern "C" int fn_801D7374(RPSysLytMenuFrame* pObj);
extern "C" void fn_801D7210(RPSysLytMenuFrame* pObj, u32 value);
extern "C" int fn_801D7220(RPSysLytMenuFrame* pObj, u32 a, u32 b);
extern "C" int fn_801D72EC(RPSysLytMenuFrame* pObj,
                           const EGG::Vector2f* pPoint);
extern "C" s32 fn_801D0120(s32 index);
extern "C" nw4r::lyt::Pane* fn_801CB564(Unk801CBB00* pObj);
extern "C" nw4r::math::VEC2 fn_801D01F0(void* pButton);
extern "C" void fn_801C8330(nw4r::math::VEC2* pOut, void* pCursor);
extern "C" s32 fn_801CE040(Unk801CDD90* pObj, s32 key);
extern "C" s32 fn_801CE31C(Unk801CDD90* pTable, s32 index, s32 mode,
                           void* pArg);
extern "C" const char* lbl_803C3028[];
extern "C" char* lbl_804BDD08;
extern "C" char* lbl_804BDD0C;
extern "C" void fn_801D79F0(RPSysLytMenuFrame* p);
extern "C" void fn_801D6E40(void* pObj, u32 arg, u32 arg2, RPSysMessage* pMsg,
                            u32 id, u32 id2, ...);
extern "C" void fn_801D6160(RPSysLytMenuFrame* pObj, u32 a, RPSysMessage* pMsg,
                            u32 c, u32 d, u32 e, ...);
extern "C" void fn_801D6AE4(void* p1, s32 a, s32 b, s32 c, s32 d, ...);
extern "C" void fn_801C8A08(void* pObj, RPSysLytBounding* pArg);
extern "C" s32 fn_801FF2A8(Unk801FE230* pThis) DECOMP_DONT_INLINE;
extern "C" const u32 lbl_80388F90[];

/**
 * @brief Object operated on by this unit
 */
struct Unk801FD328 {
    u8 unk00[0x4];              // at 0x0
    s32 state;                  // at 0x4
    s32 field8;                 // at 0x8
    u8 unk0C[0x24 - 0x0C];      // at 0xC
    nw4r::lyt::Pane* pPane24;   // at 0x24
    u8 unk28[0x34 - 0x28];      // at 0x28
    RPSysLytAnmObj* pAnmObj34;  // at 0x34
    RPSysLytTextBox* pTextBox38; // at 0x38
    RPSysLytTextBox* pTextBox3C; // at 0x3C
    RPSysLytTextBox* pTextBox40; // at 0x40
    u8 unk44[0x48 - 0x44];      // at 0x44
    s32 field48;                // at 0x48
    s32 field4C;                // at 0x4C
    u8 unk50[0x54 - 0x50];      // at 0x50
    Unk801CDD90* pTable54;      // at 0x54
    Unk801CBB00* pArg58;        // at 0x58
    s32 counter5C;              // at 0x5C
    u8 unk60[0x74 - 0x60];      // at 0x60
    u8 flag74;                  // at 0x74
    u8 field75;                 // at 0x75
    u8 unk76[0x7C - 0x76];      // at 0x76
    nw4r::lyt::Pane* pObj7C;    // at 0x7C
    f32 x80;                    // at 0x80
    f32 y84;                    // at 0x84
    s32 field88;                // at 0x88 (fn_801FDBC0 compares it in thirds)
    RPSysLayout* pLayout8C;     // at 0x8C
    RPSysLytMenuFrame* pMenu90; // at 0x90
    u8 unk94[0x98 - 0x94];      // at 0x94
    u8 field98;                 // at 0x98
    u8 unk99;                   // at 0x99
    u8 field9A;                 // at 0x9A (fn_801FDBC0 sets it)
    u8 unk9B;                   // at 0x9B
    s32 field9C;                // at 0x9C
    RPSysLytBounding* fieldA0;  // at 0xA0
    u8 unkA4[0xBC - 0xA4];      // at 0xA4
    RPSysLayout* pLayoutBC;     // at 0xBC
    RPSysLytMenuFrame* fieldC0; // at 0xC0
    u8 unkC4[0xC8 - 0xC4];      // at 0xC4
    RPUtlLytBase subC8; // at 0xC8 (the cursor object; base seen by this unit)
    u8 unkCC[0x2F0 - 0xCC];         // at 0xCC
    RPSysLytResAccessor* pAccessor; // at 0x2F0
    RPSysMessage* pMessage2F4;      // at 0x2F4
    RPSysMessage* pMessage2F8;      // at 0x2F8
    u8 unk2FC[0x328 - 0x2FC];       // at 0x2FC
    s32 field328;                   // at 0x328
    u8 unk32C[0x344 - 0x32C];       // at 0x32C
    RPSysEffect* field344;          // at 0x344
};

// TODO(fork): 93.63% frame-only: every instruction matches in order and only
// the frame differs (retail 0x20, ours 0x10). Retail copies the third argument
// into r1+8..0xF, the copy constructor of a class-typed by-value parameter
// whose use `(void)pos` makes MWCC prune; without a use MWCC refuses the
// parameter outright.
/**
 * @brief Restarts the system sound effect when the object's third steps past
 * the given one
 *
 * @param pObj Object
 * @param arg1 Step of the caller
 *
 * @param pos Position the caller passes; retail copies it into its frame and
 * never reads it, so it is marked unused.
 */
extern "C" void fn_801FDBC0(Unk801FD328* pObj, s32 arg1, nw4r::math::VEC2 pos) {
    (void)pos;

    if (pObj->field88 / 3 != arg1 / 3) {
        const char* pName = lbl_80389028 + 0x3D3;
        RPSndAudioMgr* pMgr = RP_GET_INSTANCE(RPSndAudioMgr);

        if (!(pMgr->isFanfareDisabled() && pName[7] == 'B' && pName[8] == 'G' &&
              pName[9] == 'M')) {
            ((RPSndAudioMgrVt*)pMgr)->V45((u8*)pMgr + 0x928, pName);
        }
    } else {
        const char* pName = lbl_80389028 + 0x3EE;
        RPSndAudioMgr* pMgr = RP_GET_INSTANCE(RPSndAudioMgr);

        if (!(pMgr->isFanfareDisabled() && pName[7] == 'B' && pName[8] == 'G' &&
              pName[9] == 'M')) {
            ((RPSndAudioMgrVt*)pMgr)->V45((u8*)pMgr + 0x928, pName);
        }
    }

    pObj->field9A = 1;
}

/**
 * @brief Updates the cursor position of the object
 */
extern "C" void fn_801FD328(Unk801FD328* pObj) {
    pObj->pLayout8C->calc();

    EGG::CoreStatus status =
        *RPSysCoreController::getActiveController()->getCoreStatus();

    pObj->x80 = -5000.0f;
    pObj->y84 = -5000.0f;
    s32 flag;
    if (status.getDPDValidFlag() > 0) {
        const EGG::Vector2f& rPos =
            RPSysCursorDrawMgr::instance()->getActiveCursorPos();
        pObj->x80 = rPos.x;
        pObj->y84 = rPos.y;
        flag = 1;
    } else {
        flag = 0;
    }
    pObj->flag74 = flag;
}

/**
 * @brief Updates the object's counter and sub-objects
 */
extern "C" void fn_801FDCE4(Unk801FD328* pObj) {
    pObj->field98 = fn_801FF2A8((Unk801FE230*)pObj);
    s32 count = pObj->field9C;
    if (count == 0) {
        fn_801D79F0(pObj->fieldC0);
        fn_801D6AE4(pObj->fieldC0, 0, pObj->field328, lbl_80388F90[0],
                    lbl_80388F90[1], 0);
        pObj->field9C = pObj->field9C - 1;
    } else if (count > 0) {
        pObj->field9C = count - 1;
    }
    pObj->pLayoutBC->calc();
    if (pObj->fieldA0 != NULL) {
        fn_801C8A08(&pObj->subC8, pObj->fieldA0);
    }
    pObj->subC8.calc();
    pObj->field344->update();
}

/**
 * @brief Does nothing
 */
extern "C" void fn_801FDCD8() {}

/**
 * @brief Draws the layout of the object
 */
extern "C" void fn_801FDCDC(Unk801FD328* pObj) {
    pObj->pLayoutBC->draw();
}

/**
 * @brief Tests whether the object's state is 4
 */
extern "C" s32 fn_801FD708(Unk801FD328* pObj) {
    return pObj->state == 4;
}

/**
 * @brief Tests whether the object's state is 6
 */
extern "C" s32 fn_801FD71C(Unk801FD328* pObj) {
    return pObj->state == 6;
}

/**
 * @brief Clears a flag and forwards the object
 */
extern "C" void fn_801FD6E8(Unk801FD328* pObj) {
    pObj->pObj7C->SetVisible(false);
    return fn_801CBA0C(pObj->pArg58, pObj->pLayout8C);
}

/**
 * @brief Creates the layout resource accessor
 */
extern "C" void fn_801FDB8C(Unk801FD328* pObj) {
    pObj->pAccessor = RPSysLytResAccessor::create(NULL);
}

/**
 * @brief Copies a 2D position into the layout object and clears Z
 */
extern "C" void fn_801FD8E0(Unk801FD328* pObj, const f32* pPos) {
    f32 zero = 0.0f;
    f32 x = pPos[0];
    f32 y = pPos[1];

    pObj->pObj7C->SetTranslate(nw4r::math::VEC3(x, y, zero));
}

/**
 * @brief Binds this object's animation to its layout panes
 */
extern "C" void fn_801FD914(Unk801FD328* pObj) {
    RPSysLayout* pLayout = pObj->pLayout8C;
    nw4r::lyt::Pane* pPane =
        pLayout->findPane((const char*)(lbl_80388DF8 + 0x97));
    fn_801CB574(pObj->pArg58, pPane);
    pObj->pArg58->mUnk30 = 0;
    pObj->pArg58->mUnkB4 = 0;
    pObj->pArg58->mUnkB5 = 0;
    fn_801CE404(pObj->pTable54, 0, pObj->pArg58);
    nw4r::lyt::Pane* pPane2 = pLayout->findPane(lbl_803C3028[4]);
    pObj->pPane24 = pPane2;
    RPSysLayout::bindAnmObjToPane(pObj->pAnmObj34, pPane2, true);
    pObj->field4C = 0;
    nw4r::lyt::Pane* pPane3 =
        pLayout->findPane((const char*)(lbl_80388DF8 + 0xA2));
    pPane3->SetVisible(false);
    pObj->flag74 = 1;
    pObj->field75 = 0;
    pObj->pObj7C = pObj->pLayout8C->findPane(
        (const char*)(lbl_80388DF8 + 0x11B));
    pObj->pObj7C->SetVisible(false);
    pObj->state = 3;
    fn_801CBA0C(pObj->pArg58, pObj->pLayout8C);
}

/**
 * @brief Creates this object's layout, table and scene
 */
extern "C" void fn_801FDA24(Unk801FD328* pObj, EGG::Archive* pArchive) {
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pArchive, (const char*)(lbl_80388DF8 + 0x124), 0);
    pObj->pAccessor->mountArchive(pFile, NULL);
    RPSysLayout* pLayout = RPSysLayout::create(
        NULL, pObj->pAccessor, (const char*)(lbl_80388DF8 + 0x131));
    pObj->pLayout8C = pLayout;
    void* pTable = ::operator new(0x324);
    if (pTable != NULL) {
        pTable = fn_801CE528(pTable);
    }
    pObj->pTable54 = (Unk801CDD90*)pTable;
    void* pScene = ::operator new(0xBC);
    if (pScene != NULL) {
        pScene = fn_801CBB00(pScene);
    }
    pObj->pArg58 = (Unk801CBB00*)pScene;
    RPSysLytAnmObj* pAnmObj =
        pLayout->createAnmObj(NULL, pObj->pAccessor, lbl_804BDD08);
    fn_801CB57C(pObj->pArg58, 3, pAnmObj);
    pAnmObj = pLayout->createAnmObj(NULL, pObj->pAccessor, lbl_804BDD08);
    fn_801CB57C(pObj->pArg58, 0, pAnmObj);
    pObj->pAnmObj34 =
        pLayout->createAnmObj(NULL, pObj->pAccessor, lbl_804BDD0C);
    void* pRes = RPSysResourceManager::GetMessageResource(
        (const char*)(lbl_80388DF8 + 0x143));
    pObj->pMessage2F8 = new RPSysMessage(pRes, NULL);
    pRes = RPSysResourceManager::GetMessageResource(
        (const char*)(lbl_80388DF8 + 0x156));
    pObj->pMessage2F4 = new RPSysMessage(pRes, NULL);
}

// TODO(fork): 95.18% registers: the statement sequence and all calls match;
// base and manager are callee-saved as in retail, but the sound-name pointer
// is rematerialized at each call instead of held in a register, so the
// prologue saves three registers where retail saves four (r28) and every
// address/rendering differs from there on
/**
 * @brief Runs the state machine of the object
 *
 * @param pObj Object
 */
extern "C" void fn_801FD3C8(Unk801FD328* pObj) {
    if (pObj->state == 5) {
        if (pObj->field4C == 4) {
            if (--pObj->counter5C < 0) {
                pObj->state = 6;
            }
        } else if (pObj->field4C == 2) {
            if (fn_801D71E0(pObj->pMenu90)) {
                const char* pName = (const char*)(lbl_80388DF8 + 0xB0);
                RP_GET_INSTANCE(RPSndAudioMgr)->startSystemSe(pName);
                pObj->state = 4;
            }
        } else {
            if (RPSysCoreController::getActiveController()->downTrigger(
                    EGG::cCORE_BUTTON_B | EGG::cCORE_BUTTON_MINUS)
                && fn_801D7374(pObj->pMenu90)) {
                pObj->field4C = 2;
                fn_801D7210(pObj->pMenu90, fn_801D0120(
                    RPSysCoreController::getActiveController()->getPlayerNo()));
            }
        }
    } else {
        if (pObj->field4C == 3) {
            pObj->field4C = 1;
        } else {
            if (fn_801D72EC(pObj->pMenu90,
                            (const EGG::Vector2f*)&pObj->x80) != 0) {
                pObj->field75 = 0;
                if (RPSysCoreController::getActiveController()->downTrigger(
                        EGG::cCORE_BUTTON_A)
                    && fn_801D7374(pObj->pMenu90)) {
                    pObj->field4C = 2;
                    fn_801D7210(pObj->pMenu90, fn_801D0120(
                        RPSysCoreController::getActiveController()->getPlayerNo()));
                } else {
                    if (pObj->field8 == 2) {
                        pObj->field8 = 0;
                        RPSysCoreController::getActiveController()->rumble(
                            RPSysCoreController::ERumblePattern_Cursor);
                        const char* pName =
                            (const char*)(lbl_80388DF8 + 0xCA);
                        RP_GET_INSTANCE(RPSndAudioMgr)->startSystemSe(pName);
                        fn_801D7220(pObj->pMenu90, 1, -1);
                    }
                }
            } else {
                if (RPSysCoreController::getActiveController()->downTrigger(
                        EGG::cCORE_BUTTON_A)) {
                    const char* pBase = (const char*)lbl_80388DF8;
                    const char* pName = pBase + 0xE5;
                    nw4r::math::VEC2 pos = fn_801D01F0(fn_801CB564(pObj->pArg58));
                    RP_GET_INSTANCE(RPSndAudioMgr)->startPointCursorSe(
                        pName, pos, 0.5f,
                        fn_801D0120(
                            RPSysCoreController::getActiveController()->getPlayerNo()));
                    pName = pBase + 0x100;
                    nw4r::math::VEC2 pos2 =
                        fn_801D01F0(fn_801CB564(pObj->pArg58));
                    RP_GET_INSTANCE(RPSndAudioMgr)->startPointCursorSe(
                        pName, pos2, 0.5f,
                        fn_801D0120(
                            RPSysCoreController::getActiveController()->getPlayerNo()));
                    pObj->field4C = 4;
                    fn_801CE31C(pObj->pTable54, 0, 3, pObj->pLayout8C);
                    pObj->counter5C = fn_801CE040(pObj->pTable54, 0);
                } else {
                    pObj->field8 = 2;
                    fn_801D7220(pObj->pMenu90, 0, -1);
                }
            }
        }
    }
}

struct Unk80388CF0Entry {
    u32 id;
    u32 sub;
};
extern "C" const Unk80388CF0Entry lbl_80388CF0[];
extern "C" const char* lbl_803C3040[];
extern "C" const u32 lbl_804C2120[2];

// TODO(fork): 71.95% registers: the statement order and every call match; the
// register allocation of the table bases differs, and retail keeps the frame
// controller's first mFrame store where ours is dead-store eliminated.
// Swept: table-entry pointer locals, the frame tail's store order and
// RPSysFrameCtrl access through a pointer.
/**
 * @brief Sets up the three title text boxes and the pane animation of one entry
 */
extern "C" void fn_801FD730(Unk801FD328* pThis, s32 index) {
    u8* pFlags = (u8*)pThis->pObj7C;
    pFlags[0xB7] = (u8)((pFlags[0xB7] & 0xFE) | 1);

    pThis->pTextBox38 = pThis->pLayout8C->findTextBox(lbl_803C3040[0]);
    pThis->pTextBox38->setMessage(pThis->pMessage2F8, lbl_80388CF0[index].id,
                                  lbl_80388CF0[index].sub, 0);

    pThis->pTextBox3C = pThis->pLayout8C->findTextBox(lbl_803C3040[1]);
    pThis->pTextBox3C->setMessage(pThis->pMessage2F8, lbl_80388CF0[index + 0xF].id,
                                  lbl_80388CF0[index + 0xF].sub, 0);

    pThis->pTextBox40 = pThis->pLayout8C->findTextBox(lbl_803C3040[2]);
    pThis->pTextBox40->setMessage(pThis->pMessage2F8, lbl_804C2120[0],
                                  lbl_804C2120[1], 0);

    pThis->field4C = 3;
    pThis->state = 5;
    pThis->y84 = -5000.0f;
    pThis->flag74 = 0;
    pThis->field75 = 1;
    pThis->field48 = -1;

    fn_801D6E40(pThis->pMenu90, 0, 1, pThis->pMessage2F4, lbl_80388CF0[0x20].id,
                lbl_80388CF0[0x20].sub, 0, 1);

    RPSysLytAnmObj* pAnm = pThis->pAnmObj34;
    pThis->field8 = 2;
    pThis->pLayout8C->unbindAnmObj(pAnm);

    RPSysFrameCtrl* pCtrl = &pAnm->mFrameCtrl;
    pCtrl->mFrame = (f32)pCtrl->mStartFrame;
    pCtrl->mPlayMode = 0;
    pCtrl->mFlags = 0;
    pCtrl->mFrame = (f32)index;
    pCtrl->mIsEnabled = 0;

    RPSysLayout::bindAnmObjToPane(pAnm, pThis->pPane24, true);
}


// Extern Functions
extern "C" void* fn_801CE528(void* pObj);
extern "C" void* fn_801CBB00(void* pObj);

// Extern Data
extern const char* lbl_803C314C[];
extern const char* lbl_803C3158[];
const char* lbl_804BDD10 = "training_00_open_00.brlan";

/**
 * @brief Layout animation sub-object created by this unit
 */
struct Unk801FDDB0Sub {
    u8 pad_00[0x30]; // at 0x0
    s32 field30;     // at 0x30
    u8 pad_34[0xB4 - 0x34]; // at 0x34
    u8 fieldB4;      // at 0xB4
    u8 fieldB5;      // at 0xB5
    u8 fieldB6;      // at 0xB6
};

/**
 * @brief Object operated on by this unit
 */
struct Unk801FDDB0 {
    u8 pad_00[0x20];                    // at 0x0
    u32 field_0x20;                    // at 0x20
    Unk801FDDB0Sub* pObj24;            // at 0x24
    Unk801FDDB0Sub* pObjs28[15];        // at 0x28
    Unk801FDDB0Sub* pObj64;            // at 0x64
    Unk801FDDB0Sub* pObjs68[5];         // at 0x68
    Unk801FDDB0Sub* pObj7C;            // at 0x7C
    Unk801FDDB0Sub* pObj80;            // at 0x80
    u8 pad_84[0xBC - 0x84];             // at 0x84
    RPSysLayout* mpLayout;             // at 0xBC
    u8 pad_C0[0x320 - 0xC0];            // at 0xC0
    RPSysLytResAccessor* pAcc320;      // at 0x320
    u8 pad_324[0x32C - 0x324];          // at 0x324
    u8 field32C[15];                   // at 0x32C
    s32 mSel;                          // at 0x33C
};

/**
 * @brief Creates the layout animation objects used by the scene
 *
 * @param pObj Object
 * @param pLayout Layout the animations belong to
 */
extern "C" void fn_801FDFB4(Unk801FDDB0* pObj, RPSysLayout* pLayout) {
    void* p;

    p = ::operator new(0x324);
    if (p != NULL) {
        p = fn_801CE528(p);
    }
    pObj->pObj24 = (Unk801FDDB0Sub*)p;

    for (s32 i = 0; i < 15; i++) {
        p = ::operator new(0xBC);
        if (p != NULL) {
            p = fn_801CBB00(p);
        }
        pObj->pObjs28[i] = (Unk801FDDB0Sub*)p;

        fn_801CB57C(pObj->pObjs28[i], 2,
                    pLayout->createAnmObj(NULL, pObj->pAcc320, lbl_803C3158[1]));
        fn_801CB57C(pObj->pObjs28[i], 1,
                    pLayout->createAnmObj(NULL, pObj->pAcc320, lbl_803C3158[1]));
        fn_801CB57C(pObj->pObjs28[i], 3,
                    pLayout->createAnmObj(NULL, pObj->pAcc320, lbl_803C3158[2]));
        fn_801CB57C(pObj->pObjs28[i], 6,
                    pLayout->createAnmObj(NULL, pObj->pAcc320, lbl_803C3158[0]));
        fn_801CB57C(pObj->pObjs28[i], 5,
                    pLayout->createAnmObj(NULL, pObj->pAcc320, lbl_803C3158[0]));
        fn_801CB57C(pObj->pObjs28[i], 7,
                    pLayout->createAnmObj(NULL, pObj->pAcc320, lbl_803C3158[0]));

        if (pObj->field32C[i] == 1) {
            pObj->pObjs28[i]->field30 = 2;
        } else {
            pObj->pObjs28[i]->field30 = 6;
        }
    }

    p = ::operator new(0x324);
    if (p != NULL) {
        p = fn_801CE528(p);
    }
    pObj->pObj64 = (Unk801FDDB0Sub*)p;

    for (s32 i = 0; i < 5; i++) {
        p = ::operator new(0xBC);
        if (p != NULL) {
            p = fn_801CBB00(p);
        }
        pObj->pObjs68[i] = (Unk801FDDB0Sub*)p;
        pObj->pObjs68[i]->fieldB4 = 0;

        fn_801CB57C(pObj->pObjs68[i], 2,
                    pLayout->createAnmObj(NULL, pObj->pAcc320, lbl_803C314C[1]));
        fn_801CB57C(pObj->pObjs68[i], 1,
                    pLayout->createAnmObj(NULL, pObj->pAcc320, lbl_803C314C[1]));
    }

    p = ::operator new(0x324);
    if (p != NULL) {
        p = fn_801CE528(p);
    }
    pObj->pObj7C = (Unk801FDDB0Sub*)p;

    p = ::operator new(0xBC);
    if (p != NULL) {
        p = fn_801CBB00(p);
    }
    pObj->pObj80 = (Unk801FDDB0Sub*)p;

    fn_801CB57C(pObj->pObj80, 1,
                pLayout->createAnmObj(NULL, pObj->pAcc320, lbl_804BDD10));
}

/**
 * @brief One entry of the animation name table
 */
struct Unk803C3070Entry {
    const char* pName;     // at 0x0
    const char* pPaneName; // at 0x4
    const char* pUnk8;     // at 0x8
};

// Extern Functions
extern "C" void fn_801CB56C(Unk801FDDB0Sub* pObj, nw4r::lyt::Pane* pPane);

// Extern Data

Unk803C3070Entry lbl_803C3070[15] = {
    {"P_gameButton_00", "B_gameButton_00", "?????"},
    {"P_gameButton_01", "B_gameButton_01", "P_cover_01"},
    {"P_gameButton_02", "B_gameButton_02", "P_cover_02"},
    {"P_gameButton_03", "B_gameButton_03", "?????"},
    {"P_gameButton_04", "B_gameButton_04", "P_cover_04"},
    {"P_gameButton_05", "B_gameButton_05", "P_cover_05"},
    {"P_gameButton_06", "B_gameButton_06", "??????"},
    {"P_gameButton_07", "B_gameButton_07", "P_cover_07"},
    {"P_gameButton_08", "B_gameButton_08", "P_cover_08"},
    {"P_gameButton_09", "B_gameButton_09", "??????"},
    {"P_gameButton_10", "B_gameButton_10", "P_cover_10"},
    {"P_gameButton_11", "B_gameButton_11", "P_cover_11"},
    {"P_gameButton_12", "B_gameButton_12", "??????"},
    {"P_gameButton_13", "B_gameButton_13", "P_cover_13"},
    {"P_gameButton_14", "B_gameButton_14", "P_cover_14"},
};
const char* lbl_803C3124[5] = {"W_sports_00", "W_sports_01", "W_sports_02", "W_sports_03", "W_sports_04"};

/**
 * @brief Sets up the layout animation objects used by the scene
 *
 * @param pObj Object
 * @param pLayout Layout the animations belong to
 */
extern "C" void fn_801FDEA4(Unk801FDDB0* pObj, RPSysLayout* pLayout) {
    s32 row;
    s32 col;
    s32 i;

    pObj->field_0x20 = 0;
    for (row = 0; row < 5; row++) {
        for (col = 0; col < 3; col++) {
            i = row * 3 + col;
            fn_801CB574(pObj->pObjs28[i],
                        pLayout->findPane(lbl_803C3070[i].pName));
            fn_801CB56C(pObj->pObjs28[i],
                        pLayout->findPane(lbl_803C3070[i].pPaneName));
            fn_801CE404(pObj->pObj24, i, pObj->pObjs28[i]);
            pObj->pObjs28[i]->fieldB6 = 1;
        }
    }
    for (s32 j = 0; j < 5; j++) {
        fn_801CB574(pObj->pObjs68[j], pLayout->findPane(lbl_803C3124[j]));
        fn_801CE404(pObj->pObj64, j, pObj->pObjs68[j]);
    }
}

/**
 * @brief Shows the pane of each entered row and hides the ones that are not
 *
 * @param pObj Object
 */
extern "C" void fn_801FDDB0(Unk801FDDB0* pObj) {
    RPSysLayout* pLayout = pObj->mpLayout;
    nw4r::lyt::Pane* pPane;
    s32 row;
    s32 col;
    s32 i;

    for (row = 0; row < 5; row++) {
        for (col = 1; col < 3; col++) {
            i = row * 3 + col;
            pPane = pLayout->findPane(lbl_803C3070[i].pUnk8);

            if (pObj->field32C[i] == 1 && i != pObj->mSel) {
                pPane->SetVisible(false);
            } else {
                pPane->SetVisible(true);
            }
        }
    }

    if (pObj->mSel != -1) {
        fn_801CB574(pObj->pObj80,
                    pLayout->findPane(lbl_803C3070[pObj->mSel].pUnk8));
        fn_801CE404(pObj->pObj7C, 0, pObj->pObj80);
    }
}


// Extern Functions
extern "C" void fn_801CFD64(UnkButtonA* pButton);
extern "C" void fn_801CFE90(UnkButtonA* pButton);
extern "C" void fn_801CFFE8(UnkButtonA* pButton);
extern "C" void fn_801D0044(UnkButtonA* pButton, void* pArg, u32 arg);
extern "C" void fn_801CE228(Unk801CDD90* pTable, RPSysLayout* pLayout);
extern "C" void* fn_801CE134(Unk801CDD90* pTable, s32 index);
extern "C" s32 fn_801CE28C(Unk801CDD90* pTable, Vec2 pos,
                            RPSysLayout* pLayout);
extern "C" void fn_801C9778(Unk801FE230Cursor* pCursor, u32 mode);
extern "C" void fn_801D6E40(void* pObj, u32 arg, u32 arg2, RPSysMessage* pMsg,
                            u32 id, u32 id2, ...);
extern "C" void fn_801D715C(void* pObj);
extern "C" void fn_801D6224(void* pObj, s32, s32, RPSysMessage* pMsg, u32 id,
                            u32 id2, ...);
extern "C" void fn_801F90E0(void* pOut, void* pMgr, s32 index);
extern "C" void fn_801FF234(nw4r::math::VEC2* pOut, const Unk801FE230*,
                            const nw4r::math::VEC2* pIn)
    __attribute__((never_inline));
extern "C" const u32 lbl_80388F90[];
extern "C" const u32 lbl_80388FA8[];
extern "C" const char lbl_80389028[];
extern "C" char* lbl_803C3138[];
extern "C" const u32 lbl_80388F68[];

// Extern Data
//! @brief Per-expression timer values, indexed by random draw
struct OffsetTable {
    s32 values[10];
};
extern const OffsetTable lbl_80389610;
extern Unk801FE230Sys* lbl_804BF708;
extern Unk801FE230EffectRes* lbl_804BF720;
extern s32 sTVMode__Q23EGG6Screen;
extern u16 sTVModeWidths__Q23EGG6Screen[2];
extern u16 sTVModeHeights__Q23EGG6Screen[2];

// fabricated: the row/sign test's helper; retail's branch tree is what an
// inlined helper leaves behind
static inline bool SameSign(s32 a, s32 b) {
    return ((a >= 0) && (b >= 0) || (a < 0) && (b < 0));
}

// TODO(fork): 88.54% registers: the row/sign test still lowers to another
// branch tree (retail materializes the division compare and re-tests the
// signs), and the second fn_801CE31C recomputes index / 3 where ours reuses
// the condition's value.
/**
 * @brief Moves the training menu cursor to a game and updates the layout
 *
 * @param pThis Training menu object
 * @param index Game index, or -1 for none
 */
extern "C" void fn_801FE230(Unk801FE230* pThis, s32 index) {
    if (pThis->mUnk94 == index) {
        return;
    }

    if (pThis->mUnk94 != -1) {
        if (pThis->mGameOpen[pThis->mUnk94] == 1) {
            fn_801CE31C(pThis->mpUnk24, pThis->mUnk94, 2, pThis->mpLayout);
        } else {
            fn_801CE31C(pThis->mpUnk24, pThis->mUnk94, 6, pThis->mpLayout);
        }
    }

    if (index != -1) {
        if (pThis->mGameOpen[index] == 1) {
            fn_801CE31C(pThis->mpUnk24, index, 1, pThis->mpLayout);
        } else {
            fn_801CE31C(pThis->mpUnk24, index, 5, pThis->mpLayout);
        }

        void* pBounding = fn_801CE134(pThis->mpUnk24, index);
        pThis->mUnkA0 = pBounding;
        if (pBounding != NULL) {
            fn_801C8A08(&pThis->mCursor, (RPSysLytBounding*)pBounding);
        }

        if (pThis->mGameOpen[index] == 1) {
            fn_801D6224(pThis->mpUnkC0, 0, 1, pThis->mpTitleMsg,
                        lbl_80388FA8[index * 2], lbl_80388FA8[index * 2 + 1],
                        0);
        } else {
            fn_801D6224(pThis->mpUnkC0, 0, 1, pThis->mpTitleMsg,
                        lbl_80388FA8[30], lbl_80388FA8[31], 0);
        }
    }

    if ((index / 3 == pThis->mUnk94 / 3) &&
        SameSign(index, pThis->mUnk94)) {
        return;
    }

    if (pThis->mUnk94 != -1) {
        fn_801CE31C(pThis->mpUnk64, pThis->mUnk94 / 3, 2, pThis->mpLayout);
    }
    if (index != -1) {
        fn_801CE31C(pThis->mpUnk64, index / 3, 1, pThis->mpLayout);
    }
}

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
 * @brief Puts the object into the state that shows its panes
 *
 * @param pThis Training menu object
 */
// TODO(fork): 37.33% registers: every store and both message ids land in retail's
// order and width, but retail holds the pair of 2s in r31 and so saves the link
// register and r31 for a real call, while this body is tail-called with no frame.
// The value local at the top and beside its own store, a state local for the two
// 2s, the two ids and the course message as locals, a pane pointer local, an
// explicit return and the earlier attempt's offset body all scored the same or
// lower.
extern "C" void fn_801FEEC8(Unk801FE230* pThis) {
    pThis->mUnk20 = 5;
    pThis->mUnk04 = 2;
    pThis->mpPane->SetVisible(true);

    pThis->mUnk98 = 0;
    pThis->mUnk99 = 1;
    pThis->mUnk94 = -1;
    pThis->mUnk90 = pThis->mUnk88;
    pThis->mUnk08 = 2;
    pThis->mUnk9A = 0;

    fn_801D6E40(pThis->mpUnkC0, 0, 1, pThis->mpCourseMsg, lbl_80388F90[2],
                lbl_80388F90[3], 0);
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
    fn_801FDDB0((Unk801FDDB0*)pThis);
    if (pThis->mUnk33C != -1) {
        pThis->mUnk20 = 3;
    } else {
        pThis->mUnk20 = 5;
    }
    pThis->mUnk04 = 2;

    RPSysLytAnmObj* pAnmObj = pThis->mpAnmObj;
    s32 frameNum =
        pAnmObj->getFrameCtrl().mEndFrame - pAnmObj->getFrameCtrl().mStartFrame;
    f32 rate = pAnmObj->mFrameCtrl.mUpdateRate;
    pThis->mUnk84 = (s32)((f32)frameNum / rate);
    pAnmObj->restart();

    pThis->mpPane->SetVisible(true);
    fn_801D715C(pThis->mpUnkC0);
    fn_801D6E40(pThis->mpUnkC0, 0, 1, pThis->mpCourseMsg, lbl_80388F90[2],
                lbl_80388F90[3], 0);
}

// TODO(fork): 96.82% registers: the two wrapped indices that close the moved
// branch are the same eight instructions in the other order (retail runs the
// row's multiply and subtract pair before the column's sign fix, and keeps the
// column in r4 and the row in r5). Declaration order, one expression instead
// of two locals, an inline helper, function-scope locals, wrapping back into
// row and column, a store-expression form and a compound-assignment form are
// all byte-flat or worse.
/**
 * @brief Moves the training menu cursor over the game grid by the held direction
 *
 * @param pThis Training menu object
 * @param index Game index to keep when the cursor has not moved yet
 * @return The game index under the cursor
 */
extern "C" s32 fn_801FF0CC(Unk801FE230* pThis, s32 index) {
    if (pThis->mUnk99 == 1) {
        s32 value = pThis->mUnk90;
        u32 buttons = RPSysCoreController::getActiveController()->mCursorHold;
        s32 row = value / 3;
        s32 column = value % 3;
        if (buttons & 0x10008) {
            column--;
        }
        if (buttons & 0x40001) {
            row--;
        }
        if (buttons & 0x80002) {
            row++;
        }
        if (buttons & 0x20004) {
            column++;
        }

        s32 wrappedRow = (row + 5) % 5;
        s32 wrappedColumn = (column + 3) % 3;
        value = wrappedRow * 3 + wrappedColumn;
        pThis->mUnk90 = value;
        return value;
    }

    u32 buttons = RPSysCoreController::getActiveController()->mCursorHold;
    if ((buttons & 0x10008) || (buttons & 0x20004) || (buttons & 0x40001) ||
        (buttons & 0x80002)) {
        pThis->mUnk99 = 1;
        pThis->mUnk90 = pThis->mUnk88;
        return pThis->mUnk88;
    }

    return index;
}

/**
 * @brief Positions the object's layout cursor
 *
 * @param pThis Training menu object
 * @param pPos Cursor position
 */
extern "C" s32 fn_801FF1F4(Unk801FE230* pThis, const Vec2* pPos)
    DECOMP_DONT_INLINE {
    return fn_801CE28C(pThis->mpUnk24, *pPos, pThis->mpLayout);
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

// TODO(fork): 98.83% registers: every instruction is retail's but three of the
// loop's callee-saved registers are permuted (the index, the text box walk and
// the message-id walk take r28/r29/r31 in another order). Twenty-three loop
// spellings (declaration order and scope of the counter, hoisted locals,
// pointer walks, index arithmetic, for against do/while) all compile to this
// one assignment, so here it is a colouring residue and not a source order:
// the register the earlier zero constants free up (r31) goes to the text box
// walk, where retail hands it to the index.
/**
 * @brief Sets up the training game: text boxes, the request pane and the cursor
 *
 * @param pThis Training menu object
 */
extern "C" void fn_801FF5D0(Unk801FE230* pThis) {
    fn_801FF500(pThis);
    fn_801FF36C(pThis);
    fn_801FDEA4((Unk801FDDB0*)pThis, pThis->mpLayout);

    pThis->mUnk98 = 1;
    pThis->mUnk99 = 0;
    pThis->mCursor.reset();
    pThis->mUnkA0 = NULL;

    for (s32 i = 0; i < 5; i++) {
        RPSysLytTextBox* pTextBox = pThis->mpLayout->findTextBox(lbl_803C3138[i]);
        const u32* pIds = &lbl_80388F68[i * 2];

        pThis->mpTextBoxes[i] = pTextBox;
        pTextBox->setMessage(pThis->mpTitleMsg, pIds[0], pIds[1], 0);
    }

    pThis->mUnk04 = 2;

    nw4r::lyt::Pane* pPane = pThis->mpLayout->findPane(lbl_80389028 + 0x4BA);

    pThis->mpPane = pPane;
    pPane->SetVisible(false);
    pThis->mUnk9A = 0;
    pThis->mUnk9C = 0x14;
    fn_801CE228(pThis->mpUnk24, pThis->mpLayout);
    fn_801CE228(pThis->mpUnk64, pThis->mpLayout);
    fn_801C9778(&pThis->mCursor, 0);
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

    s32 frameNum = pThis->mpAnmObj->getFrameCtrl().mEndFrame -
                   pThis->mpAnmObj->getFrameCtrl().mStartFrame;
    f32 rate = pThis->mpAnmObj->mFrameCtrl.mUpdateRate;
    pThis->mUnk84 = (s32)((f32)frameNum / rate);

    pThis->mCursor.create(pHeap);

    void* pMsgRes = RPSysResourceManager::GetMessageResource(lbl_80389028 + 0x4FF);
    pThis->mpTitleMsg = new RPSysMessage(pMsgRes, NULL);

    fn_801FDFB4((Unk801FDDB0*)pThis, pThis->mpLayout);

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
 * @brief Advances the expression switcher and applies its expression
 *
 * @param pThis Expression switcher
 */
extern "C" void fn_801FFD00(Unk801FE230Expression* pThis) {
    OffsetTable offsets = lbl_80389610;

    s32 expr = pThis->mUnk04;
    if (expr == 0) {
        switch (pThis->mState) {
        case 0:
            pThis->mTimer -= pThis->mInterval;
            if (pThis->mTimer < 0.0f) {
                pThis->mState = 1;
                pThis->mTimer = 6.0f;
                expr = 5;
            } else {
                expr = 0;
            }
            break;
        case 1:
            pThis->mTimer -= 1.0f;
            if (pThis->mTimer < 0.0f) {
                u32 idx = RPUtlRandom::getU32() % 10;
                pThis->mTimer = offsets.values[idx];
                pThis->mState = 0;
                expr = 0;
            } else {
                expr = 5;
            }
            break;
        }
    } else {
        pThis->mState = 0;
        pThis->mTimer = 0.0f;
    }

    RPSysKokeshiManager::ChangeExpression(pThis->mpModel, (RFLExpression)expr);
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
                            const Unk801FE230IconParams* pParams)
    DECOMP_DONT_INLINE {
    pIcon->mData = pParams->mData;
}

extern "C" s32 fn_801CFCD4(UnkButtonA* pButton);
extern "C" void fn_801CFCE8(UnkButtonA* pButton);
extern "C" s32 fn_801CFCC4(UnkButtonA* pButton);
extern "C" void fn_801CFEA8(UnkButtonA* pButton);
extern "C" s32 fn_801F93C4(void* pLayout, s32 index);
extern void* lbl_804BF740;
extern const char lbl_803895C0[];

extern "C" void fn_80206AE8(Unk801FE230IconParams* pObj);
extern "C" void fn_80206A30(Unk801FE230IconParams* pObj, s32 freeFlag);
extern "C" void fn_80206370(Unk801FE230IconParams* pDst,
                            Unk801FE230IconParams* pSrc, s32 count);
/**
 * @brief Virtual interface of the sub-object at Unk801FE230Icon 0x34
 * @details Only slots 0x0C, 0x18, 0x7C and 0x88 are called here; the others
 * are declared so the slot offsets are right.
 */
class Unk801FFFBCVirt {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
};

struct Unk804BF730Obj {
    u8 unk00[0x48];   // at 0x0
    s32 field48;      // at 0x48 (state)
    u8 unk4C[0x54 - 0x4C];
    s32 field54;      // at 0x54 (mode)
};
extern "C" Unk804BF730Obj* lbl_804BF730;
extern "C" void* fn_801F9390(void* pLayout, s32 index);
extern "C" s32 fn_801F84C0(void* pOwner);
extern "C" s32 fn_801F8534(void* pOwner);
extern "C" s32 fn_802068A4(void* pDst, s32 a, void* pSrc, s32 size, s32 flag);

/**
 * @brief Sets the message texts and pane flags of a training game icon
 */
extern "C" void fn_801FFFBC(Unk801FE230Icon* pThis) {
    Unk801FFFBCVirt* pVt = (Unk801FFFBCVirt*)pThis->mpVtbl34;
    void* pOwner = fn_801F9390(lbl_804BF740, pThis->mData.mId);
    RPSysMessage* pMsg = *(RPSysMessage**)((u8*)pThis->mpSub38 + 0x20);

    pThis->mpText24->setMessage(pMsg, pThis->mData.mIdx + 0x7469, 0, 0);
    pThis->mpText20->setMessage(pMsg, pThis->mData.mIdx + 0x7469, 0, 0);

    if (pThis->mData.mIdx == 0) {
        f32 vec[3] = {0.0f, 50.0f + *(f32*)((u8*)pThis->mpUnk08 + 0xA0), 0.0f};
        pVt->v0C();
        pVt->v7C();
        pVt->v88();
    } else {
        pVt->v18();
    }

    RPSysLytAnmObj* pAnm = pThis->mpAnm;
    RPSysLayout::unbindAnmObjToPane(pAnm, pThis->mpPaneC, true);

    if (pThis->mData.mIdx == 0) {
        RPSysLayout::bindAnmObjToPane(pAnm, pThis->mpPaneC, true);
        u8* pBytes = (u8*)pAnm;
        *(f32*)(pBytes + 0x14) = (f32)*(s16*)(pBytes + 0x8);
        pBytes[0x5] = 0;
        *(s16*)(pBytes + 0x6) = 1;
    }

    s32 remaining = fn_801F84C0(pOwner);
    s32 extra = fn_801F8534(pOwner);
    pThis->mpText28->setMessage(pMsg, 0x746D, 0, 2, extra, remaining);

    pThis->mpWindow1C->applyPlayerColor(pThis->mData.mId, true);
    pThis->mpPicture14->applyPlayerColor(pThis->mData.mId);

    u32 msgId = 0x7472;
    s32 r4 = 0;
    s32 r5 = 0;
    s32 mode = lbl_804BF730->field54;
    s32 state = lbl_804BF730->field48;

    switch (mode) {
    case 0:
        if (state == 0) {
            msgId = 0x747C;
            r4 = 1;
        } else if (state == 1) {
            msgId = 0x747D;
        } else if (state == 2) {
            msgId = 0x747E;
        }
        break;
    case 1:
        if (state == 0) {
            msgId = 0x7472;
        } else if (state == 1) {
            msgId = 0x7473;
        } else if (state == 2) {
            msgId = 0x7474;
        }
        break;
    case 2:
        if (state == 0) {
            msgId = 0x7486;
        } else if (state == 1) {
            msgId = 0x7487;
            r5 = 1;
        } else if (state == 2) {
            msgId = 0x7488;
        }
        break;
    case 3:
        if (state == 0) {
            msgId = 0x7492;
        } else if (state == 1) {
            msgId = 0x7491;
        } else if (state == 2) {
            msgId = 0x7490;
        }
        break;
    case 4:
        if (state == 0) {
            msgId = 0x749A;
        } else if (state == 1) {
            msgId = 0x749C;
        } else if (state == 2) {
            msgId = 0x749B;
        }
        break;
    }

    if (r4 == 0) {
        s32 flag = (r5 != 0);
        s32 found = fn_802068A4(&pThis->mBlob40, 0, &pThis->mBlob64, 0x80, flag);
        s32 same = (found == 0);
        pThis->mpText2C->setMessage(pMsg, msgId, same, 1);
        ((u8*)pThis->mpText2C)[0xB7] = (u8)((((u8*)pThis->mpText2C)[0xB7] & 0xFE) | 1);
        ((u8*)pThis->mpText30)[0xB7] = (u8)(((u8*)pThis->mpText30)[0xB7] & 0xFE);
    } else {
        s32 flag = (r5 != 0);
        s32 found = fn_802068A4(&pThis->mBlob40, 0, &pThis->mBlob64, 0x80, flag);
        s32 same = (found == 0);
        s32 found2 = fn_802068A4(&pThis->mBlob40, 1, &pThis->mBlob164, 0x80, flag);
        pThis->mpText30->setMessage(pMsg, msgId, same, 2, found2 == 0);
        ((u8*)pThis->mpText2C)[0xB7] = (u8)(((u8*)pThis->mpText2C)[0xB7] & 0xFE);
        ((u8*)pThis->mpText30)[0xB7] = (u8)((((u8*)pThis->mpText30)[0xB7] & 0xFE) | 1);
    }
}
extern "C" u32 lbl_803C34D8[];

/**
 * @brief Rebuilds the four game icons from the player records
 *
 * @param pThis Training menu object
 */
extern "C" void fn_80200418(Unk801FE230* pThis) {
    Unk801FE230IconParams entries[4];
    fn_80206AE8(&entries[0]);
    fn_80206AE8(&entries[1]);
    fn_80206AE8(&entries[2]);
    fn_80206AE8(&entries[3]);

    s32 i = pThis->mUnk80 - 1;
    Unk801FE230IconParams* pEntry = &entries[i];
    do {
        Unk801FE230IconParams tmp;
        fn_801F90E0(&tmp, lbl_804BF740, i);
        pEntry->mData = tmp.mData;
        fn_80206A30(&tmp, -1);
        pEntry->mData.mId = i;
        pEntry = (Unk801FE230IconParams*)((u8*)pEntry - 0x24);
    } while (--i >= 0);

    fn_80206370(&entries[0], &entries[0], pThis->mUnk80);

    i = pThis->mUnk80 - 1;
    do {
        Unk801FE230Icon* pIcon = pThis->mpIcons[i];
        Unk801FE230IconParams block;
        block.mpVtbl = lbl_803C34D8;
        block.mData = entries[i].mData;
        fn_802005BC(pIcon, &block);
        fn_80206A30(&block, -1);
        fn_801FFFBC(pIcon);
    } while (--i >= 0);

    fn_80206A30(&entries[3], -1);
    fn_80206A30(&entries[2], -1);
    fn_80206A30(&entries[1], -1);
    fn_80206A30(&entries[0], -1);
}

// Extern Functions
extern "C" void* fn_801F9390(void* pLayout, s32 index);
extern "C" RPSysKokeshiIcon* fn_801F84B8(void* pObj);
extern "C" void fn_801AF40C();
extern "C" void fn_801F18E8(void* pObj);

// Extern Data
extern "C" u8 lbl_804C218C;
extern "C" u8 lbl_804C218D;
extern "C" u8 lbl_804C218E;

/**
 * @brief Object drawn by fn_801FFEE0, as seen by this unit
 *
 * TODO(fork): placeholder name; the fields are the ones the function reads.
 */
struct Unk801FFEE0 {
    char unk00[0x24];            // at 0x0
    RPSysLayout* mpLayout;       // at 0x24
    char unk28[0x3C - 0x28];      // at 0x28
    u8* mpMgr;                   // at 0x3C
    char unk40[0x6C - 0x40];      // at 0x40
    u32 mFlags;                  // at 0x6C
    Unk801FE230Icon* mpIcons[4]; // at 0x70
    s32 mCount;                  // at 0x80
};

// TODO(fork): 98.42% registers: every instruction is retail's but the
// callee-saved map is permuted (index r28 vs r27, walk r30 vs r28, icon r27 vs
// r30, manager byte r29 vs r31, screen r31 vs r29) and the by-value GXColor
// local and its argument copy swap stack slots (retail's local at 8, copy at
// 12). Loop forms (for/while/pointer walk/inline indexing) and declaration
// orders all compile to the same coloring.

/**
 * @brief Draws the training menu's game icons
 *
 * @param pObj Training menu object
 */
extern "C" void fn_801FFEE0(Unk801FFEE0* pObj) {
    s32 skip = 0;
    u32 flags = pObj->mFlags;
    if (!(flags & 2)) {
        if (flags & 4) {
            skip = 1;
        }
    }
    if (skip) {
        return;
    }

    pObj->mpLayout->draw();

    u8 mgrByte = pObj->mpMgr[0xB5];
    s32 i = pObj->mCount - 1;
    do {
        Unk801FE230Icon* pIcon = pObj->mpIcons[i];
        pIcon->mpLayout->draw();
        void* pData = fn_801F9390(lbl_804BF740, pIcon->mData.mId);
        GXColor color = {lbl_804C218C, lbl_804C218D, lbl_804C218E, mgrByte};
        RPSysLayout::drawKokeshiIcon(
            RPGrpRenderer::GetCurrentScreen(), pIcon->mpPane,
            fn_801F84B8(pData), color);
    } while (--i >= 0);

    fn_801AF40C();
    fn_801F18E8(pObj);
}

// TODO(fork): 99.19% registers: the audio block's two inlined calls are one
// register permutation off (manager/id/name roles); everything else matches.
/**
 * @brief Handles the demo skip button
 *
 * @param pObj Object
 */
extern "C" void fn_801FFA20(u8* pObj) {
    if (*(s32*)(pObj + 0x8) == 1) {
        if (fn_801CFCD4(*(UnkButtonA**)(pObj + 0x4)) != 0) {
            *(s32*)(pObj + 0x8) = 2;
        }
    }

    if (*(s32*)(pObj + 0x8) == 2) {
        s32 connected = 0;
        u32 remoteMask = 0;

        for (s32 i = 0; i < 4; i++) {
            if (*(u8*)(pObj + 0xC + i) == 0) {
                continue;
            }

            s32 nth = fn_801F93C4(lbl_804BF740, i);
            u32 masks[4] = {1, 2, 4, 8};

            if (*(s32*)pObj == 1) {
                remoteMask |= masks[nth];

                EGG::CoreController* pController =
                    EGG::CoreControllerMgr::instance()->getNthController(nth);

                if (pController->downTrigger(EGG::cCORE_BUTTON_A)) {
                    connected = 1;
                }
            } else {
                EGG::CoreController* pController =
                    EGG::CoreControllerMgr::instance()->getNthController(nth);

                if (pController->downTrigger(EGG::cCORE_BUTTON_A)) {
                    connected = 1;
                    remoteMask |= masks[nth];
                }
            }
        }

        if (connected) {
            const char* pName = lbl_803895C0;
            RPSndAudioMgr::instance()->startSystemSeWithRemote(pName,
                                                              remoteMask);
            pName = lbl_803895C0 + 0x23;
            RPSndAudioMgr::instance()->startSystemSeWithRemote(pName,
                                                              remoteMask);
            fn_801CFCE8(*(UnkButtonA**)(pObj + 0x4));
            *(s32*)(pObj + 0x8) = 3;
        }
    }

    if (*(s32*)(pObj + 0x8) == 3) {
        if (fn_801CFCC4(*(UnkButtonA**)(pObj + 0x4)) != 0) {
            *(s32*)(pObj + 0x8) = 0;
        }
    }

    fn_801CFEA8(*(UnkButtonA**)(pObj + 0x4));
}



extern "C" void fn_801CB504(Unk801CBB00* pObj, s32 index);
extern "C" s32 fn_801CB52C(Unk801CBB00* pObj);
extern "C" void fn_801D636C(RPSysLytMenuFrame* pObj);
extern "C" void fn_801D6358(RPSysLytMenuFrame* pObj);

// TODO(fork): 99.24% registers: the body matches except the discarded
// isAsyncFinish call in case 3's save-data guard, the repeated -1 test in
// case 5, the r29/r31 swap in the cursor-sound blocks and the stack slots of
// the temporary vectors.
/**
 * @brief Per-frame state machine of the training menu (state 2 is the run)
 *
 * @param pThis Training menu object
 */
extern "C" void fn_801FE454(Unk801FE230* pThis) {
    if (pThis->mUnk04 != 2) {
        return;
    }

    pThis->mUnk98 = (u8)fn_801FF2A8(pThis);
    if (pThis->mUnk20 == 6) {
        if (pThis->mUnk84 < 0) {
            pThis->mUnk04 = 3;
            const char* pName = (const char*)(lbl_80389028 + 0x409);
            RPSndAudioMgr* pMgr = RP_GET_INSTANCE(RPSndAudioMgr);
            pMgr->startSystemSe(pName);
            fn_801CE228(pThis->mpUnk24, pThis->mpLayout);
            fn_801CE228(pThis->mpUnk64, pThis->mpLayout);
            fn_801C9778(&pThis->mCursor, 0);
        } else {
            pThis->mUnk84 -= 1;
        }
    } else if (pThis->mUnk20 == 2) {
        if (fn_801D71E0((RPSysLytMenuFrame*)pThis->mpUnkC0)) {
            pThis->mUnk04 = 1;
        }
    } else if (pThis->mUnk20 == 3) {
        if (pThis->mUnk84 < 0) {
            if (pThis->mpSaveDataMgr == NULL ||
                pThis->mpSaveDataMgr->isAsyncFinish()) {
        fn_801CE31C(pThis->mTable.mpTable, 0, 1, pThis->mpLayout);
        pThis->mUnk84 = fn_801CB52C(pThis->mpObj80);
        pThis->mUnk20 = 4;
        pThis->mpEffect->create();
        pThis->mpEffect->setDisableCalcDraw(false);
        {
            nw4r::math::VEC2 pos =
                fn_801D01F0(fn_801CB564(pThis->mpObj80));
            pThis->mpEffect->setPos(
                nw4r::math::VEC3(pos.x, pos.y, -120.0f));
        }
        const char* pName = (const char*)(lbl_80389028 + 0x422);
        RPSndAudioMgr* pMgr = RP_GET_INSTANCE(RPSndAudioMgr);
        pMgr->startSystemSe(pName);
            }
        } else {
            pThis->mUnk84 -= 1;
        }
    } else if (pThis->mUnk20 == 4) {
        if (pThis->mUnk84 < 0) {
            if (pThis->mUnk33C != -1) {
            fn_801CB504(pThis->mpObj80, 0);
            pThis->mUnk33C = -1;
            pThis->mUnk20 = 5;
            pThis->mUnk84 = 60;
            }
        } else {
            pThis->mUnk84 -= 1;
        }
    } else if (pThis->mUnk20 == 5) {
        if (pThis->mUnk84 < 0) {
            if (pThis->mpSaveDataMgr == NULL ||
                pThis->mpSaveDataMgr->isAsyncFinish()) {
        pThis->mUnk20 = 1;
        pThis->mUnk98 = 0;
        pThis->mUnk99 = 1;
        pThis->mUnk94 = -1;
        pThis->mUnk90 = pThis->mUnk88;
        pThis->mUnk08 = 2;
        pThis->mUnk9A = 0;
        fn_801D636C((RPSysLytMenuFrame*)pThis->mpUnkC0);
        fn_801FF2A8(pThis);
        {
            Vec2 pos = *(Vec2*)&pThis->mCursorPos;
            s32 index = fn_801FF1F4(pThis, &pos);
            if (index == -1) {
                if (fn_801D72EC((RPSysLytMenuFrame*)pThis->mpUnkC0,
                                (const EGG::Vector2f*)&pThis->mCursorPos) ==
                    0) {
                    fn_801FE230(pThis, pThis->mUnk90);
                    index = pThis->mUnk90;
                    if (pThis->mGameOpen[index] == 1) {
                        fn_801D6160((RPSysLytMenuFrame*)pThis->mpUnkC0, 1,
                                    pThis->mpTitleMsg,
                                    lbl_80388FA8[index * 2],
                                    lbl_80388FA8[index * 2 + 1], 0);
                    } else {
                        fn_801D6160((RPSysLytMenuFrame*)pThis->mpUnkC0, 1,
                                    pThis->mpTitleMsg, lbl_80388FA8[30],
                                    lbl_80388FA8[31], 0);
                    }
                } else {
                    fn_801D6160((RPSysLytMenuFrame*)pThis->mpUnkC0, 0,
                                pThis->mpTitleMsg, 1, 0, 0);
                }
            } else if (index != -1) {
                fn_801FE230(pThis, index);
                if (pThis->mGameOpen[index] == 1) {
                    fn_801D6160((RPSysLytMenuFrame*)pThis->mpUnkC0, 1,
                                pThis->mpTitleMsg, lbl_80388FA8[index * 2],
                                lbl_80388FA8[index * 2 + 1], 0);
                } else {
                    fn_801D6160((RPSysLytMenuFrame*)pThis->mpUnkC0, 1,
                                pThis->mpTitleMsg, lbl_80388FA8[30],
                                lbl_80388FA8[31], 0);
                }
                fn_801C9778(&pThis->mCursor, 0);
            }
            pThis->mUnk94 = index;
            if (index != -1) {
                pThis->mUnk88 = index;
            }
        }
            }
        } else {
            pThis->mUnk84 -= 1;
        }
    } else {
        fn_801C9778(&pThis->mCursor, 0);

        if (RPSysCoreController::getActiveController()->downTrigger(
                EGG::cCORE_BUTTON_B | EGG::cCORE_BUTTON_MINUS) &&
            fn_801D7374((RPSysLytMenuFrame*)pThis->mpUnkC0)) {
            fn_801CE228(pThis->mpUnk24, pThis->mpLayout);
            fn_801CE228(pThis->mpUnk64, pThis->mpLayout);
            fn_801C9778(&pThis->mCursor, 0);
            pThis->mUnk20 = 2;
            if (RPSndAudioMgr::instance()
                    ->getStreamHandle()
                    ->IsAttachedSound()) {
                RPSndAudioMgr::instance()->getStreamHandle()->Stop(30);
            }
            fn_801D7210(
                (RPSysLytMenuFrame*)pThis->mpUnkC0,
                fn_801D0120(RPSysCoreController::getActiveController()
                                ->getPlayerNo()));
            fn_801D6358((RPSysLytMenuFrame*)pThis->mpUnkC0);
            return;
        }

        if (RPSysCoreController::getActiveController()->downTrigger(
                EGG::cCORE_BUTTON_A) &&
            pThis->mUnk94 != -1) {
            if (pThis->mGameOpen[pThis->mUnk94] == 1) {
                const char* pName = (const char*)(lbl_80389028 + 0x444);
                if (pThis->mUnk99 == 1) {
                    nw4r::math::VEC2 pos;
                    fn_801C8330(&pos, &pThis->mCursor);
                    RPSndAudioMgr::instance()->startPointCursorSe(
                        pName, pos, 0.5f,
                        fn_801D0120(
                            RPSysCoreController::getActiveController()
                                ->getPlayerNo()));
                } else {
                    RPSndAudioMgr::instance()->startPointCursorSe(
                        pName, pThis->mCursorNorm, 0.5f,
                        fn_801D0120(
                            RPSysCoreController::getActiveController()
                                ->getPlayerNo()));
                }
                pName = (const char*)(lbl_80389028 + 0x45f);
                if (pThis->mUnk99 == 1) {
                    nw4r::math::VEC2 pos;
                    fn_801C8330(&pos, &pThis->mCursor);
                    RPSndAudioMgr::instance()->startPointCursorSe(
                        pName, pos, 0.5f,
                        fn_801D0120(
                            RPSysCoreController::getActiveController()
                                ->getPlayerNo()));
                } else {
                    RPSndAudioMgr::instance()->startPointCursorSe(
                        pName, pThis->mCursorNorm, 0.5f,
                        fn_801D0120(
                            RPSysCoreController::getActiveController()
                                ->getPlayerNo()));
                }
                pThis->mUnk20 = 6;
                s32 index = pThis->mUnk94;
                if (pThis->mGameOpen[index] == 1) {
                    fn_801CE31C(pThis->mpUnk24, index, 3,
                                pThis->mpLayout);
                } else {
                    fn_801CE31C(pThis->mpUnk24, index, 7,
                                pThis->mpLayout);
                }
                pThis->mUnk84 = fn_801CE040(pThis->mpUnk24, index);
                fn_801D6358((RPSysLytMenuFrame*)pThis->mpUnkC0);
            } else {
                const char* pName = (const char*)(lbl_80389028 + 0x47a);
                if (pThis->mUnk99 == 1) {
                    nw4r::math::VEC2 pos;
                    fn_801C8330(&pos, &pThis->mCursor);
                    RPSndAudioMgr::instance()->startPointCursorSe(
                        pName, pos, 0.5f,
                        fn_801D0120(
                            RPSysCoreController::getActiveController()
                                ->getPlayerNo()));
                } else {
                    RPSndAudioMgr::instance()->startPointCursorSe(
                        pName, pThis->mCursorNorm, 0.5f,
                        fn_801D0120(
                            RPSysCoreController::getActiveController()
                                ->getPlayerNo()));
                }
                pName = (const char*)(lbl_80389028 + 0x49a);
                if (pThis->mUnk99 == 1) {
                    nw4r::math::VEC2 pos;
                    fn_801C8330(&pos, &pThis->mCursor);
                    RPSndAudioMgr::instance()->startPointCursorSe(
                        pName, pos, 0.5f,
                        fn_801D0120(
                            RPSysCoreController::getActiveController()
                                ->getPlayerNo()));
                } else {
                    RPSndAudioMgr::instance()->startPointCursorSe(
                        pName, pThis->mCursorNorm, 0.5f,
                        fn_801D0120(
                            RPSysCoreController::getActiveController()
                                ->getPlayerNo()));
                }
            }
            return;
        }

        {
            Vec2 pos = *(Vec2*)&pThis->mCursorPos;
            s32 index = fn_801FF1F4(pThis, &pos);
            if (index != -1) {
                fn_801D7220((RPSysLytMenuFrame*)pThis->mpUnkC0, 0, -1);
                if (index != pThis->mUnk94 || pThis->mUnk99 == 1) {
                    RPSysCoreController::getActiveController()->rumble(
                        RPSysCoreController::ERumblePattern_Cursor);
                    fn_801FDBC0((Unk801FD328*)pThis, index,
                                pThis->mCursorNorm);
                }
                pThis->mUnk99 = 0;
                pThis->mUnk08 = 2;
                fn_801FE230(pThis, index);
            } else if (fn_801D72EC((RPSysLytMenuFrame*)pThis->mpUnkC0,
                                   (const EGG::Vector2f*)&pThis->mCursorPos) !=
                       0) {
                pThis->mUnk99 = 0;
                fn_801FE230(pThis, index);
                if (RPSysCoreController::getActiveController()->downTrigger(
                        EGG::cCORE_BUTTON_A) &&
                    fn_801D7374((RPSysLytMenuFrame*)pThis->mpUnkC0)) {
                    pThis->mUnk20 = 2;
                    fn_801D7210(
                        (RPSysLytMenuFrame*)pThis->mpUnkC0,
                        fn_801D0120(
                            RPSysCoreController::getActiveController()
                                ->getPlayerNo()));
                    if (RPSndAudioMgr::instance()
                            ->getStreamHandle()
                            ->IsAttachedSound()) {
                        RPSndAudioMgr::instance()->getStreamHandle()->Stop(30);
                    }
                } else if (pThis->mUnk08 == 2) {
                    pThis->mUnk08 = 0;
                    RPSysCoreController::getActiveController()->rumble(
                        RPSysCoreController::ERumblePattern_Cursor);
                    fn_801D7220((RPSysLytMenuFrame*)pThis->mpUnkC0, 1, -1);
                    fn_801FDBC0((Unk801FD328*)pThis, 0, pThis->mCursorNorm);
                }
                fn_801D6160((RPSysLytMenuFrame*)pThis->mpUnkC0, 0,
                            pThis->mpTitleMsg, 1, 0, 0);
            } else {
                pThis->mUnk08 = 2;
                fn_801D7220((RPSysLytMenuFrame*)pThis->mpUnkC0, 0, -1);
                index = fn_801FF0CC(pThis, index);
                if (pThis->mUnk99 == 1) {
                    fn_801C9778(&pThis->mCursor, 1);
                }
                fn_801FE230(pThis, index);
                if (index != pThis->mUnk94 && index != -1) {
                    nw4r::math::VEC2 pos;
                    fn_801C8330(&pos, &pThis->mCursor);
                    fn_801FDBC0((Unk801FD328*)pThis, index, pos);
                } else if (index == -1) {
                    fn_801D6160((RPSysLytMenuFrame*)pThis->mpUnkC0, 0,
                                pThis->mpTitleMsg, 1, 0, 0);
                }
            }
            pThis->mUnk94 = index;
            if (index != -1) {
                pThis->mUnk88 = index;
            }
        }
    }
}
