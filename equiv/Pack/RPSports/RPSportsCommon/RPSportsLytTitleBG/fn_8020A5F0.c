// Behaviour-equivalent tier: the title background's animation state machine, as the
// unit's own C writes it.
#include <types.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>

// Declarations of data defined in this unit
extern "C" char lbl_8038A624[];

// Declarations of data defined in other units
extern "C" const f32 lbl_804C2298;
extern "C" const f32 lbl_804C22A8;

/**
 * @brief Title background animation state (fabricated name)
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

/**
 * @brief Updates the title background's animation state
 *
 * @param pObj Title background animation state
 */
extern "C" void fn_8020A5F0(Unk8020A5F0* pObj) {
    switch (pObj->mState) {
    case 0: {
        pObj->mpLayout->unbindAllAnmObj();
        RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj04, pObj->mpPane20, true);
        pObj->mpAnmObj04->setFrame(lbl_804C22A8);
        pObj->mpAnmObj04->setRate(lbl_804C22A8);
        break;
    }
    case 1: {
        if (pObj->mpAnmObj04->isFinished()) {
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
            pObj->mpAnmObj08->restart();
            pObj->mpAnmObj0C->restart();
            pObj->mpAnmObj10->restart();
            pObj->field_0x40 = pObj->field_0x48;
            pObj->field_0x44 = pObj->field_0x4C;
        }
        break;
    }
    case 2: {
        bool flagA =
            pObj->field_0x48 != NULL && pObj->field_0x40 == NULL;
        bool flagB =
            pObj->field_0x48 == NULL && pObj->field_0x40 != NULL;
        bool flagC =
            pObj->field_0x4C != NULL && pObj->field_0x44 == NULL;
        bool flagD =
            pObj->field_0x4C == NULL && pObj->field_0x44 != NULL;

        if (flagA) {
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
            pObj->mpAnmObj18->restart();
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj14, pObj->mpPane24,
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj08, pObj->mpPane24,
                                            true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj14, pObj->mpPane24,
                                          true);
            pObj->mpAnmObj14->restart();
            pObj->mpAnmObj14->setRate(lbl_804C2298);
        } else if (flagB) {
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
            pObj->mpAnmObj0C->restart();
        }

        if (flagC) {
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
            pObj->mpAnmObj1C->restart();
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj14, pObj->mpPane24,
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj08, pObj->mpPane24,
                                            true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj14, pObj->mpPane24,
                                          true);
            pObj->mpAnmObj14->restart();
            pObj->mpAnmObj14->setRate(lbl_804C2298);
        } else if (flagD) {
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
            pObj->mpAnmObj10->restart();
        }

        if (pObj->mpAnmObj14->isFinished()) {
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj14, pObj->mpPane24,
                                            true);
            RPSysLayout::unbindAnmObjToPane(pObj->mpAnmObj08, pObj->mpPane24,
                                            true);
            RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj08, pObj->mpPane24,
                                          true);
            pObj->mpAnmObj08->restart();
            pObj->mpAnmObj14->setFrame(lbl_804C22A8);
            pObj->mpAnmObj14->setRate(lbl_804C22A8);
        }

        if ((pObj->field_0x48 != NULL && flagC) ||
            (flagA && pObj->field_0x4C != NULL)) {
            pObj->mState = 3;
            RPSndAudioMgr* pSnd = RPSndAudioMgr::instance();
            pSnd->startSystemSeWithRemote(&lbl_8038A624[0xE4], 0xF);
            pSnd->startSystemSeWithRemote(&lbl_8038A624[0x100], 1);
        } else if (flagA && pObj->field_0x4C == NULL) {
            RPSndAudioMgr::instance()->startSystemSe(&lbl_8038A624[0x11C]);
        } else if (flagC && pObj->field_0x48 == NULL) {
            RPSndAudioMgr::instance()->startSystemSe(&lbl_8038A624[0x139]);
        }

        pObj->field_0x40 = pObj->field_0x48;
        pObj->field_0x44 = pObj->field_0x4C;
        break;
    }
    default:
        break;
    }

    pObj->mpLayout->calc();
}
