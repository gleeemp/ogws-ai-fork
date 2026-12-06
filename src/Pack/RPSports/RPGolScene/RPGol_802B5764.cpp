#include <Pack/types_pack.h>

// Extern Functions
extern "C" f32 fn_802A3BF4(f32 base, f32 value);
extern "C" f32 fn_802A3CF4(f32 base, f32 value);
extern "C" f32 fn_8029683C(f32 value, f32 min, f32 max);
extern "C" void fn_802A7A64(void* p1, void* p2, void* p3, void* p4, f32 f1,
                            f32 f2, f32 f3, f32 f4, f32 f5);
extern "C" u8* fn_802A7B80(u8* pObj, u32 arg);
extern "C" void* fn_802A7B24(void* pObj, int freeFlag);
extern "C" void fn_802AA6B0();
extern "C" void __dl__FPv(void* pBlock);

// Extern Data
extern "C" u8* lbl_804BF8D0;
extern "C" f32 lbl_804A9230[18];
extern "C" u8 lbl_803C8138[];

extern "C" f32 lbl_804BE880;
extern "C" f32 lbl_804C4390;
extern "C" f32 lbl_804C44A8;
extern "C" f32 lbl_804C44AC;
extern "C" f32 lbl_804C4644;
extern "C" f32 lbl_804C4838;
extern "C" f32 lbl_804C483C;
extern "C" f32 lbl_804C4840;
extern "C" f32 lbl_804C4844;
extern "C" f32 lbl_804C4848;
extern "C" f32 lbl_804C484C;
extern "C" f32 lbl_804C4850;
extern "C" f32 lbl_804C4854;
extern "C" f32 lbl_804C4858;
extern "C" f32 lbl_804C485C;
extern "C" f32 lbl_804C4860;
extern "C" f32 lbl_804C4864;
extern "C" f32 lbl_804C4868;
extern "C" f32 lbl_804C486C;
extern "C" f32 lbl_804C4870;
extern "C" f32 lbl_804C4874;
extern "C" f32 lbl_804C4878;

/**
 * @brief Virtual object, as seen by this unit
 */
struct UnkVirtual {
    virtual void VF_08(); // at 0x8
    virtual void VF_0C(); // at 0xC
    virtual void VF_10(); // at 0x10
    virtual void VF_14(); // at 0x14
    virtual f32 VF_18();  // at 0x18
};

/**
 * @brief Gets the current state's scale factor
 */
extern "C" f32 fn_802B5764() {
    u16 state = *(u16*)(*(u8**)(lbl_804BF8D0 + 0x334) + 0x6C);

    if (state == 2) {
        return lbl_804C4838;
    }

    if (state == 3) {
        return lbl_804C483C;
    }

    return lbl_804C4840;
}

/**
 * @brief Gets a scaled virtual value
 *
 * @param pObj Object
 */
extern "C" f32 fn_802B5798(UnkVirtual* pObj) {
    return lbl_804C4844 * pObj->VF_18();
}

/**
 * @brief Gets a scaled virtual value
 *
 * @param pObj Object
 */
extern "C" f32 fn_802B57CC(UnkVirtual* pObj) {
    return lbl_804C4848 * pObj->VF_18();
}

/**
 * @brief Gets a constant scale factor
 */
extern "C" f32 fn_802B5800() {
    return lbl_804C484C;
}

/**
 * @brief Gets a constant scale factor
 */
extern "C" f32 fn_802B5AA8() {
    return lbl_804C4864;
}

/**
 * @brief Gets a constant scale factor
 */
extern "C" f32 fn_802B5AB0() {
    return lbl_804C4868;
}

/**
 * @brief Gets a constant id
 */
extern "C" u32 fn_802B5AB8() {
    return 0x92;
}

/**
 * @brief Gets a constant id
 */
extern "C" u32 fn_802B5AC0() {
    return 0xA0;
}

/**
 * @brief Scales a value into an output
 *
 * @param value Value
 * @param pOut Output
 */
extern "C" void fn_802B5AC8(void* pObj, f32 value, f32* pOut) {
    (void)pObj;
    *pOut = lbl_804C486C * value;
}

/**
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_802B5C00(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_802A7B24(pObj, 0);

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}
