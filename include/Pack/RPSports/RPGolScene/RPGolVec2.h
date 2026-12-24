#ifndef RP_GOL_SCENE_VEC2_H
#define RP_GOL_SCENE_VEC2_H
#include <Pack/types_pack.h>

#include <nw4r/math.h>

//! @addtogroup rp_gol_scene
//! @{

/**
 * @brief Point or direction on the golf course, seen from above
 * fabricated: name only; its destructor is a function of its own
 */
struct RPGolVec2 : public nw4r::math::VEC2 {
    RPGolVec2(f32 fx, f32 fy) : nw4r::math::VEC2(fx, fy) {}
    ~RPGolVec2() {}
};

//! @}

#endif
