#include <Pack/types_pack.h>

#include <math.h>

#include <Pack/RPSports/RPBoxScene/RPBoxScene.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysStringUtility.h>

#include <nw4r/lyt/lyt_pane.h>

// Extern Functions
// TODO(fork): R13 kept for fn_80308590. It has the shape of a generated deleting destructor (it
// returns `this`, calls its base destructor with freeFlag 0 and frees when the flag is positive),
// but MWCC's generated one lacks retail's second null check (88 vs 92 bytes), and the retail
// symbol has no class name to write the destructor under. `p->~T()` passes -1 (100% -> 84.30%),
// `delete` passes 1.
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int free);
extern "C" RPGrpScreen* fn_801CEFC4();
extern "C" void fn_802ED628(void* p, s32 arg);
extern RPBoxScene* lbl_804BF958;

// Extern Data
extern GXColor lbl_804C5878;

/**
 * @brief Global object holding the layout resource accessor of this scene
 */
struct Unk804BF990 {
    char unk00[0x8];            // at 0x00
    RPSysLytResAccessor* unk08; // at 0x08
    u32 unk0C;                  // at 0x0C
    char unk10[0x40 - 0x10];    // at 0x10
    u32 unk40;                  // at 0x40
};

extern Unk804BF990* lbl_804BF990;

//! Number of animation objects created by fn_80308454
static const int ANM_OBJ_COUNT = 7;
//! Number of panes found by fn_80308454
static const int PANE_COUNT = 16;
//! Number of textboxes found by fn_80308454
static const int TEXT_BOX_COUNT = 10;

/**
 * @brief Object of the functions of this unit
 */
struct Unk803082DC {
    char unk00[0x4];            // at 0x00
    RPSysLayout* unk04;         // at 0x04
    RPSysLytAnmObj** unk08;     // at 0x08
    nw4r::lyt::Pane** unk0C;    // at 0x0C
    RPSysLytTextBox** unk10;    // at 0x10
    u8 unk14;                   // at 0x14
    char unk15[0x18 - 0x15];    // at 0x15
    s32 unk18;                  // at 0x18
    f32 unk1C;                  // at 0x1C
    u8 unk20;                   // at 0x20
    char unk21[0x24 - 0x21];    // at 0x21
    RPSysKokeshiIcon* unk24;    // at 0x24
    s32 unk28;                  // at 0x28
    wchar_t unk2C[0x40];        // at 0x2C
    s32 unkAC;                  // at 0xAC
    s32 unkB0;                  // at 0xB0
    s32 unkB4;                  // at 0xB4
};

extern const f32 lbl_804C58D0;

extern const f32 lbl_804C5888;

//! Message table entry used by fn_80307C6C
struct MsgEntry {
    u32 group; // at 0x0
    u32 idx;   // at 0x4
};

extern MsgEntry lbl_80391988[];

const char* lbl_803C9E40[34] = {
    "boxFTest_00_in_00.brlan",
    "boxFTest_00_in_00.brlan",
    "boxFTest_00_count_00.brlan",
    "boxFTest_00_count_00.brlan",
    "boxFTest_00_point_00.brlan",
    "boxFTest_00_point_01.brlan",
    "boxFTest_00_out_00.brlan",
    NULL,
    "N_box_00",
    "N_FTest_00",
    "N_score_00",
    "N_tScore_00",
    "N_score_01",
    "N_tScore_01",
    "N_trainer_00",
    "N_trainer_01",
    "N_FTest_01",
    "N_tScore_02",
    "N_tScore_04",
    "N_FTest_02",
    "N_tScore_03",
    "N_timeWBase_00",
    "N_timeBase_00",
    "N_hand_00",
    "T_point_00",
    "T_point_02",
    "T_pt_00",
    "T_pt_02",
    "T_point_04",
    "T_point_08",
    "T_pt_04",
    "T_pt_08",
    "T_point_06",
    "T_pt_06",
};
extern "C" const wchar_t lbl_804BE938[];

