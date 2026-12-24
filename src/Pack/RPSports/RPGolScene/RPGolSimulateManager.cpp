#include <Pack/RPSports/RPGolScene.h>

#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayerManager.h>
#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>

// Extern Functions
extern "C" void fn_80299890(RPGolSimulateManagerObj* pObj, int flag);
extern "C" int fn_8028ED9C();
extern "C" void fn_80296FD8(RPGolSimulateManagerObj* pObj);
extern "C" void fn_8029A724(RPGolSimulateManagerObj* pObj);
extern "C" void fn_8029A898(RPGolSimulateManagerObj* pObj);
extern "C" void fn_8029AA00(RPGolSimulateManagerObj* pObj, int idx);
extern "C" s32 fn_80297088(RPGolSimulateManagerObj* pObj);
extern "C" void fn_80297934(RPGolSimulateManagerObj* pObj);
extern "C" void fn_8029A2D0(RPGolSimulateManagerObj* pObj, s32 waiting);
extern "C" void fn_802B0394(RPGolSimulateManagerItem* pItem, s32 offset);
extern "C" void fn_802B03B8(RPGolSimulateManagerItem* pItem,
                            RPGolSimulateManagerObj* pObj);
extern "C" void fn_80299ACC(RPGolSimulateManagerObj* pObj);
extern "C" void fn_80299BE4(RPGolSimulateManagerObj* pObj);
extern "C" void fn_802973DC(RPGolSimulateManagerObj* pObj);
extern "C" void fn_802972E0(RPGolSimulateManagerObj* pObj);
extern "C" void fn_802973F4(RPGolSimulateManagerObj* pObj);
extern "C" nw4r::math::VEC3* fn_80292294(void* pCtx);
extern "C" f32 PSVECSquareDistance(const Vec* pA, const Vec* pB);
extern "C" void fn_802B020C(RPGolSimulateManagerItem* pItem);
extern "C" void fn_802B02F8(RPGolSimulateManagerItem* pItem);
extern "C" void fn_802B02A8(RPGolSimulateManagerItem* pItem, int flag);
extern "C" void fn_802B0798(RPGolSimulateManagerItem* pItem, int idx);

// Extern Data
extern "C" RPGolPlayerManager* lbl_804BF8D0;
extern "C" RPGolCameraManager* lbl_804BF860;
extern "C" void* lbl_804BF868;

/**
 * @brief Creates the instance of the manager
 */
extern "C" void fn_8029BB18() {
    lbl_804BF890 = new RPGolSimulateManager();
}

/**
 * @brief Destroys the instance of the manager, if any
 */
extern "C" void fn_8029BAD4() {
    delete lbl_804BF890;
    lbl_804BF890 = NULL;
}

/**
 * @brief Initializes every object and item for a new round
 *
 * @param pThis Manager
 */
extern "C" void fn_8029B7F0(RPGolSimulateManager* pThis) {
    for (s32 i = 0; i < 4; i++) {
        fn_80296FD8(&pThis->objects[i]);
    }

    RPGolPlayerManager* pPlayerMgr = lbl_804BF8D0;
    RPGolSimulateManagerObj* pObj =
        &pThis->objects[pPlayerMgr->mpCurrentPlayer - pPlayerMgr->mPlayers];

    pThis->pCurrent = pObj;
    fn_8029A724(pObj);

    for (s32 i = 0; i < 4; i++) {
        fn_802B02F8(&pThis->pItems[i]);
        fn_802B02A8(&pThis->pItems[i], FALSE);
    }
}

/**
 * @brief Ends the simulation of every item
 *
 * @param pThis Manager
 */
extern "C" void fn_8029B240(RPGolSimulateManager* pThis) {
    for (s32 i = 0; i < 4; i++) {
        fn_802B020C(&pThis->pItems[i]);
    }
}

/**
 * @brief Resets every item with the given flag
 *
 * @param pThis Manager
 */
extern "C" void fn_8029B29C(RPGolSimulateManager* pThis) {
    for (s32 i = 0; i < 4; i++) {
        fn_802B02A8(&pThis->pItems[i], FALSE);
    }
}

/**
 * @brief Restarts the current object when it is idle
 *
 * @param pThis Manager
 */
extern "C" void fn_8029B554(RPGolSimulateManager* pThis) {
    RPGolSimulateManagerObj* pObj = pThis->pCurrent;

    if (!pObj->field_5C) {
        return;
    }

    if (pObj->field_138 != 0) {
        return;
    }

    fn_80299890(pObj, 0);
}

/**
 * @brief Initializes every object and selects the first one
 *
 * @param pThis Manager
 */
extern "C" void fn_8029B8BC(RPGolSimulateManager* pThis) {
    for (s32 i = 0; i < 4; i++) {
        fn_8029A898(&pThis->objects[i]);
    }

    pThis->pCurrent = &pThis->objects[0];
}

/**
 * @brief Prepares every object and every item for a round
 *
 * @param pThis Manager
 */
extern "C" void fn_8029B91C(RPGolSimulateManager* pThis) {
    for (s32 i = 0; i < 4; i++) {
        fn_8029AA00(&pThis->objects[i], i);
    }

    for (s32 i = 0; i < lbl_804BF8D0->mPlayerCount; i++) {
        fn_802B0798(&pThis->pItems[i], i);
    }
}

// Whether the player's shot counter is two past its ball count.
static inline BOOL IsPlayerAtEnd(RPGolPlayer* pPlayer) { // fabricated
    return pPlayer->mUnk7C == pPlayer->mUnk78 + 2;
}

