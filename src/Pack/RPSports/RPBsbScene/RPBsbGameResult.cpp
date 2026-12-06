#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>

// Extern Functions
extern "C" int fn_801BFD0C(void* pObj);
extern "C" void fn_801C4654(void* pObj, int arg);
extern "C" void fn_801C46AC(void* pObj);
extern "C" void __dl__FPv(void* pObj);
extern "C" void fn_801BFD48(void* pObj, int arg, int arg2);
extern "C" void fn_801BFD20();
extern "C" void fn_801C45A0();

// Extern Data
extern f32 lbl_804C3E08;
extern u32 lbl_803C7578[];

/**
 * @brief Animation state of the object
 */
struct Unk8028A920_State {
    u8 pad00[0x14]; // at 0x00
    u32 unk14;      // at 0x14
    f32 unk18;      // at 0x18
    u32 unk1C;      // at 0x1C
};

/**
 * @brief Owner of the animation state
 */
struct Unk8028A920 {
    u8 pad00[0x2C];               // at 0x00
    Unk8028A920_State* unk2C;     // at 0x2C
    Unk8028A920_State* unk30;     // at 0x30
};

/**
 * @brief Starts the animation of the first state
 *
 * @param pObj Object to update
 * @param arg Animation argument
 */
extern "C" void fn_8028A920(Unk8028A920* pObj, u32 arg) {
    Unk8028A920_State* pState = pObj->unk30;

    if (fn_801BFD0C(pState) == 0) {
        f32 value = lbl_804C3E08;

        pState->unk14 = 0;
        pState->unk18 = value;
        pState->unk1C = arg;
        fn_801BFD48(pState, 0x4000, 0);
    }
}

/**
 * @brief Starts the animation of the second state
 *
 * @param pObj Object to update
 * @param arg Animation argument
 */
extern "C" void fn_8028A988(Unk8028A920* pObj, u32 arg) {
    Unk8028A920_State* pState = pObj->unk2C;

    if (fn_801BFD0C(pState) == 0) {
        pState->unk18 = lbl_804C3E08;
        pState->unk14 = 0;
        pState->unk1C = arg;
        fn_801BFD48(pState, 0x4000, 0);
    }
}

/**
 * @brief Starts the dynamic animation of the layout out
 *
 * @param pObj Object holding the layout
 */
extern "C" void fn_8028A9F0(void* pObj) {
    RPSysLayout* pLayout = *(RPSysLayout**)((char*)pObj + 0x18);

    pLayout->startDynAnmOut(0);
}

/**
 * @brief Starts the dynamic animation of the layout in
 *
 * @param pObj Object holding the layout
 */
extern "C" void fn_8028A9FC(void* pObj) {
    RPSysLayout* pLayout = *(RPSysLayout**)((char*)pObj + 0x18);

    pLayout->startDynAnmIn(0);
}

/**
 * @brief Object with a virtual table at the front
 */
struct Unk8028AE9C {
    u32 unk00;     // at 0x00
    u8 pad04[0x28]; // at 0x04
    u32 unk2C;     // at 0x2C
    u32 unk30;     // at 0x30
    u32 unk34;     // at 0x34
    f32 unk38;     // at 0x38
};

/**
 * @brief Destroys the object and frees it when requested
 *
 * @param pObj Object to destroy
 * @param size Size passed to the deleting destructor
 */
extern "C" void* fn_8028AE44(void* pObj, int size) {
    if (pObj != NULL) {
        fn_801C4654(pObj, 0);
        if (size > 0) {
            __dl__FPv(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Constructs the object
 *
 * @param pObj Object to construct
 */
extern "C" void* fn_8028AE9C(Unk8028AE9C* pObj) {
    fn_801C46AC(pObj);
    f32 value = lbl_804C3E08;
    pObj->unk2C = 0;
    pObj->unk00 = (u32)lbl_803C7578;
    pObj->unk30 = 0;
    pObj->unk34 = 0;
    pObj->unk38 = value;
    return pObj;
}

/**
 * @brief Forwards to the base implementation
 */
extern "C" void fn_8028AA08() {
    fn_801BFD20();
}

/**
 * @brief Forwards to the base implementation
 */
extern "C" void fn_8028AA0C() {
    fn_801C45A0();
}
