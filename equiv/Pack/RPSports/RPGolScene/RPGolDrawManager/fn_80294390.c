// Behaviour-equivalent tier: sets the screen size and position to fixed values
// from the wind manager, written from the disassembly; certified by
// equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <egg/gfxe/eggScreen.h>

#include <Pack/RPSports/RPGolScene/RPGolDrawManager.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>

extern "C" {
extern RPGolWind948* lbl_804BF948;

RPGolWindVec2 fn_802BA9F8(RPGolWind948* pThis);
}

/**
 * @brief Sets the screen size and position to fixed values
 *
 * @param pObj Draw manager
 */
extern "C" void fn_80294390(RPGolDrawManager* pObj) {
    RPGolWind948* pMgr = lbl_804BF948;
    s32 width = 194;
    s32 height = 250;
    RPGolWindVec2 pos = fn_802BA9F8(pMgr);
    EGG::Screen* pScreen = pObj->mpUnk0C;

    pScreen->mFlags |= 1;
    pScreen->mPosition.x = (f32)(s16)(pos.x - (f32)(width / 2));

    RPGolWindVec2 pos2 = fn_802BA9F8(pMgr);
    pScreen = pObj->mpUnk0C;
    pScreen->mFlags |= 1;
    pScreen->mPosition.y = (f32)(s16)((f32)(height / 2) + pos2.y);

    pObj->mpUnk0C->SetSizeX((f32)(u16)width);
    pObj->mpUnk0C->SetSizeY((f32)(u16)height);
}
