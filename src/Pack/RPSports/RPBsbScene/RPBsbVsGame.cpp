#include <types.h>

// Declarations of data defined in other units
extern "C" void* lbl_804BF818;
extern "C" void* lbl_804BE518;
extern "C" void* lbl_804BE51C;
extern "C" void* lbl_804BE520;
extern "C" void* lbl_804BE524;
extern "C" void* lbl_804BE528;
extern "C" void* lbl_804BE52C;
extern "C" void* lbl_804BE530;
extern "C" void* lbl_804BE534;
extern "C" void* lbl_804BE538;
extern "C" u8 lbl_8038D138[];
extern "C" u8 lbl_8038D230[];
extern "C" u8 lbl_803C6B58[];
extern "C" u8 lbl_803C6B88[];
extern "C" f32 lbl_804C3C78;
extern "C" f32 lbl_804C3C80;
extern "C" f64 lbl_804C3C88;

// Declarations of functions defined in other units
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_8027B8F0(void* pObj, void* pArg, void* pColor);
extern "C" void fn_801C4188(void* pObj);
extern "C" void fn_801C41F0(void* pObj);
extern "C" void fn_801C42A4(void* pObj, void* pOther);
extern "C" void fn_801C4308(void* pObj, void* pText);
extern "C" void fn_801C43D0(void* pObj, int idx, void* pPane);
extern "C" void* fn_801C43E4(void* pObj, int idx, void* pData, int arg);
extern "C" void fn_801C446C(void* pObj, int arg0, int arg1);
extern "C" void* fn_801C4528(void* pObj, int idx);
extern "C" void* fn_801C4538(void* pObj, int idx);
extern "C" void fn_801C45A0(void* pObj);
extern "C" void fn_801C45D4(void* pObj, void* pArg0, void* pArg1);
extern "C" void fn_801C4654(void* pObj, int freeFlag);
extern "C" void unbindAllAnmObj__11RPSysLayoutFv(void* pLayout);
extern "C" void fn_801C46AC(void* pObj);
extern "C" void __dl__FPv(void* pBlock);
extern "C" int sprintf(char* pBuffer, const char* pFormat, ...);
extern "C" void* fn_8027402C(void* pObj);
extern "C" void* findPane__11RPSysLayoutFPCc(void* pLayout, const char* pName);
extern "C" s32 GetStringFullSizeNumber__18RPSysStringUtilityFlPwUlb(
    s32 text, wchar_t* pBuffer, u32 size, bool halfSize);
extern "C" void setText__15RPSysLytTextBoxFPCwie(void* pBox,
                                                 const wchar_t* pText,
                                                 int arg, ...);
extern "C" void setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(
    void* pBox, void* pMessage, u32 id, int arg, int arg2, ...);
extern "C" void startDynAnmIn__11RPSysLayoutFs(void* pLayout, s16 frame);
extern "C" void startDynAnmOut__11RPSysLayoutFs(void* pLayout, s16 frame);

/**
 * @brief Sets the color of a layout entry
 */
