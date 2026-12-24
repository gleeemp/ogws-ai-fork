#include <cstdio>

#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPKernel/RPSysStringUtility.h>

#include <egg/core.h>

#include <Pack/RPKernel/RPSysEffectBase.h>
#include <nw4r/math.h>

#include <Pack/RPSports/RPGolScene/RPGolWind.h>

extern "C" f32 fn_802BB508(RPGolWindParams* pThis);

/**
 * @brief Animation controller, as seen by this unit
 */
struct RPSysFrameCtrlView {
    u8 mPlayMode;    // offset 0x0, size 0x1
    u8 mFlags;       // offset 0x1, size 0x1
    s16 mIsEnabled;  // offset 0x2, size 0x2
    s16 mStartFrame; // offset 0x4, size 0x2
    s16 mEndFrame;   // offset 0x6, size 0x2
    s16 mLoopFrame;  // offset 0x8, size 0x2
    f32 mUpdateRate; // offset 0xC, size 0x4
    f32 mFrame;      // offset 0x10, size 0x4
};

/**
 * @brief Layout animation object, as seen by this unit
 */
struct RPSysLytAnmObjView {
    u8 pad_00[0x4];           // offset 0x0, size 0x4
    RPSysFrameCtrlView mCtrl; // offset 0x4, size 0x14
};

/**
 * @brief Object operated on by the lie/pin unit
 */
struct Unk802BF4F8 {
    // total size: 0x38
    u8 pad_00[4];                   // at 0x0
    u8 field_0x04;                  // at 0x4
    u8 pad_05[7];                   // at 0x5
    RPSysLayout* pLayout;           // at 0xC
    s32 field_0x10;                 // at 0x10
    RPSysLytAnmObj* pAnm[3];        // at 0x14: 0 in, 1 out, 2 try again
    RPSysMessage* pMessage;         // at 0x20
    RPSysLytTextBox* pTxtLie00;     // at 0x24
    RPSysLytTextBox* pTxtLie01;     // at 0x28
    RPSysLytTextBox* pTxtPin00;     // at 0x2C
    RPSysLytTextBox* pTxtPin01;     // at 0x30
    nw4r::lyt::Pane* pPaneTryAgain; // at 0x34
};

/**
 * @brief Object operated on by the give-up unit
 */
struct Unk802BFA10 {
    // total size: 0x34
    u8 pad_00[0x4];                 // at 0x0
    u8 field_0x04;                  // at 0x4
    u8 pad_05[0x7];                 // at 0x5
    RPSysLayout* pLayout;           // at 0xC
    s32 field_0x10;                 // at 0x10
    RPSysLytAnmObj* pAnm;           // at 0x14
    RPSysMessage* pMessage;         // at 0x18
    RPSysLytTextBox* pTxtGiveUp00;  // at 0x1C
    RPSysLytTextBox* pTxtGiveUp01;  // at 0x20
    RPSysLytTextBox* pTxtGiveUp02;  // at 0x24
    RPSysLytTextBox* pTxtScore00;   // at 0x28
    RPSysLytTextBox* pTxtScore01;   // at 0x2C
    RPSysLytTextBox* pTxtScore02;   // at 0x30
};

/**
 * @brief Object passed to the give-up unit's functions
 */
struct Unk802BFC08 {
    u8 pad_00[0x74];  // at 0x0
    s32 field_0x74;   // at 0x74
};

/**
 * @brief Score data, as seen by the result unit
 */
struct Unk802BFCF4Arg {
    u8 pad_00[0x70];   // offset 0x0, size 0x70
    s32 field_0x70;    // offset 0x70, size 0x4
};

/**
 * @brief Layout object operated on by the result unit
 */
struct Unk802BFCDC {
    u8 pad_00[0x4];                // offset 0x0, size 0x4
    u8 field_0x04;                 // offset 0x4, size 0x1
    u8 pad_05[0x7];                // offset 0x5, size 0x7
    RPSysLayout* pLayout;          // offset 0xC, size 0x4
    s32 field_0x10;                // offset 0x10, size 0x4
    RPSysLytAnmObj* pAnmObj;       // offset 0x14, size 0x4
    RPSysMessage* pMessage;        // offset 0x18, size 0x4
    RPSysLytTextBox* pTextBox0;    // offset 0x1C, size 0x4
    RPSysLytTextBox* pTextBox1;    // offset 0x20, size 0x4
    RPSysLytTextBox* pTextBox2;    // offset 0x24, size 0x4
};

/**
 * @brief Score data, as seen by the two-animation unit
 */
struct Unk802BFF60Arg {
    u8 pad_00[0x6C]; // offset 0x0, size 0x6C
    s32 field_0x6C;  // offset 0x6C, size 0x4
};

/**
 * @brief Layout object operated on by the two-animation unit
 */
