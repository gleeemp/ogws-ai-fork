#ifndef RP_SYSTEM_PAUSE_MGR_H
#define RP_SYSTEM_PAUSE_MGR_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSingleton.h>

//! @addtogroup rp_system
//! @{

// Forward declarations
class RPSysPauseMgr;
class RPSysPauseMenu;

extern "C" void fn_8018CCD4(RPSysPauseMgr* pMgr);

/**
 * @brief Pause menu manager
 */
class RPSysPauseMgr {
public:
    static RPSysPauseMgr* instance() {
        return spInstance;
    }

private:
    RPSysPauseMgr(EGG::Heap* pHeap);
    virtual ~RPSysPauseMgr();

private:
    /** Heap in which this object was allocated */
    EGG::Heap* mpParentHeap;

private:
    /** Class singleton instance */
    static RPSysPauseMgr* spInstance;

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
    friend void fn_8018CCD4(RPSysPauseMgr* pMgr);

    BOOL mPause;                // at 0x8
    s32 mUNK_0x0C;              // at 0xC
    f32 mFloats_0x10[4][30];    // at 0x10
    RPSysPauseMenu* mPauseMenu; // at 0x1F0
};

//! @}

#endif
