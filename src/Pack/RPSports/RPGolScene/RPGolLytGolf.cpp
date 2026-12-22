#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>

/**
 * @brief Club panel of one player of the golf scene's layout
 * @details Holds the panes and animations of the club panel, its map window and
 * its button prompt.
 */
struct Unk802BDEDCPanel {
    // total size: 0x24
    RPSysLytAnmObj* pAnmClub;          // at 0x0, "golf_00_tpaClub_00.brlan"
    nw4r::lyt::Pane* pClubIcon;        // at 0x4, "P_clubIcon_0N"
    nw4r::lyt::Pane* pMapWindow;       // at 0x8, "N_mapWindow_0N"
    nw4r::lyt::Pane* pMapWindowFrame;  // at 0xC, "W_mapWiFrame_0N"
    nw4r::lyt::Pane* pClub;            // at 0x10, "N_club_0N"
    RPSysLytTextBox* pTxtClub0;        // at 0x14, "T_club_00"/"T_club_02"
    RPSysLytTextBox* pTxtClub1;        // at 0x18, "T_club_01"/"T_club_03"
    nw4r::lyt::Pane* pCPad;            // at 0x1C, "N_cPad_0N"
    RPSysLytAnmObj* pAnmCPad;          // at 0x20, "golf_00_cPadClub_00.brlan"
};

/**
 * @brief Ball markers and animations of one hole of the golf scene's layout
 */
enum EMarker {
    EMarker_Ball,     //!< "P_ball_%02d" / "golf_00_ball_00.brlan"
    EMarker_BallMiss, //!< "P_ballMiss_%02d" / "golf_00_ballMiss_00.brlan"
    EMarker_BallOff,  //!< "P_ballOff_%02d" / "golf_00_ballOff_00.brlan"
    EMarker_Grade,    //!< "P_grade_%02d" / "golf_00_ballGread_00.brlan"
    EMarker_GradeH,   //!< "P_gradeH_%02d" / "golf_00_ballGradeH_00.brlan"
    EMarker_BallShot, //!< "P_ball_%02d" again / "golf_00_ballShot_00.brlan"
    EMarker_Count,
};

/**
 * @brief Ball markers and animations of one hole
 */
struct Unk802BDEDCEntry {
    // total size: 0x34
    nw4r::lyt::Pane* pPanes[EMarker_Count]; // at 0x0
    RPSysLytAnmObj* pAnms[EMarker_Count];   // at 0x18
    s32 field_0x30; // at 0x30, -1 when the markers are reset
};
/**
 * @brief Animation slots of the golf layout, in offset order
 */
enum EAnm {
    EAnm_In,         //!< "golf_00_in_00.brlan"
    EAnm_Out,        //!< "golf_00_out_00.brlan"
    EAnm_OutShot,    //!< "golf_00_outShot_00.brlan"
    EAnm_InShot,     //!< "golf_00_inShot_00.brlan"
    EAnm_ChangeText, //!< "golf_00_changeText_00.brlan"
    EAnm_TextPin,    //!< "golf_00_TextPin_00.brlan"
    EAnm_InAButton,  //!< "golf_00_inAButton_00.brlan"
    EAnm_OutAButton, //!< "golf_00_outAButton_00.brlan"
    EAnm_Wind,       //!< "golf_00_wind_00.brlan"
    EAnm_InContour,  //!< "golf_00_inContour_00.brlan"
    EAnm_OutContour, //!< "golf_00_outContour_00.brlan"
    EAnm_Count,
};

/**
 * @brief Layout of the golf scene
 * @details Holds the layout of the scene, the club panels of the players and
 * the ball markers of the holes.
 */
