#include <Pack/types_pack.h>

// Extern Functions
extern "C" void fn_802A7B24(void* pObj, int arg1);
extern "C" void fn_802A7B80(void* pObj, int arg1);
extern "C" f32 fn_802A3CF4(f32 value, f32 scale);
extern "C" void fn_802A7A64(void* pObj, int arg1, int arg2, int arg3, f32 f1, f32 f2, f32 f3, f32 f4,
                            f32 f5);
extern "C" void fn_802AA6B0(void* pObj);
extern "C" u8* fn_80292294(u8* pObj);
extern "C" void fn_80296E30(f32* pOut, u32 arg, u8* p);
extern "C" void __dl__FPv(void* pBlock);

// Extern Data
extern "C" u8* lbl_804BF8D0;
extern "C" f32 lbl_804C45A0;
extern "C" f32 lbl_804C45A4;
extern "C" f32 lbl_804C45A8;
extern "C" f32 lbl_804C45AC;
extern "C" f32 lbl_804C45B0;
extern "C" f32 lbl_804C45D0;
extern "C" u8* lbl_804BF860;
extern "C" u8* lbl_804BF868;
extern "C" f32 lbl_804C45B4;
extern "C" f32 lbl_804C45B8;
extern "C" f32 lbl_804C45BC;
extern "C" f32 lbl_804C45C0;
extern "C" f32 lbl_804C45C4;
extern "C" f32 lbl_804C45C8;
extern "C" f32 lbl_804A8DB0[0x12];

//! Stand-in for the object whose virtual at vtable offset 0x18 is called
class Gol802AFDD8Value {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual f32 v4();
};

//! Object reached through the game's management data
struct Gol802AFDD8Ex {
    u8 pad_00[0x334]; // at 0x0
    u8* mp334;        // at 0x334
};

/**
 * @brief Gets the animation speed for the current state
 */
extern "C" f32 fn_802AFDD8() {
    u16 state = *(u16*)(((Gol802AFDD8Ex*)lbl_804BF8D0)->mp334 + 0x6C);

    if (state == 2) {
        return lbl_804C45A0;
    }
    if (state == 3) {
        return lbl_804C45A0;
    }
    return lbl_804C45A4;
}

/**
 * @brief Scales the value returned by the virtual at 0x18
 */
extern "C" f32 fn_802AFE0C(Gol802AFDD8Value* pObj) {
    f32 value = pObj->v4();

    return lbl_804C45A8 * value;
}

/**
 * @brief Scales the value returned by the virtual at 0x18
 */
extern "C" f32 fn_802AFE40(Gol802AFDD8Value* pObj) {
    f32 value = pObj->v4();

    return lbl_804C45AC * value;
}

/**
 * @brief Gets a constant
 */
extern "C" f32 fn_802AFE74() {
    return lbl_804C45B0;
}

/**
 * @brief Gets a constant
 */
extern "C" f32 fn_802B0070() {
    return lbl_804C45B8;
}

/**
 * @brief Gets a constant
 */
extern "C" f32 fn_802B0078() {
    return lbl_804C45B8;
}

/**
 * @brief Gets a constant
 */
extern "C" f32 fn_802B0080() {
    return lbl_804C45BC;
}

/**
 * @brief Gets a constant
 */
extern "C" int fn_802B0088() {
    return 0x14;
}

/**
 * @brief Gets a constant
 */
extern "C" int fn_802B0090() {
    return 0x14;
}

/**
 * @brief Writes a constant
 */
extern "C" void fn_802B0098(void*, f32* pOut) {
    *pOut = lbl_804C45B8;
}

/**
 * @brief Resets the timer fields
 */
extern "C" void fn_802B02F8(u8* pObj) {
    *(u32*)(pObj + 0x58) = 0x7FFFFFFF;
    *(u32*)(pObj + 0x5C) = 0;
}

/**
 * @brief Sets the timer fields
 */
extern "C" void fn_802B02A8(u8* pObj, int arg1) {
    if (arg1 != 0) {
        if (*(u32*)(pObj + 0x58) == 0x80000000) {
            return;
        }
        *(u32*)(pObj + 0x58) = 0x80000000;
        *(u32*)(pObj + 0x5C) = 0;
    } else {
        if (*(u32*)(pObj + 0x58) == 0x80000000) {
            return;
        }
        *(u32*)(pObj + 0x58) = 0xB4;
        *(u32*)(pObj + 0x5C) = 0;
    }
}

/**
 * @brief Destructor
 */
extern "C" u8* fn_802B01B4(u8* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_802A7B24(pObj, 0);
        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }
    return pObj;
}

// Extern Data (continued)
extern "C" u32 lbl_803C8028[];


/**
 * @brief Tests the cross product of two transformed vectors against a limit
 *
 * @param pObj Object
 */
extern "C" void fn_802B020C(u8* pObj) {
    u8* p = fn_80292294(lbl_804BF868);
    u32 arg2 = *(u32*)(*(u8**)(lbl_804BF860 + 0x18) + 0x40);
    f32 a[3];
    f32 b[3];

    fn_80296E30(a, *(u32*)(pObj + 0x4C), p);
    fn_80296E30(b, arg2, p);

    pObj[0x54] = (a[2] * b[0] - a[0] * b[2]) > lbl_804C45D0;
}
