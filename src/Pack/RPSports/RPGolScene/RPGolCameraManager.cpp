#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolCameraSet.h>
#include <Pack/RPSports/RPGolScene/RPGolVec2.h>

// Extern Functions
extern "C" void fn_802C441C(void* pObj, void* value);
extern "C" void fn_802949EC(void* pMgr, void* pObj);
extern "C" void fn_802949D0(void* pMgr, void* pObj);
extern "C" void fn_802949B4(void* pMgr, void* pObj);
extern "C" u8 fn_8029C178(void* pObj);
extern "C" void fn_8029C180(void* pObj);
extern "C" void fn_802B6A68(void* pObj);
extern "C" void fn_802B51D0(void* pObj, void* pArg);

// Extern Data
extern void* lbl_804BF868;
extern "C" Unk8029C180Root* lbl_804BF8D0;
extern "C" nw4r::math::VEC3* fn_80292294(void* pObj);
extern "C" f32 fn_802B7448();
extern "C" s32 fn_802970BC(RPGolSimulateManagerObj* pObj);
extern "C" void fn_8029BBE0();
extern "C" s32 fn_8029BBB4();
extern "C" void fn_8029BBEC();
extern "C" void fn_8029BCC4(f32, f32, f32, f32);
extern "C" void fn_8029BE8C(void* pObj);
extern "C" void fn_80294900(void* pArg1, void* pArg2);
extern "C" void fn_80290390(void* pObj);

#define sInstance lbl_804BF860

/**
 * @brief Tests whether two points are farther apart than a distance, seen from above
 * fabricated: the inlined helper is inferred from the repeated code
 */
static inline bool IsFarther(const nw4r::math::VEC3* pA,
                             const nw4r::math::VEC3* pB, f32 distance) {
    RPGolVec2 diff(pA->x - pB->x, pA->z - pB->z);

    return diff.x * diff.x + diff.y * diff.y > distance * distance;
}

/**
 * @brief Tests whether two points are closer than a distance, seen from above
 * fabricated: the inlined helper is inferred from the repeated code
 */
static inline bool IsCloser(const nw4r::math::VEC3* pA,
                            const nw4r::math::VEC3* pB, f32 distance) {
    RPGolVec2 diff(pA->x - pB->x, pA->z - pB->z);

    return diff.x * diff.x + diff.y * diff.y < distance * distance;
}

/**
 * @brief Tests whether the ball is in flight
 */
static inline s32 IsFlying(const RPGolSimulateManagerObj* pBall) {
    s32 check = 0;
    if (pBall->field_138 == 0 && pBall->field_114 >= 0) {
        check = 1;
    }
    return check;
}

/**
 * @brief Tests whether the camera in use follows the ball
 */
static inline s32 IsFollowing() {
    s32 state = sInstance->mp0C->mState;
    s32 valid = 1;
    bool playing = state == 1 || state == 2;

    if (!playing && state != 5) {
        valid = 0;
    }
    return valid;
}

/**
 * @brief Updates the camera manager's state and objects
 *
 * @param pMgr Camera manager
 */
// TODO(fork): 99.29% registers: all instructions match; the callee-saved pointers
// pMgr/pBall/pMark are assigned in a different order (retail pMgr r31, pBall r28,
// pMark r29; ours r29, r31, r28).
extern "C" void fn_8028F0E8(RPGolCameraManager* pMgr) {
    RPGolSimulateManagerObj* pBall = lbl_804BF890->pCurrent;
    nw4r::math::VEC3* pPos = pBall->mpUnk4C;
    nw4r::math::VEC3* pMark = fn_80292294(lbl_804BF868);
    Unk8029C180Ctx* pContext = lbl_804BF8D0->pContext;

    if (IsFollowing()) {
        f32 radius = fn_802B7448();

        if (IsFarther(pPos, pMark, radius) && IsCloser(pPos, pMark, 5.0f) &&
            IsFarther(&pContext->mPos, pMark, 10.0f) &&
            pBall->field_84 < 0.05f) {
            fn_8029BBE0();
        }
    }

    if (IsFlying(pBall) && fn_802970BC(pBall) != 0 && pPos->y < pMark->y &&
        IsCloser(pPos, pMark, fn_802B7448()) && IsFollowing()) {
        fn_8029BCC4(0.18f, 0.2f, 0.4f, 4.712389f);
    } else if (pBall->field_90 == 10) {
        if (++pMgr->m14 >= 8 &&
            IsFarther(&pContext->mPos, pMark, 10.0f)) {
            fn_8029BBE0();
        }
    } else {
        pMgr->m14--;
        if (pMgr->m14 < 0) {
            pMgr->m14 = 0;
        }
    }

    if (fn_8029BBB4() == 0) {
        pMgr->mp08->unk1C();
    }
    fn_8029BE8C(pMgr->mp0C);
    fn_80294900(lbl_804BF870, pMgr->mp0C);
    fn_80290390(pMgr->mp0C->mpRow);
    pMgr->mp30->unk1C();
    fn_8029BE8C(pMgr->mp30);
    fn_8029BBEC();
}

