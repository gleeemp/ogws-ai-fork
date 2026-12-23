#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>

// Extern Functions
extern "C" void fn_802C441C(void* pObj, void* value);
extern "C" void fn_80294A08(void* pMgr, void* pObj);
extern "C" void fn_802949EC(void* pMgr, void* pObj);
extern "C" void fn_802949D0(void* pMgr, void* pObj);
extern "C" void fn_802949B4(void* pMgr, void* pObj);
extern "C" void fn_8029B240(void* pMgr);
extern "C" void fn_8029BCFC();
extern "C" u8 fn_8029C178(void* pObj);
extern "C" void fn_8029C180(void* pObj);
extern "C" void fn_802B6A68(void* pObj);
extern "C" void fn_802B51D0(void* pObj, void* pArg);

// Extern Data
extern RPGolCameraManager* lbl_804BF860;
extern void* lbl_804BF868;
extern void* lbl_804BF870;
extern void* lbl_804BF890;
extern void* lbl_804BF8D0;
extern f32 lbl_804C3EA8;
extern f32 lbl_804C3EAC;

#define sInstance lbl_804BF860

inline void RPGolCameraManager::SetObject(RPGolCameraObject* pObj) {
    if (mp08 != NULL) {
        pObj->unk18(mp08);
    } else {
        pObj->unk14();
    }

    if (mp0C == mp08) {
        mp08 = pObj;
        mp0C = pObj;
        fn_80294A08(lbl_804BF870, pObj);
    } else {
        mp08 = pObj;
    }

    fn_8029B240(lbl_804BF890);
    fn_8029BCFC();
    m14 = 0;
}

/**
 * @brief Calls the object's update when the active and stored objects match
 */
extern "C" void fn_8028EAE0(RPGolCameraManager* pMgr, void* value) {
    RPGolCameraObject* pObj = pMgr->mp24;

    if (pMgr->mp0C == pObj) {
        fn_802C441C(pObj, value);
    }
}

/**
 * @brief Tests whether the manager has a pending object
 */
extern "C" u8 fn_8028EAFC() {
    RPGolCameraManager* pMgr = sInstance;

    if (pMgr->mp0C != pMgr->mp18) {
        return 0;
    }
    return fn_8029C178(pMgr->mp18);
}

/**
 * @brief Updates the current object
 */
extern "C" void fn_8028EB20() {
    RPGolCameraManager* pMgr = sInstance;

    pMgr->SetObject(pMgr->mp18);
}

/**
 * @brief Updates the current object and marks it active
 */
extern "C" void fn_8028EBCC() {
    RPGolCameraManager* pMgr = sInstance;

    pMgr->SetObject(pMgr->mp18);
    pMgr->mp18->m55 = 1;
}

/**
 * @brief Updates one of the manager's objects
 */
extern "C" void fn_8028EC84(RPGolCameraManager* pMgr) {
    RPGolCameraAnim* pObj = pMgr->mp2C;

    pMgr->SetObject(pObj);
}

/**
 * @brief Tests whether the object has more entries
 */
extern "C" s32 fn_8028ED30(RPGolCameraManager* pMgr) {
    RPGolCameraAnim* pObj = pMgr->mp2C;

    return pMgr->mp0C == pObj && pObj->m4C < pObj->m50;
}

/**
 * @brief Returns the current field of view
 */
extern "C" f32 fn_8028ED60() {
    RPGolCameraManager* pMgr = sInstance;
    RPGolCameraObject* pCur = pMgr->mp0C;

    if (pCur->mState != 1) {
        return lbl_804C3EA8;
    }
    return lbl_804C3EAC - pMgr->mp18->m50;
}

/**
 * @brief Returns one of the manager's objects
 */
extern "C" RPGolCameraObject* fn_8028ED90() {
    return sInstance->mp30;
}

/**
 * @brief Tests whether the current object is in a valid state
 */
extern "C" s32 fn_8028ED9C() {
    s32 state = sInstance->mp0C->mState;
    s32 valid = 1;
    bool playing = state == 1 || state == 2;

    if (!playing && state != 5) {
        valid = 0;
    }
    return valid;
}

