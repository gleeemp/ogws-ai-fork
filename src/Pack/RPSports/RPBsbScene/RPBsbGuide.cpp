#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

#include <Pack/RPSports/RPBsbScene/RPBsbGuide.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026FED0.h>

// Extern Functions
extern "C" void fn_801C46AC(void* pObj);
extern "C" void fn_8028C598(Unk803C76C8* pThis);

// Extern Data
const u16 lbl_8038E088[10] = {22800, 22810, 22811, 22820, 22821, 22830, 22840, 22841, 22850, 22851};
extern const u8 lbl_8038E09C[];
const char* lbl_803C7658[20] = {
    "bblGuide_00_inTitle_00.brlan",
    "bblGuide_00_outTitle_00.brlan",
    "bblGuide_00_inGuide_00.brlan",
    "bblGuide_00_outGuide_00.brlan",
    "bblGuide_00_tpaPic_00.brlan",
    "bblGuide_00_tpaPic_00.brlan",
    "bblGuide_00_inGuide_00.brlan",
    "bblGuide_00_outGuide_00.brlan",
    "N_GuideBG_00",
    "P_picBgR_00",
    "P_picBgL_00",
    "N_bg_00",
    "P_GuideBG_00",
    "P_GuideBG_01",
    "T_Guide_00",
    "T_Guide_01",
    "T_Guide_00",
    "T_title_00",
    "T_title_01",
    "T_explain_00",
};
extern wchar_t lbl_804BE800;
extern const u8 lbl_8038E1E0[];
DECL_SECTION(".sdata") extern const char* const lbl_804BE808;
DECL_SECTION(".sdata") extern const char* const lbl_804BE80C;
DECL_SECTION(".sdata") extern const char* const lbl_804BE810;
DECL_SECTION(".sdata2") extern u16 lbl_804C3E68;

#define BSB_ANM_INIT(k)                                                       \
    mppAnmObj[k]->mFrameCtrl.mPlayMode = 0;                                    \
    mppAnmObj[k]->mFrameCtrl.mUpdateRate = 1.0f;                       \
    {                                                                         \
        RPSysLytAnmObj* pAnm = mppAnmObj[k];                                   \
        pAnm->mFrameCtrl.mFrame = (f32)pAnm->getFrameCtrl().mStartFrame;           \
        pAnm->mFrameCtrl.mFlags = 0;                                           \
        pAnm->mFrameCtrl.mIsEnabled = 1;                                       \
    }

/**
 * @brief Destructor
 */
Unk803C76F0::~Unk803C76F0() {}

/**
 * @brief Allocates the buffers of the object
 */
void Unk803C76F0::unk0C() {
    mppAnmObj = new RPSysLytAnmObj*[1];
    mppPane = new nw4r::lyt::Pane*[1];
    mppTextBox = new RPSysLytTextBox*[0];
}

/**
 * @brief Creates the layout, its animation, panes and message textbox
 */
// TODO(fork): 95.4930% registers: pMsgRes/pMsg are swapped in r30/r31, the
// layout name base is reloaded into r5 instead of r3, and the message group
// address is loaded directly instead of through r31.
void Unk803C76F0::unk10() {
    EGG::Archive* pArchive = RPSysResourceManager::LoadGameLocalArchive(-1, NULL);
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pArchive, (const char*)lbl_8038E1E0 + 0x37);
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    pAccessor->mountArchive(pFile, NULL);
    void* pMsgRes = RPSysResourceManager::GetMessageResource(
        (const char*)lbl_8038E1E0 + 0x44);

    RPSysMessage* pMsg = new RPSysMessage(pMsgRes, NULL);
    mpLayout = RPSysLayout::create(NULL, pAccessor,
                                   (const char*)lbl_8038E1E0 + 0x57);
    mppAnmObj[0] = mpLayout->createAnmObj(NULL, pAccessor, lbl_804BE808);
    mppPane[0] = mpLayout->findPane(lbl_804BE80C);
    mpLayout->findTextBox(lbl_804BE810)
        ->setMessage(pMsg, lbl_804C3E68, 0, 0);
}

/**
 * @brief Resets the state of the object
 */
void Unk803C76F0::unk18() {
    mFrame = -1;
    mUnk24 = 0;
    mMode = 0;
    mUnk2C = 0;
}