struct Unk802BFF48 {
    u8 pad_00[0x4];                // offset 0x0, size 0x4
    u8 field_0x04;                 // offset 0x4, size 0x1
    u8 pad_05[0x7];                // offset 0x5, size 0x7
    RPSysLayout* pLayout;          // offset 0xC, size 0x4
    s32 field_0x10;                // offset 0x10, size 0x4
    RPSysLytAnmObj* pAnmObj0;      // offset 0x14, size 0x4
    RPSysLytAnmObj* pAnmObj1;      // offset 0x18, size 0x4
    RPSysMessage* pMessage;        // offset 0x1C, size 0x4
    RPSysLytTextBox* pTextBox0;    // offset 0x20, size 0x4
    RPSysLytTextBox* pTextBox1;    // offset 0x24, size 0x4
    RPSysLytTextBox* pTextBox2;    // offset 0x28, size 0x4
};

/**
 * @brief Score data, as seen by the rank unit
 */
struct Unk802C024CArg {
    u8 pad_00[0x64]; // offset 0x0, size 0x64
    s32 field_0x64;  // offset 0x64, size 0x4
};

/**
 * @brief Layout object operated on by the rank unit
 */
struct Unk802C0234 {
    u8 pad_00[0x4];             // offset 0x0, size 0x4
    u8 field_0x04;              // offset 0x4, size 0x1
    u8 pad_05[0x7];             // offset 0x5, size 0x7
    RPSysLayout* pLayout;       // offset 0xC, size 0x4
    s32 field_0x10;             // offset 0x10, size 0x4
    RPSysLytAnmObj* pAnmObj;    // offset 0x14, size 0x4
    RPSysMessage* pMessage;     // offset 0x18, size 0x4
    RPSysLytTextBox* pTextBox0; // offset 0x1C, size 0x4
    RPSysLytTextBox* pTextBox1; // offset 0x20, size 0x4
};

/**
 * @brief One layout slot of the object handled by the slot unit
 */
struct Unk802C04F0Entry {
    RPSysLayout* pLayout;    // at 0x0
    RPSysLytTextBox* pTxt[3]; // at 0x4
    RPSysLytAnmObj* pAnm;     // at 0x10
};

/**
 * @brief Object handled by the slot unit
 */
struct Unk802C04F0 {
    u8 pad_00[0x4];              // at 0x0
    u8 field_0x04;               // at 0x4
    u8 pad_05[0x3];              // at 0x5
    u32 field_0x08;              // at 0x8
    Unk802C04F0Entry entries[4]; // at 0xC
    s32 field_0x5C;              // at 0x5C
    RPSysMessage* pMessage;      // at 0x60
    s32 mIndex;                  // at 0x64
};

/**
 * @brief Object passed to the selected-slot unit's update function
 */
struct Unk802C0518 {
    u8 pad_00[0x58];  // at 0x0
    s32 field_0x58;   // at 0x58
};

/**
 * @brief Score data, as seen by the two-score unit
 */
struct Unk802C0978Arg {
    u8 pad_00[0x5C]; // offset 0x0, size 0x5C
    s32 field_0x5C;  // offset 0x5C, size 0x4
    s32 field_0x60;  // offset 0x60, size 0x4
};

/**
 * @brief Layout object operated on by the two-score unit
 */
struct Unk802C0960 {
    u8 pad_00[0x4];             // offset 0x0, size 0x4
    u8 field_0x04;              // offset 0x4, size 0x1
    u8 pad_05[0x7];             // offset 0x5, size 0x7
    RPSysLayout* pLayout;       // offset 0xC, size 0x4
    s32 field_0x10;             // offset 0x10, size 0x4
    RPSysLytAnmObj* pAnmObj0;   // offset 0x14, size 0x4
    RPSysLytAnmObj* pAnmObj1;   // offset 0x18, size 0x4
    RPSysMessage* pMessage;     // offset 0x1C, size 0x4
    RPSysLytTextBox* pTextBox0; // offset 0x20, size 0x4
    RPSysLytTextBox* pTextBox1; // offset 0x24, size 0x4
};

/**
 * @brief Creates the layout of the object
 *
 * @param pObj Unknown object
 * @param pAccessor Layout resource accessor
 * @param pMessage Message holder
 */
extern "C" void fn_802C0B8C(Unk802C0960* pObj,
                            RPSysLytResAccessor* pAccessor,
                            RPSysMessage* pMessage) {
    pObj->pMessage = pMessage;

    pObj->pLayout = RPSysLayout::create(NULL, pAccessor, "glfHoleDemo_00.brlyt");
    pObj->pAnmObj0 =
        pObj->pLayout->createAnmObj(NULL, pAccessor, "glfHoleDemo_00_in_00.brlan");
    pObj->pAnmObj1 =
        pObj->pLayout->createAnmObj(NULL, pAccessor, "glfHoleDemo_00_out_00.brlan");
    pObj->pTextBox0 = pObj->pLayout->findTextBox("T_hole_00");
    pObj->pTextBox1 = pObj->pLayout->findTextBox("T_hole_01");
    pObj->field_0x10 = 0;
}

/**
 * @brief Resets the associated layout
 *
 * @param pObj Unknown object
 */
extern "C" void fn_802C0B4C(Unk802C0960* pObj) {
    pObj->pLayout->reset();
    pObj->pLayout->unbindAllAnmObj();
    pObj->field_0x10 = 0;
}

/**
 * @brief Plays the animations of the object and updates its text
 *
 * @param pObj Unknown object
 * @param pArg Score data
 */
