// Behaviour-equivalent tier: draws the training menu's layout and, unless the menu is hidden,
// the Mii icon of each game entry, from the last entry back to the first.
#include <Pack/types_pack.h>
#include <Pack/RPSystem.h>
#include <Pack/RPKernel.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801FE230.h>

#include <nw4r/lyt.h>

// Extern Functions
extern "C" void* fn_801F9390(void* pLayout, s32 index);
extern "C" RPSysKokeshiIcon* fn_801F84B8(void* pObj);
extern "C" void fn_801AF40C();
extern "C" void fn_801F18E8(void* pObj);

// Extern Data
extern "C" u8 lbl_804C218C;
extern "C" u8 lbl_804C218D;
extern "C" u8 lbl_804C218E;
extern void* lbl_804BF740;

/**
 * @brief Object drawn by fn_801FFEE0, as seen by this unit
 * @details The fields are the ones the function reads.
 * TODO(fork): placeholder name.
 */
struct Unk801FFEE0 {
    char unk00[0x24];            // at 0x0
    RPSysLayout* mpLayout;       // at 0x24
    char unk28[0x3C - 0x28];     // at 0x28
    u8* mpMgr;                   // at 0x3C
    char unk40[0x6C - 0x40];     // at 0x40
    u32 mFlags;                  // at 0x6C
    Unk801FE230Icon* mpIcons[4]; // at 0x70
    s32 mCount;                  // at 0x80
};

/**
 * @brief Draws the training menu's layout and its game icons
 *
 * @param pObj Training menu object
 */
extern "C" void fn_801FFEE0(Unk801FFEE0* pObj) {
    u32 flags = pObj->mFlags;
    if (!(flags & 2) && (flags & 4)) {
        return;
    }

    pObj->mpLayout->draw();

    u8 alpha = pObj->mpMgr[0xB5];
    s32 i = pObj->mCount - 1;
    do {
        Unk801FE230Icon* pIcon = pObj->mpIcons[i];
        pIcon->mpLayout->draw();

        GXColor color = {lbl_804C218C, lbl_804C218D, lbl_804C218E, alpha};
        RPGrpScreen* pScreen = RPGrpRenderer::GetCurrentScreen();
        RPSysKokeshiIcon* pKokeshi =
            fn_801F84B8(fn_801F9390(lbl_804BF740, pIcon->mId));
        RPSysLayout::drawKokeshiIcon(pScreen, pIcon->mpPane, pKokeshi, color);
    } while (--i >= 0);

    fn_801AF40C();
    fn_801F18E8(pObj);
}
