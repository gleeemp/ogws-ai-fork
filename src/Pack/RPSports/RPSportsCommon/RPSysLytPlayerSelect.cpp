#include <types.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

//! @brief Player-select layout screen
//! @details Reconstructed from the retail object. Fields whose purpose is not
//! yet known are named by offset.

// Forward declarations
class RPSysLytPlayerSelect;

/**
 * @brief Object with a virtual table held by the player-select screen
 */
class RPPlayerSelectNode {
public:
    virtual void v0(); // at 0x8
    virtual void v1(); // at 0xC
    virtual void v2(); // at 0x10
    virtual void v3(); // at 0x14
};

/**
 * @brief Small object with a signed halfword at 0x6
 */
struct RPPlayerSelectSub {
    u8 pad[6];
    s16 m6; // at 0x6
};

/**
 * @brief Player-select layout screen
 */
struct RPSysLytPlayerSelect {
    u8 mVisible;         // at 0x0
    u8 pad1[3];
    s32 mState;          // at 0x4
    s32 m8;              // at 0x8
    s32 mC;              // at 0xC
    s32 m10;             // at 0x10
    s32 m14;             // at 0x14
    s32 m18;             // at 0x18
    void* mp1C;          // at 0x1C
    RPPlayerSelectNode* mp20; // at 0x20
    RPPlayerSelectNode* mp24; // at 0x24
    u8 pad28[0x1C];
    RPSysLayout* mpLayout;      // at 0x44
    RPSysLytAnmObj* mAnmObjs[46]; // at 0x48
};

// Data defined in this unit

// Functions defined in this unit
extern "C" void fn_801DDEE0(RPSysLytPlayerSelect* pThis, s32 flag);
extern "C" void fn_801DDF9C(RPSysLytPlayerSelect* pThis, s32 idx, s32 a,
                            s32 b);
extern "C" void fn_801DE31C(RPSysLytPlayerSelect* pThis, s32 idx, s32 a,
                            s32 b);

// Functions defined in other units
extern "C" void fn_801D7220(void* pObj, s32 a, s32 b);
extern "C" void fn_801DBC94(void* pObj, s32 value);
extern "C" void fn_801DC37C(RPSysLytPlayerSelect* pThis, s32 value);

extern "C" void fn_801DF518(RPSysLytPlayerSelect* pThis) {
    pThis->mpLayout->calc();
}

extern "C" void fn_801DF4E0(RPSysLytPlayerSelect* pThis) {
    fn_801DDEE0(pThis, 2);
    pThis->mpLayout->draw();
}

extern "C" void fn_801DF49C(RPSysLytPlayerSelect* pThis) {
    fn_801DDEE0(pThis, 1);
    pThis->mpLayout->draw();
    fn_801DDEE0(pThis, 0);
}

extern "C" bool fn_801DF184(RPSysLytPlayerSelect* pThis) {
    if (((RPPlayerSelectSub*)pThis->mAnmObjs[0])->m6 == 1 || ((RPPlayerSelectSub*)pThis->mAnmObjs[1])->m6 == 1) {
        return true;
    }
    return false;
}

extern "C" bool fn_801DE760(RPSysLytPlayerSelect* pThis) {
    if (((RPPlayerSelectSub*)pThis->mAnmObjs[43])->m6 == 1 ||
        ((RPPlayerSelectSub*)pThis->mAnmObjs[44])->m6 == 1) {
        return true;
    }
    return false;
}

extern "C" s32 fn_801DEBE8(RPSysLytPlayerSelect* pThis) {
    return ((RPPlayerSelectSub*)pThis->mAnmObjs[30])->m6 == 1;
}

extern "C" void fn_801DD740(RPSysLytPlayerSelect* pThis) {
    if (pThis->mState < 0) {
        return;
    }
    if (pThis->mState == 11) {
        return;
    }
    pThis->mp20->v3();
}

extern "C" void fn_801DD76C(RPSysLytPlayerSelect* pThis) {
    if (pThis->mState < 0) {
        return;
    }
    if (pThis->mState == 11) {
        return;
    }
    pThis->mp24->v3();
}

extern "C" void fn_801DDE24(RPSysLytPlayerSelect* pThis, s32, s32 value) {
    pThis->m18 = value;
    pThis->mp24->v0();
}