extern "C" void fn_802C0978(Unk802C0960* pObj, const Unk802C0978Arg* pArg) {
    wchar_t buf0[0x20];
    wchar_t buf1[0x20];

    if (pObj->field_0x10 == 0 || pObj->field_0x10 == 3) {
        if (pObj->field_0x04 != 0) {
            RPSysLytAnmObjView* pAnmObjView;

            pObj->pLayout->unbindAllAnmObj();
            pObj->pLayout->bindAnmObj(pObj->pAnmObj0);

            pAnmObjView = (RPSysLytAnmObjView*)pObj->pAnmObj0;
            pAnmObjView->mCtrl.mFrame = pAnmObjView->mCtrl.mStartFrame;
            pAnmObjView->mCtrl.mFlags = 0;
            pAnmObjView->mCtrl.mIsEnabled = 1;

            pObj->field_0x10 = 1;
        }
    }

    if ((u32)(pObj->field_0x10 - 1) <= 1) {
        if (pObj->field_0x04 == 0) {
            RPSysLytAnmObjView* pAnmObjView;

            pObj->pLayout->unbindAllAnmObj();
            pObj->pLayout->bindAnmObj(pObj->pAnmObj1);

            pAnmObjView = (RPSysLytAnmObjView*)pObj->pAnmObj1;
            pAnmObjView->mCtrl.mFrame = pAnmObjView->mCtrl.mStartFrame;
            pAnmObjView->mCtrl.mFlags = 0;
            pAnmObjView->mCtrl.mIsEnabled = 1;

            pObj->field_0x10 = 3;
        }
    }

    if (pObj->field_0x10 == 1) {
        RPSysLytAnmObjView* pAnmObjView = (RPSysLytAnmObjView*)pObj->pAnmObj0;

        if (pAnmObjView->mCtrl.mFlags & 1) {
            pObj->field_0x10 = 2;
        }
    }

    if (pObj->field_0x10 == 3) {
        RPSysLytAnmObjView* pAnmObjView = (RPSysLytAnmObjView*)pObj->pAnmObj1;

        if (pAnmObjView->mCtrl.mFlags & 1) {
            pObj->field_0x10 = 0;
        }
    }

    RPSysStringUtility::GetStringHalfSizeNumber(pArg->field_0x5C, buf0, 0x20);
    RPSysStringUtility::GetStringHalfSizeNumber(pArg->field_0x60, buf1, 0x20);

    pObj->pTextBox0->setMessage(pObj->pMessage, 0x5A46, 0, 2, buf0, buf1);
    pObj->pTextBox1->setMessage(pObj->pMessage, 0x5A46, 0, 2, buf0, buf1);

    pObj->pLayout->calc();
}

/**
 * @brief Draws the associated layout
 *
 * @param pObj Unknown object
 */
extern "C" void fn_802C0970(Unk802C0960* pObj) {
    pObj->pLayout->draw();
}

/**
 * @brief Tests whether the layout of the object is idle
 *
 * @param pObj Unknown object
 */
extern "C" BOOL fn_802C0960(Unk802C0960* pObj) {
    return pObj->field_0x10 == 0;
}

/**
 * @brief Creates the layout, text boxes and animations of every slot
 *
 * @param pObj Object
 * @param pAccessor Layout resource accessor
 * @param pMessage Message object
 */
extern "C" void fn_802C087C(Unk802C04F0* pObj, RPSysLytResAccessor* pAccessor,
                            RPSysMessage* pMessage) {
    char buf[0xFC];

    pObj->pMessage = pMessage;

    for (s32 i = 0; i < 4; i++) {
        Unk802C04F0Entry* pEntry = &pObj->entries[i];

        sprintf(buf, "glfHoleOutText_%02d.brlyt", i);
        pEntry->pLayout = RPSysLayout::create(NULL, pAccessor, buf);

        for (s32 j = 0; j < 3; j++) {
            sprintf(buf, "T_holeOut_%02d", j);
            pEntry->pTxt[j] = pEntry->pLayout->findTextBox(buf);
        }

        sprintf(buf, "glfHoleOutText_%02d_holeOut_00.brlan", i);
        pEntry->pAnm = pEntry->pLayout->createAnmObj(NULL, pAccessor, buf);
    }

    pObj->field_0x5C = 0;
}

/**
 * @brief Resets every layout slot and clears the object's state
 *
 * @param pObj Object
 */
extern "C" void fn_802C0810(Unk802C04F0* pObj) {
    Unk802C04F0Entry* pEntry = pObj->entries;

    for (s32 i = 0; i < 4; i++, pEntry++) {
        pEntry->pLayout->reset();
        pEntry->pLayout->unbindAllAnmObj();
    }

    pObj->field_0x5C = 0;
    pObj->mIndex = 0;
}