/**
 * @brief Updates every object of the manager and resets the state
 *
 * @param pMgr Camera manager
 */
extern "C" void fn_8028EF98(RPGolCameraManager* pMgr) {
    RPGolCamera* pObj;

    pMgr->mp18->Reset();
    pMgr->mp1C->Reset();
    pMgr->mp20->Reset();
    pMgr->mp24->Reset();
    pMgr->mp28->Reset();
    pMgr->mp2C->Reset();
    fn_802949EC(lbl_804BF870, pMgr->mp30);
    fn_802949D0(lbl_804BF870, pMgr->mp34);
    pMgr->mp38->Reset();
    fn_802949B4(lbl_804BF870, pMgr->mp38);

    pObj = pMgr->mp18;
    pMgr->mp08 = NULL;
    pMgr->mp0C = NULL;

    pMgr->SetObject(pObj);
}

/**
 * @brief Updates the current object and forwards an argument
 */
extern "C" void fn_8028EED0(RPGolCameraManager* pMgr, void* pArg) {
    RPGolCamera* pObj = pMgr->mp18;

    pMgr->SetObject(pObj);
    fn_802B51D0(pMgr->mp30, pArg);
}

/**
 * @brief Does nothing
 */
extern "C" void fn_8028EECC() {}

/**
 * @brief Forwards the manager's object to a callee
 */
extern "C" void fn_8028EEC4(RPGolCameraManager* pMgr) {
    fn_802B6A68(pMgr->mp2C);
}

/**
 * @brief Updates the current object
 */
extern "C" void fn_8028EE18(RPGolCameraManager* pMgr) {
    RPGolCamera* pObj = pMgr->mp20;

    pMgr->SetObject(pObj);
}

/**
 * @brief Initializes the current object
 */
extern "C" void fn_8028EE0C() {
    fn_8029C180(sInstance->mp18);
}

/**
 * @brief Clears the current object's flag
 */
extern "C" void fn_8028EDF8() {
    sInstance->mp18->m54 = 0;
}

/**
 * @brief Tests whether the current object is in state 1
 */
extern "C" s32 fn_8028EDDC() {
    return sInstance->mp0C->mState == 1;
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
 * @brief Returns one of the manager's objects
 */
extern "C" RPGolCamera* fn_8028ED90() {
    return sInstance->mp30;
}

/**
 * @brief Returns the current field of view
 */
extern "C" f32 fn_8028ED60() {
    RPGolCameraManager* pMgr = sInstance;
    RPGolCamera* pCur = pMgr->mp0C;

    if (pCur->mState != 1) {
        return 0.0f;
    }
    return 1.0f - pMgr->mp18->m50;
}

/**
 * @brief Tests whether the object has more entries
 */
extern "C" s32 fn_8028ED30(RPGolCameraManager* pMgr) {
    RPGolCameraAnim* pObj = pMgr->mp2C;

    return pMgr->mp0C == pObj && pObj->m4C < pObj->m50;
}

/**
 * @brief Updates one of the manager's objects
 */
extern "C" void fn_8028EC84(RPGolCameraManager* pMgr) {
    RPGolCameraAnim* pObj = pMgr->mp2C;

    pMgr->SetObject(pObj);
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
 * @brief Updates the current object
 */
extern "C" void fn_8028EB20() {
    RPGolCameraManager* pMgr = sInstance;

    pMgr->SetObject(pMgr->mp18);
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
 * @brief Calls the object's update when the active and stored objects match
 */
extern "C" void fn_8028EAE0(RPGolCameraManager* pMgr, void* value) {
    RPGolCamera* pObj = pMgr->mp24;

    if (pMgr->mp0C == pObj) {
        fn_802C441C(pObj, value);
    }
}
