#include <Pack/RPSports/RPSportsCommon.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysLayout.h>

#include <nw4r/lyt.h>

#include <cstdio>

extern "C" {
// Extern Functions
void fn_801FFC74(void* pArg);

// Extern Data
RPSportsBaseScene* lbl_804BF730;

//! Layout resource and pane names loaded by this unit
const char lbl_803839A8[];
}

/**
 * @brief Entry of the table handled by fn_801CCB70 and neighbours
 */
struct Unk801CCB70Entry {
    u8 isValid;    // at 0x0
    u8 pad_01[3];  // at 0x1
    u32 value;     // at 0x4
};

/**
 * @brief Table of entries, indexed directly
 */
struct Unk801CCB70Table {
    // total size: 0x40
    Unk801CCB70Entry entries[8]; // at 0x0
};

/**
 * @brief Pair of animations of one player
 */
struct Unk801CCC00AnmPair {
    RPSysLytAnmObj* mpAnmObjs[2]; // at 0x0, [0] off, [1] on
};

/**
 * @brief Object holding a layout, operated on by this unit
 */
struct Unk801CCC00 {
    // total size: 0x78
    u8 unk00[0x4];                   // at 0x0
    u8 mUnk04;                       // at 0x4
    u8 unk05[0xC - 0x5];             // at 0x5
    RPSysLayout* pLayout;            // at 0xC
    RPSysLytAnmObj* pInAnmObj;       // at 0x10
    RPSysLytAnmObj* pOutAnmObj;      // at 0x14
    u32 state;                       // at 0x18
    nw4r::lyt::Pane* pPanes[4];      // at 0x1C
    nw4r::lyt::Pane* pStrapPane;     // at 0x2C
    Unk801CCC00AnmPair anmPairs[4];  // at 0x30
    s32 mAnmStates[4];              // at 0x50, animation applied per pane
    RPSysLytTextBox* pNameTextBox;   // at 0x60
    u32 field_64;                    // at 0x64
    RPSysLytPicture* pBasePicture;   // at 0x68
    u8 field_6C;                     // at 0x6C
    u8 unk6D[0x3];                  // at 0x6D
    s32 field_70;                    // at 0x70
    u8 field_74;                     // at 0x74
    u8 unk75[0x3];                  // at 0x75
};

/**
 * @brief Object with a one-byte field set by fn_801CD374
 */
struct Unk801CD374 {
    u8 pad_00[0x4]; // at 0x0
    u8 field_04;    // at 0x4
};

extern "C" s32 lbl_804BF6E8;
extern "C" void* lbl_804BF740;

extern "C" s32 fn_801F93C4(void* pObj, s32 arg);
extern "C" s32 fn_801F9410(void* pObj);
extern "C" s32 fn_801F9404(void* pObj);
extern "C" void* fn_801F9390(void* pObj, s32 arg);
extern "C" s32 fn_801F8534(void* pObj);
extern "C" s32 fn_801F84C0(void* pObj);
extern "C" void fn_801FF9D0(void* pObj, void* pPane, f32 f1, f32 f2,
                            bool flag);
extern "C" void fn_801FF988(void* pObj);
extern "C" void fn_801FF94C(void* pObj, s32 arg);
extern "C" void fn_801FF958(void* pObj, s32 arg);
extern "C" s32 fn_801FF9B0(void* pObj);
extern "C" s32 fn_801FF9A0(void* pObj);
extern "C" void fn_801D19DC(void* pObj, s32 arg);
extern "C" s32 fn_801D1948(void* pObj);
extern "C" void fn_801EE518(void* pObj, s32 arg);


/**
 * @brief Always succeeds
 */
extern "C" bool fn_801CD37C() {
    return TRUE;
}

/**
 * @brief Stores the given byte in the object
 *
 * @param pObj Object to update
 * @param value Value to store
 */
extern "C" void fn_801CD374(Unk801CD374* pObj, u8 value) {
    pObj->field_04 = value;
}

/**
 * @brief Unused
 */
extern "C" void fn_801CD370() {}

/**
 * @brief Unused
 */
extern "C" void fn_801CD36C() {}

/**
 * @brief Unused
 */
extern "C" void fn_801CD368() {}

/**
 * @brief Creates the layout of the object and finds its panes
 *
 * @param pObj Object to initialize
 * @param pAccessor Layout resource accessor
 * @param param Unknown value stored in the object
 */