/**
 * @brief Draws the layout when the flag at 0x24 is set
 */
void Unk803C76F0::unk1C() {
    if (mUnk24) {
        mpLayout->draw();
    }
}

/**
 * @brief Updates the guide animation state machine
 */
void Unk803C76F0::unk20() {
    if (mUnk24 != 0) {
        if (mFrame > 0) {
            mFrame -= 1;
        }
        if (mFrame == 0) {
            switch (mMode) {
            case 0:
                mFrame = -1;
                break;
            case 1:
                mMode = 2;
                mFrame = mUnk2C;
                break;
            case 2:
                s32 msg = mUnk1C;
                mMode = 3;
                switch (msg) {
                case 0:
                    mpLayout->unbindAnmObj(mppAnmObj[0]);
                    mppAnmObj[0]->mFrameCtrl.mUpdateRate = -1.0f;
                    RPSysLytAnmObj* pAnm = mppAnmObj[0];
                    pAnm->play((s16)(pAnm->getFrameMax() - 1.0f));
                    mppAnmObj[0]->mFrameCtrl.mPlayMode = 1;
                    RPSysLayout::bindAnmObjToPane(mppAnmObj[0], mppPane[0],
                                                  true);
                    mUnk18 = mppAnmObj[0]->getFrameCtrl().mEndFrame -
                             mppAnmObj[0]->getFrameCtrl().mStartFrame;
                    break;
                }
                s32 frame = mUnk18;
                mMode = 3;
                mFrame = frame;
                break;
            case 3:
                mMode = 0;
                mFrame = -1;
                mUnk24 = 0;
                break;
            }
        }
        mpLayout->calc();
    }
}

/**
 * @brief Restarts the guide animation with a message
 *
 * TODO(fork): a free function, not a member: RPBsbGame.cpp calls it by
 * this name, so renaming it would break the link.
 *
 * @param pThis Guide object
 * @param arg1 Message
 * @param arg2 Frame adjustment
 */
extern "C" void fn_8028DAC4(Unk803C76F0* pThis, s32 arg1, s32 arg2) {
    pThis->mUnk1C = arg1;
    pThis->mUnk24 = 1;
    pThis->mMode = 1;
    switch (arg1) {
    case 0:
        pThis->mpLayout->unbindAnmObj(pThis->mppAnmObj[0]);
        pThis->mppAnmObj[0]->mFrameCtrl.mPlayMode = 0;
        pThis->mppAnmObj[0]->mFrameCtrl.mUpdateRate = 1.0f;
        {
            RPSysLytAnmObj* pAnm = pThis->mppAnmObj[0];
            pAnm->mFrameCtrl.mFrame = (f32)pAnm->getFrameCtrl().mStartFrame;
            pAnm->mFrameCtrl.mFlags = 0;
            pAnm->mFrameCtrl.mIsEnabled = 1;
        }
        RPSysLayout::bindAnmObjToPane(pThis->mppAnmObj[0], pThis->mppPane[0],
                                      true);
        pThis->mUnk18 = pThis->mppAnmObj[0]->getFrameCtrl().mEndFrame -
                        pThis->mppAnmObj[0]->getFrameCtrl().mStartFrame;
        break;
    default:
        break;
    }
    pThis->mFrame = pThis->mUnk18;
    pThis->mppPane[0]->SetVisible(true);
    if (arg2 >= 0) {
        s32 v = arg2 - (pThis->mFrame << 1);
        pThis->mUnk2C = v;
        if (v < 0) {
            pThis->mUnk2C = 0;
        }
    } else {
        pThis->mUnk2C = arg2;
    }
}

/**
 * @brief Restarts the guide animation
 *
 * TODO(fork): a free function, not a member: RPBsbGame.cpp calls it by
 * this name, so renaming it would break the link.
 *
 * @param pThis Guide object
 * @param arg Restart flag
 */
