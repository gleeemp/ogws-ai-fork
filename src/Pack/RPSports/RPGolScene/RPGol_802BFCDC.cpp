#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysStringUtility.h>

#include <egg/core.h>

// Data left in the retail binary, not yet reproduced from source
extern const char lbl_8038F4A0[]; // Resource and pane names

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
 * @brief Score data, as seen by this unit
 */
struct Unk802BFCF4Arg {
    u8 pad_00[0x70];   // offset 0x0, size 0x70
    s32 field_0x70;    // offset 0x70, size 0x4
};

/**
 * @brief Layout object operated on by this unit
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
 * @brief Tests whether the layout of the object is idle
 *
 * @param pObj Unknown object
 */
extern "C" BOOL fn_802BFCDC(Unk802BFCDC* pObj) {
    return pObj->field_0x10 == 0;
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

    pObj->pLayout = RPSysLayout::create(NULL, pAccessor, lbl_8038F4A0 + 0x13F);
    pObj->pAnmObj =
        pObj->pLayout->createAnmObj(NULL, pAccessor, lbl_8038F4A0 + 0x156);
    pObj->pTextBox0 = pObj->pLayout->findTextBox(lbl_8038F4A0 + 0x17B);
    pObj->pTextBox1 = pObj->pLayout->findTextBox(lbl_8038F4A0 + 0x18B);
    pObj->pTextBox2 = pObj->pLayout->findTextBox(lbl_8038F4A0 + 0x19B);
    pObj->field_0x10 = 0;
}
