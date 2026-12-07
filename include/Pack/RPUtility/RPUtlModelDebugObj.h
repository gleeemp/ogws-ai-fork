#ifndef RP_UTILITY_MODEL_DEBUG_OBJ_H
#define RP_UTILITY_MODEL_DEBUG_OBJ_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

// Forward declarations
class RPGrpModel;

//! @addtogroup rp_utility
//! @{

/******************************************************************************
 *
 * RPUtlModelDebugObj
 *
 ******************************************************************************/

/**
 * @brief Object that owns one model and draws it on request (0xC bytes)
 *
 * Layout evidence: fn_801C1908 in RPUtlModelDebug.cpp constructs it with
 * __ct__15RP_DEBUG_STUB_1Fv and clears the model pointer; fn_801C1838 creates
 * the model into 0x4; and the objects RPBsbFieldCloud allocates for the field
 * clouds set their vtable (lbl_803C54B8) and their flag at 0x8, which the
 * update slot of that vtable tests before it enters the model.
 *
 * TODO(fork): placeholder name; RPUtlModelDebug.cpp declares this object as
 * UnkModelDebug and reaches the model through a struct view, so neither name
 * is evidence. Its virtual functions (the destructor, a model setup, an empty
 * slot, the model calculation and the frame update) are still fn_ symbols in
 * the units that define them.
 */
class RPUtlModelDebugObj : public RP_DEBUG_STUB_1 {
public:
    RPGrpModel* mpModel; // at 0x4
    bool mUnk8;          // at 0x8
};

//! @}

#endif
