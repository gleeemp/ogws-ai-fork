// Behaviour-equivalent tier: steps the object's three-state timer. In state 0
// the timer counts up and the object moves to state 1 past its limit; state 1
// counts a frame counter down and moves to state 2 when it runs out; state 2
// counts the timer back down and moves to state 3 at its floor.
#include <types.h>

#include <Pack/RPSports/RPBsbScene/RPBsbScene.h>

extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_8027BC08(void* pObj);
extern "C" void fn_8027BC30(void* pObj, s32 arg1, s32 arg2);

extern "C" float lbl_804BE3A8;
extern "C" float lbl_804C3900;
extern "C" float lbl_804C3904;

/**
 * @brief Timer state machine of this unit
 */
struct Unk8027571C {
    u8 pad_000[0x14];  // at 0x0
    void* mpObj;       // at 0x14
    s32 mState;        // at 0x18
    s32 mCount;        // at 0x1C
    f32 mTimer;        // at 0x20
    s32 mArg;          // at 0x24
    u8 pad_028[0x4];   // at 0x28
    u8 mFlag;          // at 0x2C
};

/**
 * @brief Advances the object's timer state machine by one step
 *
 * @param pThis Object to step
 * @return Always 0
 */
extern "C" s32 fn_8027571C(Unk8027571C* pThis) {
    switch (pThis->mState) {
    case 0: {
        float timer = pThis->mTimer + lbl_804BE3A8;
        pThis->mTimer = timer;
        if (timer > lbl_804C3900) {
            fn_8027BC30(pThis->mpObj, pThis->mArg, pThis->mFlag);
            pThis->mState++;
            pThis->mTimer = lbl_804C3900;
        }
        break;
    }
    case 1:
        if (pThis->mCount >= 0) {
            if (--pThis->mCount < 0) {
                fn_8027BC08(pThis->mpObj);
                pThis->mState++;
            }
        }
        break;
    case 2: {
        float timer = pThis->mTimer - lbl_804BE3A8;
        pThis->mTimer = timer;
        if (timer < lbl_804C3904) {
            pThis->mTimer = lbl_804C3904;
            pThis->mState++;
            fn_801BFD20(pThis);
        }
        break;
    }
    }

    return 0;
}
