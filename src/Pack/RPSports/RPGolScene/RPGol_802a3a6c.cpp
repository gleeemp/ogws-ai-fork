#include <types.h>
#include <nw4r/math.h>

using namespace nw4r::math;

/**
 * @brief The three row vectors of a 3x3 matrix
 * @note fabricated name: the type is unknown; its members are the matrix rows
 */
struct RPAxes {
    VEC3 x; // at 0x0
    VEC3 y; // at 0xC
    VEC3 z; // at 0x18
};

//! Shared constant vectors and matrices, initialised before main
VEC3 lbl_804A8BB8(0.0f, 0.0f, 0.0f);
VEC3 lbl_804A8BC4(1.0f, 0.0f, 0.0f);
VEC3 lbl_804A8BD0(0.0f, 1.0f, 0.0f);
VEC3 lbl_804A8BDC(0.0f, 0.0f, 1.0f);
VEC3 lbl_804A8BE8(1.0f, 1.0f, 1.0f);
VEC2 lbl_804BF8E8(0.0f, 0.0f);
RPAxes lbl_804A8BF4 = {lbl_804A8BC4, lbl_804A8BD0, lbl_804A8BDC};
MTX34 lbl_804A8C18(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
