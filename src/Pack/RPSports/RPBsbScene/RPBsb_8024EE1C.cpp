#include <Pack/types_pack.h>

// Extern Functions
extern "C" void* fn_802640B0(void* pObj, s32 arg);

extern "C" void fn_80253DBC(void* pObj, s32 arg);
extern "C" void fn_802574C0(void* pArg, void* pObj);
extern "C" void fn_80257610(void* pArg, s32 arg);
extern "C" void fn_80265280(void* pObj);
extern "C" void fn_80270F58(void* pObj, s32 arg);
extern "C" s32 fn_80271EE8(void* pObj);
extern "C" void fn_80278AF4(void* pObj, s32 arg);
extern "C" void fn_80278C6C(void* pObj, s32 arg0, s32 arg1);
extern "C" void fn_80278C80(void* pObj, s32 arg0, s32 arg1);
extern "C" s32 fn_802656BC(void* pHandle, s32 arg);
extern "C" s32 fn_802656A4(void* pHandle, s32 arg0, s32 arg1);
extern "C" void fn_80267B40(void* pObj, s32 arg);
extern "C" void fn_80274D04(void* pObj, s32 arg0, s32 arg1);
extern "C" f32 fn_8027287C(void* pObj);
extern "C" void fn_8025762C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern "C" void fn_801F4D44(s32 arg0, s32 arg1, void* pLow, void* pHigh,
                            s32 arg4, f32 arg5, f32 arg6);
extern void* lbl_804BF730;
extern f32 lbl_804C32B8;

/**
 * @brief Toggles the two panels of the scene
 *
 * @param pObj Object
 * @param enableLeft Whether to enable the left panel
 * @param enableRight Whether to enable the right panel
 */
extern "C" void fn_8024EE1C(void* pObj, s32 enableLeft, s32 enableRight) {
    u8* pSelf = (u8*)pObj;

    u8* pPanel = (u8*)fn_802640B0(*(void**)(pSelf + 0x2B0), 1);
    void* pArg = *(void**)*(void**)(pSelf + 0x100);

    if (enableLeft != 0) {
        *(u8*)(*(u8**)(pSelf + 0x11C) + 0xF4) = 1;
        fn_802574C0(pArg, *(void**)(pSelf + 0x11C));
    } else {
        *(u8*)(*(u8**)(pSelf + 0x11C) + 0xF4) = 0;
        fn_80257610(pArg, 1);
    }

    if (enableRight != 0) {
        *(u8*)(pPanel + 0xF4) = 1;
    } else {
        *(u8*)(pPanel + 0xF4) = 0;
    }
}


// TODO(fork): 96.34% registers: retail allocates pHandle r31, group r30, frame
// r29, pSelf r28; the body is instruction-identical, only the mapping differs.
/**
 * @brief Compares the poses of the two players and updates the score widgets
 *
 * @param pObj Object
 */
extern "C" void fn_8024EEC4(void* pObj) {
    u8* pSelf = (u8*)pObj;
    u8* pHandle = *(u8**)(*(u8**)(pSelf + 0x118) + 0x180);
    s32 frame = *(s32*)(pSelf + 0x228);
    s32 values[4];

    values[2] = fn_802656BC(pHandle, 0);
    values[3] = fn_802656BC(pHandle, 1);

    fn_80267B40(*(void**)(pSelf + 0x118), frame);

    values[0] = fn_802656BC(pHandle, 0);
    values[1] = fn_802656BC(pHandle, 1);

    fn_80274D04(*(void**)(pSelf + 0x280), frame, fn_802656BC(pHandle, frame));
    s32 group = *(s32*)((u8*)lbl_804BF730 + 0x6C);

    fn_801F4D44(group, 4, values, &values[2], 0, lbl_804C32B8,
                fn_8027287C(pSelf));

    s32 model = *(s32*)(pHandle + 0x60);
    fn_8025762C(*(s32*)*(void**)(pSelf + 0x100), 1, frame, model,
                fn_802656A4(pHandle, frame, model));
    fn_8025762C(*(s32*)*(void**)(pSelf + 0x100), 1, frame, 4,
                fn_802656BC(pHandle, frame));

    fn_80270F58(pSelf, 1);
}

/**
 * @brief Shows the current frame's message window
 *
 * @param pObj Object
 */
extern "C" void fn_8024F00C(void* pObj) {
    u8* pSelf = (u8*)pObj;

    fn_80253DBC(*(void**)(pSelf + 0x128), 1);
    fn_80265280(*(void**)(pSelf + 0x2B0));

    if ((*(u32*)(*(u8**)(pSelf + 0x118) + 0x188) & 0x20000) == 0) {
        u8* pWindow = *(u8**)(pSelf + 0x2BC);

        *(s32*)(pWindow + 0x14) = 10;
        *(u8*)(pWindow + 0x20) = 0;
        *(f32*)(pWindow + 0x18) = 0.0f;
    }
}

/**
 * @brief Plays the next cutscene step
 *
 * @param pObj Object
 */
extern "C" void fn_8024F074(void* pObj) {
    fn_80278AF4(*(void**)((u8*)pObj + 0x108), 11);
}

/**
 * @brief Switches the scene to the left panel
 *
 * @param pObj Object
 */
extern "C" void fn_8024F080(void* pObj) {
    u8* pSelf = (u8*)pObj;

    u8* pPanel = (u8*)fn_802640B0(*(void**)(pSelf + 0x2B0), 1);
    u8* pScroller = *(u8**)(pSelf + 0x11C);
    void* pArg = *(void**)*(void**)(pSelf + 0x100);

    pScroller[0xF4] = 1;
    fn_802574C0(pArg, *(void**)(pSelf + 0x11C));

    pPanel[0xF4] = 0;
}

/**
 * @brief Switches the scene to the left panel (second entry point)
 *
 * @param pObj Object
 */
extern "C" void fn_8024F0E4(void* pObj) {
    u8* pSelf = (u8*)pObj;

    u8* pPanel = (u8*)fn_802640B0(*(void**)(pSelf + 0x2B0), 1);
    u8* pScroller = *(u8**)(pSelf + 0x11C);
    void* pArg = *(void**)*(void**)(pSelf + 0x100);

    pScroller[0xF4] = 1;
    fn_802574C0(pArg, *(void**)(pSelf + 0x11C));

    pPanel[0xF4] = 0;
}

/**
 * @brief Updates the score widgets of the scene
 *
 * @param pObj Object
 */
extern "C" void fn_8024F148(void* pObj) {
    u8* pSelf = (u8*)pObj;

    if (fn_80271EE8(pObj) != 0) {
        fn_80278C80(*(void**)(pSelf + 0x108), 1, 1);
        fn_80278C6C(*(void**)(pSelf + 0x10C), 2, 1);
        fn_80278AF4(*(void**)(pSelf + 0x10C), 3);
    } else {
        u8* pEntry = *(u8**)(pSelf + 0x100) + *(s32*)(pSelf + 0x224) * 8;

        if (*(u8*)(pEntry + 0x22) != 0) {
            fn_80278C6C(*(void**)(pSelf + 0x108), 3, 1);
        } else {
            fn_80278C80(*(void**)(pSelf + 0x108), 0, 1);
        }

        fn_80278C6C(*(void**)(pSelf + 0x10C), 2, 1);
    }
}