/**
 * @brief Tests whether the current object is in state 1
 */
extern "C" s32 fn_8028EDDC() {
    return sInstance->mp0C->mState == 1;
}

/**
 * @brief Clears the current object's flag
 */
extern "C" void fn_8028EDF8() {
    sInstance->mp18->m54 = 0;
}

/**
 * @brief Initializes the current object
 */
extern "C" void fn_8028EE0C() {
    fn_8029C180(sInstance->mp18);
}

/**
 * @brief Updates the current object
 */
extern "C" void fn_8028EE18(RPGolCameraManager* pMgr) {
    RPGolCameraObject* pObj = pMgr->mp20;

    pMgr->SetObject(pObj);
}

/**
 * @brief Forwards the manager's object to a callee
 */
extern "C" void fn_8028EEC4(RPGolCameraManager* pMgr) {
    fn_802B6A68(pMgr->mp2C);
}

/**
 * @brief Does nothing
 */
extern "C" void fn_8028EECC() {}

/**
 * @brief Updates the current object and forwards an argument
 */
extern "C" void fn_8028EED0(RPGolCameraManager* pMgr, void* pArg) {
    RPGolCameraObject* pObj = pMgr->mp18;

    pMgr->SetObject(pObj);
    fn_802B51D0(pMgr->mp30, pArg);
}

// Extern Functions (camera manager object)
// TODO(fork): mangled base-ctor kept: the derived class this constructor belongs to is not
// declared, so only its own constructor gives the base call plus retail's vtable store.
extern "C" void __ct__15RP_DEBUG_STUB_1Fv(void* pObj);
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int freeFlag);
extern "C" void* fn_8029C998(void* pObj);
extern "C" void* fn_802A7930(void* pObj);
extern "C" void* fn_802C75B4(void* pObj);
extern "C" void* fn_802C5830(void* pObj);
extern "C" void* fn_802C6800(void* pObj);
extern "C" void* fn_802B6B20(void* pObj);
extern "C" void* fn_802B54A0(void* pObj);
extern "C" void* fn_802B8478(void* pObj);
extern "C" void* fn_802B83D0(void* pObj);

// Extern Data (camera manager object)
extern u8 lbl_803C77DC[];
extern u8 lbl_803C77D0[];

// Extern Functions (camera manager update)
extern "C" u8* fn_80292294(void* pObj);
extern "C" f32 fn_802B7448();
extern "C" s32 fn_802970BC(u8* pObj);
extern "C" void fn_8029BBE0();
extern "C" s32 fn_8029BBB4();
extern "C" void fn_8029BBEC();
extern "C" void fn_8029BCC4(f32, f32, f32, f32);
extern "C" void fn_8029BE8C(void* pObj);
extern "C" void fn_80294900(void* pArg1, void* pArg2);
extern "C" void fn_80290390(void* pObj);

// Extern Data (camera manager update)
extern f32 lbl_804C3EB0;
extern f32 lbl_804C3EB4;
extern f32 lbl_804C3EB8;
extern f32 lbl_804C3EBC;
extern f32 lbl_804C3EC0;
extern f32 lbl_804C3EC4;
extern f32 lbl_804C3EC8;

/**
 * @brief Updates the camera manager's state and objects
 *
 * @param pMgr Camera manager
 */
