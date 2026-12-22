#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytPicture.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMessage.h>

#include <nw4r/lyt.h>

extern "C" int sprintf(char* pBuf, const char* pFormat, ...);

extern const f32 lbl_804C4AB0;

/**
 * @brief Animation objects of one scorecard entry
 */
struct UnkGolScoreEntryAnm {
    RPSysLytAnmObj* pAnm0;  // at 0x0
    RPSysLytAnmObj* pAnm1;  // at 0x4
    RPSysLytAnmObj* pAnm2;  // at 0x8
};

/**
 * @brief Animation objects of one scorecard row
 */
struct UnkGolScoreAnm {
    RPSysLytAnmObj* pAnm0;  // at 0x0
    RPSysLytAnmObj* pAnm1;  // at 0x4
    RPSysLytAnmObj* pAnm2;  // at 0x8
    RPSysLytAnmObj* pAnm3;  // at 0xC
};

/**
 * @brief One scorecard row
 */
struct UnkGolScoreEntry {
    RPSysLayout* pLayout;              // at 0x0
    u8 pad_04[8];                      // at 0x4
    nw4r::lyt::Pane* pPane;             // at 0xC
    RPSysLytTextBox* pBoxes[9];         // at 0x10
    UnkGolScoreEntryAnm anms[9];        // at 0x34
    u8 pad_A0[0x24];                   // at 0xA0
    RPSysLytTextBox* pBoxC4;            // at 0xC4
    RPSysLytPicture* pPicC8;            // at 0xC8
    RPSysLytPicture* pPicCC;            // at 0xCC
    RPSysLytTextBox* pBoxD0;            // at 0xD0
    RPSysLytTextBox* pBoxD4;            // at 0xD4
};

/**
 * @brief Object operated on by this unit
 */
struct Unk802C0C38 {
    // total size: 0x490
    u8 pad_00[0x4];               // at 0x0
    u8 field_0x4;                 // at 0x4
    u8 pad_05[0x7];               // at 0x5
    RPSysLayout* pLayout;         // at 0xC
    nw4r::lyt::Pane* pPane10;      // at 0x10
    nw4r::lyt::Pane* pPane14;      // at 0x14
    RPSysMessage* pMessage;       // at 0x18
    u32 field_0x1C;               // at 0x1C
    RPSysLytAnmObj* pAnm20;       // at 0x20
    RPSysLytAnmObj* pAnm24;       // at 0x24
    UnkGolScoreEntry entries[4];  // at 0x28
    f32 field_0x388;              // at 0x388
    f32 field_0x38C;              // at 0x38C
    RPSysLytTextBox* pBoxes390[9];  // at 0x390
    RPSysLytTextBox* pBoxes3B4[9];  // at 0x3B4
    UnkGolScoreAnm anms3D8[9];      // at 0x3D8
    u8 pad_468[0x24];              // at 0x468
    RPSysLytTextBox* pBox48C;      // at 0x48C
};

/**
 * @brief Creates the scorecard layout and finds all of its panes
 *
 * @param pObj Object
 * @param pAccessor Layout resource accessor
 * @param pMessage Message resource
 */