// TODO(fork): 99.76% registers: the count n (a named local) and the strength-reduced walker over
// pEntry->pTxt (a compiler temporary) take r26/r27 the other way round - retail holds n in r26 and
// the walker in r27, and all 190 instructions are otherwise identical. The colour order is the
// value's number: this compiler numbers the function's own locals below every temporary and colours
// in descending order, so no placement of n can colour it before the walker's temporary. Earlier batches
// swept 64 spellings of the n block, the loop and the flag, all eight differences or worse; another batch
// added n declared first, after the entry and as u32, a named count, and the walker typed as a named
// pTxt pointer, which does reach retail's pair but rewrites the entry base too (97.6). What is left
// is a spelling in which the count is an inlined helper's local.
/**
 * @brief Updates the selected layout slot, its text boxes and its effect
 *
 * @param pObj Object
 * @param pOther Object holding the state to display
 */
extern "C" void fn_802C0518(Unk802C04F0* pObj, Unk802C0518* pOther) {
    const u32 tbl[8] = {0, 0, 0, 0, 1, 2, 2, 2};

    s32 idx;
    if (pOther->field_0x58 >= 0x3E8) {
        s32 i = pOther->field_0x58 - 0x3E8;
        idx = tbl[i];
    } else {
        idx = 3;
    }

    Unk802C04F0Entry* pEntry = &pObj->entries[idx];
    pObj->mIndex = idx;

    bool flag = false;
    if ((pObj->field_0x5C == 0 || pObj->field_0x5C == 3) &&
        pObj->field_0x04 != 0) {
        pEntry->pLayout->unbindAllAnmObj();
        pEntry->pLayout->bindAnmObj(pEntry->pAnm);
        pEntry->pAnm->restart();
        pObj->field_0x5C = 1;
        flag = true;
    }

    if ((u32)(pObj->field_0x5C - 1) <= 1 && pObj->field_0x04 == 0) {
        pObj->field_0x5C = 0;
    }

    if (pObj->field_0x5C == 1 && pEntry->pAnm->isFinished()) {
        pObj->field_0x5C = 0;
    }

    s32 n = 8;
    if (pOther->field_0x58 >= 0x3E8) {
        n = pOther->field_0x58 - 0x3E8;
    }

    wchar_t buf[0x20];

    for (s32 j = 0; j < 3; j++) {
        if (n == 8) {
            RPSysStringUtility::GetStringHalfSizeNumber(pOther->field_0x58, buf,
                                                        0x20, true);
            pEntry->pTxt[j]->setText(buf, 0);
        } else {
            pEntry->pTxt[j]->setMessage(pObj->pMessage, 0x5A6E, n, 0);
        }
    }

    pEntry->pLayout->calc();

    if (flag) {
        const char* pName = NULL;

        if (pOther->field_0x58 == 0x3E9) {
            pName = "Gol_2d_albat";
        }
        if (pOther->field_0x58 == 0x3EA) {
            pName = "Gol_2d_eagle";
        }
        if (pOther->field_0x58 == 0x3EB) {
            pName = "Gol_2d_birdie";
        }

        if (pName != NULL) {
            nw4r::math::MTX34 mtx = pEntry->pTxt[0]->GetGlobalMtx();
            RPSysEffect effect(pName, pObj->field_0x08, 0);

            effect.create();
            effect.setPos(
                nw4r::math::VEC3(mtx.m[0][3], mtx.m[1][3], mtx.m[2][3]));
            effect.update();
        }
    }
}

/**
 * @brief Unused
 */
extern "C" void fn_802C0514() {}

/**
 * @brief Draws the layout selected by the object's index
 *
 * @param pObj Object
 */
extern "C" void fn_802C0500(Unk802C04F0* pObj) {
    RPSysLayout* pLayout =
        *(RPSysLayout**)((u8*)pObj + 0xC + pObj->mIndex * 0x14);

    pLayout->draw();
}

/**
 * @brief Tests whether the pointer at 0x5C of the object is null
 *
 * @param pObj Object
 */
extern "C" BOOL fn_802C04F0(Unk802C04F0* pObj) {
    return pObj->field_0x5C == 0;
}

/**
 * @brief Creates the layout of the object
 *
 * @param pObj Unknown object
 * @param pAccessor Layout resource accessor
 * @param pMessage Message holder
 */
extern "C" void fn_802C045C(Unk802C0234* pObj,
                            RPSysLytResAccessor* pAccessor,
                            RPSysMessage* pMessage) {
    pObj->pMessage = pMessage;

    pObj->pLayout = RPSysLayout::create(NULL, pAccessor, "glfTargetPoint_00.brlyt");
    pObj->pAnmObj =
        pObj->pLayout->createAnmObj(NULL, pAccessor, "glfTargetPoint_00_point_00.brlan");
    pObj->pTextBox0 = pObj->pLayout->findTextBox("T_point_01");
    pObj->pTextBox1 = pObj->pLayout->findTextBox("T_point_00");
    pObj->field_0x10 = 0;
}

/**
 * @brief Resets the associated layout
 *
 * @param pObj Unknown object
 */
extern "C" void fn_802C041C(Unk802C0234* pObj) {
    pObj->pLayout->reset();
    pObj->pLayout->unbindAllAnmObj();
    pObj->field_0x10 = 0;
}

/**
 * @brief Updates the text of the object
 *
 * @param pObj Unknown object
 * @param pArg Score data
 */