struct Unk802BDEDC {
    // total size: 0x2F8
    u8 pad_0x00[0x4];   // at 0x0
    u8 field_0x04;      // at 0x4
    u8 pad_0x05[0x7];   // at 0x5
    RPSysLayout* pLayout;             // at 0xC
    s32 field_0x10;                   // at 0x10, animation state
    RPSysLytAnmObj* pAnms[EAnm_Count]; // at 0x14
    Unk802BDEDCPanel panels[2];       // at 0x40
    Unk802BDEDCEntry entries[10];     // at 0x88
    nw4r::lyt::Pane* pBallsTBase;     // at 0x290, "N_ballsTBase_00"
    nw4r::lyt::Pane* pBallsBase;      // at 0x294, "N_ballsBase_00"
    nw4r::lyt::Pane* pBallsTotal;     // at 0x298, "N_ballsTotal_00"
    nw4r::lyt::Pane* pWind3dPos;      // at 0x29C, "N_3dWindPo_00"
    nw4r::lyt::Pane* pTWind;          // at 0x2A0, "N_tWind_00"
    nw4r::lyt::Pane* pWindW3d;        // at 0x2A4, "N_windW3d_00"
    u8 field_0x2A8;                  // at 0x2A8, pAnmWind bound to pTWind
    u8 pad_0x2A9[0x3];                // at 0x2A9
    nw4r::lyt::Pane* pWind;           // at 0x2AC, "N_wind_00"
    u8 field_0x2B0;                   // at 0x2B0, pWind's last visibility
    u8 pad_0x2B1[0x3];                // at 0x2B1
    nw4r::lyt::Pane* pAButton;        // at 0x2B4, "N_AButton_00"
    s32 field_0x2B8;                 // at 0x2B8, A-button animation state
    nw4r::lyt::Pane* pContour;        // at 0x2BC, "N_contour_00"
    s32 field_0x2C0;                  // at 0x2C0
    nw4r::lyt::Pane* pTHole;          // at 0x2C4, "N_tHole_00"
    nw4r::lyt::Pane* pTPin;           // at 0x2C8, "N_tPin_00"
    RPSysLytTextBox* pTxtNWind0;      // at 0x2CC, "T_nWind_00"
    RPSysLytTextBox* pTxtNWind1;      // at 0x2D0, "T_nWind_01"
    RPSysLytTextBox* pTxtUWind0;      // at 0x2D4, "T_uWind_00"
    RPSysLytTextBox* pTxtUWind1;      // at 0x2D8, "T_uWind_01"
    RPSysLytTextBox* pTxtTotal;       // at 0x2DC, "T_total_00"
    RPSysLytTextBox* pTxtPin0;        // at 0x2E0, "T_pin_00"
    RPSysLytTextBox* pTxtPin1;        // at 0x2E4, "T_pin_01"
    RPSysLytTextBox* pTxtHole0;       // at 0x2E8, "T_hole_00"
    RPSysLytTextBox* pTxtHole1;       // at 0x2EC, "T_hole_01"
    RPSysMessage* pMessage;           // at 0x2F0
    u8 field_0x2F4;                   // at 0x2F4, player whose panel is shown
    u8 field_0x2F5;                   // at 0x2F5
    u8 field_0x2F6;                   // at 0x2F6
};

// Extern Data
extern "C" const char lbl_8038F058[];  // Resource names

/**
 * @brief Creates the golf layout and binds its animations, panes and text
 *
 * @param pObj Object
 * @param pAccessor Layout resource accessor
 * @param pMessage Message object
 */
