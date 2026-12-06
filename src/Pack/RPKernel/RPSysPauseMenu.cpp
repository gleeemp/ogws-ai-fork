#include <Pack/RPKernel.h>

extern "C" void __dl__FPv(void* pBlock);

extern "C" void* fn_801A0BE0(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        __dl__FPv(pObj);
    }
    return pObj;
}

void RPSysPauseMenu::draw() {
    if (!mUNK_0x78) {
        mLayout->draw();
        //! todo(texline): define RPUtlLytFrameCursor
        // mUtlCursor->draw();
    }
}

RPSysPauseMenu::~RPSysPauseMenu() {}