extern "C" void fn_8028D9E8(Unk803C76F0* pThis, s32 arg) {
    switch (arg) {
    case 0:
        pThis->mpLayout->unbindAnmObj(pThis->mppAnmObj[0]);
        pThis->mppAnmObj[0]->mFrameCtrl.mUpdateRate = -1.0f;
        RPSysLytAnmObj* pAnm = pThis->mppAnmObj[0];
        pAnm->play((s16)(pAnm->getFrameMax() - 1.0f));
        pThis->mppAnmObj[0]->mFrameCtrl.mPlayMode = 1;
        RPSysLayout::bindAnmObjToPane(pThis->mppAnmObj[0], pThis->mppPane[0],
                                      true);
        pThis->mUnk18 = pThis->mppAnmObj[0]->getFrameCtrl().mEndFrame -
                        pThis->mppAnmObj[0]->getFrameCtrl().mStartFrame;
        break;
    default:
        break;
    }
    s32 frame = pThis->mUnk18;
    pThis->mMode = 3;
    pThis->mFrame = frame;
}

/**
 * @brief Destructor
 */
Unk803C76C8::~Unk803C76C8() {}

/**
 * @brief Allocates the buffers of the object
 */
void Unk803C76C8::unk0C() {
    mppAnmObj = new RPSysLytAnmObj*[8];
    mppPane = new nw4r::lyt::Pane*[7];
    mppTextBox = new RPSysLytTextBox*[5];
}

/**
 * @brief Creates the layout, its panes, texts and animations
 */
// TODO(fork): 95.6163% registers: the code is retail's instruction for
// instruction, but every callee-saved value sits one or two registers off
// (pAccessor in r28 against r26, pFile in r29 against r27, the name table in
// r27 against r29), so retail opened six callee-saved registers where we open
// five. Declaration order, giving each loop its own name pointer and making
// the message resource a temporary all leave the count at five.
void Unk803C76C8::unk10() {
    RPSysLytResAccessor* pAccessor;
    void* pFile;
    u16 i;
    const char** ppNames = lbl_803C7658;
    const char** pName = ppNames;

    pFile = RPSysResourceManager::GetFileFromArchive(
        RPSysResourceManager::LoadGameLocalArchive(-1, NULL),
        (const char*)(lbl_8038E09C + 0x112));
    pAccessor = RPSysLytResAccessor::create(NULL);
    pAccessor->mountArchive(pFile, NULL);
    void* pMsgRes = RPSysResourceManager::GetMessageResource(
        (const char*)(lbl_8038E09C + 0x11F));

    mpMessage = new RPSysMessage(pMsgRes, NULL);
    mpLayout = RPSysLayout::create(
        NULL, pAccessor, (const char*)(lbl_8038E09C + 0x132));

    for (i = 0; i < 8; i++) {
        mppAnmObj[i] = mpLayout->createAnmObj(NULL, pAccessor, pName[i]);
    }
    pName = ppNames + 8;
    for (i = 0; i < 7; i++) {
        mppPane[i] = mpLayout->findPane(pName[i]);
    }
    pName = ppNames + 15;
    for (i = 0; i < 5; i++) {
        mppTextBox[i] = mpLayout->findTextBox(pName[i]);
        mppTextBox[i]->setText(&lbl_804BE800, 0);
    }
}

/**
 * @brief Resets the object and its panes
 */
void Unk803C76C8::unk18() {
    f32 b;
    f32 a;

    a = -1.0f;
    b = 0.0f;
    mUnk2C = a;
    mUnk28 = 0;
    mUnk29 = 0;
    mUnk24 = 0;
    mUnk30 = b;
    mppPane[0]->SetVisible(false);
    mppPane[1]->SetVisible(false);
    mppPane[2]->SetVisible(false);
    mppPane[3]->SetVisible(false);
    mppPane[4]->SetVisible(false);
    mppPane[5]->SetVisible(false);
    mppPane[6]->SetVisible(false);
}

/**
 * @brief Draws the layout when the flag at 0x28 is set
 */
void Unk803C76C8::unk1C() {
    if (mUnk28) {
        mpLayout->draw();
    }
}

/**
 * @brief Updates the guide state and fades its panes
 */