extern "C" void fn_802BEED0(Unk802BDEDC* pObj,
                            RPSysLytResAccessor* pAccessor,
                            RPSysMessage* pMessage) {
    char buf[0x40];

    pObj->pMessage = pMessage;
    pObj->pLayout = RPSysLayout::create(NULL, pAccessor, lbl_8038F058);
    pObj->pAnms[EAnm_In] = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                                      lbl_8038F058 + 0xE);
    pObj->pAnms[EAnm_Out] = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                                       lbl_8038F058 + 0x22);
    pObj->pAnms[EAnm_OutShot] = pObj->pLayout->createAnmObj(
        NULL, pAccessor, lbl_8038F058 + 0x37);
    pObj->pAnms[EAnm_InShot] = pObj->pLayout->createAnmObj(
        NULL, pAccessor, lbl_8038F058 + 0x50);
    pObj->pAnms[EAnm_ChangeText] = pObj->pLayout->createAnmObj(
        NULL, pAccessor, lbl_8038F058 + 0x68);
    pObj->pAnms[EAnm_TextPin] = pObj->pLayout->createAnmObj(
        NULL, pAccessor, lbl_8038F058 + 0x84);
    pObj->pAnms[EAnm_InAButton] = pObj->pLayout->createAnmObj(
        NULL, pAccessor, lbl_8038F058 + 0x9D);
    pObj->pAnms[EAnm_OutAButton] = pObj->pLayout->createAnmObj(
        NULL, pAccessor, lbl_8038F058 + 0xB8);
    pObj->pAnms[EAnm_Wind] = pObj->pLayout->createAnmObj(
        NULL, pAccessor, lbl_8038F058 + 0xD4);
    pObj->pAnms[EAnm_InContour] = pObj->pLayout->createAnmObj(
        NULL, pAccessor, lbl_8038F058 + 0xEA);
    pObj->pAnms[EAnm_OutContour] = pObj->pLayout->createAnmObj(
        NULL, pAccessor, lbl_8038F058 + 0x105);

    pObj->panels[0].pClub = pObj->pLayout->findPane(lbl_8038F058 + 0x121);
    pObj->panels[0].pClubIcon = pObj->pLayout->findPane(lbl_8038F058 + 0x12B);
    pObj->panels[0].pAnmClub =
        pObj->pLayout->createAnmObj(NULL, pAccessor, lbl_8038F058 + 0x139);
    pObj->panels[0].pMapWindow = pObj->pLayout->findPane(lbl_8038F058 + 0x152);
    pObj->panels[0].pTxtClub0 =
        pObj->pLayout->findTextBox(lbl_8038F058 + 0x161);
    pObj->panels[0].pTxtClub1 =
        pObj->pLayout->findTextBox(lbl_8038F058 + 0x16B);
    pObj->panels[0].pMapWindowFrame =
        pObj->pLayout->findPane(lbl_8038F058 + 0x175);
    pObj->panels[0].pCPad = pObj->pLayout->findPane(lbl_8038F058 + 0x185);
    pObj->panels[0].pAnmCPad =
        pObj->pLayout->createAnmObj(NULL, pAccessor, lbl_8038F058 + 0x18F);

    pObj->panels[1].pClub = pObj->pLayout->findPane(lbl_8038F058 + 0x1A9);
    pObj->panels[1].pClubIcon = pObj->pLayout->findPane(lbl_8038F058 + 0x1B3);
    pObj->panels[1].pAnmClub =
        pObj->pLayout->createAnmObj(NULL, pAccessor, lbl_8038F058 + 0x139);
    pObj->panels[1].pMapWindow = pObj->pLayout->findPane(lbl_8038F058 + 0x1C1);
    pObj->panels[1].pTxtClub0 =
        pObj->pLayout->findTextBox(lbl_8038F058 + 0x1D0);
    pObj->panels[1].pTxtClub1 =
        pObj->pLayout->findTextBox(lbl_8038F058 + 0x1DA);
    pObj->panels[1].pMapWindowFrame =
        pObj->pLayout->findPane(lbl_8038F058 + 0x1E4);
    pObj->panels[1].pCPad = pObj->pLayout->findPane(lbl_8038F058 + 0x1F4);
    pObj->panels[1].pAnmCPad =
        pObj->pLayout->createAnmObj(NULL, pAccessor, lbl_8038F058 + 0x18F);

    pObj->pBallsTBase = pObj->pLayout->findPane(lbl_8038F058 + 0x1FE);
    pObj->pBallsBase = pObj->pLayout->findPane(lbl_8038F058 + 0x20E);
    pObj->pBallsTotal = pObj->pLayout->findPane(lbl_8038F058 + 0x21D);

    for (int i = 0; i < 10; i++) {
        sprintf(buf, lbl_8038F058 + 0x22D, i);
        pObj->entries[i].pPanes[EMarker_Ball] = pObj->pLayout->findPane(buf);
        sprintf(buf, lbl_8038F058 + 0x239, i);
        pObj->entries[i].pPanes[EMarker_BallMiss] = pObj->pLayout->findPane(buf);
        sprintf(buf, lbl_8038F058 + 0x249, i);
        pObj->entries[i].pPanes[EMarker_BallOff] = pObj->pLayout->findPane(buf);
        sprintf(buf, lbl_8038F058 + 0x258, i);
        pObj->entries[i].pPanes[EMarker_Grade] = pObj->pLayout->findPane(buf);
        sprintf(buf, lbl_8038F058 + 0x265, i);
        pObj->entries[i].pPanes[EMarker_GradeH] = pObj->pLayout->findPane(buf);
        sprintf(buf, lbl_8038F058 + 0x22D, i);
        pObj->entries[i].pPanes[EMarker_BallShot] =
            pObj->entries[i].pPanes[EMarker_Ball];

        pObj->entries[i].pAnms[EMarker_Ball] = pObj->pLayout->createAnmObj(
            NULL, pAccessor, lbl_8038F058 + 0x273);
        pObj->entries[i].pAnms[EMarker_BallMiss] = pObj->pLayout->createAnmObj(
            NULL, pAccessor, lbl_8038F058 + 0x289);
        pObj->entries[i].pAnms[EMarker_BallOff] = pObj->pLayout->createAnmObj(
            NULL, pAccessor, lbl_8038F058 + 0x2A3);
        pObj->entries[i].pAnms[EMarker_Grade] = pObj->pLayout->createAnmObj(
            NULL, pAccessor, lbl_8038F058 + 0x2BC);
        pObj->entries[i].pAnms[EMarker_GradeH] = pObj->pLayout->createAnmObj(
            NULL, pAccessor, lbl_8038F058 + 0x2D7);
        pObj->entries[i].pAnms[EMarker_BallShot] = pObj->pLayout->createAnmObj(
            NULL, pAccessor, lbl_8038F058 + 0x2F3);
    }

    pObj->pWind3dPos = pObj->pLayout->findPane(lbl_8038F058 + 0x30D);
    pObj->pTWind = pObj->pLayout->findPane(lbl_8038F058 + 0x31B);
    pObj->pWindW3d = pObj->pLayout->findPane(lbl_8038F058 + 0x326);
    pObj->pWind = pObj->pLayout->findPane(lbl_8038F058 + 0x333);
    pObj->pTxtNWind0 = pObj->pLayout->findTextBox(lbl_8038F058 + 0x33D);
    pObj->pTxtNWind1 = pObj->pLayout->findTextBox(lbl_8038F058 + 0x348);
    pObj->pTxtUWind0 = pObj->pLayout->findTextBox(lbl_8038F058 + 0x353);
    pObj->pTxtUWind1 = pObj->pLayout->findTextBox(lbl_8038F058 + 0x35E);
    pObj->pTxtTotal = pObj->pLayout->findTextBox(lbl_8038F058 + 0x369);
    pObj->pTxtPin0 = pObj->pLayout->findTextBox(lbl_8038F058 + 0x374);
    pObj->pTxtPin1 = pObj->pLayout->findTextBox(lbl_8038F058 + 0x37D);
    pObj->pTxtHole0 = pObj->pLayout->findTextBox(lbl_8038F058 + 0x386);
    pObj->pTxtHole1 = pObj->pLayout->findTextBox(lbl_8038F058 + 0x390);
    pObj->pAButton = pObj->pLayout->findPane(lbl_8038F058 + 0x39A);
    pObj->pTHole = pObj->pLayout->findPane(lbl_8038F058 + 0x3A7);
    pObj->pTPin = pObj->pLayout->findPane(lbl_8038F058 + 0x3B2);
    pObj->pContour = pObj->pLayout->findPane(lbl_8038F058 + 0x3BC);

    pObj->pLayout->findTextBox(lbl_8038F058 + 0x3C9)
        ->setMessage(pMessage, 0x5A5C, 1, 0);
    pObj->pLayout->findTextBox(lbl_8038F058 + 0x3D6)
        ->setMessage(pMessage, 0x5A5C, 1, 0);
    pObj->pLayout->findTextBox(lbl_8038F058 + 0x3E3)
        ->setMessage(pMessage, 0x5BCC, 0, 0);
    pObj->pLayout->findTextBox(lbl_8038F058 + 0x3ED)
        ->setMessage(pMessage, 0x5BCC, 0, 0);
    pObj->pLayout->findTextBox(lbl_8038F058 + 0x3F7)
        ->setMessage(pMessage, 0x5BCD, 0, 0);
    pObj->pLayout->findTextBox(lbl_8038F058 + 0x400)
        ->setMessage(pMessage, 0x5BCD, 0, 0);
}