/**
 * @brief Destroys the object and frees it when requested
 *
 * @param pObj Object to destroy
 * @param size Size passed to the deleting destructor
 */
extern "C" void* fn_80308590(RP_DEBUG_STUB_1* pObj, int size) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }
        if (size > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Allocates the buffers of the object
 *
 * @param pObj Object to set up
 */
extern "C" void fn_80308544(Unk803082DC* pObj) {
    pObj->unk08 = new RPSysLytAnmObj*[ANM_OBJ_COUNT];
    pObj->unk0C = new nw4r::lyt::Pane*[PANE_COUNT];
    pObj->unk10 = new RPSysLytTextBox*[TEXT_BOX_COUNT];
}

/**
 * @brief Creates the layout, its animations, its panes and its textboxes
 *
 * @param pObj Object to set up
 * @param pName Name of the layout resource
 */
extern "C" void fn_80308454(Unk803082DC* pObj, const char* pName) {
    const char** pNames = lbl_803C9E40;

    pObj->unk04 = RPSysLayout::create(NULL, lbl_804BF990->unk08, pName);

    for (u16 i = 0; i < ANM_OBJ_COUNT; i++) {
        pObj->unk08[i] =
            pObj->unk04->createAnmObj(NULL, lbl_804BF990->unk08, pNames[i]);
    }

    pNames += ANM_OBJ_COUNT + 1;

    for (u16 i = 0; i < PANE_COUNT; i++) {
        pObj->unk0C[i] = pObj->unk04->findPane(pNames[i]);
    }

    pNames += PANE_COUNT;

    for (u16 i = 0; i < TEXT_BOX_COUNT; i++) {
        pObj->unk10[i] = pObj->unk04->findTextBox(pNames[i]);
        pObj->unk10[i]->setText(lbl_804BE938, 0);
    }
}

/**
 * @brief Shows the first pane and hides the others
 *
 * @param pObj Object to update
 */
extern "C" void fn_803083B8(Unk803082DC* pObj) {
    pObj->unk0C[0]->SetAlpha(0xFF);
    pObj->unk0C[1]->SetVisible(false);
    pObj->unk0C[8]->SetVisible(false);
    pObj->unk0C[11]->SetVisible(false);
    pObj->unk0C[13]->SetVisible(false);
    pObj->unk0C[14]->SetVisible(false);

    pObj->unk24 = NULL;
    pObj->unkAC = -1;
    pObj->unk20 = 1;
    pObj->unk1C = lbl_804C58D0;
    pObj->unk14 = 0;
}

/**
 * @brief Draws the layout and the Kokeshi icons of the object
 *
 * @param pObj Object to draw
 */
extern "C" void fn_80308324(Unk803082DC* pObj) {
    if (!pObj->unk14) {
        return;
    }

    pObj->unk04->draw();

    if (pObj->unk24 == NULL) {
        return;
    }

    RPSysLayout::drawKokeshiIcon(fn_801CEFC4(), pObj->unk0C[7], pObj->unk24,
                                 lbl_804C5878);
    RPSysLayout::drawKokeshiIcon(fn_801CEFC4(), pObj->unk0C[6], pObj->unk24);
}

/**
 * @brief Updates the layout of the object
 *
 * @param pObj Object to update
 */
extern "C" void fn_803082DC(Unk803082DC* pObj) {
    if (!pObj->unk14) {
        return;
    }

    if (pObj->unkAC > 0) {
        pObj->unkAC--;
    }

    if (pObj->unkAC == 0) {
        pObj->unk14 = 0;
        pObj->unkAC = -1;
    }

    pObj->unk04->calc();
}

/**
 * @brief Allocates the buffers of the object
 */
extern "C" void fn_803082D8() {}

/**
 * @brief Updates the number text and animation of the object
 *
 * @param pObj Object to update
 * @param index Number to display
 * @param flag Whether the layout is displayed
 */
extern "C" void fn_80307C6C(Unk803082DC* pObj, s32 index, bool flag) {
    bool singular = RPSysStringUtility::IsSingular(index);
    bool plusSign = index != 0 && (pObj->unk28 == 1 || pObj->unk28 == 2);

    RPSysStringUtility::GetStringFullSizeNumber(index, pObj->unk2C, 0x40,
                                                plusSign);

    int textIdx;
    int msgIdx;
    u32 paneIdx;
    u32 anmIdx = 4;

    switch (pObj->unk28) {
    case 1:
        if (!flag) {
            textIdx = 0;
            msgIdx = 2;
            paneIdx = 3;
        } else {
            textIdx = 1;
            msgIdx = 3;
            paneIdx = 5;
            anmIdx = 5;
        }
        break;
    case 2:
        if (!flag) {
            textIdx = 4;
            msgIdx = 6;
            paneIdx = 9;
        } else {
            textIdx = 5;
            msgIdx = 7;
            anmIdx = 5;
            paneIdx = 10;
        }
        break;
    case 3:
        textIdx = 8;
        msgIdx = 9;
        paneIdx = 12;
        break;
    case 0:
        return;
    }

    pObj->unk10[textIdx]->setText(pObj->unk2C, 0);
    pObj->unk10[msgIdx]->setMessage((RPSysMessage*)lbl_804BF990->unk0C,
                                    lbl_80391988[singular].group,
                                    lbl_80391988[singular].idx, 0);

    if (pObj->unkB0 != index && !flag) {
        pObj->unk04->unbindAnmObj(pObj->unk08[(u16)anmIdx]);
        pObj->unk08[(u16)anmIdx]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
        pObj->unk08[(u16)anmIdx]->setRate(lbl_804C5888);
        pObj->unk08[(u16)anmIdx]->restart();
        RPSysLayout::bindAnmObjToPane(pObj->unk08[(u16)anmIdx],
                                      pObj->unk0C[(u16)paneIdx], true);
        pObj->unk18 = pObj->unk08[(u16)anmIdx]->getFrameCtrl().mEndFrame -
                      pObj->unk08[(u16)anmIdx]->getFrameCtrl().mStartFrame;
        pObj->unkB0 = index;
    }

    if (pObj->unkB4 != index && flag) {
        pObj->unk04->unbindAnmObj(pObj->unk08[(u16)anmIdx]);
        pObj->unk08[(u16)anmIdx]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
        pObj->unk08[(u16)anmIdx]->setRate(lbl_804C5888);
        pObj->unk08[(u16)anmIdx]->restart();
        RPSysLayout::bindAnmObjToPane(pObj->unk08[(u16)anmIdx],
                                      pObj->unk0C[(u16)paneIdx], true);
        pObj->unk18 = pObj->unk08[(u16)anmIdx]->getFrameCtrl().mEndFrame -
                      pObj->unk08[(u16)anmIdx]->getFrameCtrl().mStartFrame;
        pObj->unkB4 = index;
    }
}

// TODO(fork): 99.42% registers: the animation and array pointers get r5/r6
// swapped
/**
 * @brief Restarts the pane animation of the object
 *
 * @param pObj Object to update
 */
extern "C" void fn_80307F54(Unk803082DC* pObj) {
    pObj->unk28 = 0;
    pObj->unk18 = pObj->unk08[6]->getFrameCtrl().mEndFrame -
                  pObj->unk08[6]->getFrameCtrl().mStartFrame;

    pObj->unk04->unbindAnmObj(pObj->unk08[6]);

    pObj->unk08[6]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    pObj->unk08[6]->setRate(lbl_804C5888);
    pObj->unk08[6]->restart();

    RPSysLayout::forceBindAnmObjToPane(pObj->unk08[6], pObj->unk0C[0], true);

    pObj->unkAC = pObj->unk18;
}

/**
 * @brief Sets up the layout animation of the object for the specified mode
 *
 * @param pObj Object to set up
 * @param type Animation mode
 */
extern "C" void fn_80308024(Unk803082DC* pObj, int type) {
    pObj->unk14 = true;
    pObj->unk28 = type;
    pObj->unk18 = 0;

    pObj->unk04->unbindAnmObj(pObj->unk08[6]);
    pObj->unk08[6]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
    pObj->unk08[6]->stop();
    RPSysLayout::forceBindAnmObjToPane(pObj->unk08[6], pObj->unk0C[0], true);

    u32 paneIdx;
    switch (type) {
    case 1:
        pObj->unk24 = (RPSysKokeshiIcon*)lbl_804BF990->unk40;
        paneIdx = 1;
        break;
    case 2:
        paneIdx = 8;
        break;
    case 3:
        paneIdx = 11;
        break;
    }

    pObj->unk04->unbindAnmObj(pObj->unk08[1]);
    pObj->unk08[1]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    pObj->unk08[1]->setRate(lbl_804C5888);
    pObj->unk08[1]->restart();
    RPSysLayout::bindAnmObjToPane(pObj->unk08[1], pObj->unk0C[0], true);
    pObj->unk18 = pObj->unk08[1]->getFrameCtrl().mEndFrame -
                  pObj->unk08[1]->getFrameCtrl().mStartFrame;

    pObj->unk04->unbindAnmObj(pObj->unk08[0]);
    pObj->unk08[0]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    pObj->unk08[0]->setRate(lbl_804C5888);
    pObj->unk08[0]->restart();
    RPSysLayout::bindAnmObjToPane(pObj->unk08[0], pObj->unk0C[(u16)paneIdx],
                                  true);
    pObj->unk18 = pObj->unk08[0]->getFrameCtrl().mEndFrame -
                  pObj->unk08[0]->getFrameCtrl().mStartFrame;
    pObj->unk20 = 1;
    pObj->unk1C = lbl_804C58D0;

    pObj->unk0C[1]->SetVisible(false);
    pObj->unk0C[8]->SetVisible(false);
    pObj->unk0C[11]->SetVisible(false);
    pObj->unk0C[13]->SetVisible(false);
    pObj->unk0C[14]->SetVisible(false);
    pObj->unk0C[paneIdx]->SetVisible(true);
    pObj->unk0C[13]->SetVisible(true);
    pObj->unk0C[14]->SetVisible(true);

    pObj->unkB0 = 0;
    pObj->unkB4 = 0;
}

/**
 * @brief Updates the test animation rotation and state from the frame input
 *
 * @param pObj Object to update
 * @param frame Animation input
 */
extern "C" void fn_80307610(Unk803082DC* pObj, f32 frame) {
    f32 step;
    f32 value = 359.0f * frame;

    if (value <= 60.0f && value != 0.0f) {
        if (pObj->unk20) {
            pObj->unk20 = 0;
            switch (pObj->unk28) {
            case 1:
                pObj->unk04->unbindAnmObj(pObj->unk08[2]);
                pObj->unk08[2]->setRate(1.0f);
                pObj->unk08[2]->setPlayMode(RPSysFrameCtrl::EPlayMode_Loop);
                pObj->unk08[2]->restart();
                RPSysLayout::bindAnmObjToPane(pObj->unk08[2],
                                              pObj->unk0C[13], true);
                pObj->unk18 = pObj->unk08[2]->getFrameCtrl().mEndFrame -
                              pObj->unk08[2]->getFrameCtrl().mStartFrame;
                break;
            case 2:
                pObj->unk04->unbindAnmObj(pObj->unk08[2]);
                pObj->unk08[2]->setRate(0.85714287f);
                pObj->unk08[2]->setPlayMode(RPSysFrameCtrl::EPlayMode_Loop);
                pObj->unk08[2]->restart();
                RPSysLayout::bindAnmObjToPane(pObj->unk08[2],
                                              pObj->unk0C[13], true);
                pObj->unk18 = pObj->unk08[2]->getFrameCtrl().mEndFrame -
                              pObj->unk08[2]->getFrameCtrl().mStartFrame;
                break;
            case 3:
                pObj->unk04->unbindAnmObj(pObj->unk08[2]);
                pObj->unk08[2]->setRate(1.0f);
                pObj->unk08[2]->setPlayMode(RPSysFrameCtrl::EPlayMode_Loop);
                pObj->unk08[2]->restart();
                RPSysLayout::bindAnmObjToPane(pObj->unk08[2],
                                              pObj->unk0C[13], true);
                pObj->unk18 = pObj->unk08[2]->getFrameCtrl().mEndFrame -
                              pObj->unk08[2]->getFrameCtrl().mStartFrame;
                break;
            }
        }
    } else {
        if (!pObj->unk20) {
            pObj->unk18 = 0;
            pObj->unk04->unbindAnmObj(pObj->unk08[2]);
            pObj->unk08[2]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
            pObj->unk08[2]->setFrame(
                (f32)pObj->unk08[2]->getFrameCtrl().mEndFrame);
            pObj->unk08[2]->setRate(1.0f);
            pObj->unk08[2]->restart();
            RPSysLayout::bindAnmObjToPane(pObj->unk08[2],
                                          pObj->unk0C[13], true);
        }
        pObj->unk20 = 1;
    }

    step = (f32)floor(value / 6.0f);
    if (value != 0.0f) {
        step += 1.0f;
    }
    if (value != 0.0f) {
        value = 0.5f * (f32)floor(value / 3.0f) + 0.5f;
    }

    if (value == 30.0f || value == 20.0f || value == 15.0f ||
        value == 10.0f || value == 9.0f || value == 8.0f ||
        value == 7.0f || value == 6.0f || value == 5.0f ||
        value == 4.0f || value == 3.0f || value == 2.0f ||
        value == 1.0f) {
        if (pObj->unk1C > value) {
            pObj->unk1C = value;
            if (value == 5.0f && value != 0.0f) {
                switch (pObj->unk28) {
                case 1:
                    pObj->unk04->unbindAnmObj(pObj->unk08[2]);
                    pObj->unk08[2]->setRate(2.0f);
                    pObj->unk08[2]->setPlayMode(
                        RPSysFrameCtrl::EPlayMode_Loop);
                    pObj->unk08[2]->restart();
                    RPSysLayout::bindAnmObjToPane(pObj->unk08[2],
                                                  pObj->unk0C[13], true);
                    pObj->unk18 = pObj->unk08[2]->getFrameCtrl().mEndFrame -
                                  pObj->unk08[2]->getFrameCtrl().mStartFrame;
                    break;
                case 2:
                    pObj->unk04->unbindAnmObj(pObj->unk08[2]);
                    pObj->unk08[2]->setRate(1.7142857f);
                    pObj->unk08[2]->setPlayMode(
                        RPSysFrameCtrl::EPlayMode_Loop);
                    pObj->unk08[2]->restart();
                    RPSysLayout::bindAnmObjToPane(pObj->unk08[2],
                                                  pObj->unk0C[13], true);
                    pObj->unk18 = pObj->unk08[2]->getFrameCtrl().mEndFrame -
                                  pObj->unk08[2]->getFrameCtrl().mStartFrame;
                    break;
                case 3:
                    pObj->unk04->unbindAnmObj(pObj->unk08[2]);
                    pObj->unk08[2]->setRate(2.0f);
                    pObj->unk08[2]->setPlayMode(
                        RPSysFrameCtrl::EPlayMode_Loop);
                    pObj->unk08[2]->restart();
                    RPSysLayout::bindAnmObjToPane(pObj->unk08[2],
                                                  pObj->unk0C[13], true);
                    pObj->unk18 = pObj->unk08[2]->getFrameCtrl().mEndFrame -
                                  pObj->unk08[2]->getFrameCtrl().mStartFrame;
                    break;
                }
            }
            fn_802ED628(lbl_804BF958->mpA4, 3);
        }
    }

    pObj->unk0C[15]->SetRotate(nw4r::math::VEC3(0.0f, 0.0f, 6.0f * step));
}