void Unk803C76C8::unk20() {
    s32 i;

    if (!mUnk28) {
        return;
    }

    if (mUnk2C > 0.0f) {
        mUnk2C -= 1.0f;
    }

    if (mUnk24 == 7) {
        for (i = 0; i < 7; i++) {
            mppPane[i]->SetAlpha((u8)(255.0f * mUnk2C / 20.0f));
        }
    }

    if (0.0f == mUnk2C) {
        switch (mUnk24) {
        case 0:
            mUnk2C = -1.0f;
            break;
        case 1:
            mUnk24 = 2;
            mUnk2C = mUnk30;
            break;
        case 2:
            mUnk24 = 3;
            mpLayout->unbindAnmObj(mppAnmObj[7]);
            BSB_ANM_INIT(7);
            RPSysLayout::bindAnmObjToPane(mppAnmObj[7], mppPane[3], true);
            mUnk18 = mppAnmObj[7]->getFrameCtrl().mEndFrame -
                     mppAnmObj[7]->getFrameCtrl().mStartFrame;
            mUnk2C = (f32)mUnk18;
            switch (mMode) {
            case 0:
            case 1:
                mpLayout->unbindAnmObj(mppAnmObj[3]);
                BSB_ANM_INIT(3);
                RPSysLayout::bindAnmObjToPane(mppAnmObj[3], mppPane[1], true);
                mUnk18 = mppAnmObj[3]->getFrameCtrl().mEndFrame -
                         mppAnmObj[3]->getFrameCtrl().mStartFrame;
                break;
            case 2:
            case 3:
                mpLayout->unbindAnmObj(mppAnmObj[3]);
                BSB_ANM_INIT(3);
                RPSysLayout::bindAnmObjToPane(mppAnmObj[3], mppPane[2], true);
                mUnk18 = mppAnmObj[3]->getFrameCtrl().mEndFrame -
                         mppAnmObj[3]->getFrameCtrl().mStartFrame;
                break;
            }
            break;
        case 3:
            if (mUnk29) {
                for (i = 0; i < 7; i++) {
                    mppPane[i]->SetVisible(false);
                }
                mUnk24 = 0;
                mUnk28 = 0;
            } else {
                mUnk24 = 4;
                fn_8028C598(this);
                mpLayout->unbindAnmObj(mppAnmObj[6]);
                BSB_ANM_INIT(6);
                RPSysLayout::bindAnmObjToPane(mppAnmObj[6], mppPane[3], true);
                mUnk18 = mppAnmObj[6]->getFrameCtrl().mEndFrame -
                         mppAnmObj[6]->getFrameCtrl().mStartFrame;
                mppPane[3]->SetVisible(true);
                mUnk2C = (f32)mUnk18;
                switch (mMode) {
                case 0:
                case 1:
                    mpLayout->unbindAnmObj(mppAnmObj[2]);
                    BSB_ANM_INIT(2);
                    RPSysLayout::bindAnmObjToPane(mppAnmObj[2], mppPane[1], true);
                    mUnk18 = mppAnmObj[2]->getFrameCtrl().mEndFrame -
                             mppAnmObj[2]->getFrameCtrl().mStartFrame;
                    mppPane[1]->SetVisible(true);
                    mppPane[2]->SetVisible(false);
                    break;
                case 2:
                case 3:
                    mpLayout->unbindAnmObj(mppAnmObj[2]);
                    BSB_ANM_INIT(2);
                    RPSysLayout::bindAnmObjToPane(mppAnmObj[2], mppPane[2], true);
                    mUnk18 = mppAnmObj[2]->getFrameCtrl().mEndFrame -
                             mppAnmObj[2]->getFrameCtrl().mStartFrame;
                    mppPane[1]->SetVisible(false);
                    mppPane[2]->SetVisible(true);
                    break;
                }
            }
            break;
        case 4:
            mUnk24 = 5;
            mUnk2C = mUnk30;
            break;
        case 5:
            mUnk24 = 6;
            mpLayout->unbindAnmObj(mppAnmObj[1]);
            BSB_ANM_INIT(1);
            RPSysLayout::bindAnmObjToPane(mppAnmObj[1], mppPane[0], true);
            RPSysLytAnmObj** ppAnmObj = mppAnmObj;
            mUnk18 = ppAnmObj[1]->getFrameCtrl().mEndFrame -
                     ppAnmObj[1]->getFrameCtrl().mStartFrame;
            mUnk2C = (f32)mUnk18;
            mpLayout->unbindAnmObj(ppAnmObj[7]);
            BSB_ANM_INIT(7);
            RPSysLayout::bindAnmObjToPane(mppAnmObj[7], mppPane[3], true);
            mUnk18 = mppAnmObj[7]->getFrameCtrl().mEndFrame -
                     mppAnmObj[7]->getFrameCtrl().mStartFrame;
            mUnk2C = (f32)mUnk18;
            switch (mMode) {
            case 0:
            case 1:
                mpLayout->unbindAnmObj(mppAnmObj[3]);
                BSB_ANM_INIT(3);
                RPSysLayout::bindAnmObjToPane(mppAnmObj[3], mppPane[1], true);
                mUnk18 = mppAnmObj[3]->getFrameCtrl().mEndFrame -
                         mppAnmObj[3]->getFrameCtrl().mStartFrame;
                break;
            case 2:
            case 3:
                mpLayout->unbindAnmObj(mppAnmObj[3]);
                BSB_ANM_INIT(3);
                RPSysLayout::bindAnmObjToPane(mppAnmObj[3], mppPane[2], true);
                mUnk18 = mppAnmObj[3]->getFrameCtrl().mEndFrame -
                         mppAnmObj[3]->getFrameCtrl().mStartFrame;
                break;
            }
            break;
        case 6:
            for (i = 0; i < 7; i++) {
                mppPane[i]->SetVisible(false);
            }
            mUnk24 = 0;
            mUnk28 = 0;
            break;
        case 7:
            for (i = 0; i < 7; i++) {
                mppPane[i]->SetVisible(false);
            }
            mUnk24 = 0;
            mUnk28 = 0;
            break;
        }
    }
    mpLayout->calc();
}