extern "C" void fn_802C024C(Unk802C0234* pObj, const Unk802C024CArg* pArg) {
    if (pObj->field_0x10 == 0 || pObj->field_0x10 == 3) {
        if (pObj->field_0x04 != 0) {
            RPSysLytAnmObjView* pAnmObjView;

            pObj->pLayout->unbindAllAnmObj();
            pObj->pLayout->bindAnmObj(pObj->pAnmObj);

            pAnmObjView = (RPSysLytAnmObjView*)pObj->pAnmObj;
            pAnmObjView->mCtrl.mFrame = pAnmObjView->mCtrl.mStartFrame;
            pAnmObjView->mCtrl.mFlags = 0;
            pAnmObjView->mCtrl.mIsEnabled = 1;

            pObj->field_0x10 = 1;
        }
    }

    if ((u32)(pObj->field_0x10 - 1) <= 1) {
        if (pObj->field_0x04 == 0) {
            pObj->field_0x10 = 0;
        }
    }

    if (pObj->field_0x10 == 1) {
        RPSysLytAnmObjView* pAnmObjView = (RPSysLytAnmObjView*)pObj->pAnmObj;

        if (pAnmObjView->mCtrl.mFlags & 1) {
            pObj->field_0x10 = 0;
        }
    }

    s32 idx = -1;

    if (pArg->field_0x64 == 0) {
        idx = 0;
    }

    if (pArg->field_0x64 == 0xA) {
        idx = 1;
    }

    if (pArg->field_0x64 == 0x19) {
        idx = 2;
    }

    if (pArg->field_0x64 == 0x32) {
        idx = 3;
    }

    if (pArg->field_0x64 == 0x64) {
        idx = 4;
    }

    if (pArg->field_0x64 == 0x4B) {
        idx = 5;
    }

    u32 colors[6] = {0, 1, 1, 1, 2, 1};

    pObj->pTextBox0->setMessage(pObj->pMessage, 0x5B69, idx, 0);
    pObj->pTextBox1->setMessage(pObj->pMessage, 0x5B69, idx, 0);

    pObj->pLayout->changeFontColor(pObj->pTextBox1, colors[idx]);

    pObj->pLayout->calc();
}

/**
 * @brief Draws the associated layout
 *
 * @param pObj Unknown object
 */
extern "C" void fn_802C0244(Unk802C0234* pObj) {
    pObj->pLayout->draw();
}

/**
 * @brief Tests whether the layout of the object is idle
 *
 * @param pObj Unknown object
 */
extern "C" BOOL fn_802C0234(Unk802C0234* pObj) {
    return pObj->field_0x10 == 0;
}

/**
 * @brief Creates the layout of the object
 *
 * @param pObj Unknown object
 * @param pAccessor Layout resource accessor
 * @param pMessage Message holder
 */
extern "C" void fn_802C0178(Unk802BFF48* pObj,
                            RPSysLytResAccessor* pAccessor,
                            RPSysMessage* pMessage) {
    pObj->pMessage = pMessage;

    pObj->pLayout = RPSysLayout::create(NULL, pAccessor, "glfShotNumber_00.brlyt");
    pObj->pAnmObj0 =
        pObj->pLayout->createAnmObj(NULL, pAccessor, "glfShotNumber_00_in_00.brlan");
    pObj->pAnmObj1 =
        pObj->pLayout->createAnmObj(NULL, pAccessor, "glfShotNumber_00_out_00.brlan");
    pObj->pTextBox0 = pObj->pLayout->findTextBox("T_shot_00");
    pObj->pTextBox1 = pObj->pLayout->findTextBox("T_shot_01");
    pObj->pTextBox2 = pObj->pLayout->findTextBox("T_shot_02");
    pObj->field_0x10 = 0;
}

/**
 * @brief Resets the associated layout
 *
 * @param pObj Unknown object
 */
extern "C" void fn_802C0138(Unk802BFF48* pObj) {
    pObj->pLayout->reset();
    pObj->pLayout->unbindAllAnmObj();
    pObj->field_0x10 = 0;
}

/**
 * @brief Plays the animations of the object and updates its text
 *
 * @param pObj Unknown object
 * @param pArg Score data
 */
