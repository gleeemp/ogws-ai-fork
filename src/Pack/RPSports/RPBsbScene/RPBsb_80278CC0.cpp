#include <types.h>

class RPBsbObject;

typedef void (RPBsbObject::*RPBsbCallback)();

/**
 * @brief Object holding a member function pointer table
 */
class RPBsbObject {
public:
    u8 mPad00[4];          // at 0x0
    RPBsbObject* mOwner;   // at 0x4
    RPBsbCallback mCall0;  // at 0x8
    u8 mPad14[0xC];        // at 0x14
    RPBsbCallback mCall1;  // at 0x20
};

// Extern Functions
extern "C" void __dl__FPv(void* pBlock);
extern "C" void fn_8027895C(u8* p);
extern "C" void fn_80278964(u8* p);
extern "C" void fn_8027896C(u8* p);
extern "C" void fn_80278C98(u8* p);
extern "C" void fn_80278CB8(u8* p);
extern "C" void fn_80278CBC(u8* p);
extern "C" void fn_8026E544(void* p, int x);
extern "C" void fn_801BFE0C(void* p, int x);
extern "C" void fn_801F9390(void* p, int index);
extern "C" s32 fn_801F8470();
extern "C" s32 fn_801F8494();
extern "C" s32 fn_801F9410(void* p);
extern "C" u8* lbl_804BF708;
extern "C" u8* lbl_804BF740;

/**
 * @brief Destroys the object and releases it when asked
 */
extern "C" void* fn_80278CC0(u8* p, int flag) {
    if (p != NULL) {
        fn_8026E544(p + 0x354, -1);
        fn_8026E544(p + 0x31C, -1);
        fn_801BFE0C(p + 0x2C, 0);
        if (flag > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}

/**
 * @brief Releases the object when it has a positive size
 */
extern "C" void* fn_80279620(void* pBlock, s32 size) {
    if (pBlock != NULL && size > 0) {
        __dl__FPv(pBlock);
    }

    return pBlock;
}

/**
 * @brief Runs the first callback
 */
extern "C" void fn_80279660(RPBsbObject* pThis) {
    (pThis->mOwner->*pThis->mCall0)();
}

/**
 * @brief Runs the second callback
 */
extern "C" void fn_80279690(RPBsbObject* pThis) {
    (pThis->mOwner->*(*(RPBsbCallback*)((u8*)pThis + 0x14)))();
}

/**
 * @brief Adjustor thunk
 */
extern "C" void fn_8027A38C(u8* p) {
    fn_8027895C(p - 0x2c);
}

/**
 * @brief Adjustor thunk
 */
extern "C" void fn_8027A394(u8* p) {
    fn_80278964(p - 0x2c);
}

/**
 * @brief Adjustor thunk
 */
extern "C" void fn_8027A39C(u8* p) {
    fn_8027896C(p - 0x2c);
}

/**
 * @brief Adjustor thunk
 */
extern "C" void fn_8027A3A4(u8* p) {
    fn_80278C98(p - 0x2c);
}

/**
 * @brief Adjustor thunk
 */
extern "C" void fn_8027A3AC(u8* p) {
    fn_80278CB8(p - 0x2c);
}

/**
 * @brief Adjustor thunk
 */
extern "C" void fn_8027A3B4(u8* p) {
    fn_80278CBC(p - 0x2c);
}

/**
 * @brief Adjustor thunk
 */
extern "C" void fn_8027A3BC(u8* p) {
    void (*fn)(u8*) = (void (*)(u8*))fn_80278CC0;
    fn(p - 0x2c);
}

/**
 * @brief Configures the object from the shared manager state
 */
extern "C" void fn_8027A3C4(void* /* unused */, u8* p) {
    s32 state;
    u8* pMgr;
    s32 mode;

    pMgr = lbl_804BF740;
    if (lbl_804BF708 != NULL) {
        state = *(s32*)(lbl_804BF708 + 8);
        mode = *(s32*)(lbl_804BF708 + 0xC);
        fn_801F9390(pMgr, 0);
        *(u8*)(p + 0x20) = fn_801F8470();
        fn_801F9390(pMgr, 0);
        *(u8*)(p + 0x21) = fn_801F8494();
        fn_801F9390(pMgr, 1);
        *(u8*)(p + 0x28) = fn_801F8470();
        fn_801F9390(pMgr, 1);
        *(u8*)(p + 0x29) = fn_801F8494();
        switch (state) {
        case 2:
            *(s32*)(p + 0x10) = 0;
            if (fn_801F9410(pMgr) <= 1) {
                *(u8*)(p + 0x22) = 0;
                *(s32*)(p + 0x14) = 1;
                *(u8*)(p + 0x2A) = 1;
                return;
            }
            *(s32*)(p + 0x14) = 0;
            *(u8*)(p + 0x22) = 0;
            *(u8*)(p + 0x2A) = 0;
            break;
        case 0:
        case 1:
            switch (mode) {
            case 0:
                *(s32*)(p + 0x10) = 1;
                break;
            case 1:
                *(s32*)(p + 0x10) = 3;
                break;
            case 2:
                *(s32*)(p + 0x10) = 2;
                break;
            default:
                *(s32*)(p + 0x10) = 1;
                break;
            }
            break;
        }
    }
}