extern "C" void fn_801DF0A4(RPSysLytPlayerSelect* pThis, s32 idx, s32 a,
                            s32 b) {
    if (idx >= 3) {
        fn_801DE31C(pThis, idx, a, b);
    } else {
        fn_801DDF9C(pThis, idx, a, b);
    }
}

extern "C" const char lbl_80385B28[];

extern "C" void fn_801DDD8C(RPSysLytPlayerSelect* pThis) {
    pThis->mState = 0;
    pThis->m8 = 1;
    pThis->mC = 1;
    pThis->m10 = 0;
    pThis->m14 = 6;
    fn_801D7220(pThis->mp1C, 0, -1);
    fn_801DC37C(pThis, 0x191);
    pThis->mp20->v1();
    pThis->mp24->v1();
    fn_801DBC94(pThis->mp24, pThis->m18);
}

extern "C" nw4r::lyt::Pane* fn_801DE6A8(RPSysLytPlayerSelect* pThis,
                                          s32 idx) {
    const char* names[20] = {
        "N_3Dmodel_00", "N_3Dmodel_01", "N_3Dmodel_02", "N_3Dmodel_03",
        "N_3Dmodel_04", "N_3Dmodel_05", "N_3Dmodel_06", "N_3Dmodel_07",
        "N_3Dmodel_08", "N_3Dmodel_09", "N_3Dmodel_10", "N_3Dmodel_11",
        "N_3Dmodel_12", "N_3Dmodel_13", "N_3Dmodel_14", "N_3Dmodel_15",
        "N_3Dmodel_16", "N_3Dmodel_17", "N_3Dmodel_18", "N_3Dmodel_19"};
    return pThis->mpLayout->findPane(names[idx]);
}

extern "C" nw4r::lyt::Pane* fn_801DE704(RPSysLytPlayerSelect* pThis,
                                          s32 idx) {
    const char* names[20] = {
        "N_face_00", "N_face_01", "N_face_02", "N_face_03", "N_face_04",
        "N_face_05", "N_face_06", "N_face_07", "N_face_08", "N_face_09",
        "N_face_10", "N_face_11", "N_face_12", "N_face_13", "N_face_14",
        "N_face_15", "N_face_16", "N_face_17", "N_face_18", "N_face_19"};
    return pThis->mpLayout->findPane(names[idx]);
}

extern "C" void fn_801DE790(RPSysLytPlayerSelect* pThis) {
    nw4r::lyt::Pane* pPane = pThis->mpLayout->findPane(lbl_80385B28 + 0x560);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[43], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[44], pPane, true);
    RPSysLayout::bindAnmObjToPane(pThis->mAnmObjs[44], pPane, true);

    u8* pAnm = (u8*)pThis->mAnmObjs[44];
    *(f32*)(pAnm + 0x14) = (f32) * (s16*)(pAnm + 0x8);
    *(u8*)(pAnm + 0x5) = 0;
    *(s16*)(pAnm + 0x6) = 1;
}

extern "C" void fn_801DF264(RPSysLytPlayerSelect* pThis, RPSysMessage* pMsg) {
    pThis->mpLayout->findTextBox(lbl_80385B28 + 0x56D)
        ->setMessage(pMsg, 0x262, 0, 0);
    pThis->mpLayout->findTextBox(lbl_80385B28 + 0x579)
        ->setMessage(pMsg, 0x263, 0, 0);
    pThis->mpLayout->findTextBox(lbl_80385B28 + 0x585)
        ->setMessage(pMsg, 0x264, 0, 0);
    pThis->mpLayout->findTextBox(lbl_80385B28 + 0x591)
        ->setMessage(pMsg, 0x265, 0, 0);
}

extern "C" nw4r::lyt::Pane* fn_801DEFF0(RPSysLytPlayerSelect* pThis,
                                          s32 idx) {
    const char* names[15] = {
        "B_button_00", "B_button_01", "B_button_02", "B_arrowR_00",
        "B_arrowL_00", "B_face_00",   "B_face_01",   "B_face_02",
        "B_face_03",   "B_face_04",   "B_face_05",   "B_face_06",
        "B_face_07",   "B_face_08",   "B_face_09"};
    return pThis->mpLayout->findPane(names[idx]);
}