extern "C" void fn_801CD248(Unk801CCC00* pObj, RPSysLytResAccessor* pAccessor,
                            u32 param) {
    char name[0x40];

    pObj->field_64 = param;
    pObj->pLayout = RPSysLayout::create(NULL, pAccessor, lbl_803839A8 + 0x40);
    pObj->pInAnmObj = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                                  lbl_803839A8 + 0x5C);
    pObj->pOutAnmObj = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                                   lbl_803839A8 + 0x7E);
    pObj->pStrapPane = pObj->pLayout->findPane(lbl_803839A8 + 0xA1);

    for (s32 i = 0; i < 4; i++) {
        sprintf(name, lbl_803839A8 + 0xAC, i + 1);
        pObj->pPanes[i] = pObj->pLayout->findPane(name);
        pObj->anmPairs[i].mpAnmObjs[0] =
            pObj->pLayout->createAnmObj(NULL, pAccessor, lbl_803839A8 + 0xB8);
        pObj->anmPairs[i].mpAnmObjs[1] =
            pObj->pLayout->createAnmObj(NULL, pAccessor, lbl_803839A8 + 0xDE);
    }

    pObj->pBasePicture = pObj->pLayout->findPicture(lbl_803839A8 + 0x103);
    pObj->pNameTextBox = pObj->pLayout->findTextBox(lbl_803839A8 + 0x10D);
}

/**
 * @brief Resets the layout and the state of the object
 *
 * @param pObj Object to reset
 */
extern "C" void fn_801CD1D4(Unk801CCC00* pObj) {
    pObj->pLayout->reset();
    pObj->pLayout->unbindAllAnmObj();
    pObj->state = 0;
    pObj->mAnmStates[3] = -1;
    pObj->mAnmStates[2] = -1;
    pObj->mAnmStates[1] = -1;
    pObj->mAnmStates[0] = -1;
    fn_801FFC74(lbl_804BF730->unk7C);
    pObj->field_6C = 0;
    pObj->field_70 = 0;
    pObj->field_74 = 0;
}

/**
 * @brief Runs the player select state machine of this layout
 *
 * @param pObj Object holding the layout
 * @param pArg Player/controller data
 */