// TODO(fork): 92.18% registers: retail materializes each float compare as a bool value, and the
// callee-saved allocation and the 0x10-larger frame differ.
extern "C" void fn_8028F0E8(RPGolCameraManager* pMgr) {
    u8* pCtx = *(u8**)((u8*)lbl_804BF890 + 0x6B4);
    u8* pSelf = *(u8**)(pCtx + 0x4C);
    u8* pTarget = (u8*)fn_80292294(lbl_804BF868);
    u8* pAudio = *(u8**)((u8*)lbl_804BF8D0 + 0x334);

    s32 state = sInstance->mp0C->mState;
    bool playing = state == 1 || state == 2;
    bool enabled = playing || state == 5;

    if (enabled) {
        f32 radius = fn_802B7448();

        struct Vec2 {
            f32 x;
            f32 z;
        } v;
        v.z = *(f32*)(pSelf + 0x8) - *(f32*)(pTarget + 0x8);
        v.x = *(f32*)(pSelf + 0x0) - *(f32*)(pTarget + 0x0);
        f32 distSq = v.x * v.x + v.z * v.z;

        if (distSq <= radius * radius) {
            if (distSq >= lbl_804C3EB0) {
                v.z = *(f32*)(pAudio + 0x5C) - *(f32*)(pTarget + 0x8);
                v.x = *(f32*)(pAudio + 0x54) - *(f32*)(pTarget + 0x0);
                f32 targetSq = v.x * v.x + v.z * v.z;

                if (targetSq <= lbl_804C3EB4 && *(f32*)(pCtx + 0x84) < lbl_804C3EB8) {
                    fn_8029BBE0();
                }
            }
        }
    }

    s32 check = 0;
    if (*(s32*)(pCtx + 0x138) == 0 && *(s32*)(pCtx + 0x114) >= 0) {
        check = 1;
    }

    if (check) {
        if (fn_802970BC(pCtx) != 0) {
            if (*(f32*)(pSelf + 0x4) < *(f32*)(pTarget + 0x4)) {
                f32 radius = fn_802B7448();

                struct Vec2 {
                    f32 x;
                    f32 z;
                } v;
                v.z = *(f32*)(pSelf + 0x8) - *(f32*)(pTarget + 0x8);
                v.x = *(f32*)(pSelf + 0x0) - *(f32*)(pTarget + 0x0);
                f32 distSq = v.x * v.x + v.z * v.z;

                bool close = distSq < radius * radius;
                if (close) {
                    s32 state2 = sInstance->mp0C->mState;
                    bool playing2 = state2 == 1 || state2 == 2;
                    enabled = playing2 || state2 == 5;

                    if (enabled) {
                        fn_8029BCC4(lbl_804C3EBC, lbl_804C3EC0, lbl_804C3EC4, lbl_804C3EC8);
                        goto after;
                    }
                }
            }
        }
    }

    if (*(u16*)(pCtx + 0x90) == 10) {
        if (++pMgr->m14 >= 8) {
            struct Vec2 {
                f32 x;
                f32 z;
            } v;
            v.z = *(f32*)(pAudio + 0x5C) - *(f32*)(pTarget + 0x8);
            v.x = *(f32*)(pAudio + 0x54) - *(f32*)(pTarget + 0x0);
            f32 targetSq = v.x * v.x + v.z * v.z;

            if (targetSq <= lbl_804C3EB4) {
                fn_8029BBE0();
            }
        }
    } else {
        pMgr->m14--;
        if (pMgr->m14 < 0) {
            pMgr->m14 = 0;
        }
    }

after:
    if (fn_8029BBB4() == 0) {
        pMgr->mp08->unk1C();
    }
    fn_8029BE8C(pMgr->mp0C);
    fn_80294900(lbl_804BF870, pMgr->mp0C);
    fn_80290390(*(void**)((u8*)pMgr->mp0C + 0x3C));
    pMgr->mp30->unk1C();
    fn_8029BE8C(pMgr->mp30);
    fn_8029BBEC();
}

/**
 * @brief Destructor that optionally frees the object
 */