extern "C" void fn_802BFF60(Unk802BFF48* pObj, const Unk802BFF60Arg* pArg) {
    wchar_t buf[0x20];

    if (pObj->field_0x10 == 0 || pObj->field_0x10 == 3) {
        if (pObj->field_0x04 != 0) {
            RPSysLytAnmObjView* pAnmObjView;

            pObj->pLayout->unbindAllAnmObj();
            pObj->pLayout->bindAnmObj(pObj->pAnmObj0);

            pAnmObjView = (RPSysLytAnmObjView*)pObj->pAnmObj0;
            pAnmObjView->mCtrl.mFrame = pAnmObjView->mCtrl.mStartFrame;
            pAnmObjView->mCtrl.mFlags = 0;
            pAnmObjView->mCtrl.mIsEnabled = 1;

            pObj->field_0x10 = 1;
        }
    }

    if ((u32)(pObj->field_0x10 - 1) <= 1) {
        if (pObj->field_0x04 == 0) {
            RPSysLytAnmObjView* pAnmObjView;

            pObj->pLayout->unbindAllAnmObj();
            pObj->pLayout->bindAnmObj(pObj->pAnmObj1);

            pAnmObjView = (RPSysLytAnmObjView*)pObj->pAnmObj1;
            pAnmObjView->mCtrl.mFrame = pAnmObjView->mCtrl.mStartFrame;
            pAnmObjView->mCtrl.mFlags = 0;
            pAnmObjView->mCtrl.mIsEnabled = 1;

            pObj->field_0x10 = 3;
        }
    }

    if (pObj->field_0x10 == 1) {
        RPSysLytAnmObjView* pAnmObjView = (RPSysLytAnmObjView*)pObj->pAnmObj0;

        if (pAnmObjView->mCtrl.mFlags & 1) {
            pObj->field_0x10 = 2;
        }
    }

    if (pObj->field_0x10 == 3) {
        RPSysLytAnmObjView* pAnmObjView = (RPSysLytAnmObjView*)pObj->pAnmObj1;

        if (pAnmObjView->mCtrl.mFlags & 1) {
            pObj->field_0x10 = 0;
        }
    }

    RPSysStringUtility::GetStringHalfSizeNumber(pArg->field_0x6C, buf, 0x20);

    pObj->pTextBox0->setMessage(pObj->pMessage, 0x5A50, 0, 1, buf);
    pObj->pTextBox1->setMessage(pObj->pMessage, 0x5A50, 0, 1, buf);
    pObj->pTextBox2->setMessage(pObj->pMessage, 0x5A50, 0, 1, buf);

    pObj->pLayout->calc();
}

/**
 * @brief Draws the associated layout
 *
 * @param pObj Unknown object
 */
extern "C" void fn_802BFF58(Unk802BFF48* pObj) {
    pObj->pLayout->draw();
}

/**
 * @brief Tests whether the layout of the object is idle
 *
 * @param pObj Unknown object
 */
extern "C" BOOL fn_802BFF48(Unk802BFF48* pObj) {
    return pObj->field_0x10 == 0;
}

/**
 * @brief Creates the layout of the object
 *
 * @param pObj Unknown object
 * @param pAccessor Layout resource accessor
 * @param pMessage Message holder
 */
extern "C" void fn_802BFEA4(Unk802BFCDC* pObj,
                            RPSysLytResAccessor* pAccessor,
                            RPSysMessage* pMessage) {
    pObj->pMessage = pMessage;

    pObj->pLayout = RPSysLayout::create(NULL, pAccessor, "glfStartPoint_00.brlyt");
    pObj->pAnmObj =
        pObj->pLayout->createAnmObj(NULL, pAccessor, "glfStartPoint_00_startPoint_00.brlan");
    pObj->pTextBox0 = pObj->pLayout->findTextBox("T_startPoint_00");
    pObj->pTextBox1 = pObj->pLayout->findTextBox("T_startPoint_01");
    pObj->pTextBox2 = pObj->pLayout->findTextBox("T_startPoint_02");
    pObj->field_0x10 = 0;
}

/**
 * @brief Resets the associated layout
 *
 * @param pObj Unknown object
 */
extern "C" void fn_802BFE64(Unk802BFCDC* pObj) {
    pObj->pLayout->reset();
    pObj->pLayout->unbindAllAnmObj();
    pObj->field_0x10 = 0;
}

/**
 * @brief Plays the animation of the object and updates its text
 *
 * @param pObj Unknown object
 * @param pArg Score data
 */
extern "C" void fn_802BFCF4(Unk802BFCDC* pObj, const Unk802BFCF4Arg* pArg) {
    wchar_t buf[0x20];

    if (pObj->field_0x10 == 0 || pObj->field_0x10 == 3) {
        if (pObj->field_0x04 != 0) {
            RPSysLytAnmObjView* pAnmObjView;

            pObj->pLayout->unbindAllAnmObj();
            pObj->pLayout->bindAnmObj(pObj->pAnmObj);

            pAnmObjView = (RPSysLytAnmObjView*)pObj->pAnmObj;
            pAnmObjView->mCtrl.mFrame = pAnmObjView->mCtrl.mStartFrame;
            pAnmObjView->mCtrl.mFlags = 0;
            pAnmObjView->mCtrl.mIsEnabled = 1;

            pObj->field_0x10 = 1;
        }
    }

    if ((u32)(pObj->field_0x10 - 1) <= 1) {
        if (pObj->field_0x04 == 0) {
            pObj->field_0x10 = 0;
        }
    }

    if (pObj->field_0x10 == 1) {
        RPSysLytAnmObjView* pAnmObjView = (RPSysLytAnmObjView*)pObj->pAnmObj;

        if (pAnmObjView->mCtrl.mFlags & 1) {
            pObj->field_0x10 = 0;
            pObj->pLayout->unbindAllAnmObj();
        }
    }

    RPSysStringUtility::GetStringHalfSizeNumber(pArg->field_0x70, buf, 0x20);

    pObj->pTextBox0->setMessage(pObj->pMessage, 0x5AA0, 0, 1, buf);
    pObj->pTextBox1->setMessage(pObj->pMessage, 0x5AA0, 0, 1, buf);
    pObj->pTextBox2->setMessage(pObj->pMessage, 0x5AA0, 0, 1, buf);

    pObj->pLayout->calc();
}

