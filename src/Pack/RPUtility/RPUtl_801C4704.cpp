#include <Pack/RPUtility/RPUtl_801C4704.h>

#include <Pack/RPKernel/RPSysLytAnmObj.h>

/**
 * @brief Destructor
 */
Unk803C19E0::~Unk803C19E0() {}

/**
 * @brief Constructor
 */
Unk803C19E0::Unk803C19E0() {}

/**
 * @brief Stubbed for release
 *
 * TODO(fork): called on the socket with arguments in RPBow_80313028, so it is
 * probably a method; its signature is not recovered.
 */
extern "C" void fn_801C478C() {}

/**
 * @brief Returns zero
 */
u32 Unk803C19E0::unk14() {
    return 0;
}

/**
 * @brief Restarts the animation of the object's layout, once
 *
 * @param pObj Object whose animation is restarted
 */
extern "C" void fn_801C4704(Unk801C4704* pObj) {
    if (pObj->mUnk08 != 0) {
        return;
    }

    pObj->ListenPropertyEvent();
    pObj->mpAnmObj->restart();
    pObj->mUnk08 = 1;
}