extern "C" void* fn_8028F3E0(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_8028F420(void) {}

// Extern Functions (camera state update)
extern "C" s32 fn_802C5B18(void* pObj);
extern "C" s32 fn_802A7A00(void* pArg, void* pObj);
extern "C" s32 fn_802A79F8(void* pArg, void* pObj);
extern "C" s32 fn_802C5A14(void* pObj);

// Extern Data (camera state update)
extern f32 lbl_804C3ECC;

/**
 * @brief Updates the camera object for the manager's current state
 *
 * @param pMgr Camera manager
 */
// TODO(fork): 97.90% registers: retail keeps pMgr in r30 and the state in r31; every instruction is identical.
// Reading the state through a temporary pointer, an untyped parameter, a reference, a const parameter and an
// unsigned state all leave our assignment (pMgr r31, state r30) as it is.
extern "C" void fn_8028F424(RPGolCameraManager* pMgr) {
    s32 state = *(s32*)((u8*)pMgr->mp08 + 4);

    switch (state) {
    case 1: {
        s32 result = fn_802C5B18(pMgr->mp18);
        if (result == 1) {
            RPGolCameraObject* pObj = pMgr->mp28;

            if (pMgr->mp08 != NULL) {
                pObj->unk18(pMgr->mp08);
            } else {
                pObj->unk14();
            }

            if (pMgr->mp0C == pMgr->mp08) {
                pMgr->mp08 = pObj;
                pMgr->mp0C = pObj;
                fn_80294A08(lbl_804BF870, pObj);
            } else {
                pMgr->mp08 = pObj;
            }

            fn_8029B240(lbl_804BF890);
            fn_8029BCFC();
            pMgr->m14 = 0;
        } else if (result == 2 && fn_802A7A00(pMgr->mp04, pMgr->mp18) != 0) {
            RPGolCameraObject* pObj = pMgr->mp1C;

            if (pMgr->mp08 != NULL) {
                pObj->unk18(pMgr->mp08);
            } else {
                pObj->unk14();
            }

            if (pMgr->mp0C == pMgr->mp08) {
                pMgr->mp08 = pObj;
                pMgr->mp0C = pObj;
                fn_80294A08(lbl_804BF870, pObj);
            } else {
                pMgr->mp08 = pObj;
            }

            fn_8029B240(lbl_804BF890);
            fn_8029BCFC();
            pMgr->m14 = 0;
        }
        break;
    }
    case 2:
        if (fn_802A79F8(pMgr->mp04, pMgr->mp1C) != 0) {
            RPGolCameraObject* pObj = pMgr->mp24;

            if (pMgr->mp08 != NULL) {
                pObj->unk18(pMgr->mp08);
            } else {
                pObj->unk14();
            }

            if (pMgr->mp0C == pMgr->mp08) {
                pMgr->mp08 = pObj;
                pMgr->mp0C = pObj;
                fn_80294A08(lbl_804BF870, pObj);
            } else {
                pMgr->mp08 = pObj;
            }

            fn_8029B240(lbl_804BF890);
            fn_8029BCFC();
            pMgr->m14 = 0;
        }
        break;
    case 5:
        if (fn_802C5A14(pMgr->mp28) != 0) {
            RPGolCameraObject* pObj = pMgr->mp24;

            if (pMgr->mp08 != NULL) {
                pObj->unk18(pMgr->mp08);
            } else {
                pObj->unk14();
            }

            if (pMgr->mp0C == pMgr->mp08) {
                pMgr->mp08 = pObj;
                pMgr->mp0C = pObj;
                fn_80294A08(lbl_804BF870, pObj);
            } else {
                pMgr->mp08 = pObj;
            }

            fn_8029B240(lbl_804BF890);
            fn_8029BCFC();
            pMgr->m14 = 0;
        }
        break;
    }

    if (state == 1 || state == 2 || state == 5) {
        if (*(f32*)(*(u8**)((u8*)pMgr->mp08 + 0x3C) + 0x10) < lbl_804C3ECC) {
            RPGolCameraObject* pObj = pMgr->mp24;

            if (pMgr->mp08 != NULL) {
                pObj->unk18(pMgr->mp08);
            } else {
                pObj->unk14();
            }

            if (pMgr->mp0C == pMgr->mp08) {
                pMgr->mp08 = pObj;
                pMgr->mp0C = pObj;
                fn_80294A08(lbl_804BF870, pObj);
            } else {
                pMgr->mp08 = pObj;
            }

            fn_8029B240(lbl_804BF890);
            fn_8029BCFC();
            pMgr->m14 = 0;
        }
    }
}

/**
 * @brief Destructor that optionally frees the object
 */
extern "C" void* fn_8028F77C(RPGolCameraManager* pObj, int freeFlag) {
    if (pObj != NULL) {
        pObj->RPGolCameraManager::~RPGolCameraManager();
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Constructor
 */
extern "C" void* fn_8028F7D8(RPGolCameraManager* pThis) {
    // TODO(fork): R13 kept, only the class's own constructor emits retail's base
    // constructor call: placement new adds the null check MWCC puts in front of it and
    // C++98 has no other way to call a base constructor, so the mangled name stays.
    __ct__15RP_DEBUG_STUB_1Fv(pThis);
    *(void**)pThis = lbl_803C77DC;

    RPGolCameraStub* pStub = (RPGolCameraStub*)::operator new(4);
    if (pStub != NULL) {
        __ct__15RP_DEBUG_STUB_1Fv(pStub);
        *(void**)pStub = lbl_803C77D0;
    }
    pThis->mp04 = pStub;
    pThis->mp08 = NULL;
    pThis->mp0C = NULL;

    void* pObj;
    pObj = ::operator new(0x58);
    if (pObj != NULL) {
        pObj = fn_8029C998(pObj);
    }
    pThis->mp18 = (RPGolCameraStatic*)pObj;

    pObj = ::operator new(0x68);
    if (pObj != NULL) {
        pObj = fn_802A7930(pObj);
    }
    pThis->mp1C = (RPGolCameraObject*)pObj;

    pObj = ::operator new(0x48);
    if (pObj != NULL) {
        pObj = fn_802C75B4(pObj);
    }
    pThis->mp20 = (RPGolCameraObject*)pObj;

    pObj = ::operator new(0x80);
    if (pObj != NULL) {
        pObj = fn_802C5830(pObj);
    }
    pThis->mp24 = (RPGolCameraObject*)pObj;

    pObj = ::operator new(0xB8);
    if (pObj != NULL) {
        pObj = fn_802C6800(pObj);
    }
    pThis->mp28 = (RPGolCameraObject*)pObj;

    pObj = ::operator new(0x54);
    if (pObj != NULL) {
        pObj = fn_802B6B20(pObj);
    }
    pThis->mp2C = (RPGolCameraAnim*)pObj;

    pObj = ::operator new(0x60);
    if (pObj != NULL) {
        pObj = fn_802B54A0(pObj);
    }
    pThis->mp30 = (RPGolCameraObject*)pObj;

    pObj = ::operator new(0x48);
    if (pObj != NULL) {
        pObj = fn_802B8478(pObj);
    }
    pThis->mp34 = (RPGolCameraObject*)pObj;

    pObj = ::operator new(0x48);
    if (pObj != NULL) {
        pObj = fn_802B83D0(pObj);
    }
    pThis->mp38 = (RPGolCameraObject*)pObj;

    return pThis;
}

/**
 * @brief Deletes the global camera manager
 */
extern "C" void fn_8028F928(void) {
    RPGolCameraManager* pObj = lbl_804BF860;

    delete pObj;
    lbl_804BF860 = NULL;
}

/**
 * @brief Creates the global camera manager
 */
extern "C" void fn_8028F96C(void) {
    RPGolCameraManager* pObj = (RPGolCameraManager*)::operator new(0x3C);
    if (pObj != NULL) {
        pObj = (RPGolCameraManager*)fn_8028F7D8(pObj);
    }
    lbl_804BF860 = pObj;
}

/**
 * @brief Destructor that optionally frees the object
 */
extern "C" void* fn_8028F9A0(RPGolCameraStub* pObj, int freeFlag) {
    if (pObj != NULL) {
        pObj->RPGolCameraStub::~RPGolCameraStub();
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Updates every object of the manager and resets the state
 *
 * @param pMgr Camera manager
 */
extern "C" void fn_8028EF98(RPGolCameraManager* pMgr) {
    RPGolCameraObject* pObj;

    pMgr->mp18->unk10();
    pMgr->mp1C->unk10();
    pMgr->mp20->unk10();
    pMgr->mp24->unk10();
    pMgr->mp28->unk10();
    pMgr->mp2C->unk10();
    fn_802949EC(lbl_804BF870, pMgr->mp30);
    fn_802949D0(lbl_804BF870, pMgr->mp34);
    pMgr->mp38->unk10();
    fn_802949B4(lbl_804BF870, pMgr->mp38);

    pObj = pMgr->mp18;
    pMgr->mp08 = NULL;
    pMgr->mp0C = NULL;

    pMgr->SetObject(pObj);
}
