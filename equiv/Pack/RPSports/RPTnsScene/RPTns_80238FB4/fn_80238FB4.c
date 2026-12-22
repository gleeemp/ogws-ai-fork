// Behaviour-equivalent tier: sets up the tennis scene's player animations and
// camera mode. When the scene object reports the player's animation as ready,
// it selects the animation sequence, then picks the camera mode from the flag
// on the other scene object.
#include <types.h>

extern "C" s32 fn_801F93FC(void* pArg);
extern "C" void fn_80220A2C(void* pObj, s32 arg);
extern "C" void fn_80220B9C(void* pObj, s32 index, s32 arg);
extern "C" void fn_80220C80(void* pObj, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern "C" void fn_80231E30(void* pObj, s32 arg);
extern "C" BOOL fn_80234128(void* pObj, s32 arg);
extern "C" BOOL fn_802341BC(void* pObj, s32 arg);

extern "C" u8* lbl_804BF740;
extern "C" u8* lbl_804BF768;
extern "C" u8* lbl_804BF770;
extern "C" void* lbl_803C39D8[];
extern "C" u8* lbl_804BDDD0;

/**
 * @brief Sets up the tennis scene's player animations and camera mode
 */
extern "C" void fn_80238FB4(void) {
    u8* pObj = lbl_804BF768;
    u8* pOther = lbl_804BF770;

    void* pAnim = *(void**)(pObj + 0x18);
    s32 count = fn_801F93FC(lbl_804BF740);

    if (fn_802341BC(*(void**)(pObj + 0x24), 0x6A)) {
        fn_80231E30(*(void**)(pObj + 0x14), 0);

        lbl_804BDDD0 = (u8*)&lbl_803C39D8[3];

        fn_80220C80(pAnim, 0, count + 1, 1, 3);

        for (s32 i = 3; i >= 1; i--) {
            fn_80220B9C(pAnim, i, 0);
        }

        fn_80220A2C(pAnim, 4);
    }

    if (*(s32*)(pOther + 0x1C) != 0) {
        fn_80234128(*(void**)(lbl_804BF768 + 0x24), 5);
    } else {
        fn_80234128(*(void**)(lbl_804BF768 + 0x24), 3);
    }
}
