#include <Pack/RPSports/RPBsbScene/RPBsb_802739E0.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPUtility/RPUtlLytEntry.h>

#include <nw4r/math.h>

#include <cwchar>

// Extern Functions
extern "C" s32 fn_801BFD0C(void* pObj);
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_801BFD48(void* pObj, u32 flags, s32 arg);
extern "C" void fn_801C40C4(RPUtlLytEntry* pEntry);
extern "C" void fn_801C41F0(RPUtlLytEntry* pEntry);
extern "C" void fn_801C4308(RPUtlLytEntry* pEntry, const char* pName);
extern "C" void fn_801C43D0(Unk803C19A8* pObj, s32 index, void* pPane);
extern "C" RPUtlLytEntry* fn_801C43E4(Unk803C19A8* pObj, s32 index,
                                      const char* pName, s32 arg3);
extern "C" void fn_801C446C(Unk803C19A8* pObj, s32 numEntries, s32 numPanes);
extern "C" void* fn_801C4528(Unk803C19A8* pObj, s32 index);
extern "C" RPUtlLytEntry* fn_801C4538(Unk803C19A8* pObj, s32 index);
extern "C" void fn_801C45D4(Unk803C19A8* pObj, const char* pArc,
                            const char* pLayout);

static const char* sMessageName = "sports_message.bmg";
static const char* sArchiveName = "baseball.arc";
static const char* sLayoutName = "bblGameText_00.brlyt";
static const char* sBattingAnmName = "bblGameText_00_batting_00.brlan";
static const char* sPitchingAnmName = "bblGameText_00_pitching_00.brlan";
static const char* sBallAnmName = "bblGameText_00_ball_00.brlan";
static const char* sGameAnmName = "bblGameText_00_game00.brlan";
static const char* sAdviseAnmName = "bblGameText_00_advise_00.brlan";

//! The game text layout of the scene
RPBsbGameTextLayout* lbl_804BF818;

//! Every message the layout can show; the last one has the id 0
RPBsbGameTextMsg lbl_804A7A98[] = {
    RPBsbGameTextMsg(1, 2, 0x5780, 0, 0.0f, 0.0f, false),
    RPBsbGameTextMsg(2, 2, 0x5780, 1, 0.0f, 0.0f, false),
    RPBsbGameTextMsg(3, 4, 0x578A, 0, 0.0f, 60.0f, false),
    RPBsbGameTextMsg(4, 4, 0x578A, 1, 0.0f, 60.0f, false),
    RPBsbGameTextMsg(5, 4, 0x578A, 2, 0.0f, 60.0f, false),
    RPBsbGameTextMsg(6, 4, 0x578A, 3, 0.0f, 60.0f, false),
    RPBsbGameTextMsg(7, 0, 0x5668, 0, 0.0f, 0.0f, false),
    RPBsbGameTextMsg(8, 0, 0x5668, 1, 0.0f, 0.0f, true),
    RPBsbGameTextMsg(9, 0, 0x5668, 2, 0.0f, 0.0f, true),
    RPBsbGameTextMsg(10, 0, 0x5668, 3, 0.0f, 0.0f, true),
    RPBsbGameTextMsg(11, 0, 0x5668, 4, 0.0f, 0.0f, false),
    RPBsbGameTextMsg(12, 0, 0x5668, 5, 0.0f, 0.0f, false),
    RPBsbGameTextMsg(13, 1, 0x565E, 0, 0.0f, 0.0f, false),
    RPBsbGameTextMsg(14, 1, 0x565E, 1, 0.0f, 0.0f, false),
    RPBsbGameTextMsg(15, 1, 0x565E, 2, 0.0f, 0.0f, false),
    RPBsbGameTextMsg(16, 1, 0x565E, 3, 0.0f, 0.0f, false),
    RPBsbGameTextMsg(17, 3, 0x5672, 0, 0.0f, 0.0f, true),
    RPBsbGameTextMsg(18, 3, 0x5672, 1, 0.0f, 0.0f, true),
    RPBsbGameTextMsg(19, 3, 0x5672, 2, 0.0f, 0.0f, false),
    RPBsbGameTextMsg(20, 3, 0x5672, 3, 0.0f, 0.0f, false),
    RPBsbGameTextMsg(21, 3, 0x5672, 4, 0.0f, 0.0f, false),
    RPBsbGameTextMsg(0, 0, 0, 0, 0.0f, 0.0f, false),
};

static inline RPBsbGameTextMsg* FindMsg(s32 id) {
    for (s32 i = 0; lbl_804A7A98[i].mId != 0; i++) {
        if (id == lbl_804A7A98[i].mId) {
            return &lbl_804A7A98[i];
        }
    }
    return NULL;
}

inline RPBsbGameTextEntry::RPBsbGameTextEntry()
    : mUnk14(0),
      mUnk18(0.0f),
      mUnk1C(0),
      mpMsg(NULL),
      mpAnm(NULL),
      mpMessage(NULL) {
    std::swprintf(mUnk1E, 0x1E, L"no message");
}

