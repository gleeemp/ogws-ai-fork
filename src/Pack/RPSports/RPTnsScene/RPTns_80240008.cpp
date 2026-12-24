#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023F968.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802437EC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80247C44.h>

/**
 * @brief Constructor
 */
Unk8023F968::Unk8023F968() {}

/**
 * @brief Does nothing
 */
void Unk8023F968::v0() {}

/**
 * @brief Calls the first virtual function of the object
 */
extern "C" void fn_80240090(Unk8023F968* pObj) {
    pObj->v0();
}

/**
 * @brief Does nothing
 */
void Unk8023F968::v1() {}

/**
 * @brief Marks the object as running and calls its second virtual function
 */
extern "C" void fn_80240074(Unk8023F968* pObj) {
    pObj->mState = 1;
    pObj->v1();
}

/**
 * @brief Does nothing
 */
void Unk8023F968::v2() {}

/**
 * @brief Calls the third virtual function of the object when it is running
 */
extern "C" void fn_80240050(Unk8023F968* pObj) {
    if (pObj->mState != 0) {
        pObj->v2();
    }
}

/**
 * @brief Does nothing
 */
void Unk8023F968::v3() {}

/**
 * @brief Calls the fourth virtual function of the object when it is running
 */
extern "C" void fn_8024002C(Unk8023F968* pObj) {
    if (pObj->mState != 0) {
        pObj->v3();
    }
}

/**
 * @brief Does nothing
 */
void Unk8023F968::v4() {}

/**
 * @brief Calls the fifth virtual function of the object when it is running
 */
extern "C" void fn_80240008(Unk8023F968* pObj) {
    if (pObj->mState != 0) {
        pObj->v4();
    }
}
