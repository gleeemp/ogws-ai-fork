#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBoxScene/RPBoxLytEx.h>

extern "C" s32 fn_801F93FC(void* pObj);
extern "C" u32 fn_801F93C4(void* pObj, s32 index);

extern "C" u8* lbl_804BF740;

/**
 * @brief Gets the controller index of the object's current state
 *
 * @param pObj Object
 *
 * @return Controller index, or -1 when the object is not idle
 */
extern "C" s32 fn_802F5AB0(Unk80311040Owner* pObj) {
    s32 index;

    if (pObj->unk14 != 0) {
        return -1;
    }

    Unk80311040State* pState = pObj->mpState;
    if (pState->unk1E & 0x20) {
        index = fn_801F93FC(lbl_804BF740);
    } else {
        index = pState->unk18;
    }

    return (s8)fn_801F93C4(lbl_804BF740, index);
}