RPBsbGameTextEntry::~RPBsbGameTextEntry() {}

void RPBsbGameTextEntry::reset() {
    mUnk14 = 0;
    mUnk18 = 0.0f;
}

int RPBsbGameTextEntry::calc() {
    static f32 sSpeed = 1.0f;

    mUnk18 += sSpeed;
    switch (mUnk14) {
    case 0:
        if (mUnk18 > mpMsg->mDelay) {
            fn_801C41F0(mpAnm);
            mUnk18 = 0.0f;
            mUnk14++;
        }
        break;
    case 1:
        if (mUnk18 > 30.0f) {
            fn_801C40C4(mpAnm);
            mUnk18 = 0.0f;
            mUnk14++;
        }
        break;
    case 2:
        if (mUnk1C == 0 && mUnk18 > mpMsg->mTime) {
            ((RPSysLytAnmObj*)mpAnm->mpAnmObj)->play(-1);
            mUnk14++;
        }
        break;
    case 3:
        if ((((u8*)mpAnm->mpAnmObj)[5] & 1) != 0) {
            fn_801BFD20(this);
        }
        break;
    }
    return 1;
}

int RPBsbGameTextEntry::draw() {
    return 0;
}

void RPBsbGameTextEntry::VF_0x24() {
    fn_801BFD20(this);
}

/**
 * @brief Creates the layout
 */
extern "C" void fn_80274414() {
    lbl_804BF818 = new RPBsbGameTextLayout();
}

/**
 * @brief Deletes the layout
 */
extern "C" void fn_802743D0() {
    delete lbl_804BF818;
    lbl_804BF818 = NULL;
}

inline RPBsbGameTextLayout::RPBsbGameTextLayout() : mpMessage(NULL), mUnk58(0) {
    for (int i = 0; i < 10; i++) {
        mpEntries[i] = NULL;
    }
}

RPBsbGameTextLayout::~RPBsbGameTextLayout() {}

void RPBsbGameTextLayout::create() {
    fn_801C446C(this, 5, 10);
    for (int i = 0; i < 10; i++) {
        mpEntries[i] = new RPBsbGameTextEntry();
    }
}

void RPBsbGameTextLayout::init() {
    void* pResource = RPSysResourceManager::GetMessageResource(sMessageName);
    mpMessage = new RPSysMessage(pResource, NULL);

    for (int i = 0; i < 10; i++) {
        mpEntries[i]->mpMessage = mpMessage;
    }

    fn_801C45D4(this, sArchiveName, sLayoutName);
    fn_801C43E4(this, 0, sBattingAnmName, -1);
    fn_801C43E4(this, 1, sPitchingAnmName, -1);
    fn_801C43E4(this, 2, sBallAnmName, -1);
    fn_801C43E4(this, 3, sGameAnmName, -1);
    fn_801C43E4(this, 4, sAdviseAnmName, -1);
    findPanes();
}

void RPBsbGameTextLayout::reset() {
    mpLayout->unbindAllAnmObj();
    fn_801C4308(fn_801C4538(this, 0), "N_batting_00");
    fn_801C4308(fn_801C4538(this, 1), "N_pitching_00");
    fn_801C4308(fn_801C4538(this, 2), "N_ball_00");
    fn_801C4308(fn_801C4538(this, 3), "N_gameTex_00");
    fn_801C4308(fn_801C4538(this, 4), "N_advise_00");

    for (int i = 0; i < 5; i++) {
        RPSysLytAnmObj* pAnm = (RPSysLytAnmObj*)fn_801C4538(this, i)->mpAnmObj;

        pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
        pAnm->mFrameCtrl.mFlags = 0;
        ((RPSysLytAnmObj*)fn_801C4538(this, i)->mpAnmObj)
            ->mFrameCtrl.mIsEnabled = 0;
    }
}

extern "C" RPSysMessage* fn_8027402C(RPBsbGameTextLayout* pObj) {
    return pObj->mpMessage;
}

inline const wchar_t* RPBsbGameTextLayout::getText(s32 id) {
    RPBsbGameTextMsg* pMsg = FindMsg(id);
    const wchar_t* pText = NULL;

    if (pMsg->mGroup != 0 || pMsg->mIndex != 0) {
        pText = mpMessage->GetMsg(pMsg->mGroup, pMsg->mIndex);
    }
    return pText;
}

extern "C" void fn_802739E0(RPBsbGameTextLayout* pObj, RPBsbGameTextMsg* pMsg,
                            bool arg2) DECOMP_DONT_INLINE;
extern "C" void fn_80273B90(RPBsbGameTextLayout* pObj,
                            RPBsbGameTextMsg* pMsg) DECOMP_DONT_INLINE;

/**
 * @brief Shows a message
 */
