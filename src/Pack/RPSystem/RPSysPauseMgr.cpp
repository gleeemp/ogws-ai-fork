#include <Pack/RPKernel.h>
#include <Pack/RPSingleton.h>
#include <Pack/RPSystem.h>

extern "C" void fn_801A1DAC(RPSysPauseMenu* pMenu);

RP_SINGLETON_IMPL_EX(RPSysPauseMgr);

void RPSysPauseMgr::draw() {
    if (isPause()) {
        mPauseMenu->draw();
    }
}

extern "C" void fn_8018D418(RPSysPauseMgr* pMgr) {
    fn_801A1DAC(pMgr->getPauseMenu());
}

/**
 * @brief Destructor
 */
RPSysPauseMgr::~RPSysPauseMgr() {
    //TODO(texline): delete mPauseMenu (it does not have a singleton)
}

extern "C" void __dl__FPv(void* pBlock);
extern "C" void fn_801A0BE0(void* pObj, int flag);
extern "C" u32 lbl_803B9978[];

extern "C" void* fn_8018CC6C(void* pThis, int freeFlag) {
    if (pThis != NULL) {
        *(u32**)pThis = lbl_803B9978;
        fn_801A0BE0(*(void**)((u8*)pThis + 0x1F0), 1);
        if (freeFlag > 0) {
            __dl__FPv(pThis);
        }
    }
    return pThis;
}
