#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPKernel/RPSysStringUtility.h>
#include <Pack/RPSports/RPBsbScene/RPBsbVsGame.h>

// Declarations of data defined in other units
extern "C" void* lbl_804BF818;
extern "C" const char* lbl_804BE518;
extern "C" const char* lbl_804BE51C;
extern "C" const char* lbl_804BE520;
extern "C" const char* lbl_804BE524;
extern "C" const char* lbl_804BE528;
extern "C" const char* lbl_804BE52C;
extern "C" const char* lbl_804BE530;
extern "C" const char* lbl_804BE534;
extern "C" const char* lbl_804BE538;

//! Pane name pool of the scenes before this one; the names below sit at 0xDF
//! and 0xEE ("N_ballSpeed_00" and "N_feet_00")
extern "C" const char lbl_8038D138[];
//! This unit's own string pool, "baseball.arc" first
extern "C" const char lbl_8038D230[];

extern "C" u8 lbl_803C6B58[];
extern "C" u8 lbl_803C6B88[];

extern "C" f32 lbl_804C3C78;
extern "C" const f32 lbl_804C3C80;

// Declarations of functions defined in other units
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_8027B8F0(Unk8027B9C0Obj* pObj, void* pArg, void* pColor);
extern "C" void fn_801C4188(Unk8027B9C0Entry* pEntry);
extern "C" void fn_801C41F0(Unk8027B9C0Entry* pEntry);
extern "C" void fn_801C42A4(Unk8027B9C0Entry* pEntry, nw4r::lyt::Pane* pPane);
extern "C" void fn_801C4308(Unk8027B9C0Entry* pEntry, const char* pName);
extern "C" void fn_801C43D0(Unk803C19A8* pObj, s32 index,
                            nw4r::lyt::Pane* pPane);
extern "C" Unk8027B9C0Entry* fn_801C43E4(Unk803C19A8* pObj, s32 index,
                                         const char* pName, s32 count);
extern "C" void fn_801C446C(Unk803C19A8* pObj, s32 numEntries, s32 numPanes);
extern "C" RPSysLytTextBox* fn_801C4528(Unk803C19A8* pObj, s32 index);
extern "C" Unk8027B9C0Entry* fn_801C4538(Unk803C19A8* pObj, s32 index);
extern "C" void fn_801C45A0(Unk803C19A8* pObj);
extern "C" void fn_801C45D4(Unk803C19A8* pObj, const char* pName,
                            const char* pLayoutName);
extern "C" void fn_801C4654(Unk803C19A8* pObj, s32 freeFlag);
extern "C" void fn_801C46AC(Unk803C19A8* pObj);
extern "C" int sprintf(char* pBuffer, const char* pFormat, ...);
extern "C" RPSysMessage* fn_8027402C(void* pObj);

/**
 * @brief Sets the color of a layout entry
 */
extern "C" void fn_8027BC30(Unk8027B9C0Obj* pObj, void* pArg, int flag) {
    if (flag != 0) {
        u32 color = 0xFF0000FF;
        fn_8027B8F0(pObj, pArg, &color);
    } else {
        s32 color = -1;
        fn_8027B8F0(pObj, pArg, &color);
    }

    fn_801C41F0(fn_801C4538(pObj, 0));
}

/**
 * @brief Releases the layout
 */
extern "C" void fn_8027BC98(Unk8027B9C0Obj* pObj) {
    fn_801BFD20(pObj);
}

/**
 * @brief Locks the layout
 */
extern "C" void fn_8027BC9C(Unk8027B9C0Obj* pObj) {
    fn_801C45A0(pObj);
}

/**
 * @brief Releases the layout
 */
extern "C" void fn_8027C040(Unk8027BE84Obj* pObj) {
    fn_801BFD20(pObj);
}

/**
 * @brief Locks the layout
 */
extern "C" void fn_8027C044(Unk8027BE84Obj* pObj) {
    fn_801C45A0(pObj);
}

