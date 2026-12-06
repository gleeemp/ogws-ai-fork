#include <types.h>

// Declarations of data defined in other units
extern "C" void* lbl_804BF8D0;
extern "C" f32 lbl_804C4558;
extern "C" f32 lbl_804C455C;
extern "C" f32 lbl_804C4560;
extern "C" f32 lbl_804C4580;
extern "C" f32 lbl_804C4584;
extern "C" f32 lbl_804C4588;
extern "C" f32 lbl_804C4564;
extern "C" f32 lbl_804C4568;
extern "C" f32 lbl_804C456C;

//! Object reached through the game's management data
struct Gol802AF8E8Ex {
    u8 pad_00[0x334]; // at 0x0
    u8* mp334;        // at 0x334
};

/**
 * @brief Gets the ball speed for the current state
 */
extern "C" f32 fn_802AF8E8() {
    u16 state = *(u16*)(((Gol802AF8E8Ex*)lbl_804BF8D0)->mp334 + 0x6C);

    if (state == 2) {
        return lbl_804C4558;
    }
    if (state == 3) {
        return lbl_804C455C;
    }
    return lbl_804C4560;
}

//! Stand-in for the object whose virtual at vtable offset 0x18 is called
class Gol802AF8E8Value {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual f32 v4();
};

/**
 * @brief Scales the value returned by the virtual at 0x18
 */
extern "C" f32 fn_802AF91C(Gol802AF8E8Value* pObj) {
    f32 value = pObj->v4();

    return lbl_804C4564 * value;
}

/**
 * @brief Scales the value returned by the virtual at 0x18
 */
extern "C" f32 fn_802AF950(Gol802AF8E8Value* pObj) {
    f32 value = pObj->v4();

    return lbl_804C4568 * value;
}

/**
 * @brief Gets a constant
 */
extern "C" f32 fn_802AF984() {
    return lbl_804C456C;
}

/**
 * @brief Gets a constant
 */
extern "C" f32 fn_802AFC2C() {
    return lbl_804C4580;
}

/**
 * @brief Gets a constant
 */
extern "C" f32 fn_802AFC34() {
    return lbl_804C4584;
}

/**
 * @brief Gets the shot type
 */
extern "C" int fn_802AFC3C() {
    return 0x37;
}

/**
 * @brief Gets the shot type
 */
extern "C" int fn_802AFC44() {
    return 0x3C;
}

/**
 * @brief Scales the specified value
 */
extern "C" void fn_802AFC4C(void* pObj, f32 value, f32* pOut) {
    (void)pObj;
    *pOut = lbl_804C4588 * value;
}

// Declarations of functions defined in other units
extern "C" void fn_802A7B24(void* pObj, int arg);
extern "C" void __dl__FPv(void* pObj);

/**
 * @brief Deleting destructor
 *
 * @param pObj Object
 * @param freeFlag Whether the object should be freed
 * @return Object
 */
extern "C" void* fn_802AFD80(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_802A7B24(pObj, 0);

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}
