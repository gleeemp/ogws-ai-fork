#include <types.h>

/**
 * @brief Object reached through the pointer at 0x14
 */
class Unk802706C8Channel {
public:
    virtual void mUnk08(); // at 0x8
    virtual void mUnk0C(); // at 0xC
    virtual void mUnk10(); // at 0x10
    virtual void mUnk14(); // at 0x14
    virtual void mUnk18(); // at 0x18
    virtual void mUnk1C(); // at 0x1C
    virtual void mUnk20(); // at 0x20
    virtual void mUnk24(); // at 0x24
};

/**
 * @brief State machine driven by this unit
 */
struct Unk802706C8Obj {
    u8 pad_00[0x14];                  // at 0x0
    Unk802706C8Channel* mpChannel;    // at 0x14
    u32 mState;                       // at 0x18
    s32 mUnk1C;                       // at 0x1C
    s32 mUnk20;                       // at 0x20
    s32 mUnk24;                       // at 0x24
    u32 mUnk28;                       // at 0x28
    f32 mUnk2C;                       // at 0x2C
    f32 mUnk30;                       // at 0x30
};

/**
 * @brief View of the object initialized by fn_80270D80
 */
struct Unk80270D80Obj {
    u8 pad_00[0x14]; // at 0x0
    void* mp14;      // at 0x14
    f32 mUnk18;      // at 0x18
};

/**
 * @brief Larger object viewed by the tail helpers
 */
struct Unk80270DF0Obj {
    u8 pad_00[0x11C]; // at 0x0
    void* mp11C;      // at 0x11C
    u8 pad_120[0x8];  // at 0x120
    void* mp128;      // at 0x128
};

// Declarations of data defined in other units
extern const f32 lbl_804C3838;
extern const f32 lbl_804C3850;
extern const f32 lbl_804BE334;
extern const f32 lbl_804BE338;
extern const f32 lbl_804BE33C;
extern s32 lbl_804BE330;
extern u8* spInstance__13RPSndAudioMgr;

// Declarations of functions defined in other units
extern "C" void __dl__FPv(void* pMem);
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_801BFD48(void* pObj, u32 mask, int value);
extern "C" void fn_801BFE0C(void* pObj, int freeFlag);
extern "C" void fn_8025307C(void* pObj);
extern "C" void fn_8025889C(void* pObj);
extern "C" void fn_8028C790(Unk802706C8Channel* pChannel, int value);

/**
 * @brief Resets the state machine
 */
extern "C" void fn_802709A0(Unk802706C8Obj* pObj) {
    pObj->mpChannel->mUnk18();
    pObj->mState = 0;
}

/**
 * @brief Forwards to the channel's 0x10 virtual
 */
extern "C" void fn_802709E4(Unk802706C8Obj* pObj) {
    pObj->mpChannel->mUnk10();
}

/**
 * @brief Forwards to the channel's 0x0C virtual
 */
extern "C" void fn_802709F8(Unk802706C8Obj* pObj) {
    pObj->mpChannel->mUnk0C();
}

/**
 * @brief Destroys and optionally frees an object
 */
extern "C" void* fn_80270A0C(void* pObj, s32 size) {
    if (pObj != NULL) {
        fn_801BFE0C(pObj, 0);
        if (size > 0) {
            __dl__FPv(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Clears the channel pointer
 */
extern "C" void fn_80270A64(Unk802706C8Obj* pObj) {
    pObj->mpChannel = NULL;
}

/**
 * @brief Configures the state machine and enables a pad mask
 */
extern "C" void fn_80270A70(Unk802706C8Obj* pObj, s32 arg1, s32 arg2,
                            s32 arg3) {
    pObj->mUnk20 = arg1;
    pObj->mUnk24 = arg2;
    pObj->mpChannel = (Unk802706C8Channel*)1;
    pObj->mUnk28 = arg3;
    return fn_801BFD48(pObj, 0x4000, 0);
}

/**
 * @brief Resets the timer and clears the channel pointer
 */
extern "C" void fn_80270D80(Unk80270D80Obj* pObj) {
    pObj->mp14 = NULL;
    pObj->mUnk18 = lbl_804C3838;
}

/**
 * @brief Destroys and optionally frees an object
 */
extern "C" void* fn_80270D94(void* pObj, s32 size) {
    if (pObj != NULL) {
        fn_801BFE0C(pObj, 0);
        if (size > 0) {
            __dl__FPv(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Empty stub
 */
extern "C" void fn_80270DEC() {}

/**
 * @brief Forwards the object at 0x128
 */
extern "C" void fn_80270DF0(Unk80270DF0Obj* pObj) {
    return fn_8025307C(pObj->mp128);
}

/**
 * @brief Empty stub
 */
extern "C" void fn_80270DF8() {}

/**
 * @brief Forwards the object at 0x11C when present
 */
extern "C" void fn_80270DFC(Unk80270DF0Obj* pObj) {
    if (pObj->mp11C != NULL) {
        fn_8025889C(pObj->mp11C);
    }
}

/**
 * @brief Empty stub
 */
extern "C" void fn_80270E10() {}

/**
 * @brief Empty stub
 */
extern "C" void fn_80270E14() {}

/**
 * @brief Empty stub
 */
extern "C" void fn_80270E18() {}
