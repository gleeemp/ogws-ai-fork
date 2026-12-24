#ifndef RP_BOX_CURVE_H
#define RP_BOX_CURVE_H
#include <Pack/types_pack.h>

//! @addtogroup rp_box
//! @{

/**
 * @brief Hermite curve from (x0, y0) to (x1, y1) with a slope at each end
 *
 * The boxing units construct static curves of this shape.
 *
 * TODO(fork): placeholder name; the class is not named in the retail symbols.
 */
class RPBoxCurve {
public:
    f32 mX0;     // at 0x0
    f32 mY0;     // at 0x4
    f32 mSlope0; // at 0x8
    f32 mX1;     // at 0xC
    f32 mY1;     // at 0x10
    f32 mSlope1; // at 0x14

public:
    RPBoxCurve(f32 x0, f32 y0, f32 slope0, f32 x1, f32 y1, f32 slope1)
        : mX0(x0),
          mY0(y0),
          mSlope0(slope0),
          mX1(x1),
          mY1(y1),
          mSlope1(slope1) {}
    virtual ~RPBoxCurve() {}

    //! Height of the curve at x, the form the boxer's functions compile
    f32 Calc(f32 x) const {
        f32 offset = x - mX0;
        f32 t = offset / (mX1 - mX0);
        f32 square = t * t;
        f32 diff = square - t;
        return ((t + t) * diff - square) * (mY0 - mY1) + mY0 -
               offset * (t * mSlope0 -
                         (mSlope1 * diff + (mSlope0 * diff + mSlope0)));
    }

    //! Height of the curve at x
    f32 Eval(f32 x) const {
        f32 p = x - mX0;
        f32 u = p / (mX1 - mX0);
        f32 u2 = u * u;
        f32 v = u2 - u;

        return mY0 + (mY0 - mY1) * ((u + u) * v - u2) -
               p * (u * mSlope0 - (mSlope0 * v + mSlope0 + mSlope1 * v));
    }
};

//! @}

#endif