extern "C" void fn_802C137C(Unk802C0C38* pObj,
                            RPSysLytResAccessor* pAccessor,
                            RPSysMessage* pMessage) {
    char buf[0x40];

    pObj->pMessage = pMessage;

    pObj->pLayout = RPSysLayout::create(NULL, pAccessor, "glfScorecard_00.brlyt");
    pObj->pPane10 = pObj->pLayout->findPane("N_scorecard_00");
    pObj->pPane14 = pObj->pLayout->findPane("N_scoreBaseH_00");
    pObj->pAnm20 = pObj->pLayout->createAnmObj(
        NULL, pAccessor, "glfScorecard_00_in_00.brlan");
    pObj->pAnm24 = pObj->pLayout->createAnmObj(
        NULL, pAccessor, "glfScorecard_00_out_00.brlan");

    for (s32 i = 0; i < 4; i++) {
        UnkGolScoreEntry* pEntry = &pObj->entries[i];

        pEntry->pLayout =
            RPSysLayout::create(NULL, pAccessor, "glfScorecard_01.brlyt");
        pEntry->pPane = pEntry->pLayout->findPane("RootPane");

        for (s32 j = 0; j < 9; j++) {
            sprintf(buf, "T_nScore_%02d", j);
            pEntry->pBoxes[j] = pEntry->pLayout->findTextBox(buf);

            pEntry->anms[j].pAnm0 = pObj->pLayout->createAnmObj(
                NULL, pAccessor, "glfScorecard_01_scoreBogey_00.brlan");
            pEntry->anms[j].pAnm1 = pObj->pLayout->createAnmObj(
                NULL, pAccessor, "glfScorecard_01_scorePar_00.brlan");
            pEntry->anms[j].pAnm2 = pObj->pLayout->createAnmObj(
                NULL, pAccessor, "glfScorecard_01_scorebirdie_00.brlan");
        }

        pEntry->pBoxC4 = pEntry->pLayout->findTextBox("T_nTotalScore_00");
        pEntry->pPicC8 = pEntry->pLayout->findPicture("P_scoreBaseB_00");
        pEntry->pPicCC = pEntry->pLayout->findPicture("P_scoreBaseB_04");
        pEntry->pBoxD0 = pEntry->pLayout->findTextBox("T_pName_00");
        pEntry->pBoxD4 = pEntry->pLayout->findTextBox("T_pName_01");

        pObj->pPane10->AppendChild(pEntry->pPane);
    }

    for (s32 i = 0; i < 9; i++) {
        sprintf(buf, "T_nHole_%02d", i);
        pObj->pBoxes390[i] = pObj->pLayout->findTextBox(buf);

        sprintf(buf, "T_nPar_%02d", i);
        pObj->pBoxes3B4[i] = pObj->pLayout->findTextBox(buf);

        pObj->anms3D8[i].pAnm2 = pObj->pLayout->createAnmObj(
            NULL, pAccessor, "glfScorecard_00_playHole_00.brlan");
        pObj->anms3D8[i].pAnm3 = pObj->pLayout->createAnmObj(
            NULL, pAccessor, "glfScorecard_00_playHole_00.brlan");
        pObj->anms3D8[i].pAnm0 = pObj->pLayout->createAnmObj(
            NULL, pAccessor, "glfScorecard_00_piayHole_01.brlan");
        pObj->anms3D8[i].pAnm1 = pObj->pLayout->createAnmObj(
            NULL, pAccessor, "glfScorecard_00_piayHole_01.brlan");
    }

    pObj->pLayout->findTextBox("T_hole_00")->setMessage(pMessage, 0x5A8E, 0, 0);
    pObj->pLayout->findTextBox("T_total_00")->setMessage(pMessage, 0x5A8F, 0, 0);
    pObj->pLayout->findTextBox("T_par_00")->setMessage(pMessage, 0x5A90, 0, 0);
    RPSysLytTextBox* pBox = pObj->pLayout->findTextBox("T_parTotal_00");

    pObj->field_0x388 = lbl_804C4AB0;
    pObj->pBox48C = pBox;

    // TODO(fork): retail schedules the 0x48C store before this tail.
    nw4r::lyt::Pane* pPane = pObj->pPane14;
    pObj->field_0x38C = *(f32*)((u8*)pPane + 0x30);
}

/**
 * @brief Resets the object's layout
 *
 * @param pObj Object
 */
extern "C" void fn_802C133C(Unk802C0C38* pObj) {
    pObj->pLayout->reset();
    pObj->pLayout->unbindAllAnmObj();
    pObj->field_0x1C = NULL;
}

/**
 * @brief Draws the object's layout
 *
 * @param pObj Object
 */
extern "C" void fn_802C0C48(Unk802C0C38* pObj) {
    pObj->pLayout->draw();
}

/**
 * @brief Tests whether the object has no layout state
 *
 * @param pObj Object
 */
extern "C" u32 fn_802C0C38(Unk802C0C38* pObj) {
    return pObj->field_0x1C == NULL;
}
