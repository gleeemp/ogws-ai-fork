// Behaviour-equivalent tier: sets the screen size and position from the wind
// manager values, written from the disassembly; certified by equiv_test, not
// by bytes.
#include <Pack/types_pack.h>

#include <egg/gfxe/eggScreen.h>

#include <Pack/RPSports/RPGolScene/RPGolDrawManager.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>

extern "C" {
extern RPGolWind948* lbl_804BF948;

s32 fn_802BA878(RPGolWind948* pThis);
s32 fn_802BA7D4(RPGolWind948* pThis);
RPGolWindVec2 fn_802BA930(RPGolWind948* pThis);
}

/**
 * @brief Sets the screen size and position from the manager values
 *
 * @param pObj Draw manager
 */
extern "C" void fn_80294184(RPGolDrawManager* pObj) {
    RPGolWind948* pMgr = lbl_804BF948;
    s32 width = fn_802BA878(pMgr);
    s32 height = fn_802BA7D4(pMgr);
    RPGolWindVec2 pos = fn_802BA930(pMgr);

    EGG::Screen* pScreen = pObj->mpUnk14;
    pScreen->mFlags |= 1;
    pScreen->mPosition.x = (f32)(s16)(pos.x - (f32)(width / 2));

    RPGolWindVec2 pos2 = fn_802BA930(pMgr);
    pScreen = pObj->mpUnk14;
    pScreen->mFlags |= 1;
    pScreen->mPosition.y = (f32)(s16)((f32)(height / 2) + pos2.y);

    pScreen->SetSizeX((f32)(u16)width);
    pScreen->SetSizeY((f32)(u16)height);
}