/**
 * @brief Does nothing
 */
void Unk803C76C8::unk24() {}

void Unk803C76C8::unkC790(s32 mode, s32 arg) {
    s32 i;
    s32 msgId;
    s32 entry;

    mMode = mode;
    mUnk28 = 1;
    mUnk29 = 0;
    mUnk24 = 1;

    for (i = 0; i < 7; i++) {
        mppPane[i]->SetAlpha(0xFF);
    }

    fn_8028C598(this);

    mpLayout->unbindAnmObj(mppAnmObj[6]);
    BSB_ANM_INIT(6);
    RPSysLayout::bindAnmObjToPane(mppAnmObj[6], mppPane[3], true);
    mUnk18 = mppAnmObj[6]->getFrameCtrl().mEndFrame -
             mppAnmObj[6]->getFrameCtrl().mStartFrame;
    mppPane[3]->SetVisible(true);

    mUnk2C = (f32)mUnk18;

    switch (mMode) {
    case 0:
    case 1:
        mpLayout->unbindAnmObj(mppAnmObj[2]);
        BSB_ANM_INIT(2);
        RPSysLayout::bindAnmObjToPane(mppAnmObj[2], mppPane[1], true);
        mUnk18 = mppAnmObj[2]->getFrameCtrl().mEndFrame -
                 mppAnmObj[2]->getFrameCtrl().mStartFrame;
        mppPane[1]->SetVisible(true);
        mppPane[2]->SetVisible(false);
        break;
    case 2:
    case 3:
        mpLayout->unbindAnmObj(mppAnmObj[2]);
        BSB_ANM_INIT(2);
        RPSysLayout::bindAnmObjToPane(mppAnmObj[2], mppPane[2], true);
        mUnk18 = mppAnmObj[2]->getFrameCtrl().mEndFrame -
                 mppAnmObj[2]->getFrameCtrl().mStartFrame;
        mppPane[1]->SetVisible(false);
        mppPane[2]->SetVisible(true);
        break;
    }

    mpLayout->unbindAnmObj(mppAnmObj[0]);
    BSB_ANM_INIT(0);
    RPSysLayout::bindAnmObjToPane(mppAnmObj[0], mppPane[0], true);
    mUnk18 = mppAnmObj[0]->getFrameCtrl().mEndFrame -
             mppAnmObj[0]->getFrameCtrl().mStartFrame;
    mppPane[0]->SetVisible(true);
    mppPane[4]->SetVisible(true);
    mppPane[5]->SetVisible(true);
    mppPane[6]->SetVisible(true);

    mUnk2C = (f32)mUnk18;

    switch (mode) {
    case 0:
    case 2:
        entry = 0;
        break;
    case 1:
    case 3:
        entry = 5;
        break;
    }

    msgId = lbl_8038E088[entry];
    mppTextBox[0]->setMessage(mpMessage, msgId, 0, 0);
    mppTextBox[1]->setMessage(mpMessage, msgId, 0, 0);

    if (arg >= 0) {
        f32 h = 0.5f * (f32)arg - mUnk2C -
                (f32)(mppAnmObj[7]->getFrameCtrl().mEndFrame -
                      mppAnmObj[7]->getFrameCtrl().mStartFrame);
        mUnk30 = h;
        if (h < 0.0f) {
            mUnk30 = 0.0f;
        }
    }
}

