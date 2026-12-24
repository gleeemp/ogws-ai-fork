#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_8024F1FC.h>

// Extern Functions
extern "C" void* fn_802640B0(Unk8024F1FCWidget* pObj, s32 arg);

extern "C" void fn_80253DBC(Unk8024F1FCWidget* pObj, s32 arg);
extern "C" void fn_802574C0(void* pArg, Unk8024F1FCSeq* pObj);
extern "C" void fn_80257610(void* pArg, s32 arg);
extern "C" void fn_80265280(Unk8024F1FCWidget* pObj);
extern "C" void fn_80270F58(Unk8024F1FCGame* pObj, s32 arg);
extern "C" s32 fn_80271EE8(Unk8024F1FCGame* pObj);
extern "C" void fn_80278AF4(Unk8026F108* pObj, s32 arg);
extern "C" void fn_80278C6C(Unk8026F108* pObj, s32 arg0, s32 arg1);
extern "C" void fn_80278C80(Unk8026F108* pObj, s32 arg0, s32 arg1);
extern "C" s32 fn_802656BC(void* pHandle, s32 arg);
extern "C" s32 fn_802656A4(void* pHandle, s32 arg0, s32 arg1);
extern "C" void fn_80267B40(Unk8026F118* pObj, s32 arg);
extern "C" void fn_80274D04(Unk8024F1FCWidget* pObj, s32 arg0, s32 arg1);
extern "C" f32 fn_8027287C(Unk8024F1FCGame* pObj);
extern "C" void fn_8025762C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern "C" void fn_801F4D44(s32 arg0, s32 arg1, void* pLow, void* pHigh,
                            s32 arg4, f32 arg5, f32 arg6);

// Extern Data
extern "C" const f32 lbl_804C32B8;

/**
 * @brief Updates the score widgets of the scene
 *
 * @param pGame Game object
 */
extern "C" void fn_8024F148(Unk8024F1FCGame* pGame) {
    if (fn_80271EE8(pGame) != 0) {
        fn_80278C80(pGame->mpUnk108, 1, 1);
        fn_80278C6C(pGame->mpUnk10C, 2, 1);
        fn_80278AF4(pGame->mpUnk10C, 3);
    } else {
        if (pGame->mpData->GetSlotFlag(pGame->mUnk224) != 0) {
            fn_80278C6C(pGame->mpUnk108, 3, 1);
        } else {
            fn_80278C80(pGame->mpUnk108, 0, 1);
        }

        fn_80278C6C(pGame->mpUnk10C, 2, 1);
    }
}

/**
 * @brief Switches the scene to the left panel (second entry point)
 *
 * @param pGame Game object
 */
extern "C" void fn_8024F0E4(Unk8024F1FCGame* pGame) {
    u8* pPanel = (u8*)fn_802640B0(pGame->mpUnk2B0, 1);
    Unk8024F1FCSeq* pScroller = pGame->mpUnk11C;
    void* pArg = pGame->mpData->mpUnk000;

    pScroller->mUnkF4 = 1;
    fn_802574C0(pArg, pGame->mpUnk11C);

    pPanel[0xF4] = 0;
}

/**
 * @brief Switches the scene to the left panel
 *
 * @param pGame Game object
 */
extern "C" void fn_8024F080(Unk8024F1FCGame* pGame) {
    u8* pPanel = (u8*)fn_802640B0(pGame->mpUnk2B0, 1);
    Unk8024F1FCSeq* pScroller = pGame->mpUnk11C;
    void* pArg = pGame->mpData->mpUnk000;

    pScroller->mUnkF4 = 1;
    fn_802574C0(pArg, pGame->mpUnk11C);

    pPanel[0xF4] = 0;
}

/**
 * @brief Plays the next cutscene step
 *
 * @param pGame Game object
 */
extern "C" void fn_8024F074(Unk8024F1FCGame* pGame) {
    fn_80278AF4(pGame->mpUnk108, 11);
}

/**
 * @brief Shows the current frame's message window
 *
 * @param pGame Game object
 */
extern "C" void fn_8024F00C(Unk8024F1FCGame* pGame) {
    fn_80253DBC(pGame->mpUnk128, 1);
    fn_80265280(pGame->mpUnk2B0);

    if ((pGame->mpScore->mUnk188 & 0x20000) == 0) {
        Unk8024F1FCWidget* pWindow = pGame->mpUnk2BC;

        pWindow->mUnk14 = 10;
        pWindow->mUnk20 = 0;
        pWindow->mUnk18 = lbl_804C32B8;
    }
}

/**
 * @brief Compares the poses of the two players and updates the score widgets
 *
 * @param pGame Game object
 */
extern "C" void fn_8024EEC4(Unk8024F1FCGame* pGame) {
    u8* pHandle = (u8*)pGame->mpScore->mpUnk180;
    s32 group;
    s32 frame;
    frame = pGame->mUnk228;
    s32 values[4];

    values[2] = fn_802656BC(pHandle, 0);
    values[3] = fn_802656BC(pHandle, 1);

    fn_80267B40(pGame->mpScore, frame);

    s32 first = fn_802656BC(pHandle, 0);
    values[0] = first;
    values[1] = fn_802656BC(pHandle, 1);

    fn_80274D04(pGame->mpUnk280, frame, fn_802656BC(pHandle, frame));
    group = (s32)lbl_804BF730->mpUnk6C;

    fn_801F4D44(group, 4, values, &values[2], 0, lbl_804C32B8,
                fn_8027287C(pGame));

    // TODO(fork): the handle object at mpScore->mpUnk180 has no recovered class
    s32 model = *(s32*)(pHandle + 0x60);
    fn_8025762C(*(s32*)pGame->mpData, 1, frame, model,
                fn_802656A4(pHandle, frame, model));
    fn_8025762C(*(s32*)pGame->mpData, 1, frame, 4, fn_802656BC(pHandle, frame));

    fn_80270F58(pGame, 1);
}

/**
 * @brief Toggles the two panels of the scene
 *
 * @param pGame Game object
 * @param enableLeft Whether to enable the left panel
 * @param enableRight Whether to enable the right panel
 */
extern "C" void fn_8024EE1C(Unk8024F1FCGame* pGame, s32 enableLeft,
                            s32 enableRight) {
    u8* pPanel = (u8*)fn_802640B0(pGame->mpUnk2B0, 1);
    void* pArg = pGame->mpData->mpUnk000;

    if (enableLeft != 0) {
        pGame->mpUnk11C->mUnkF4 = 1;
        fn_802574C0(pArg, pGame->mpUnk11C);
    } else {
        pGame->mpUnk11C->mUnkF4 = 0;
        fn_80257610(pArg, 1);
    }

    if (enableRight != 0) {
        pPanel[0xF4] = 1;
    } else {
        pPanel[0xF4] = 0;
    }
}
