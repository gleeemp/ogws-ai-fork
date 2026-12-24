#ifndef RP_SPORTS_BOX_SND_FX_SETUP_H
#define RP_SPORTS_BOX_SND_FX_SETUP_H
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndFxSetup.h>

//! @addtogroup rp_box
//! @{

/**
 * @brief Sound range and effects of the boxing scene
 */
class RPBoxSndFxSetup : public RPSndFxSetup {
public:
    virtual ~RPBoxSndFxSetup() {} // at 0x8
    virtual void setFx(s32 type); // at 0xC
};

//! @}

#endif