/**
 * @brief Draws the associated layout
 *
 * @param pObj Unknown object
 */
extern "C" void fn_802BFCEC(Unk802BFCDC* pObj) {
    pObj->pLayout->draw();
}

/**
 * @brief Tests whether the layout of the object is idle
 *
 * @param pObj Unknown object
 */
extern "C" BOOL fn_802BFCDC(Unk802BFCDC* pObj) {
    return pObj->field_0x10 == 0;
}

/**
 * @brief Creates the object's layout and binds its text boxes
 *
 * @param pObj Object
 * @param pAccessor Layout resource accessor
 * @param pMessage Message object
 */
extern "C" void fn_802BFC08(Unk802BFA10* pObj,
                            RPSysLytResAccessor* pAccessor,
                            RPSysMessage* pMessage) {
    pObj->pMessage = pMessage;

    pObj->pLayout = RPSysLayout::create(NULL, pAccessor, "glfGiveUp_00.brlyt");
    pObj->pAnm = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                             "glfGiveUp_00_giveUp_00.brlan");

    pObj->pTxtGiveUp00 = pObj->pLayout->findTextBox("T_giveUp_00");
    pObj->pTxtGiveUp01 = pObj->pLayout->findTextBox("T_giveUp_01");
    pObj->pTxtGiveUp02 = pObj->pLayout->findTextBox("T_giveUp_02");
    pObj->pTxtScore00 = pObj->pLayout->findTextBox("T_score_00");
    pObj->pTxtScore01 = pObj->pLayout->findTextBox("T_score_01");
    pObj->pTxtScore02 = pObj->pLayout->findTextBox("T_score_02");

    pObj->field_0x10 = 0;
}

/**
 * @brief Resets the object's layout
 *
 * @param pObj Object
 */
extern "C" void fn_802BFBC8(Unk802BFA10* pObj) {
    pObj->pLayout->reset();
    pObj->pLayout->unbindAllAnmObj();
    pObj->field_0x10 = 0;
}

/**
 * @brief Updates the object's layout and text boxes
 *
 * @param pObj Object
 * @param pOther Object holding the value to display
 */
extern "C" void fn_802BFA28(Unk802BFA10* pObj, Unk802BFC08* pOther) {
    if ((pObj->field_0x10 == 0 || pObj->field_0x10 == 3) &&
        pObj->field_0x04 != 0) {
        pObj->pLayout->unbindAllAnmObj();
        pObj->pLayout->bindAnmObj(pObj->pAnm);
        pObj->pAnm->restart();
        pObj->field_0x10 = 1;
    }

    if ((pObj->field_0x10 == 1 || pObj->field_0x10 == 2) &&
        pObj->field_0x04 == 0) {
        pObj->field_0x10 = 0;
    }

    if (pObj->field_0x10 == 1 && pObj->pAnm->isFinished()) {
        pObj->field_0x10 = 0;
        pObj->pLayout->unbindAllAnmObj();
    }

    wchar_t buf[0x20];
    RPSysStringUtility::GetStringHalfSizeNumber(pOther->field_0x74, buf, 0x20,
                                                true);

    pObj->pTxtGiveUp00->setMessage(pObj->pMessage, 0x5A78, 0, 0);
    pObj->pTxtGiveUp01->setMessage(pObj->pMessage, 0x5A78, 0, 0);
    pObj->pTxtGiveUp02->setMessage(pObj->pMessage, 0x5A78, 0, 0);

    pObj->pTxtScore00->setText(buf, 0);
    pObj->pTxtScore01->setText(buf, 0);
    pObj->pTxtScore02->setText(buf, 0);

    pObj->pLayout->calc();
}

/**
 * @brief Draws the object's layout
 *
 * @param pObj Object
 */
extern "C" void fn_802BFA20(Unk802BFA10* pObj) {
    pObj->pLayout->draw();
}

/**
 * @brief Tests whether the object has no active animation
 *
 * @param pObj Object
 */
extern "C" u32 fn_802BFA10(Unk802BFA10* pObj) {
    return pObj->field_0x10 == 0;
}

/**
 * @brief Creates the object's layout and binds its animations
 *
 * @param pObj Object
 * @param pAccessor Layout resource accessor
 * @param pMessage Message object
 */