extern "C" bool fn_801DF0B4(RPSysLytPlayerSelect* pThis, s32 idx,
                             const EGG::Vector2f* pPoint) {
    const char* names[15] = {
        "B_button_00", "B_button_01", "B_button_02", "B_arrowR_00",
        "B_arrowL_00", "B_face_00",   "B_face_01",   "B_face_02",
        "B_face_03",   "B_face_04",   "B_face_05",   "B_face_06",
        "B_face_07",   "B_face_08",   "B_face_09"};
    RPSysLytBounding* pBounding =
        RPSysLayout::castToBounding(pThis->mpLayout->findPane(names[idx]));
    return pThis->mpLayout->isInsideBounding(pBounding, *pPoint);
}

struct RPAnmView {
    u8 pad0[5];
    u8 m5;   // at 0x5
    s16 m6;  // at 0x6
    s16 m8;  // at 0x8
    u8 padA[6];
    f32 m10; // at 0x10
    f32 m14; // at 0x14
};


extern "C" void fn_801DECB8(RPSysLytPlayerSelect* pThis, bool forward) {
    if (forward) {
        RPAnmView* pAnm = (RPAnmView*)((RPPlayerSelectSub*)pThis->mAnmObjs[30]);
        pAnm->m14 = (f32)pAnm->m8;
        pAnm->m5 = 0;
        pAnm->m6 = 1;
        ((RPAnmView*)((RPPlayerSelectSub*)pThis->mAnmObjs[30]))->m6 = 0;
    } else {
        RPSysLytAnmObj* pAnm = (RPSysLytAnmObj*)((RPPlayerSelectSub*)pThis->mAnmObjs[30]);
        pAnm->play((s16)(pAnm->getFrameMax() - 1.0f));
        ((RPAnmView*)((RPPlayerSelectSub*)pThis->mAnmObjs[30]))->m6 = 0;
    }
}

extern "C" void fn_801DF770(RPSysLytPlayerSelect* pThis, EGG::Archive* pArchive) {
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pArchive, lbl_80385B28 + 0x5AD, NULL);
    pAccessor->mountArchive(pFile, NULL);
    pThis->mpLayout =
        RPSysLayout::create(NULL, pAccessor, lbl_80385B28 + 0x5BE);

    const char* names[46] = {
        "playerSelect_00_inFrame_00.brlan",
        "playerSelect_00_outFrame_00.brlan",
        "playerSelect_00_activeArrow_00.brlan",
        "playerSelect_00_activeArrow_00.brlan",
        "playerSelect_00_activePlayer_00.brlan",
        "playerSelect_00_activePlayer_00.brlan",
        "playerSelect_00_activePlayer_00.brlan",
        "playerSelect_00_activePlayer_00.brlan",
        "playerSelect_00_activePlayer_00.brlan",
        "playerSelect_00_activePlayer_00.brlan",
        "playerSelect_00_activePlayer_00.brlan",
        "playerSelect_00_activePlayer_00.brlan",
        "playerSelect_00_activePlayer_00.brlan",
        "playerSelect_00_activePlayer_00.brlan",
        "playerSelect_00_pushArrow_00.brlan",
        "playerSelect_00_pushArrow_00.brlan",
        "playerSelect_00_pushPlayer_00.brlan",
        "playerSelect_00_pushPlayer_00.brlan",
        "playerSelect_00_pushPlayer_00.brlan",
        "playerSelect_00_pushPlayer_00.brlan",
        "playerSelect_00_pushPlayer_00.brlan",
        "playerSelect_00_pushPlayer_00.brlan",
        "playerSelect_00_pushPlayer_00.brlan",
        "playerSelect_00_pushPlayer_00.brlan",
        "playerSelect_00_pushPlayer_00.brlan",
        "playerSelect_00_pushPlayer_00.brlan",
        "playerSelect_00_moveArrow_00.brlan",
        "playerSelect_00_moveArrow_00.brlan",
        "playerSelect_00_inoutArrow_00.brlan",
        "playerSelect_00_inoutArrow_00.brlan",
        "playerSelect_00_slidePlayer_00.brlan",
        "playerSelect_00_activeButton_00.brlan",
        "playerSelect_00_activeButton_00.brlan",
        "playerSelect_00_activeButton_00.brlan",
        "playerSelect_00_pushButton_00.brlan",
        "playerSelect_00_pushButton_00.brlan",
        "playerSelect_00_pushButton_00.brlan",
        "playerSelect_00_activeButton_01.brlan",
        "playerSelect_00_activeButton_01.brlan",
        "playerSelect_00_activeButton_01.brlan",
        "playerSelect_00_pushButton_01.brlan",
        "playerSelect_00_pushButton_01.brlan",
        "playerSelect_00_pushButton_01.brlan",
        "playerSelect_00_inoutText_00.brlan",
        "playerSelect_00_moveText_00.brlan",
        "playerSelect_00_loopMark_00.brlan"};
    for (int i = 0; i < 46; i++) {
        pThis->mAnmObjs[i] =
            pThis->mpLayout->createAnmObj(NULL, pAccessor, names[i]);
    }
}