/**
 * @brief Resets the layout and clears the per-player state
 *
 * @param pObj Object
 */
extern "C" void fn_802BEE50(Unk802BDEDC* pObj) {
    pObj->pLayout->reset();
    pObj->pLayout->unbindAllAnmObj();

    pObj->field_0x10 = 0;
    for (u32 i = 0; i < 10; i++) {
        pObj->entries[i].field_0x30 = -1;
    }
    pObj->field_0x2F4 = 0;

    pObj->pLayout->calc();

    pObj->field_0x2B0 = 1;
}

//! Wind value getters of RPGolWind.cpp, taking the wind sound object
extern "C" f32 fn_802BB588(RPGolWindParams* pThis);
extern "C" f32 fn_802BB4BC(RPGolWindParams* pThis);
extern "C" f32 fn_802BB508(RPGolWindParams* pThis);

// TODO(fork): 91.73% registers: a few pane loops are still unrolled and the rest is register allocation
/**
 * @brief Updates the golf layout
 *
 * @param pObj Layout object
 * @param pWind Wind sound object
 */
extern "C" void fn_802BE034(Unk802BDEDC* pObj, RPGolWindSound* pWind) {
    wchar_t buf[0x40];
    wchar_t buf2[0x40];

    if ((pObj->field_0x10 == 0 || pObj->field_0x10 == 6) &&
        pObj->field_0x04 != 0) {
        pObj->pLayout->unbindAllAnmObj();
        pObj->pLayout->bindAnmObj(pObj->pAnms[EAnm_In]);

        if (pWind->m34 == 3) {
            RPSysLayout::bindAnmObjToPane(pObj->pAnms[EAnm_ChangeText],
                                          pObj->pTHole, true);
            RPSysLayout::bindAnmObjToPane(pObj->pAnms[EAnm_ChangeText],
                                          pObj->pTPin, true);
            pObj->pAnms[EAnm_ChangeText]->restart();
            pObj->pTxtHole0->SetVisible(true);
            pObj->pTxtHole1->SetVisible(true);
        } else {
            RPSysLayout::bindAnmObjToPane(pObj->pAnms[EAnm_TextPin],
                                          pObj->pTHole, true);
            RPSysLayout::bindAnmObjToPane(pObj->pAnms[EAnm_TextPin],
                                          pObj->pTPin, true);
            pObj->pAnms[EAnm_TextPin]->restart();
            pObj->pTxtHole0->SetVisible(false);
            pObj->pTxtHole1->SetVisible(false);
        }

        for (int i = 0; i < 2; i++) {
            RPSysLayout::forceBindAnmObjToPane(pObj->panels[i].pAnmClub,
                                               pObj->panels[i].pClubIcon,
                                               true);
            pObj->panels[i].pAnmClub->restart();
        }

        for (int i = 0; i < 2; i++) {
            RPSysLayout::forceBindAnmObjToPane(pObj->panels[i].pAnmCPad,
                                               pObj->panels[i].pCPad, true);
            pObj->panels[i].pAnmCPad->restart();
        }

        for (int i = 0; i < 10; i++) {
            pObj->entries[i].field_0x30 = -1;
        }

        pObj->field_0x2B8 = 0;
        pObj->pAnms[EAnm_In]->restart();
        pObj->field_0x10 = 1;
        pObj->field_0x2A8 = 0;
        pObj->field_0x2C0 = 10;
        RPSysLayout::bindAnmObjToPane(pObj->pAnms[EAnm_OutContour],
                                      pObj->pContour, true);
        pObj->pAnms[EAnm_OutContour]->play(
            (s16)(pObj->pAnms[EAnm_OutContour]->getFrameMax() - 1.0f));
        pObj->field_0x2B0 = 0;
    }

    if ((u32)(pObj->field_0x10 - 1) <= 1 && pObj->field_0x04 == 0) {
        pObj->pLayout->unbindAllAnmObj();
        pObj->pLayout->bindAnmObj(pObj->pAnms[EAnm_Out]);
        pObj->pAnms[EAnm_Out]->restart();
        pObj->field_0x10 = 6;
    }

    if (pObj->field_0x10 == 1 && pObj->pAnms[EAnm_In]->isFinished()) {
        pObj->field_0x10 = 2;
    }

    if (pObj->field_0x10 == 6 && pObj->pAnms[EAnm_Out]->isFinished()) {
        pObj->field_0x10 = 0;
    }

    if (pObj->field_0x10 == 3 && pObj->pAnms[EAnm_OutShot]->isFinished()) {
        pObj->field_0x10 = 4;
    }

    if (pObj->field_0x10 == 5 && pObj->pAnms[EAnm_InShot]->isFinished()) {
        if (pWind->m34 == 3) {
            RPSysLayout::unbindAnmObjToPane(pObj->pAnms[EAnm_ChangeText],
                                            pObj->pTHole, true);
            RPSysLayout::unbindAnmObjToPane(pObj->pAnms[EAnm_ChangeText],
                                            pObj->pTPin, true);
        } else {
            RPSysLayout::unbindAnmObjToPane(pObj->pAnms[EAnm_TextPin],
                                            pObj->pTHole, true);
            RPSysLayout::unbindAnmObjToPane(pObj->pAnms[EAnm_TextPin],
                                            pObj->pTPin, true);
        }

        pObj->pLayout->unbindAnmObj(pObj->pAnms[EAnm_InShot]);
        pObj->field_0x10 = 2;

        if (pWind->m34 == 3) {
            RPSysLayout::bindAnmObjToPane(pObj->pAnms[EAnm_ChangeText],
                                          pObj->pTHole, true);
            RPSysLayout::bindAnmObjToPane(pObj->pAnms[EAnm_ChangeText],
                                          pObj->pTPin, true);
        } else {
            RPSysLayout::bindAnmObjToPane(pObj->pAnms[EAnm_TextPin],
                                          pObj->pTHole, true);
            RPSysLayout::bindAnmObjToPane(pObj->pAnms[EAnm_TextPin],
                                          pObj->pTPin, true);
        }
    }

    for (int i = 0; i < 2; i++) {
        pObj->panels[i].pAnmClub->setFrame((f32)pWind->m3C);
        pObj->panels[i].pAnmCPad->setFrame((f32)(s32)pWind->mC0);

        bool visible =
            (pWind->m40 != 0 && i == 1) || (pWind->m40 == 0 && i == 0);
        if (pWind->m38 != 0) {
            visible = false;
        }

        pObj->panels[i].pTxtClub0->setMessage(pObj->pMessage, 0x5A5D,
                                              pWind->m3C, 0);
        pObj->panels[i].pTxtClub1->setMessage(pObj->pMessage, 0x5A5D,
                                              pWind->m3C, 0);

        pObj->panels[i].pClub->SetVisible(visible);
        pObj->panels[i].pClubIcon->SetVisible(visible);
        pObj->panels[i].pMapWindow->SetVisible(visible);
        if (pWind->mCC == 0) {
            pObj->panels[i].pMapWindow->SetVisible(false);
        }
    }

    if (pWind->m34 == 0 || pWind->m34 == 1) {
        pObj->pBallsBase->SetVisible(true);
        pObj->pBallsTBase->SetVisible(false);
        pObj->pBallsTotal->SetVisible(true);
    }

    if (pWind->m34 == 2) {
        pObj->pBallsBase->SetVisible(false);
        pObj->pBallsTBase->SetVisible(true);
        pObj->pBallsTotal->SetVisible(true);
    }

    if (pWind->m34 == 3) {
        pObj->pBallsBase->SetVisible(false);
        pObj->pBallsTBase->SetVisible(false);
        pObj->pBallsTotal->SetVisible(false);
    }

    if (pWind->m34 == 0 || pWind->m34 == 1 || pWind->m34 == 2) {
        s32 count = pWind->m34 == 2 ? 5 : 10;
        for (s32 i = 0; i < count; i++) {
            s32 index;
            if (count == 10) {
                index = 9 - i;
            } else {
                index = 4 - i;
            }
            Unk802BDEDCEntry* pEntry = &pObj->entries[index];
            s32 state = pWind->mStates[i];
            if (pEntry->field_0x30 == state) {
                continue;
            }

            pEntry->field_0x30 = state;
            for (int j = 0; j < EMarker_Count; j++) {
                RPSysLayout::unbindAnmObjToPane(pEntry->pAnms[j],
                                                pEntry->pPanes[j], true);
            }

            RPSysLayout::forceBindAnmObjToPane(pEntry->pAnms[pEntry->field_0x30],
                                               pEntry->pPanes[pEntry->field_0x30],
                                               true);
            pEntry->pAnms[pEntry->field_0x30]->restart();

            for (int j = 0; j < EMarker_Count; j++) {
                pEntry->pPanes[j]->SetVisible(false);
            }
            pEntry->pPanes[pEntry->field_0x30]->SetVisible(true);
        }

        for (s32 i = count; i < 10; i++) {
            for (int j = 0; j < EMarker_Count; j++) {
                pObj->entries[i].pPanes[j]->SetVisible(false);
            }
        }
    }

    for (int i = 0; i < EMarker_Count; i++) {
        for (int j = 0; j < EAnm_Count; j++) {
            RPSysLayout::unbindAnmObjToPane(pObj->pAnms[j],
                                            pObj->entries[0].pPanes[i], true);
        }
    }

    RPSysStringUtility::GetStringHalfSizeNumber(
        (s32)fn_802BB588((RPGolWindParams*)pWind), buf, 0x40, false);
    pObj->pTxtNWind0->setText(buf, 0);
    pObj->pTxtNWind1->setText(buf, 0);
    pObj->pTxtUWind0->setMessage(pObj->pMessage, 0x5A5C, 2, 0);
    pObj->pTxtUWind1->setMessage(pObj->pMessage, 0x5A5C, 2, 0);

    if (pWind->m34 == 0) {
        RPSysStringUtility::GetStringHalfSizeNumber((s32)pWind->m50, buf, 0x40,
                                                    false);
        pObj->pTxtTotal->setMessage(
            pObj->pMessage, 0x5B68,
            !RPSysStringUtility::IsSingular((s32)pWind->m50), 1, buf);
    }

    if (pWind->m34 == 1) {
        RPSysStringUtility::GetStringHalfSizeNumber(
            fn_802BB4BC((RPGolWindParams*)pWind), 4, 1, buf, 0x40, false,
            RPSysStringUtility::FillType_HalfWidth);
        pObj->pTxtTotal->setMessage(
            pObj->pMessage, 0x5B04,
            !RPSysStringUtility::IsSingular(
                fn_802BB4BC((RPGolWindParams*)pWind)),
            1, buf);
    }

    if (pWind->m34 == 3) {
        RPSysStringUtility::GetStringHalfSizeNumber(pWind->m5C, buf, 0x40,
                                                    false);
        RPSysStringUtility::GetStringHalfSizeNumber(pWind->m60, buf2, 0x40,
                                                    false);
        pObj->pTxtHole0->setMessage(pObj->pMessage, 0x5A5A, 0, 2, buf, buf2);
        pObj->pTxtHole1->setMessage(pObj->pMessage, 0x5A5A, 0, 2, buf, buf2);
    }

    s32 plural = !RPSysStringUtility::IsSingular(fn_802BB508(
        (RPGolWindParams*)pWind));
    s32 offset;
    if (pWind->m68 != 0) {
        offset = 2;
        RPSysStringUtility::GetStringHalfSizeNumber(
            fn_802BB508((RPGolWindParams*)pWind), 2, 1, buf, 0x40, false,
            RPSysStringUtility::FillType_HalfWidth);
    } else {
        offset = 0;
        RPSysStringUtility::GetStringHalfSizeNumber(
            (s32)fn_802BB508((RPGolWindParams*)pWind), buf, 0x40, false);
    }

    s32 index = offset + plural;
    pObj->pTxtPin0->setMessage(pObj->pMessage, 0x5A5B, 1, index, buf);
    pObj->pTxtPin1->setMessage(pObj->pMessage, 0x5A5B, 1, index, buf);

    if ((pObj->field_0x2B8 == 0 || pObj->field_0x2B8 == 3) &&
        pWind->mB4 != 0) {
        pObj->pLayout->unbindAnmObj(pObj->pAnms[EAnm_InAButton]);
        pObj->pLayout->unbindAnmObj(pObj->pAnms[EAnm_OutAButton]);
        RPSysLayout::bindAnmObjToPane(pObj->pAnms[EAnm_InAButton],
                                      pObj->pAButton, true);
        pObj->pAnms[EAnm_InAButton]->restart();
        pObj->field_0x2B8 = 1;
    }

    if ((u32)(pObj->field_0x2B8 - 1) <= 1 && pWind->mB4 == 0) {
        pObj->pLayout->unbindAnmObj(pObj->pAnms[EAnm_InAButton]);
        pObj->pLayout->unbindAnmObj(pObj->pAnms[EAnm_OutAButton]);

        if (pWind->m38 != 0) {
            pObj->field_0x2B8 = 0;
        } else {
            RPSysLayout::bindAnmObjToPane(pObj->pAnms[EAnm_OutAButton],
                                          pObj->pAButton, true);
            pObj->pAnms[EAnm_OutAButton]->restart();
            pObj->field_0x2B8 = 3;
        }
    }

    if (pObj->field_0x2B8 == 1 && pObj->pAnms[EAnm_InAButton]->isFinished()) {
        pObj->field_0x2B8 = 2;
    }

    if (pObj->field_0x2B8 == 3 && pObj->pAnms[EAnm_OutAButton]->isFinished()) {
        pObj->field_0x2B8 = 0;
    }

    if (pWind->mBC != 0) {
        if (pObj->field_0x2A8 == 0) {
            RPSysLayout::unbindAnmObjToPane(pObj->pAnms[EAnm_Wind],
                                            pObj->pTWind, true);
            RPSysLayout::bindAnmObjToPane(pObj->pAnms[EAnm_Wind],
                                          pObj->pTWind, true);
            pObj->pAnms[EAnm_Wind]->restart();
            pObj->field_0x2A8 = 1;
        }
    } else if (pObj->field_0x2A8 != 0) {
        RPSysLayout::unbindAnmObjToPane(pObj->pAnms[EAnm_Wind], pObj->pTWind,
                                        true);
        pObj->field_0x2A8 = 0;
    }

    if (pWind->mC5 != 0) {
        if (pObj->field_0x2C0 == 10) {
            RPSysLayout::unbindAnmObjToPane(pObj->pAnms[EAnm_OutContour],
                                            pObj->pContour, true);
            RPSysLayout::bindAnmObjToPane(pObj->pAnms[EAnm_InContour],
                                          pObj->pContour, true);
            pObj->pAnms[EAnm_InContour]->restart();
            pObj->field_0x2C0 = 9;
        }
    } else if (pObj->field_0x2C0 == 9) {
        RPSysLayout::unbindAnmObjToPane(pObj->pAnms[EAnm_InContour],
                                        pObj->pContour, true);
        RPSysLayout::bindAnmObjToPane(pObj->pAnms[EAnm_OutContour],
                                      pObj->pContour, true);
        pObj->pAnms[EAnm_OutContour]->restart();
        pObj->field_0x2C0 = 10;
    }

    pObj->pWind->SetVisible(pWind->mC4 != 0);
    pObj->field_0x2B0 = pWind->mC4;
    pObj->pLayout->calc();
    pObj->field_0x2F4 = pWind->m40;
    pObj->field_0x2F5 = !pWind->m38;
    pObj->field_0x2F6 = pWind->mCC;
}

