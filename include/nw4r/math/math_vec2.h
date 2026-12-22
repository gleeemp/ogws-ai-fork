#ifndef NW4R_MATH_VEC2_H
#define NW4R_MATH_VEC2_H
#include <nw4r/types_nw4r.h>

namespace nw4r {
namespace math {

// Provides a POD type that can be upcasted to the real structure.
// (Has the added benefit of forcing struct copies to use lwz/stw.)
struct _VEC2 {
    f32 x, y;
};

} // namespace math
} // namespace nw4r

#endif
