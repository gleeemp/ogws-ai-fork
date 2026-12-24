#ifndef RP_SPORTS_TNS_SND_FX_SETUP_H
#define RP_SPORTS_TNS_SND_FX_SETUP_H
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndFxSetup.h>

//! @addtogroup rp_tns
//! @{

/**
 * @brief Sound range and effects of the tennis scene
 */
class RPTnsSndFxSetup : public RPSndFxSetup {
public:
    virtual ~RPTnsSndFxSetup() {} // at 0x8
    virtual void setFx(s32 type); // at 0xC
};

//! @}

#endif