/**
 * @brief Allocates the layout's thirty entries and twenty panes
 */
extern "C" void fn_8027C248(Unk8027BE84Obj* pObj) {
    fn_801C446C(pObj, 0x1E, 0x14);
}

/**
 * @brief Allocates the layout's two entries and ten panes
 */
extern "C" void fn_8027BDDC(Unk8027B9C0Obj* pObj) {
    fn_801C446C(pObj, 2, 0xA);
}

/**
 * @brief Starts the layout's dynamic animation out
 */
extern "C" void fn_8027C028(Unk8027BE84Obj* pObj) {
    pObj->mpLayout->startDynAnmOut(0);
}

/**
 * @brief Starts the layout's dynamic animation in
 */
extern "C" void fn_8027C034(Unk8027BE84Obj* pObj) {
    pObj->mpLayout->startDynAnmIn(0);
}

/**
 * @brief Enables a layout entry with an offset
 */
extern "C" void fn_8027C000(Unk8027BE84Obj* pObj, int idx) {
    fn_801C41F0(fn_801C4538(pObj, idx + 0x14));
}

/**
 * @brief Enables a layout entry
 */
extern "C" void fn_8027BC08(Unk8027B9C0Obj* pObj) {
    fn_801C4188(fn_801C4538(pObj, 0));
}

/**
 * @brief Copies a layout entry's text with an offset
 */
extern "C" void fn_8027BF34(Unk8027BE84Obj* pObj, int idx) {
    Unk8027B9C0Entry* pEntry = fn_801C4538(pObj, idx + 0xA);
    RPSysLytTextBox* pText = fn_801C4528(pObj, idx);

    fn_801C42A4(pEntry, pText);
    fn_801C41F0(pEntry);
}

/**
 * @brief Copies a layout entry's text
 */
extern "C" void fn_8027BF9C(Unk8027BE84Obj* pObj, int idx) {
    Unk8027B9C0Entry* pEntry = fn_801C4538(pObj, idx);
    RPSysLytTextBox* pText = fn_801C4528(pObj, idx);

    fn_801C42A4(pEntry, pText);
    fn_801C41F0(pEntry);
}

/**
 * @brief Sets the message of two layout boxes
 */
extern "C" void fn_8027BA5C(Unk8027B9C0Obj* pObj, u32 id, int arg) {
    RPSysMessage* pMsg = fn_8027402C(lbl_804BF818);

    fn_801C4528(pObj, 6)->setMessage(pMsg, id, arg, 0);
    fn_801C4528(pObj, 7)->setMessage(pMsg, id, arg, 0);
}

/**
 * @brief Sets the message of two layout boxes
 */
extern "C" void fn_8027BAF8(Unk8027B9C0Obj* pObj, u32 id, int arg) {
    RPSysMessage* pMsg = fn_8027402C(lbl_804BF818);

    fn_801C4528(pObj, 4)->setMessage(pMsg, id, arg, 0);
    fn_801C4528(pObj, 5)->setMessage(pMsg, id, arg, 0);
}

/**
 * @brief Sets the message of two layout boxes
 */
extern "C" void fn_8027B9C0(Unk8027B9C0Obj* pObj, u32 id, int arg) {
    RPSysMessage* pMsg = fn_8027402C(lbl_804BF818);

    fn_801C4528(pObj, 8)->setMessage(pMsg, id, arg, 0);
    fn_801C4528(pObj, 9)->setMessage(pMsg, id, arg, 0);
}

/**
 * @brief Sets the text of two layout boxes
 */
extern "C" void fn_8027BB94(Unk8027B9C0Obj* pObj, s32 text) {
    wchar_t buf[0x20];

    RPSysStringUtility::GetStringFullSizeNumber(text, buf, 0x20);
    fn_801C4528(pObj, 2)->setText(buf, 0);
    fn_801C4528(pObj, 3)->setText(buf, 0);
}

/**
 * @brief Resets the animation frame of two layout entries
 */
