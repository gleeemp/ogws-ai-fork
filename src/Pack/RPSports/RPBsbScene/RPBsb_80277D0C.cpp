#include <Pack/RPSports/RPBsbScene.h>


struct UnkPlain {
    u8 pad[0x8];
};

class UnkPoly : public UnkPlain {
public:
    virtual void b0();
    virtual void b1();
    virtual void b2();
};

// Extern Functions
extern "C" int fn_801C4900(void* pObj, void* pArg);
extern "C" void fn_801C4914(void* pObj);
extern "C" void fn_801BFD20(void* pObj);
extern "C" void* GetDrawPathManager__17RPGrpModelManagerCFUc(s32, int);
extern "C" void fn_801C48F4(void* pObj, void* pArg);
extern "C" s32 spCurrent__17RPGrpModelManager;

// Extern Data
extern "C" float lbl_804C391C;
extern "C" float lbl_804BE4D0;
extern "C" float lbl_804BE4FC;
extern "C" float lbl_804BE500;

/**
 * @brief Resets the shot state
 */
extern "C" void fn_802780D0(u8* pThis) {
    float zero = lbl_804C391C;
    *(int*)(pThis + 0x2AC) = 0;
    *(float*)(pThis + 0x2B0) = zero;
}

/**
 * @brief Resets the shot state and the aim angles
 */
extern "C" void fn_80278508(u8* pThis) {
    float zero = lbl_804C391C;
    *(int*)(pThis + 0x2AC) = 0;
    *(float*)(pThis + 0x28C) = zero;
    *(float*)(pThis + 0x288) = zero;
    *(float*)(pThis + 0x284) = zero;
    *(float*)(pThis + 0x2B0) = zero;
}

/**
 * @brief Resets the shot state
 */
extern "C" void fn_80278668(u8* pThis) {
    float zero = lbl_804C391C;
    *(int*)(pThis + 0x2AC) = 0;
    *(float*)(pThis + 0x2B0) = zero;
}

/**
 * @brief Unknown
 */
extern "C" void fn_80278958() {}

/**
 * @brief Unknown
 */
extern "C" void fn_8027895C(u8* pThis) {
    return fn_801BFD20(pThis + 0x2C);
}

/**
 * @brief Unknown
 */
extern "C" void* fn_80278964() {
    return NULL;
}

/**
 * @brief Tests whether the swing is active
 */
extern "C" int fn_80278AA0(u8* pThis) {
    if (fn_801C4900(pThis, pThis + 0x180) && *(float*)(pThis + 0x2B0) > lbl_804BE4D0) {
        return 1;
    }
    return 0;
}

/**
 * @brief Sets the draw path for the current model state
 */
extern "C" void fn_80278AF4(u8* pThis, u32 state) {
    void* pTemp;

    *(s8*)(pThis + 0x20D) = 0;
    pTemp = *(void**)((u8*)GetDrawPathManager__17RPGrpModelManagerCFUc(
                         spCurrent__17RPGrpModelManager, 0) +
                     0x30);
    ((UnkPoly*)pTemp)->b2();
    *(s8*)(pThis + 0x20E) = 0;
    *(u32*)(pThis + 0x204) = state;
    switch (state) {
    case 3:
        fn_801C48F4(pThis, pThis + 0x40);
        return;
    case 1:
        fn_801C48F4(pThis, pThis + 0x160);
        return;
    case 2:
        fn_801C48F4(pThis, pThis + 0x160);
        return;
    case 4:
        fn_801C48F4(pThis, pThis + 0x40);
        return;
    case 5:
        fn_801C48F4(pThis, pThis + 0xA0);
        return;
    case 6:
        fn_801C48F4(pThis, pThis + 0x60);
        return;
    case 7:
        fn_801C48F4(pThis, pThis + 0xE0);
        return;
    case 8:
        fn_801C48F4(pThis, pThis + 0x40);
        return;
    case 11:
        fn_801C48F4(pThis, pThis + 0x120);
        return;
    case 9:
        fn_801C48F4(pThis, pThis + 0xC0);
        return;
    case 10:
        fn_801C48F4(pThis, pThis + 0x100);
        return;
    case 12:
        fn_801C48F4(pThis, pThis + 0x180);
        return;
    case 13:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
        fn_801C48F4(pThis, pThis + 0x1A0);
        return;
    case 20:
        fn_801C48F4(pThis, pThis + 0x1E0);
        return;
    case 14:
    case 21:
        fn_801C48F4(pThis, pThis + 0x1C0);
        // fallthrough
    default:
        return;
    }
}

/**
 * @brief Starts the swing
 */
extern "C" void fn_80278C6C(u8* pThis) {
    *(int*)(pThis + 0x208) = 1;
    *(float*)(pThis + 0x3AC) = lbl_804BE500;
}

/**
 * @brief Stops the swing
 */
extern "C" void fn_80278C80(u8* pThis) {
    *(u8*)(pThis + 0x20C) = 0;
    *(int*)(pThis + 0x208) = 0;
    *(float*)(pThis + 0x3AC) = lbl_804BE4FC;
}

/**
 * @brief Resets the ball state
 */
extern "C" void fn_80278C98(u8* pThis) {
    float zero = lbl_804C391C;
    *(int*)(pThis + 0x2AC) = 0;
    *(float*)(pThis + 0x2B0) = zero;
    *(float*)(pThis + 0x210) = zero;
    *(float*)(pThis + 0x3AC) = zero;
    *(int*)(pThis + 0x278) = 0;
    fn_801C4914(pThis);
}

/**
 * @brief Unknown
 */
extern "C" void fn_80278CB8() {}

/**
 * @brief Unknown
 */
extern "C" void fn_80278CBC() {}
