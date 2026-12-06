#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysStringUtility.h>

#include <egg/core.h>

// Data left in the retail binary, not yet reproduced from source
extern const char lbl_8038F4A0[]; // Resource and pane names

/**
 * @brief Score data, as seen by this unit
 */
struct Unk802C024CArg {
    u8 pad_00[0x64]; // offset 0x0, size 0x64
    s32 field_0x64;  // offset 0x64, size 0x4
};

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
 * @brief Layout object operated on by this unit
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
 * @brief Tests whether the layout of the object is idle
 *
 * @param pObj Unknown object
 */
extern "C" BOOL fn_802C0234(Unk802C0234* pObj) {
    return pObj->field_0x10 == 0;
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

    pObj->pLayout = RPSysLayout::create(NULL, pAccessor, lbl_8038F4A0 + 0x21B);
    pObj->pAnmObj =
        pObj->pLayout->createAnmObj(NULL, pAccessor, lbl_8038F4A0 + 0x233);
    pObj->pTextBox0 = pObj->pLayout->findTextBox(lbl_8038F4A0 + 0x254);
    pObj->pTextBox1 = pObj->pLayout->findTextBox(lbl_8038F4A0 + 0x25F);
    pObj->field_0x10 = 0;
}
