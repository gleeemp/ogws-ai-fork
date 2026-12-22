#include <Pack/types_pack.h>
#include <Pack/RPSports/RPBoxScene/RPBox_802CB9F4.h>

// Extern Data
//! @brief Global object holding the layout resource accessor of this scene
extern void* lbl_804BF990;
extern const f32 lbl_804C4D70;
extern const f32 lbl_804C4D74;
extern const f32 lbl_804C4D78;

// Extern Functions
extern "C" void fn_80306A48(Unk80306A48* pObj);
extern "C" void fn_80306FA4(void* pObj, f32 value);
extern "C" void fn_80306FB4(void* pObj, void* pSrc);

/**
 * @brief Fills a parameter block with the accessor's defaults, sets its type and sub-type words and submits it
 */
static void submitBlock(s32 m28, s32 m2C) {
    Unk80306A48 block;

    fn_80306A48(&block);
    block.m00 = 3;
    block.m04 = 7;
    block.m28 = m28;
    block.m2C = m2C;

    fn_80306FB4(lbl_804BF990, &block);
}

extern "C" void fn_802CB9F4(Unk802CB9F4* pObj, s32 arg1, s32 arg2) {
    f32 divisor;

    switch (pObj->m00) {
    case 3:
        divisor = lbl_804C4D74;
        break;
    case 0:
    case 1:
    case 2:
    case 4:
        divisor = lbl_804C4D70;
        break;
    default:
        divisor = lbl_804C4D78;
        break;
    }

    fn_80306FA4(lbl_804BF990, pObj->m2C / divisor);

    submitBlock(arg1, 0);

    if (arg2 != -1) {
        submitBlock(-arg2, 1);
    }
}
