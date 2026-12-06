#include <types.h>

// Declarations of data defined in other units
extern "C" void* lbl_804BF818;

// Declarations of functions defined in other units
extern "C" void* fn_801C4538(void* pObj, int idx);
extern "C" void fn_801C41F0(void* pObj);
extern "C" void fn_801C43B0(void* pObj, int idx, int enable);
extern "C" void fn_801C4384(void* pObj, int idx);
extern "C" void* fn_801C4528(void* pObj, int idx);
extern "C" void fn_801C40D4(void* pObj);
extern "C" void fn_801C413C(void* pObj);
extern "C" void fn_801BFD20(void* pObj);
extern "C" void startDynAnmOut__11RPSysLayoutFs(void* pLayout, s16 frame);
extern "C" void startDynAnmIn__11RPSysLayoutFs(void* pLayout, s16 frame);
extern "C" void* fn_8027402C(void* pObj);
extern "C" s32 GetStringHalfSizeNumber__18RPSysStringUtilityFlPwUlb(
    s32 text, wchar_t* pBuffer, u32 size, bool halfSize);
extern "C" void setText__15RPSysLytTextBoxFPCwie(void* pBox,
                                                 const wchar_t* pText,
                                                 int arg, ...);
extern "C" void setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(
    void* pBox, void* pMessage, u32 id, int arg, int arg2, ...);

//! Fields set through the accessors above
struct Unk8027C6C8 {
    u8 pad_00[0x30]; // at 0x0
    u8 flags[4];    // at 0x30
    s32 unk34;      // at 0x34
    s32 unk38;      // at 0x38
    s32 unk3C;      // at 0x3C
    s32 unk40[2];   // at 0x40
    s32 unk48[2];   // at 0x48
};

/**
 * @brief Resets the layout entries of the specified index
 */
extern "C" void fn_8027C6C8(Unk8027C6C8* pObj, int idx) {
    u8* pEntry = (u8*)fn_801C4538(pObj, idx);
    u8* pData = *(u8**)(pEntry + 0x4);

    *(f32*)(pData + 0x14) = (f32) * (s16*)(pData + 0x8);
    pData[0x5] = 0;
    *(u16*)(pData + 0x6) = 1;

    pData = *(u8**)((u8*)fn_801C4538(pObj, idx) + 0x4);
    *(u16*)(pData + 0x6) = 0;
    pObj->flags[idx] = 0;
}

/**
 * @brief Enables the layout entry of the specified index
 */
extern "C" void fn_8027C75C(Unk8027C6C8* pObj, int idx) {
    if (pObj->flags[idx] == 0) {
        fn_801C41F0(fn_801C4538(pObj, idx));
        pObj->flags[idx] = 1;
    }
}

/**
 * @brief Sets the visible entries (two of them)
 */
extern "C" void fn_8027C7A0(Unk8027C6C8* pObj, int num) {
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
 * @brief Sets the visible entries (three of them)
 */
extern "C" void fn_8027C844(Unk8027C6C8* pObj, int num) {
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
 * @brief Sets the visible entries (two of them, offset entries)
 */
extern "C" void fn_8027C8E8(Unk8027C6C8* pObj, int num) {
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
 * @brief Swaps the visibility of two layout entries
 */
extern "C" void fn_8027C98C(Unk8027C6C8* pObj, int swap) {
    if (swap == 0) {
        fn_801C40D4(fn_801C4538(pObj, 10));
        fn_801C413C(fn_801C4538(pObj, 11));
    } else {
        fn_801C40D4(fn_801C4538(pObj, 11));
        fn_801C413C(fn_801C4538(pObj, 10));
    }
}

/**
 * @brief Sets the text of the layout box (unfinished)
 */
extern "C" void fn_8027C9F8(void* pObj, int type, void* pText) {
    wchar_t buf[0x20];

    fn_8027402C(lbl_804BF818);
    GetStringHalfSizeNumber__18RPSysStringUtilityFlPwUlb((s32)pText, buf, 0x20, 0);
    if (type == 0) {
        pObj = fn_801C4528(pObj, 12);
    } else {
        pObj = fn_801C4528(pObj, 13);
    }
    setText__15RPSysLytTextBoxFPCwie(pObj, buf, 0);
}

/**
 * @brief Sets the message of the layout box (unfinished)
 */
extern "C" void fn_8027CA88(void* pObj, int type) {
    void* pMsg = fn_8027402C(lbl_804BF818);
    void* pBox = fn_801C4528(pObj, 18);

    switch (type) {
    case 1:
        setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(pBox, pMsg, 0x5690, 0, 0);
        break;
    case 2:
        setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(pBox, pMsg, 0x5690, 1, 0);
        break;
    case 3:
        setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(pBox, pMsg, 0x5690, 2, 0);
        break;
    default:
        setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(pBox, pMsg, 0x5690, 2, 0);
        break;
    }
}

/**
 * @brief Forwards a layout entry lookup with an offset
 */
extern "C" void fn_8027CB6C(void* pObj, int idx) {
    fn_801C4384(pObj, idx + 0xC);
}

/**
 * @brief Enables a layout entry with an offset
 */
extern "C" void fn_8027CB74(void* pObj, int idx) {
    fn_801C41F0(fn_801C4538(pObj, idx + 0xC));
}

/**
 * @brief Starts the layout's dynamic animation out
 */
extern "C" void fn_8027CB9C(void* pObj) {
    startDynAnmOut__11RPSysLayoutFs(*(void**)((u8*)pObj + 0x18), 0);
}

/**
 * @brief Starts the layout's dynamic animation in
 */
extern "C" void fn_8027CBA8(void* pObj) {
    startDynAnmIn__11RPSysLayoutFs(*(void**)((u8*)pObj + 0x18), 0);
}

/**
 * @brief Stores a value in one of the layout's arrays
 */
extern "C" void fn_8027CBB4(void* pObj, int idx, s32 value) {
    ((s32*)((u8*)pObj + 0x48))[idx] = value;
}

/**
 * @brief Stores a value in one of the layout's arrays
 */
extern "C" void fn_8027CBC4(void* pObj, int idx, s32 value) {
    ((s32*)((u8*)pObj + 0x40))[idx] = value;
}

/**
 * @brief Releases the layout
 */
extern "C" void fn_8027CBD4(void* pObj) {
    fn_801BFD20(pObj);
}