extern "C" void fn_801C4074(void* pObj);
extern "C" u32 lbl_803C2130[];

extern "C" void* fn_801DF848(RPSysLytPlayerSelect* pThis) {
    fn_801C4074(pThis);
    *(u32**)pThis = lbl_803C2130;
    s32* pWords = (s32*)pThis;
    for (int i = 0; i < 15; i++) {
        pWords[i + 2] = 6;
    }
    pThis->mpLayout = NULL;
    for (int i = 0; i < 46; i++) {
        pThis->mAnmObjs[i] = NULL;
    }
    return pThis;
}

extern "C" void fn_801DE840(RPSysLytPlayerSelect* pThis, bool forward) {
    nw4r::lyt::Pane* pPane = pThis->mpLayout->findPane(lbl_80385B28 + 0x560);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[43], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[44], pPane, true);
    RPSysLayout::bindAnmObjToPane(pThis->mAnmObjs[43], pPane, true);
    if (forward) {
        RPSysLytAnmObj* pAnm = pThis->mAnmObjs[43];
        pAnm->play((s16)(pAnm->getFrameMax() - 1.0f));
        ((RPAnmView*)pThis->mAnmObjs[43])->m10 = -1.0f;
    } else {
        RPAnmView* pAnm = (RPAnmView*)pThis->mAnmObjs[43];
        pAnm->m14 = (f32)pAnm->m8;
        pAnm->m5 = 0;
        pAnm->m6 = 1;
        ((RPAnmView*)pThis->mAnmObjs[43])->m10 = 1.0f;
    }
    ((RPAnmView*)pThis->mAnmObjs[44])->m6 = 0;
}



extern "C" void fn_801DF1B4(RPSysLytPlayerSelect* pThis) {
    nw4r::lyt::Pane* pPane = pThis->mpLayout->findPane(lbl_80385B28 + 0x555);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[0], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[1], pPane, true);
    RPSysLayout::bindAnmObjToPane(pThis->mAnmObjs[1], pPane, false);

    RPAnmView* pAnm = (RPAnmView*)pThis->mAnmObjs[1];
    pAnm->m14 = (f32)pAnm->m8;
    pAnm->m5 = 0;
    pAnm->m6 = 1;
}



extern "C" const char* lbl_804C1E68;
extern "C" const char* lbl_804C1E6C;

extern "C" void fn_801DDEE0(RPSysLytPlayerSelect* pThis, s32 flag) {
    bool visible = true;
    const char* names[2] = {lbl_804C1E68, lbl_804C1E6C};
    if (flag == 1) {
        visible = false;
    }
    for (int i = 0; i < 2; i++) {
        if (flag) {
            visible ^= 1;
        }
        nw4r::lyt::Group* pGroup = pThis->mpLayout->findGroup(names[i]);
        if (pGroup != NULL) {
            NW4R_UT_LINKLIST_FOREACH(it, pGroup->GetPaneList(), {
                nw4r::lyt::Pane* pPane = it->mTarget;
                pPane->SetVisible(visible);
            });
        }
    }
}


extern "C" void* __nw__FUl(u32 size);
extern "C" void* fn_801DC224(void* pObj, u8 field);


extern "C" void fn_801DEC00(RPSysLytPlayerSelect* pThis, bool forward) {
    if (forward) {
        RPAnmView* pAnm = (RPAnmView*)((RPPlayerSelectSub*)pThis->mAnmObjs[30]);
        pAnm->m14 = (f32)pAnm->m8;
        pAnm->m5 = 0;
        pAnm->m6 = 1;
        ((RPAnmView*)pThis->mAnmObjs[30])->m10 = 1.0f;
    } else {
        RPSysLytAnmObj* pAnm = (RPSysLytAnmObj*)((RPPlayerSelectSub*)pThis->mAnmObjs[30]);
        pAnm->play((s16)(pAnm->getFrameMax() - 1.0f));
        ((RPAnmView*)((RPPlayerSelectSub*)pThis->mAnmObjs[30]))->m10 = -1.0f;
    }
}


