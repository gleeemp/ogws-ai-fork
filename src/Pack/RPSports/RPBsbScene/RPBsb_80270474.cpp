#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <types.h>

/**
 * @brief Object reached through the pointer at 0x14
 */
class Unk80270474Channel {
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
 * @brief Data view of the object above, whose byte at 0x24 is read directly
 */
struct Unk80270474ChannelView {
    u8 pad_00[0x24]; // at 0x0
    u8 mUnk24;       // at 0x24
};

/**
 * @brief State machine driven by this unit
 */
struct Unk80270474Obj {
    u8 pad_00[0x14];                 // at 0x0
    Unk80270474Channel* mpChannel;   // at 0x14
    u32 mState;                      // at 0x18
};

// Declarations of data defined in other units
extern u8 lbl_804A4830[];
extern const u8 lbl_804BF615;
extern s32 lbl_804BDC0C;

// Declarations of functions defined in other units
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pStub,
                                          int freeFlag);
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_801BFE0C(void* pObj, int freeFlag);
extern "C" void fn_8028D9E8(Unk80270474Channel* pChannel, int value);
extern "C" void fn_8028DAC4(Unk80270474Channel* pChannel, int value,
                            int threshold);

/**
 * @brief Steps the state machine of this object during a pause
 *
 * @param pObj Object to step
 * @return Always 0
 */
extern "C" s32 fn_80270668(Unk80270474Obj* pObj) {
    if (lbl_804A4830[0x14] == lbl_804BF615 && lbl_804BDC0C == 5 &&
        pObj->mpChannel != NULL) {
        pObj->mpChannel->mUnk1C();
    }

    return 0;
}

/**
 * @brief Passes the call at 0x24 to the object at 0x14 of this one
 */
extern "C" void fn_80270654(Unk80270474Obj* pObj) {
    pObj->mpChannel->mUnk24();
}

/**
 * @brief Destroys this object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_802705FC(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys this object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_802705A4(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_801BFE0C(pObj, 0);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Passes the call at 0x0C to the object at 0x10 of this one
 */
extern "C" void fn_80270590(Unk80270474Obj* pObj) {
    pObj->mpChannel->mUnk0C();
}

/**
 * @brief Passes the call at 0x14 to the object at 0x10 of this one
 */
extern "C" void fn_8027057C(Unk80270474Obj* pObj) {
    pObj->mpChannel->mUnk10();
}

/**
 * @brief Resets the state of this object
 *
 * @param pObj Object to reset
 */
extern "C" void fn_80270538(Unk80270474Obj* pObj) {
    pObj->mpChannel->mUnk18();
    pObj->mState = 0;
}

/**
 * @brief Steps the state machine of this object
 *
 * @param pObj Object to step
 * @return Always 0
 */
extern "C" s32 fn_80270474(Unk80270474Obj* pObj) {
    pObj->mpChannel->mUnk20();

    switch (pObj->mState) {
    case 0:
    case 2: {
        break;
    }
    case 1: {
        fn_8028DAC4(pObj->mpChannel, 0, -1);
        pObj->mState = 2;
        break;
    }
    case 3: {
        fn_8028D9E8(pObj->mpChannel, 0);
        pObj->mState = 4;
        break;
    }
    case 4: {
        if (((Unk80270474ChannelView*)pObj->mpChannel)->mUnk24 == 0) {
            pObj->mState = 0;
            fn_801BFD20(pObj);
        }
        break;
    }
    }

    return 0;
}