extern "C" void fn_8027BC30(void* pObj, void* pArg, int flag) {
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
extern "C" void fn_8027BC98(void* pObj) {
    fn_801BFD20(pObj);
}

/**
 * @brief Locks the layout
 */
extern "C" void fn_8027BC9C(void* pObj) {
    fn_801C45A0(pObj);
}

/**
 * @brief Releases the layout
 */
extern "C" void fn_8027C040(void* pObj) {
    fn_801BFD20(pObj);
}

/**
 * @brief Locks the layout
 */
extern "C" void fn_8027C044(void* pObj) {
    fn_801C45A0(pObj);
}

/**
 * @brief Sets a layout entry's text scale
 */
extern "C" void fn_8027C248(void* pObj) {
    fn_801C446C(pObj, 0x1E, 0x14);
}

/**
 * @brief Sets a layout entry's text scale
 */
extern "C" void fn_8027BDDC(void* pObj) {
    fn_801C446C(pObj, 2, 0xA);
}

/**
 * @brief Starts the layout's dynamic animation out
 */
extern "C" void fn_8027C028(void* pObj) {
    startDynAnmOut__11RPSysLayoutFs(*(void**)((u8*)pObj + 0x18), 0);
}

/**
 * @brief Starts the layout's dynamic animation in
 */
extern "C" void fn_8027C034(void* pObj) {
    startDynAnmIn__11RPSysLayoutFs(*(void**)((u8*)pObj + 0x18), 0);
}

/**
 * @brief Enables a layout entry with an offset
 */
extern "C" void fn_8027C000(void* pObj, int idx) {
    fn_801C41F0(fn_801C4538(pObj, idx + 0x14));
}

/**
 * @brief Enables a layout entry
 */
extern "C" void fn_8027BC08(void* pObj) {
    fn_801C4188(fn_801C4538(pObj, 0));
}

/**
 * @brief Copies a layout entry's text with an offset
 */
extern "C" void fn_8027BF34(void* pObj, int idx) {
    void* pEntry = fn_801C4538(pObj, idx + 0xA);
    void* pText = fn_801C4528(pObj, idx);

    fn_801C42A4(pEntry, pText);
    fn_801C41F0(pEntry);
}

/**
 * @brief Copies a layout entry's text
 */
extern "C" void fn_8027BF9C(void* pObj, int idx) {
    void* pEntry = fn_801C4538(pObj, idx);
    void* pText = fn_801C4528(pObj, idx);

    fn_801C42A4(pEntry, pText);
    fn_801C41F0(pEntry);
}

/**
 * @brief Sets the message of two layout boxes
 */
extern "C" void fn_8027BA5C(void* pObj, u32 id, int arg) {
    void* pMsg = fn_8027402C(lbl_804BF818);

    setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(fn_801C4528(pObj, 6),
                                                        pMsg, id, arg, 0);
    setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(fn_801C4528(pObj, 7),
                                                        pMsg, id, arg, 0);
}

/**
 * @brief Sets the message of two layout boxes
 */
extern "C" void fn_8027BAF8(void* pObj, u32 id, int arg) {
    void* pMsg = fn_8027402C(lbl_804BF818);

    setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(fn_801C4528(pObj, 4),
                                                        pMsg, id, arg, 0);
    setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(fn_801C4528(pObj, 5),
                                                        pMsg, id, arg, 0);
}

/**
 * @brief Sets the message of two layout boxes
 */
extern "C" void fn_8027B9C0(void* pObj, u32 id, int arg) {
    void* pMsg = fn_8027402C(lbl_804BF818);

    setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(fn_801C4528(pObj, 8),
                                                        pMsg, id, arg, 0);
    setMessage__15RPSysLytTextBoxFP12RPSysMessageUlUlie(fn_801C4528(pObj, 9),
                                                        pMsg, id, arg, 0);
}

/**
 * @brief Sets the text of two layout boxes
 */
extern "C" void fn_8027BB94(void* pObj, s32 text) {
    wchar_t buf[0x20];

    GetStringFullSizeNumber__18RPSysStringUtilityFlPwUlb(text, buf, 0x20, 0);
    setText__15RPSysLytTextBoxFPCwie(fn_801C4528(pObj, 2), buf, 0);
    setText__15RPSysLytTextBoxFPCwie(fn_801C4528(pObj, 3), buf, 0);
}

/**
 * @brief Resets the animation frame of two layout entries
 */
extern "C" void fn_8027BCA0(void* pObj) {
    u8* pEntry = (u8*)fn_801C4538(pObj, 0);
    u8* pData = *(u8**)(pEntry + 0x4);

    *(f32*)(pData + 0x14) = (f32) * (s16*)(pData + 0x8);
    pData[0x5] = 0;

    pEntry = (u8*)fn_801C4538(pObj, 1);
    pData = *(u8**)(pEntry + 0x4);

    *(f32*)(pData + 0x14) = (f32) * (s16*)(pData + 0x8);
    pData[0x5] = 0;

    fn_801C45A0(pObj);
}

//! Object with the layout interface used below
class UnkLayoutObject {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
};

/**
 * @brief Sets up the layout entries
 */
extern "C" void fn_8027BD4C(void* pObj) {
    fn_801C45D4(pObj, lbl_804BE518, lbl_804BE51C);

    fn_801C4308(fn_801C43E4(pObj, 0, lbl_804BE520, -1), lbl_8038D138 + 0xDF);
    fn_801C4308(fn_801C43E4(pObj, 1, lbl_804BE524, -1), lbl_8038D138 + 0xEE);

    ((UnkLayoutObject*)pObj)->v8();
}

/**
 * @brief Resets all layout entries
 */
extern "C" void fn_8027C048(void* pObj) {
    unbindAllAnmObj__11RPSysLayoutFv(*(void**)((u8*)pObj + 0x18));

    for (int i = 0; i < 10; i++) {
        u8* pData = *(u8**)((u8*)fn_801C4538(pObj, i) + 0x4);
        *(f32*)(pData + 0x14) = (f32) * (s16*)(pData + 0x8);
        pData[0x5] = 0;

        pData = *(u8**)((u8*)fn_801C4538(pObj, i + 0x14) + 0x4);
        *(f32*)(pData + 0x14) = (f32) * (s16*)(pData + 0x8);
        pData[0x5] = 0;

        pData = *(u8**)((u8*)fn_801C4538(pObj, i + 0x14) + 0x4);
        *(f32*)(pData + 0x14) = (f32) * (s16*)(pData + 0x8);
        pData[0x5] = 0;

        u8* pEntry = (u8*)fn_801C4538(pObj, i + 0xA);
        fn_801C42A4(pEntry, fn_801C4528(pObj, i + 0xA));

        pData = *(u8**)(pEntry + 0x4);
        *(f32*)(pData + 0x10) = lbl_804C3C80;
        *(f32*)(pData + 0x14) = (f32) * (s16*)(pData + 0x8);
        pData[0x5] = 0;
        *(u16*)(pData + 0x6) = 1;
    }

    fn_801C45A0(pObj);
}

/**
 * @brief Sets up ten layout entry groups
 */
extern "C" void fn_8027C1AC(void* pObj) {
    fn_801C45D4(pObj, lbl_804BE528, lbl_804BE52C);

    for (int i = 0; i < 10; i++) {
        fn_801C43E4(pObj, i, lbl_804BE530, -1);
        fn_801C43E4(pObj, i + 10, lbl_804BE534, -1);
        fn_801C43E4(pObj, i + 20, lbl_804BE538, -1);
    }

    ((UnkLayoutObject*)pObj)->v8();
}

/**
 * @brief Finds and registers ten pairs of panes
 */
extern "C" void fn_8027BE84(void* pObj) {
    char buf[0x48];

    for (int i = 0; i < 10; i++) {
        sprintf(buf, (const char*)(lbl_8038D230 + 0x20F), i);
        fn_801C43D0(pObj, i,
                    findPane__11RPSysLayoutFPCc(*(void**)((u8*)pObj + 0x18), buf));
        sprintf(buf, (const char*)(lbl_8038D230 + 0x21A), i);
        fn_801C43D0(pObj, i + 10,
                    findPane__11RPSysLayoutFPCc(*(void**)((u8*)pObj + 0x18), buf));
    }
}

/**
 * @brief Destructor
 */
extern "C" void* fn_8027BDE8(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_801C4654(pObj, 0);

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destructor
 */
extern "C" void* fn_8027C254(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_801C4654(pObj, 0);

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Constructor
 */
extern "C" void* fn_8027BE40(void* pObj) {
    fn_801C46AC(pObj);

    f32 f = lbl_804C3C78;

    *(void**)pObj = lbl_803C6B58;
    *(f32*)((u8*)pObj + 0x2C) = f;

    return pObj;
}

/**
 * @brief Constructor
 */
extern "C" void* fn_8027C2AC(void* pObj) {
    fn_801C46AC(pObj);

    f32 f = lbl_804C3C80;

    *(void**)pObj = lbl_803C6B88;
    *(f32*)((u8*)pObj + 0x2C) = f;

    return pObj;
}