extern "C" void fn_802BF8A4(Unk802BF4F8* pObj,
                            RPSysLytResAccessor* pAccessor,
                            RPSysMessage* pMessage) {
    pObj->pMessage = pMessage;

    pObj->pLayout = RPSysLayout::create(NULL, pAccessor, "glfLiePinTA_00.brlyt");
    pObj->pAnm[0] = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                                "glfLiePinTA_00_in_00.brlan");
    pObj->pAnm[1] = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                                "glfLiePinTA_00_out_00.brlan");
    pObj->pAnm[2] = pObj->pLayout->createAnmObj(NULL, pAccessor,
                                                "glfLiePinTA_00_tryAgain_00.brlan");

    pObj->pPaneTryAgain = pObj->pLayout->findPane("N_tTryAgain_00");

    pObj->pTxtLie00 = pObj->pLayout->findTextBox("T_lie_00");
    pObj->pTxtLie01 = pObj->pLayout->findTextBox("T_lie_01");
    pObj->pTxtPin00 = pObj->pLayout->findTextBox("T_pin_00");
    pObj->pTxtPin01 = pObj->pLayout->findTextBox("T_pin_01");

    pObj->pLayout->findTextBox("T_tryAgain_00")
        ->setMessage(pMessage, 0x5AB4, 0, 0);
    pObj->pLayout->findTextBox("T_tryAgain_01")
        ->setMessage(pMessage, 0x5AB4, 0, 0);
    pObj->pLayout->findTextBox("T_tryAgain_02")
        ->setMessage(pMessage, 0x5AB4, 0, 0);

    pObj->field_0x10 = NULL;
}

/**
 * @brief Resets the object's layout
 *
 * @param pObj Object
 */
extern "C" void fn_802BF864(Unk802BF4F8* pObj) {
    pObj->pLayout->reset();
    pObj->pLayout->unbindAllAnmObj();
    pObj->field_0x10 = NULL;
}

// TODO(fork): 96.99% registers: the saved flag m68 takes r31 where retail takes r28; the closer form
// (`if (m34 != 0 && m34 != 1 && m34 != 2) {} else { m68 = 1; }`) reaches 99.17% but has an empty if block (R17)
/**
 * @brief Updates the object's lie/pin display
 *
 * @param pObj Object
 * @param pOther Object holding the displayed values
 */
extern "C" void fn_802BF510(Unk802BF4F8* pObj, RPGolWindParams* pOther) {
    s32 idx = 0;
    if (pOther->m78 != 0) {
        idx = 2;
    }

    if ((pObj->field_0x10 == 0 || pObj->field_0x10 == 3) &&
        pObj->field_0x04 != 0) {
        pObj->pLayout->unbindAllAnmObj();
        pObj->pLayout->bindAnmObj(pObj->pAnm[idx]);
        pObj->pAnm[idx]->restart();
        pObj->field_0x10 = 1;

        if (idx == 2) {
            pObj->pPaneTryAgain->SetVisible(true);
        } else {
            pObj->pPaneTryAgain->SetVisible(false);
        }
    }

    if ((u32)(pObj->field_0x10 - 1) <= 1 && pObj->field_0x04 == 0) {
        pObj->pLayout->unbindAllAnmObj();
        pObj->pLayout->bindAnmObj(pObj->pAnm[1]);
        pObj->pAnm[1]->restart();
        pObj->field_0x10 = 3;
    }

    if (pObj->field_0x10 == 1 && pObj->pAnm[idx]->isFinished()) {
        pObj->field_0x10 = 2;
    }

    if (pObj->field_0x10 == 3 && pObj->pAnm[1]->isFinished()) {
        pObj->field_0x10 = 0;
    }

    pObj->pTxtLie00->setMessage(pObj->pMessage, 0x5A64, pOther->GetM7C(), 0);
    pObj->pTxtLie01->setMessage(pObj->pMessage, 0x5A64, pOther->GetM7C(), 0);

    s32 msgId;
    u8 old = pOther->m68;
    if (pOther->GetM34() == 0 || pOther->GetM34() == 1 || pOther->GetM34() == 2) {
        pOther->m68 = 1;
    }

    f32 value = fn_802BB508(pOther);

    wchar_t buf[0x40];
    RPSysStringUtility::GetStringHalfSizeNumber(
        value, 2, 1, buf, 0x40, false, RPSysStringUtility::FillType_HalfWidth);

    u32 plural =
        !RPSysStringUtility::IsSingular(RPSysStringUtility::GetFloat(buf));

    if (pOther->m80 != 0) {
        msgId = 0x5B0F;
        plural = 1;
    } else if (pOther->m68 != 0) {
        msgId = 0x5A66;
    } else {
        msgId = 0x5A65;
        RPSysStringUtility::GetStringHalfSizeNumber((s32)value, buf, 0x40,
                                                    false);
    }

    pObj->pTxtPin00->setMessage(pObj->pMessage, msgId, plural, 1, buf);
    pObj->pTxtPin01->setMessage(pObj->pMessage, msgId, plural, 1, buf);

    pOther->m68 = old;

    if (pOther->GetM7C() == 5 || pOther->GetM7C() == 6) {
        pObj->pTxtPin00->SetVisible(false);
        pObj->pTxtPin01->SetVisible(false);
    } else {
        pObj->pTxtPin00->SetVisible(true);
        pObj->pTxtPin01->SetVisible(true);
    }

    pObj->pLayout->calc();
}

/**
 * @brief Draws the object's layout
 *
 * @param pObj Object
 */
extern "C" void fn_802BF508(Unk802BF4F8* pObj) {
    pObj->pLayout->draw();
}

/**
 * @brief Tests whether the object has no active animation
 *
 * @param pObj Object
 */
extern "C" u32 fn_802BF4F8(Unk802BF4F8* pObj) {
    return pObj->field_0x10 == NULL;
}
