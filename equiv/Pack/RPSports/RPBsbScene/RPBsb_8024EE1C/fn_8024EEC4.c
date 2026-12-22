#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_8024F1FC.h>

// Extern Functions
extern "C" s32 fn_802656BC(void* pHandle, s32 arg);
extern "C" s32 fn_802656A4(void* pHandle, s32 arg0, s32 arg1);
extern "C" void fn_80267B40(Unk8026F118* pObj, s32 arg);
extern "C" void fn_80274D04(Unk8024F1FCWidget* pObj, s32 arg0, s32 arg1);
extern "C" f32 fn_8027287C(Unk8024F1FCGame* pObj);
extern "C" void fn_8025762C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern "C" void fn_801F4D44(s32 arg0, s32 arg1, void* pLow, void* pHigh,
                            s32 arg4, f32 arg5, f32 arg6);
extern "C" void fn_80270F58(Unk8024F1FCGame* pObj, s32 arg);

// Extern Data
extern f32 lbl_804C32B8;

/**
 * @brief Compares the poses of the two players and updates the score widgets
 *
 * @param pGame Game object
 */
extern "C" void fn_8024EEC4(Unk8024F1FCGame* pGame) {
    u8* pHandle = (u8*)pGame->mpScore->mpUnk180;
    s32 frame = pGame->mUnk228;
    s32 values[4];

    values[2] = fn_802656BC(pHandle, 0);
    values[3] = fn_802656BC(pHandle, 1);

    fn_80267B40(pGame->mpScore, frame);

    values[0] = fn_802656BC(pHandle, 0);
    values[1] = fn_802656BC(pHandle, 1);

    fn_80274D04(pGame->mpUnk280, frame, fn_802656BC(pHandle, frame));
    s32 group = (s32)lbl_804BF730->mpUnk6C;

    fn_801F4D44(group, 4, values, &values[2], 0, lbl_804C32B8,
                fn_8027287C(pGame));

    s32 model = *(s32*)(pHandle + 0x60);
    fn_8025762C(*(s32*)pGame->mpData, 1, frame, model,
                fn_802656A4(pHandle, frame, model));
    fn_8025762C(*(s32*)pGame->mpData, 1, frame, 4, fn_802656BC(pHandle, frame));

    fn_80270F58(pGame, 1);
}
