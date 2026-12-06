#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

// Declarations of functions defined in other units
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __ct__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pStub);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pStub,
                                          int freeFlag);

// Declarations of data defined in other units
extern "C" void* lbl_803C4B40[];

/**
 * @brief Object operated on by this unit
 */
class Unk8023F968 : public RP_DEBUG_STUB_2 {
public:
    virtual void v0(); // at 0x0C
    virtual void v1(); // at 0x10
    virtual void v2(); // at 0x14
    virtual void v3(); // at 0x18
    virtual void v4(); // at 0x1C

public:
    s32 mState; // at 0x4
};

/**
 * @brief Constructor
 */
extern "C" Unk8023F968* fn_802400A4(Unk8023F968* pObj) {
    __ct__15RP_DEBUG_STUB_2Fv(pObj);
    *(void**)pObj = lbl_803C4B40;
    return pObj;
}

/**
 * @brief Deleting destructor
 */
extern "C" Unk8023F968* fn_802400E0(Unk8023F968* pObj, s32 flag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        if (flag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Deleting destructor
 */
extern "C" Unk8023F968* fn_8023FFB0(Unk8023F968* pObj, s32 flag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        if (flag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_80240028() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_8024004C() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_80240070() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_8024008C() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_802400A0() {}

/**
 * @brief Calls the first virtual function of the object
 */
extern "C" void fn_80240090(Unk8023F968* pObj) {
    pObj->v0();
}

/**
 * @brief Marks the object as running and calls its second virtual function
 */
extern "C" void fn_80240074(Unk8023F968* pObj) {
    pObj->mState = 1;
    pObj->v1();
}

/**
 * @brief Calls the third virtual function of the object when it is running
 */
extern "C" void fn_80240050(Unk8023F968* pObj) {
    if (pObj->mState != 0) {
        pObj->v2();
    }
}

/**
 * @brief Calls the fourth virtual function of the object when it is running
 */
extern "C" void fn_8024002C(Unk8023F968* pObj) {
    if (pObj->mState != 0) {
        pObj->v3();
    }
}

/**
 * @brief Calls the fifth virtual function of the object when it is running
 */
extern "C" void fn_80240008(Unk8023F968* pObj) {
    if (pObj->mState != 0) {
        pObj->v4();
    }
}
