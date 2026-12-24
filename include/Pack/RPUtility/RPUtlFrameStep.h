#ifndef RP_UTILITY_FRAME_STEP_H
#define RP_UTILITY_FRAME_STEP_H
#include <Pack/types_pack.h>

//! @addtogroup rp_utility
//! @{

extern f32 lbl_804BDC30; // frames each update stands for (RPUtlDebugStub2.cpp)

/**
 * @brief Gets the number of frames one update stands for
 */
static inline f32 GetFrameStep() {
    return lbl_804BDC30;
}

//! @}

#endif