/**
 * @brief Updates the item of every player still in the round
 *
 * A player is updated when it is still playing, when it is the current
 * player, or when its ball is neither waiting nor at the end of its shot;
 * the current player is skipped while it is being played.
 *
 * @param pThis Manager
 */
extern "C" void fn_8029B2FC(RPGolSimulateManager* pThis) {
    s32 count = lbl_804BF8D0->mPlayerCount;

    for (s32 i = 0; i < count; i++) {
        bool flag;

        if (lbl_804BF8D0->mPlayers[i].mUnk78 <= 0) {
            flag = false;
        } else if (i == lbl_804BF8D0->mpCurrentPlayer -
                          lbl_804BF8D0->mPlayers &&
                   lbl_804BF8D0->mUnk33C == 0) {
            flag = true;
        } else if (lbl_804BF8D0->mPlayers[i].mUnk37 != 0 ||
                   IsPlayerAtEnd(&lbl_804BF8D0->mPlayers[i])) {
            flag = false;
        } else {
            flag = true;
        }

        if (flag) {
            bool waiting = false;

            if (i != lbl_804BF8D0->mpCurrentPlayer -
                          lbl_804BF8D0->mPlayers &&
                fn_80297088(&pThis->objects[i]) != 0) {
                waiting = true;
            }

            if (!waiting) {
                fn_80297934(&pThis->objects[i]);
            }
        }
    }
}

/**
 * @brief Updates the current ball and hands its state to every item
 *
 * @param pThis Manager
 */
extern "C" void fn_8029B43C(RPGolSimulateManager* pThis) {
    if (pThis->pCurrent->field_5C != 0) {
        if (pThis->pCurrent->field_138 != 0) {
            fn_80299ACC(pThis->pCurrent);
        } else {
            fn_80299BE4(pThis->pCurrent);
        }
    } else if (pThis->pCurrent->field_5D == 0 &&
               pThis->pCurrent->field_B8 != 0) {
        fn_802973DC(pThis->pCurrent);
    }

    fn_802972E0(pThis->pCurrent);
    fn_802973F4(pThis->pCurrent);

    if (fn_8028ED9C() == 0) {
        nw4r::math::VEC3* pPos = fn_80292294(lbl_804BF868);
        f32 dist = PSVECSquareDistance((const Vec*)pThis->pCurrent->mpUnk4C,
                                      (const Vec*)pPos);
        BOOL near = dist < 10000.0f;

        for (s32 i = 0; i < 4; i++) {
            fn_802B02A8(&pThis->pItems[i],
                        fn_80297088(&pThis->objects[i]) != 0 && near);
        }
    }
}

// Keeps the best distance seen so far; the boolean it returns says whether
// the candidate won, so a caller can test it in the same expression.
static inline BOOL UpdateBest(f32 distance, f32& rBest) { // fabricated
    if (distance > rBest) {
        rBest = distance;
        return TRUE;
    }

    return FALSE;
}

/**
 * @brief Ranks the items by distance and updates each player's ball and item
 *
 * @param pThis Manager
 */
// TODO(fork): 98.73% registers: the body is retail's instruction for
// instruction, but the allocator gives the player count and the dists walker
// each other's callee-saved register, and every later register follows from it.
extern "C" void fn_8029B57C(RPGolSimulateManager* pThis) {
    s32 order[4];
    f32 dists[4];
    s32 count = lbl_804BF8D0->mPlayerCount;
    nw4r::math::VEC3* pPos = ((RPGolCamera*)lbl_804BF860->mp0C)->mpPos;

    for (s32 i = 0; i < count; i++) {
        dists[i] = PSVECSquareDistance(
            (const Vec*)pPos, (const Vec*)pThis->pItems[i].mpUnk4C);
    }

    for (s32 n = 0; n < count; n++) {
        f32 best = -1.0f;
        s32 bestIdx = -1;

        for (s32 j = 0; j < count; j++) {
            f32 d = dists[j];

            if (d != -1.0f && UpdateBest(d, best)) {
                bestIdx = j;
            }
        }

        order[bestIdx] = n;
        dists[bestIdx] = -1.0f;
    }

    for (s32 i = 0; i < count; i++) {
        bool flag;

        if (lbl_804BF8D0->mPlayers[i].mUnk78 <= 0) {
            flag = false;
        } else if (i == lbl_804BF8D0->mpCurrentPlayer -
                          lbl_804BF8D0->mPlayers &&
                   lbl_804BF8D0->mUnk33C == 0) {
            flag = true;
        } else if (lbl_804BF8D0->mPlayers[i].mUnk37 != 0 ||
                   IsPlayerAtEnd(&lbl_804BF8D0->mPlayers[i])) {
            flag = false;
        } else {
            flag = true;
        }

        if (flag) {
            bool waiting = false;

            if (i != lbl_804BF8D0->mpCurrentPlayer -
                          lbl_804BF8D0->mPlayers &&
                fn_80297088(&pThis->objects[i]) != 0) {
                waiting = true;
            }

            fn_8029A2D0(&pThis->objects[i], waiting);

            if (i != lbl_804BF8D0->mpCurrentPlayer -
                          lbl_804BF8D0->mPlayers) {
                fn_802B0394(&pThis->pItems[i], order[i]);
                fn_802B03B8(&pThis->pItems[i], &pThis->objects[i]);
            }
        }
    }
}