extern "C" void fn_801D6BA8(void* p, s32 a, s32 b, s32 c, s32 d, s32 e,
                           s32 f, ...);

extern "C" void fn_801DC37C(RPSysLytPlayerSelect* pThis, s32 arg) {
    if (RPSysProjectLocal::instance()->getPack() == 0) {
        s32 id = RPSysQueuedScene::instance()->getNextSceneID();

        if (id == 6) {
            fn_801D6BA8(pThis->mp1C, 0x192, 0, pThis->m18, 0x192, 0, 0);
        } else if (id == 3) {
            fn_801D6BA8(pThis->mp1C, 0x193, 0, pThis->m18, 0x193, 0, 0);
        } else if (id == 4) {
            fn_801D6BA8(pThis->mp1C, 0x194, 0, pThis->m18, 0x194, 0, 0);
        } else if (id == 0xE) {
            fn_801D6BA8(pThis->mp1C, 0x195, 0, pThis->m18, 0x195, 0, 0);
        } else if (id == 7) {
            fn_801D6BA8(pThis->mp1C, 0x196, 0, pThis->m18, 0x196, 0, 0);
        } else if (id == 0xA) {
            fn_801D6BA8(pThis->mp1C, 0x197, 0, pThis->m18, 0x197, 0, 0);
        } else if (id == 0xB) {
            fn_801D6BA8(pThis->mp1C, 0x198, 0, pThis->m18, 0x198, 0, 0);
        }
    } else {
        fn_801D6BA8(pThis->mp1C, arg, 0, pThis->m18, arg, 0, 0);
    }
}

extern "C" const char* lbl_804C1E60;
extern "C" const char* lbl_804C1E64;

extern "C" void fn_801DE958(RPSysLytPlayerSelect* pThis, s32 idx, s32 a,
                            s32 b) {
    s32 inv = 0x1D - idx;
    RPSysLytAnmObj* pAnm;

    if (b == 0) {
        if (a != 0) {
            f32 frame = ((RPAnmView*)pThis->mAnmObjs[inv])->m14;
            if (frame > pThis->mAnmObjs[inv]->getFrameMax() - 2.0f) {
                goto body;
            }
        }
        if (a != 0) {
            return;
        }
        if (((RPAnmView*)pThis->mAnmObjs[inv])->m14 < 1.0f) {
            goto body;
        }
        return;
    }
body:
    const char* names[2] = {lbl_804C1E60, lbl_804C1E64};
    nw4r::lyt::Pane* pPane = pThis->mpLayout->findPane(names[idx]);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[3 - idx], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[15 - idx], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[inv], pPane, true);
    RPSysLayout::forceBindAnmObjToPane(pThis->mAnmObjs[inv], pPane, true);

    if (b != 0) {
        if (a != 0) {
            RPAnmView* pAnm = (RPAnmView*)pThis->mAnmObjs[inv];
            pAnm->m14 = (f32)pAnm->m8;
            pAnm->m5 = 0;
            pAnm->m6 = 1;
            ((RPAnmView*)pThis->mAnmObjs[inv])->m10 = -1.0f;
            pThis->mAnmObjs[0x1B - idx]->play(-1);
        } else {
            pAnm = pThis->mAnmObjs[inv];
            pAnm->play((s16)(pAnm->getFrameMax() - 1.0f));
            ((RPAnmView*)pThis->mAnmObjs[inv])->m10 = 1.0f;
        }
    } else {
        if (a != 0) {
            pAnm = pThis->mAnmObjs[inv];
            pAnm->play((s16)(pAnm->getFrameMax() - 1.0f));
            ((RPAnmView*)pThis->mAnmObjs[inv])->m10 = -1.0f;
            pThis->mAnmObjs[0x1B - idx]->play(-1);
        } else {
            RPAnmView* pAnm = (RPAnmView*)pThis->mAnmObjs[inv];
            pAnm->m14 = (f32)pAnm->m8;
            pAnm->m5 = 0;
            pAnm->m6 = 1;
            ((RPAnmView*)pThis->mAnmObjs[inv])->m10 = 1.0f;
        }
    }
    ((s32*)((u8*)pThis + 8))[4 - idx] = 0;
}
