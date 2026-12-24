#ifndef RP_UTILITY_VIEW_CLIPPER_H
#define RP_UTILITY_VIEW_CLIPPER_H
#include <Pack/types_pack.h>

#include <nw4r/math.h>

//! @addtogroup rp_utility
//! @{

/**
 * @brief View-frustum clipper state (0x4C bytes)
 *
 * Evidence: the game view allocates 0x4C bytes for it with ::operator new and keeps a
 * pointer to it beside its screen (see RPTns_802281FC.h), and this unit's four
 * functions own it: the constructor clears every member, fn_801BE810 builds the four side
 * planes at 0x8 from the corners of the field of view and stores the two half extents
 * at 0x0 and 0x4, fn_801BE7C0 transforms a point into the direction at 0x38 and stores
 * the extent radius at 0x44, and fn_801BE574 walks the planes from the state at 0x48.
 *
 * TODO(fork): placeholder type and member names, kept from the unit's own labels; no
 * string or symbol carries them.
 */
struct UnkViewClipper {
    //! @brief Clears every member
    UnkViewClipper();

    f32 m00;                  // at 0x0, half width of the field of view
    f32 m04;                  // at 0x4, half height of the field of view
    nw4r::math::VEC3 mPt0;    // at 0x8
    nw4r::math::VEC3 mPt1;    // at 0x14
    nw4r::math::VEC3 mPt2;    // at 0x20
    nw4r::math::VEC3 mPt3;    // at 0x2C
    nw4r::math::VEC3 mNormal; // at 0x38, direction the planes are tested against
    f32 m44;                  // at 0x44, extent radius
    u32 mState;               // at 0x48, last plane tested
};

//! @}

#endif