/**
 * @brief Starts or ends the guide animation
 */
void Unk803C76C8::unkC450() {
    u8 i;

    if (mUnk24 == 3) {
        mUnk29 = 1;
        mpLayout->unbindAnmObj(mppAnmObj[1]);
        mppAnmObj[1]->mFrameCtrl.mPlayMode = 0;
        mppAnmObj[1]->mFrameCtrl.mUpdateRate = 1.0f;
        {
            RPSysLytAnmObj* pAnm = mppAnmObj[1];
            pAnm->mFrameCtrl.mFrame = (f32)pAnm->getFrameCtrl().mStartFrame;
            pAnm->mFrameCtrl.mFlags = 0;
            pAnm->mFrameCtrl.mIsEnabled = 1;
        }
        RPSysLayout::bindAnmObjToPane(mppAnmObj[1], mppPane[0],
                                      true);
        mUnk18 = mppAnmObj[1]->getFrameCtrl().mEndFrame -
                       mppAnmObj[1]->getFrameCtrl().mStartFrame;
        mUnk2C = (f32)mUnk18;
    } else if (mUnk24 == 6) {
        mUnk29 = 1;
    } else {
        mUnk24 = 7;
        mUnk2C = 20.0f;
        for (i = 0; i < 8; i++) {
            mpLayout->unbindAnmObj(mppAnmObj[i]);
        }
    }
}

/**
 * @brief Switches the guide animation and its message
 *
 * @param pObj Guide object
 */
extern "C" void fn_8028C598(Unk803C76C8* pObj) {
    u16 anmIdx = 4;
    u16 paneIdx;
    u32 frame;
    s32 msg0;
    s32 msg1;

    switch (pObj->mMode) {
    case 0:
    case 1:
        paneIdx = 1;
        break;
    case 2:
    case 3:
        anmIdx = 5;
        paneIdx = 2;
        break;
    }

    switch (pObj->mUnk24) {
    case 1:
    case 2:
    case 3:
        switch (pObj->mMode) {
        case 0:
        case 2:
            frame = 3;
            msg0 = 1;
            msg1 = 2;
            break;
        case 1:
        case 3:
            frame = 2;
            msg0 = 6;
            msg1 = 7;
            break;
        }
        break;
    case 4:
    case 5:
    case 6:
        switch (pObj->mMode) {
        case 0:
        case 2:
            frame = 1;
            msg0 = 3;
            msg1 = 4;
            break;
        case 1:
        case 3:
            frame = 0;
            msg0 = 8;
            msg1 = 9;
            break;
        }
        break;
    }

    pObj->mUnk18 = 0;
    pObj->mpLayout->unbindAnmObj(pObj->mppAnmObj[anmIdx]);
    pObj->mppAnmObj[anmIdx]->mFrameCtrl.mUpdateRate = 0.0f;
    pObj->mppAnmObj[anmIdx]->mFrameCtrl.mFrame = (f32)frame;
    RPSysLayout::bindAnmObjToPane(pObj->mppAnmObj[anmIdx],
                                  pObj->mppPane[paneIdx], true);
    pObj->mppTextBox[2]->setMessage(pObj->mpMessage, lbl_8038E088[msg0], 0, 0);
    pObj->mppTextBox[3]->setMessage(pObj->mpMessage, lbl_8038E088[msg0], 0, 0);
    pObj->mppTextBox[4]->setMessage(pObj->mpMessage, lbl_8038E088[msg1], 0, 0);
}
