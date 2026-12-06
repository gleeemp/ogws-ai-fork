#ifndef RP_SYSTEM_PAUSE_MGR_H
#define RP_SYSTEM_PAUSE_MGR_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSingleton.h>

//! @addtogroup rp_system
//! @{

/**
 * @brief Pause menu manager
 */
class RPSysPauseMgr {
    RP_SINGLETON_DECL_EX(RPSysPauseMgr);

public:
    static RPSysPauseMgr* createInstance(EGG::Heap* pHeap);
    void init();
    void calc();
    void draw();
    bool isPause() const {
        return mPause & 1;
    }
    RPSysPauseMenu* getPauseMenu() const {
        return mPauseMenu;
    }

private:
    friend BOOL fn_8018CF28(RPSysPauseMgr* pMgr, int idx);

    BOOL mPause;
    s32 mUNK_0x0C;
    f32 mFloats_0x10[4][30];
    RPSysPauseMenu *mPauseMenu;
};

//! @}

#endif
