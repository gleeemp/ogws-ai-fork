#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>
#include <types.h>

/**
 * @brief Object drawn by this function
 */
struct Unk8028B610 {
    u8 pad_00[0x18];             // at 0x0
    RPSysLayout* mpLayout;       // at 0x18
    u8 pad_1C[0x34 - 0x1C];      // at 0x1C
    RPSysKokeshiIcon* mpIcon34;  // at 0x34
    RPSysKokeshiIcon* mpIcon38;  // at 0x38
};

/**
 * @brief View of a pane reaching its protected global alpha byte
 *
 * TODO(fork): fabricated; mGlbAlpha (0xB5) is protected in the library header.
 */
struct UnkPaneAlpha {
    u8 pad_00[0xB5]; // at 0x0
    u8 mGlbAlpha;    // at 0xB5
};

// Declarations of data defined in other units
extern u8 lbl_804A4830[];
extern const u8 lbl_804BF615;
extern s32 lbl_804BDC0C;
extern const u8 lbl_804C3E20;
extern const u8 lbl_804C3E21;
extern const u8 lbl_804C3E22;
extern RPSysLayout* lbl_804BF740;

// Extern Functions
extern "C" nw4r::lyt::Pane* fn_801C4528(Unk8028B610* pObj, int pane);
extern "C" void fn_801F9390(RPSysLayout* pLayout, int value);
extern "C" void fn_801AF40C(void);

/**
 * @brief Draws the Mii icons of this object
 *
 * @return Always 0
 */
extern "C" s32 fn_8028B610(Unk8028B610* pObj) {
    if (lbl_804A4830[0x14] == lbl_804BF615 && lbl_804BDC0C == 5 &&
        pObj->mpLayout != NULL) {
        pObj->mpLayout->draw();

        RPSysLayout* pLayout = lbl_804BF740;

        fn_801F9390(pLayout, 0);
        fn_801F9390(pLayout, 1);

        GXColor color;

        color.r = lbl_804C3E20;
        color.g = lbl_804C3E21;
        color.b = lbl_804C3E22;
        color.a = ((UnkPaneAlpha*)fn_801C4528(pObj, 0))->mGlbAlpha;

        RPSysLayout::drawKokeshiIcon(RPGrpRenderer::GetCurrentScreen(),
                                     fn_801C4528(pObj, 1), pObj->mpIcon34,
                                     color);

        RPSysLayout::drawKokeshiIcon(RPGrpRenderer::GetCurrentScreen(),
                                     fn_801C4528(pObj, 2), pObj->mpIcon38,
                                     color);

        fn_801AF40C();
    }

    return 0;
}
