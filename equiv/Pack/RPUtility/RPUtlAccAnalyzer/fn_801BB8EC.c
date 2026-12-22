// Behaviour-equivalent tier: fills the unit's debug box with the EGG colour palette.
#include <Pack/types_pack.h>

#include <egg/gfxe.h>

#include <nw4r/math.h>

#include <revolution/GX.h>

/**
 * @brief Lines of the debug box this unit draws, one colour each
 */
struct RPUtlDebugBox {
    nw4r::math::VEC3 mCenter; // at 0x00
    f32 mHalfExtent;          // at 0x0C
    GXColor mColors[4];       // at 0x10
};

extern "C" nw4r::math::VEC3 lbl_804A4750;
extern "C" RPUtlDebugBox lbl_804A4760;

extern "C" const f32 lbl_804C19E0;
extern "C" const f32 lbl_804C19E8;

/**
 * @brief Resets the debug box to a unit cube centred on the origin
 */
extern "C" void fn_801BB8EC() {
    lbl_804A4750.x = lbl_804C19E0;
    lbl_804A4750.y = lbl_804C19E8;
    lbl_804A4750.z = lbl_804C19E0;

    lbl_804A4760.mColors[0] = EGG::DrawGX::RED;
    lbl_804A4760.mColors[1] = EGG::DrawGX::GREEN;
    lbl_804A4760.mColors[2] = EGG::DrawGX::BLUE;
    lbl_804A4760.mColors[3] = EGG::DrawGX::ORANGE;
}
