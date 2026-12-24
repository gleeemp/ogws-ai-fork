// Behaviour-equivalent tier: a pane's anchor position turned into a 2D offset.
// The base position packs a 3x3 anchor (the horizontal one in the low digit,
// the vertical one in the high one): each axis keeps the pane's global
// translation, or shifts it by half of the pane's size taken through the
// global matrix.
#include <Pack/types_pack.h>

#include <nw4r/lyt.h>
#include <nw4r/math/math_types.h>

// Extern Data
extern const f32 lbl_804C1D00;

/**
 * @brief Computes a transformed position from a pane's global matrix
 *
 * @param pPane Layout pane
 */
extern "C" Vec2 fn_801D01F0(nw4r::lyt::Pane* pPane) {
    nw4r::math::MTX34 mtx = pPane->GetGlobalMtx();
    u8 horizontal = pPane->GetBasePositionH();
    u8 vertical = pPane->GetBasePositionV();
    nw4r::lyt::Size size = pPane->GetSize();
    f32 offset;
    Vec2 result;

    switch (horizontal) {
    case 0:
        offset = size.width * lbl_804C1D00 * mtx._00;
        result.x = mtx._03 - offset;
        break;
    case 1:
        result.x = mtx._03;
        break;
    default:
        result.x = mtx._03 + size.width * lbl_804C1D00 * mtx._00;
        break;
    }

    switch (vertical) {
    case 0:
        offset = size.height * lbl_804C1D00 * mtx._11;
        result.y = mtx._13 - offset;
        break;
    case 1:
        result.y = mtx._13;
        break;
    default:
        result.y = mtx._13 + size.height * lbl_804C1D00 * mtx._11;
        break;
    }

    return result;
}