/**
 * @brief Hides the interface objects of the scene and draws the layout
 *
 * @param pObj Object
 */
extern "C" void fn_802BDFE0(Unk802BDEDC* pObj) {
    if (pObj->field_0x2F5 == 0) {
        return;
    }

    pObj->panels[pObj->field_0x2F4].pMapWindowFrame->SetVisible(false);
    pObj->pWindW3d->SetVisible(false);
    pObj->pTWind->SetVisible(false);

    pObj->pLayout->draw();
}

/**
 * @brief Shows the interface objects of the current player and the panels
 *
 * @param pObj Object
 */
extern "C" void fn_802BDEEC(Unk802BDEDC* pObj) {
    if (pObj->field_0x2F5 == 0) {
        return;
    }

    if (pObj->field_0x2F6 != 0) {
        pObj->panels[pObj->field_0x2F4].pMapWindowFrame->SetVisible(true);
        pObj->panels[pObj->field_0x2F4].pMapWindowFrame->Draw(
            *pObj->pLayout->getDrawInfo());
    }

    if (pObj->field_0x2B0 != 0) {
        pObj->pWindW3d->SetVisible(true);
        pObj->pWindW3d->Draw(*pObj->pLayout->getDrawInfo());
        pObj->pTWind->SetVisible(true);
        pObj->pTWind->Draw(*pObj->pLayout->getDrawInfo());
    }
}

/**
 * @brief Tests whether the layout of the object has been created
 *
 * @param pObj Object
 */
extern "C" BOOL fn_802BDEDC(Unk802BDEDC* pObj) {
    return pObj->field_0x10 == 0;
}