extern "C" void fn_80273F24(RPBsbGameTextLayout* pObj, s32 id, bool arg2) {
    RPBsbGameTextMsg* pMsg = FindMsg(id);

    if (pObj->getText(id) != NULL) {
        fn_802739E0(pObj, pMsg, arg2);
    }
}

/**
 * @brief Tests whether a message is shown
 */
extern "C" s32 fn_80273E8C(RPBsbGameTextLayout* pObj, s32 id) {
    for (int i = 0; i < 10; i++) {
        RPBsbGameTextEntry* pEntry = pObj->mpEntries[i];

        if (fn_801BFD0C(pEntry) != 0) {
            s32 entryId = pEntry->mpMsg != NULL ? pEntry->mpMsg->mId : 0;
            if (id == entryId) {
                return 1;
            }
        }
    }
    return 0;
}

/**
 * @brief Tests whether any message is shown
 */
extern "C" s32 fn_80273E2C(RPBsbGameTextLayout* pObj) {
    for (int i = 0; i < 10; i++) {
        if (fn_801BFD0C(pObj->mpEntries[i]) != 0) {
            return 1;
        }
    }
    return 0;
}

int RPBsbGameTextLayout::calc() {
    return Unk803C19A8::calc();
}

void RPBsbGameTextLayout::VF_0x24() {
    for (int i = 0; i < 10; i++) {
        mpEntries[i]->VF_0x24();
    }
    fn_801BFD20(this);
}

void RPBsbGameTextLayout::findPanes() {
    fn_801C43D0(this, 0, mpLayout->findTextBox("T_batting_00"));
    fn_801C43D0(this, 1, mpLayout->findTextBox("T_batting_01"));
    fn_801C43D0(this, 2, mpLayout->findTextBox("T_pitching_00"));
    fn_801C43D0(this, 3, mpLayout->findTextBox("T_pitching_01"));
    fn_801C43D0(this, 4, mpLayout->findTextBox("T_ball_00"));
    fn_801C43D0(this, 5, mpLayout->findTextBox("T_ball_01"));
    fn_801C43D0(this, 6, mpLayout->findTextBox("T_gameTex_00"));
    fn_801C43D0(this, 7, mpLayout->findTextBox("T_gameTex_01"));
    fn_801C43D0(this, 8, mpLayout->findTextBox("T_advise_00"));
    fn_801C43D0(this, 9, mpLayout->findTextBox("T_advise_01"));
}

/**
 * @brief Sets the text and its shadow for the message's type
 */
extern "C" void fn_80273B90(RPBsbGameTextLayout* pObj,
                            RPBsbGameTextMsg* pMsg) {
    s32 index = 0;

    switch (pMsg->mType) {
    case 0:
        index = 0;
        break;
    case 1:
        index = 2;
        break;
    case 2:
        index = 4;
        break;
    case 3:
        index = 6;
        break;
    case 4:
        index = 8;
        break;
    }
    ((RPSysLytTextBox*)fn_801C4528(pObj, index))
        ->setMessage(pObj->mpMessage, pMsg->mGroup, pMsg->mIndex, 0);
    ((RPSysLytTextBox*)fn_801C4528(pObj, index + 1))
        ->setMessage(pObj->mpMessage, pMsg->mGroup, pMsg->mIndex, 0);
}

/**
 * @brief Shows a message in the first free entry
 */
extern "C" void fn_802739E0(RPBsbGameTextLayout* pObj, RPBsbGameTextMsg* pMsg,
                            bool arg2) {
    static f32 sLowerPosY = -90.0f;

    for (int i = 0; i < 10; i++) {
        RPBsbGameTextEntry* pEntry = pObj->mpEntries[i];

        if (fn_801BFD0C(pEntry) != 0) {
            continue;
        }
        pEntry->reset();
        pEntry->mpMsg = pMsg;
        RPUtlLytEntry* pAnm = NULL;

        switch (pMsg->mType) {
        case 0:
            pAnm = fn_801C4538(pObj, 0);
            break;
        case 1:
            pAnm = fn_801C4538(pObj, 1);
            break;
        case 2:
            pAnm = fn_801C4538(pObj, 2);
            break;
        case 3:
            pAnm = fn_801C4538(pObj, 3);
            break;
        case 4:
            pAnm = fn_801C4538(pObj, 4);
            break;
        }
        pEntry->mpAnm = pAnm;
        pEntry->mUnk1C = arg2;
        fn_80273B90(pObj, pMsg);

        if (pMsg->mIsLower) {
            pObj->mpLayout->findPane("RootPane")->SetTranslate(
                nw4r::math::VEC3(0.0f, sLowerPosY, 0.0f));
        } else {
            pObj->mpLayout->findPane("RootPane")->SetTranslate(
                nw4r::math::VEC3(0.0f, 0.0f, 0.0f));
        }
        fn_801BFD48(pEntry, 0x4000, 0);
        break;
    }
}