extern "C" void fn_8027BCA0(Unk8027B9C0Obj* pObj) {
    fn_801C4538(pObj, 0)->mpAnmObj->mFrameCtrl.reset();
    fn_801C4538(pObj, 1)->mpAnmObj->mFrameCtrl.reset();

    fn_801C45A0(pObj);
}

/**
 * @brief Sets up the layout entries
 */
extern "C" void fn_8027BD4C(Unk8027B9C0Obj* pObj) {
    fn_801C45D4(pObj, lbl_804BE518, lbl_804BE51C);

    fn_801C4308(fn_801C43E4(pObj, 0, lbl_804BE520, -1), lbl_8038D138 + 0xDF);
    fn_801C4308(fn_801C43E4(pObj, 1, lbl_804BE524, -1), lbl_8038D138 + 0xEE);

    pObj->findPanes();
}

/**
 * @brief Resets all layout entries
 */
extern "C" void fn_8027C048(Unk8027BE84Obj* pObj) {
    pObj->mpLayout->unbindAllAnmObj();

    for (int i = 0; i < 10; i++) {
        fn_801C4538(pObj, i)->mpAnmObj->mFrameCtrl.reset();
        fn_801C4538(pObj, i + 0xA)->mpAnmObj->mFrameCtrl.reset();
        fn_801C4538(pObj, i + 0x14)->mpAnmObj->mFrameCtrl.reset();

        Unk8027B9C0Entry* pEntry = fn_801C4538(pObj, i + 0x14);
        fn_801C42A4(pEntry, fn_801C4528(pObj, i + 0xA));

        pEntry->mpAnmObj->mFrameCtrl.mUpdateRate = lbl_804C3C80;
        pEntry->mpAnmObj->mFrameCtrl.restart();
    }

    fn_801C45A0(pObj);
}

/**
 * @brief Sets up ten layout entry groups
 */
extern "C" void fn_8027C1AC(Unk8027BE84Obj* pObj) {
    fn_801C45D4(pObj, lbl_804BE528, lbl_804BE52C);

    for (int i = 0; i < 10; i++) {
        fn_801C43E4(pObj, i, lbl_804BE530, -1);
        fn_801C43E4(pObj, i + 10, lbl_804BE534, -1);
        fn_801C43E4(pObj, i + 20, lbl_804BE538, -1);
    }

    pObj->findPanes();
}

/**
 * @brief Finds and registers ten pairs of panes
 */
extern "C" void fn_8027BE84(Unk8027BE84Obj* pObj) {
    char buf[0x48];

    for (int i = 0; i < 10; i++) {
        sprintf(buf, lbl_8038D230 + 0x20F, i);
        fn_801C43D0(pObj, i, pObj->mpLayout->findPane(buf));

        sprintf(buf, lbl_8038D230 + 0x21A, i);
        fn_801C43D0(pObj, i + 10, pObj->mpLayout->findPane(buf));
    }
}

/**
 * @brief Destructor
 */
extern "C" void* fn_8027BDE8(Unk8027B9C0Obj* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_801C4654(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destructor
 */
extern "C" void* fn_8027C254(Unk8027BE84Obj* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_801C4654(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Constructor
 */
extern "C" void* fn_8027BE40(Unk8027B9C0Obj* pObj) {
    fn_801C46AC(pObj);

    f32 f = lbl_804C3C78;

    // TODO(fork): the vtable is retail data in this unit's .data, so the
    // compiler's own store is written as an assignment of its address
    *(void**)pObj = lbl_803C6B58;
    pObj->mUnk2C = f;

    return pObj;
}

/**
 * @brief Constructor
 */
extern "C" void* fn_8027C2AC(Unk8027BE84Obj* pObj) {
    fn_801C46AC(pObj);

    f32 f = lbl_804C3C80;

    // TODO(fork): the vtable is retail data in this unit's .data, so the
    // compiler's own store is written as an assignment of its address
    *(void**)pObj = lbl_803C6B88;
    pObj->mUnk2C = f;

    return pObj;
}