// TODO(fork): 99.78% registers: the loop and the audio address materialization
// now match; left are the saved-register numbers of the two audio names
// (r24/r25 here, r25/r26 retail), pAnim (r22 here, r25 retail) and the tail
// message argument b (r23 here, r29 retail).
extern "C" void fn_801CCC18(Unk801CCC00* pObj, const s32* pArg) {
    if ((pObj->state == 1 || pObj->state == 2) && pObj->field_74 == 0 &&
        (lbl_804BF6E8 == 1 || pArg[0xC] > 0x1E)) {
        u32 remote = 0;
        s32 dev = fn_801F93C4(lbl_804BF740, pArg[0]);

        if (dev == 0) {
            remote = 1;
        }
        if (dev == 1) {
            remote = 2;
        }
        if (dev == 2) {
            remote = 4;
        }
        if (dev == 3) {
            remote = 8;
        }

        {
            const char* pName = lbl_803839A8;
            RPSndAudioMgr::instance()->startSystemSeWithRemote(pName, remote);
        }
        {
            const char* pName = lbl_803839A8 + 0x15;
            RPSndAudioMgr::instance()->startSystemSeWithRemote(pName, remote);
        }

        pObj->field_74 = 1;
    }

    switch (pObj->state) {
    case 0:
        if (pObj->mUnk04 != 0) {
            pObj->field_74 = 0;
            pObj->pLayout->unbindAllAnmObj();
            pObj->pLayout->bindAnmObj(pObj->pInAnmObj);
            pObj->pInAnmObj->restart();
            pObj->mAnmStates[3] = -1;
            pObj->mAnmStates[2] = -1;
            pObj->mAnmStates[1] = -1;
            pObj->mAnmStates[0] = -1;
            pObj->state = 1;
            pObj->pBasePicture->applyPlayerColor(pArg[0]);

            if (lbl_804BF6E8 == 1 && fn_801F9410(lbl_804BF740) == 1) {
                pObj->field_6C = 1;
            } else {
                pObj->field_6C = 0;
            }

            pObj->field_70 = 0;

            if (pObj->field_6C == 0) {
                void* pAnim = lbl_804BF730->unk7C;
                fn_801FF9D0(pAnim,
                            pObj->pLayout->findPane(lbl_803839A8 + 0x2F),
                            0.0f, 0.0f, true);
            }
        }
        break;

    case 1:
        if (pObj->pInAnmObj->isFinished()) {
            pObj->state = 2;
            fn_801D19DC(lbl_804BF730->unk98, pArg[0]);
        }
        break;

    case 2:
        fn_801FF988(lbl_804BF730->unk7C);

        if (!fn_801D1948(lbl_804BF730->unk98)) {
            fn_801FF94C(lbl_804BF730->unk7C, 0);
            fn_801EE518(lbl_804BF730, 0);
        } else {
            pObj->field_70++;
            fn_801FF94C(lbl_804BF730->unk7C, 1);
            fn_801EE518(lbl_804BF730, 1);
            fn_801FF958(lbl_804BF730->unk7C, pArg[0]);

            bool done = false;

            if (pObj->field_6C == 0 &&
                fn_801FF9B0(lbl_804BF730->unk7C) != 0) {
                done = true;
            }
            if (pObj->field_6C != 0 && pObj->field_70 > 0x66) {
                done = true;
            }

            if (done) {
                pObj->pLayout->unbindAllAnmObj();
                pObj->pLayout->bindAnmObj(pObj->pOutAnmObj);
                pObj->pOutAnmObj->restart();
                pObj->mAnmStates[3] = -1;
                pObj->mAnmStates[2] = -1;
                pObj->mAnmStates[1] = -1;
                pObj->mAnmStates[0] = -1;
                pObj->state = 3;
            }
        }
        break;

    case 3:
        if (pObj->pOutAnmObj->isFinished()) {
            if (fn_801FF9A0(lbl_804BF730->unk7C)) {
                pObj->state = 0;
            }
        }
        break;
    }

    for (s32 i = 0; i < 4; i++) {
        bool active = false;
        s32 old = fn_801F93C4(lbl_804BF740, pArg[0]);

        if (i == EGG::CoreControllerMgr::instance()
                     ->getNthController(old)
                     ->getChannelID()) {
            active = true;
        }

        old = pObj->mAnmStates[i];

        if ((s32)active != old) {
            if (old >= 0) {
                RPSysLayout::unbindAnmObjToPane(
                    pObj->anmPairs[i].mpAnmObjs[old],
                    pObj->pPanes[i], true);
            }

            RPSysLayout::bindAnmObjToPane(
                pObj->anmPairs[i].mpAnmObjs[active], pObj->pPanes[i], true);
            pObj->anmPairs[i].mpAnmObjs[active]->restart();
            pObj->mAnmStates[i] = active;
        }
    }

    bool visible = false;
    void* pSys = lbl_804BF740;
    s32 max = fn_801F9410(pSys);
    s32 cur = fn_801F9404(pSys);
    if (cur < max) {
        visible = true;
    }
    pObj->pStrapPane->SetVisible(visible);

    void* p = fn_801F9390(lbl_804BF740, pArg[0]);
    fn_801F8534(p);
    s32 b = fn_801F84C0(p);
    s32 a = fn_801F8534(p);
    pObj->pNameTextBox->setMessage(
        (RPSysMessage*)pObj->field_64, 0x5A51, 0, 2, a, b);

    pObj->pLayout->calc();
}

/**
 * @brief Draws the associated layout
 *
 * @param pObj Object holding the layout
 */
extern "C" void fn_801CCC10(Unk801CCC00* pObj) {
    pObj->pLayout->draw();
}

/**
 * @brief Tests whether the object is in its idle state
 *
 * @param pObj Object to test
 */
extern "C" bool fn_801CCC00(Unk801CCC00* pObj) {
    return pObj->state == 0;
}

/**
 * @brief Clears every entry of the table
 *
 * @param pTable Table of entries
 */
extern "C" void fn_801CCBB8(Unk801CCB70Table* pTable) {
    for (u32 i = 0; i < 8; i++) {
        pTable->entries[i].isValid = FALSE;
        pTable->entries[i].value = 0;
    }
}

/**
 * @brief Sets the value of the given table entry
 *
 * @param pTable Table of entries
 * @param idx Entry index
 * @param value Value to store
 */
extern "C" void fn_801CCBA0(Unk801CCB70Table* pTable, u32 idx, u32 value) {
    pTable->entries[idx].isValid = TRUE;
    pTable->entries[idx].value = value;
}

/**
 * @brief Tests whether the given table entry is used
 *
 * @param pTable Table of entries
 * @param idx Entry index
 */
extern "C" u8 fn_801CCB94(Unk801CCB70Table* pTable, u32 idx) {
    return pTable->entries[idx].isValid;
}

/**
 * @brief Gets the value of the given table entry
 *
 * @param pTable Table of entries
 * @param idx Entry index
 * @return Entry value, or -1 when the entry is unused
 */
extern "C" s32 fn_801CCB70(Unk801CCB70Table* pTable, u32 idx) {
    if (!pTable->entries[idx].isValid) {
        return -1;
    }

    return pTable->entries[idx].value;
}
