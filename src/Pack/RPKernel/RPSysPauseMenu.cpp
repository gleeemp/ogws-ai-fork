#include <Pack/RPKernel.h>

extern "C" void* fn_801A0BE0(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Drawable view of the frame cursor
 *
 * @details RPUtlLytFrameCursor is not defined yet; draw() is its fourth
 * virtual function (vtable offset 0x14 in this build).
 */
class RPUtlLytFrameCursorDrawable {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void draw();
};

void RPSysPauseMenu::draw() {
    if (!mUNK_0x78) {
        mLayout->draw();
        reinterpret_cast<RPUtlLytFrameCursorDrawable*>(mUtlCursor)->draw();
    }
}

RPSysPauseMenu::~RPSysPauseMenu() {}
