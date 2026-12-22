#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>
#include <types.h>

/**
 * @brief Object drawn by this unit
 */
struct Unk8027CBD8 {
    u8 pad_00[0x18];              // at 0x0
    RPSysLayout* mpLayout;        // at 0x18
    u8 pad_1C[0x34];              // at 0x1C
    RPSysKokeshiIcon* mpIcon0;    // at 0x50
    RPSysKokeshiIcon* mpIcon1;    // at 0x54
};

// Declarations of data defined in other units
extern u8 lbl_804A4830[];
extern const u8 lbl_804BF615;
extern const u8 lbl_804C3C90;
extern const u8 lbl_804C3C91;
extern const u8 lbl_804C3C92;
extern const u8 lbl_804C3C93;
extern s32 lbl_804BDC0C;
extern RPSysLayout* lbl_804BF740;

// Extern Functions
extern "C" nw4r::lyt::Pane* fn_801C4528(Unk8027CBD8* pObj, int pane);
extern "C" void fn_801F9390(RPSysLayout* pLayout, int value);
extern "C" void fn_801AF40C(void);

/**
 * @brief Draws the icons of this object
 *
 * @return Always 0
 */
extern "C" s32 fn_8027CBD8(Unk8027CBD8* pObj) {
    if (lbl_804A4830[0x14] == lbl_804BF615 && lbl_804BDC0C == 5 &&
        pObj->mpLayout != NULL) {
        pObj->mpLayout->draw();

        RPSysLayout* pLayout = lbl_804BF740;

        fn_801F9390(pLayout, 0);
        fn_801F9390(pLayout, 1);

        GXColor color;

        color.r = lbl_804C3C90;
        color.g = lbl_804C3C91;
        color.b = lbl_804C3C92;
        color.a = lbl_804C3C93;

        RPSysLayout::drawKokeshiIcon(RPGrpRenderer::GetCurrentScreen(),
                                     fn_801C4528(pObj, 0xA), pObj->mpIcon0,
                                     color);

        RPSysLayout::drawKokeshiIcon(RPGrpRenderer::GetCurrentScreen(),
                                     fn_801C4528(pObj, 0xB), pObj->mpIcon1,
                                     color);

        fn_801AF40C();
    }

    return 0;
}
