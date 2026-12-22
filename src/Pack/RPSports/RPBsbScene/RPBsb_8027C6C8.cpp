#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPKernel/RPSysStringUtility.h>
#include <Pack/RPSports/RPBsbScene/RPBsbVsGame.h>

// Declarations of data defined in other units
extern "C" void* lbl_804BF818;

// Declarations of functions defined in other units
extern "C" Unk8027B9C0Entry* fn_801C4538(Unk803C19A8* pObj, s32 index);
extern "C" void fn_801C41F0(Unk8027B9C0Entry* pEntry);
extern "C" void fn_801C43B0(Unk803C19A8* pObj, s32 index, s32 enable);
extern "C" void fn_801C4384(Unk803C19A8* pObj, s32 index);
extern "C" RPSysLytTextBox* fn_801C4528(Unk803C19A8* pObj, s32 index);
extern "C" void fn_801C40D4(Unk8027B9C0Entry* pEntry);
extern "C" void fn_801C413C(Unk8027B9C0Entry* pEntry);
extern "C" void fn_801BFD20(void* pObj);
extern "C" RPSysMessage* fn_8027402C(void* pObj);

/**
 * @brief Releases the layout
 */
extern "C" void fn_8027CBD4(Unk8027C2F0Obj* pObj) {
    fn_801BFD20(pObj);
}

/**
 * @brief Stores a value in one of the layout's arrays
 */
extern "C" void fn_8027CBC4(Unk8027C2F0Obj* pObj, int idx, s32 value) {
    pObj->unk40[idx] = value;
}

/**
 * @brief Stores a value in one of the layout's arrays
 */
extern "C" void fn_8027CBB4(Unk8027C2F0Obj* pObj, int idx, s32 value) {
    pObj->unk48[idx] = value;
}

/**
 * @brief Starts the layout's dynamic animation in
 */
extern "C" void fn_8027CBA8(Unk8027C2F0Obj* pObj) {
    pObj->mpLayout->startDynAnmIn(0);
}

/**
 * @brief Starts the layout's dynamic animation out
 */
extern "C" void fn_8027CB9C(Unk8027C2F0Obj* pObj) {
    pObj->mpLayout->startDynAnmOut(0);
}

/**
 * @brief Enables a layout entry with an offset
 */
extern "C" void fn_8027CB74(Unk8027C2F0Obj* pObj, int idx) {
    fn_801C41F0(fn_801C4538(pObj, idx + 0xC));
}

/**
 * @brief Forwards a layout entry lookup with an offset
 */
extern "C" void fn_8027CB6C(Unk8027C2F0Obj* pObj, int idx) {
    fn_801C4384(pObj, idx + 0xC);
}

/**
 * @brief Sets the message of the layout box (unfinished)
 */
extern "C" void fn_8027CA88(Unk8027C2F0Obj* pObj, int type) {
    RPSysMessage* pMsg = fn_8027402C(lbl_804BF818);
    RPSysLytTextBox* pBox = fn_801C4528(pObj, 18);

    switch (type) {
    case 1:
        pBox->setMessage(pMsg, 0x5690, 0, 0);
        break;
    case 2:
        pBox->setMessage(pMsg, 0x5690, 1, 0);
        break;
    case 3:
        pBox->setMessage(pMsg, 0x5690, 2, 0);
        break;
    default:
        pBox->setMessage(pMsg, 0x5690, 2, 0);
        break;
    }
}

/**
 * @brief Sets the text of the layout box (unfinished)
 */
extern "C" void fn_8027C9F8(Unk8027C2F0Obj* pObj, int type, s32 value) {
    wchar_t buf[0x20];

    fn_8027402C(lbl_804BF818);
    RPSysStringUtility::GetStringHalfSizeNumber(value, buf, 0x20, 0);
    RPSysLytTextBox* pTextBox;
    if (type == 0) {
        pTextBox = fn_801C4528(pObj, 12);
    } else {
        pTextBox = fn_801C4528(pObj, 13);
    }
    pTextBox->setText(buf, 0);
}

/**
 * @brief Swaps the visibility of two layout entries
 */
extern "C" void fn_8027C98C(Unk8027C2F0Obj* pObj, int swap) {
    if (swap == 0) {
        fn_801C40D4(fn_801C4538(pObj, 10));
        fn_801C413C(fn_801C4538(pObj, 11));
    } else {
        fn_801C40D4(fn_801C4538(pObj, 11));
        fn_801C413C(fn_801C4538(pObj, 10));
    }
}

/**
 * @brief Sets the visible entries (two of them, offset entries)
 */
extern "C" void fn_8027C8E8(Unk8027C2F0Obj* pObj, int num) {
    if (num > 0 && num < 3 && pObj->unk34 < num) {
        fn_801C41F0(fn_801C4538(pObj, num + 5));
    }

    for (int i = 0; i < 2; i++) {
        if (i < num) {
            fn_801C43B0(pObj, i + 3, 1);
        } else {
            fn_801C43B0(pObj, i + 3, 0);
        }
    }

    pObj->unk34 = num;
}

/**
 * @brief Sets the visible entries (three of them)
 */
extern "C" void fn_8027C844(Unk8027C2F0Obj* pObj, int num) {
    if (num > 0 && num < 4 && pObj->unk38 < num) {
        fn_801C41F0(fn_801C4538(pObj, num + 2));
    }

    for (int i = 0; i < 3; i++) {
        if (i < num) {
            fn_801C43B0(pObj, i, 1);
        } else {
            fn_801C43B0(pObj, i, 0);
        }
    }

    pObj->unk38 = num;
}

/**
 * @brief Sets the visible entries (two of them)
 */
extern "C" void fn_8027C7A0(Unk8027C2F0Obj* pObj, int num) {
    if (num > 0 && num < 3 && pObj->unk3C < num) {
        fn_801C41F0(fn_801C4538(pObj, num + 7));
    }

    for (int i = 0; i < 2; i++) {
        if (i < num) {
            fn_801C43B0(pObj, i + 5, 1);
        } else {
            fn_801C43B0(pObj, i + 5, 0);
        }
    }

    pObj->unk3C = num;
}

/**
 * @brief Enables the layout entry of the specified index
 */
extern "C" void fn_8027C75C(Unk8027C2F0Obj* pObj, int idx) {
    if (pObj->flags[idx] == 0) {
        fn_801C41F0(fn_801C4538(pObj, idx));
        pObj->flags[idx] = 1;
    }
}

/**
 * @brief Resets the layout entries of the specified index
 */
extern "C" void fn_8027C6C8(Unk8027C2F0Obj* pObj, int idx) {
    Unk8027B9C0Entry* pEntry = fn_801C4538(pObj, idx);

    pEntry->mpAnmObj->mFrameCtrl.restart();

    fn_801C4538(pObj, idx)->mpAnmObj->mFrameCtrl.stop();
    pObj->flags[idx] = 0;
}
