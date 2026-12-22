#ifndef RP_UTILITY_MODEL_H
#define RP_UTILITY_MODEL_H
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

#include <nw4r/math.h>

// Forward declarations
class RPGrpModel;

//! @addtogroup rp_utility
//! @{

/**
 * @brief Object that owns one model and places it at a position, a rotation and
 * a scale (0x44 bytes)
 *
 * Evidence: its constructor zeroes the model at 0x4, copies the default
 * position lbl_804A4770 to 0x8, the default rotation lbl_804A47AC to 0x14 and
 * the default scale lbl_804A47A0 to 0x38, and stores the class's vtable;
 * fn_801BE3CC builds RPGrpModel::Construct into 0x4, fn_801BE340 enters that
 * model into the draw list and fn_801BE348 places it with a matrix from 0x8 and
 * 0x14 and the scale from 0x38.
 *
 * The destructor is inline here: a class that derives from this one calls
 * RP_DEBUG_STUB_2's destructor directly and tests `this` twice in its deleting
 * destructor, which MWCC only emits for an inlined base destructor (the shape
 * RPTns_802281FC.h records for Unk803C42A8).
 *
 * TODO(fork): placeholder name, taken from the vtable label. No string or
 * symbol carries the class's name.
 */
class Unk803C17E8 : public RP_DEBUG_STUB_2 {
public:
    Unk803C17E8();
    virtual ~Unk803C17E8() {} // at 0x8

    RPGrpModel* mpModel;     // at 0x4
    nw4r::math::VEC3 mPos;   // at 0x8
    nw4r::math::MTX33 mRot;  // at 0x14
    nw4r::math::VEC3 mScale; // at 0x38
};

//! @}

#endif
