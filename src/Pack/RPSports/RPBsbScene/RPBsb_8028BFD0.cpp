#include <Pack/RPKernel.h>
#include <types.h>

/**
 * @brief Object whose flags decide the state change
 */
struct Unk8028BFD0Flags {
    u8 pad_00[0x5]; // at 0x0
    u8 mUnk5;       // at 0x5
};

/**
 * @brief Object returning the flags above
 */
struct Unk8028BFD0Inner {
    u8 pad_00[0x4];              // at 0x0
    Unk8028BFD0Flags* mpUnk4;    // at 0x4
};

/**
 * @brief Scene driven by this unit
 */
class Unk8028BFD0Scene {
public:
    virtual void mUnk08(); // at 0x8
    virtual void mUnk0C(); // at 0xC
    virtual void mUnk10(); // at 0x10
    virtual void mUnk14(); // at 0x14
    virtual void mUnk18(); // at 0x18
    virtual void mUnk1C(); // at 0x1C
    virtual void mUnk20(); // at 0x20
    virtual void mUnk24(); // at 0x24
    virtual void mUnk28(); // at 0x28

private:
    u8 pad_04[0x14]; // at 0x4

public:
    RPSysLayout* mpLayout; // at 0x18
    u8 pad_1C[0x10];       // at 0x1C
    f32 mUnk2C;            // at 0x2C
    u32 mState;            // at 0x30
    u8 pad_34[0x5];        // at 0x34
    u8 mUnk39;             // at 0x39
};

// Declarations of data defined in this unit
extern const char* lbl_804BE7D8;
extern const char* lbl_804BE7DC;

// Declarations of data defined in other units
extern const char* lbl_804BE7E0;
extern const char* lbl_804BE7E4;
extern const char* lbl_804BE7E8;
extern const char* lbl_804BE7EC;
extern const char* lbl_804BE7F0;
extern const char* lbl_804BE7F4;
extern const f32 lbl_804C3E30;
extern const f32 lbl_804C3E34;

// Declarations of functions defined in other units
extern "C" void __dl__FPv(void* pMem);
extern "C" int fn_801BFD0C(Unk8028BFD0Scene* pObj);
extern "C" void fn_801BFD20(Unk8028BFD0Scene* pObj);
extern "C" void fn_801BFD48(Unk8028BFD0Scene* pObj, u32 mask, int value);
extern "C" void fn_801C41F0(void* pPane);
extern "C" void fn_801C42FC(void* pPane0, void* pPane1);
extern "C" void fn_801C43E4(Unk8028BFD0Scene* pObj, int id, const char* pName,
                            int value);
extern "C" void fn_801C446C(Unk8028BFD0Scene* pObj, int value, int count);
extern "C" void* fn_801C4528(Unk8028BFD0Scene* pObj, int id);
extern "C" void* fn_801C4538(Unk8028BFD0Scene* pObj, int id);
extern "C" void fn_801C4548(Unk8028BFD0Scene* pObj);
extern "C" void fn_801C45A0(Unk8028BFD0Scene* pObj);
extern "C" void fn_801C45D4(Unk8028BFD0Scene* pObj, const char* pName0,
                            const char* pName1);
extern "C" void fn_801C4654(Unk8028BFD0Scene* pObj, int freeFlag);
extern "C" void fn_8028BD00(Unk8028BFD0Scene* pObj);
extern "C" void fn_8028BE54(Unk8028BFD0Scene* pObj, int value);

/**
 * @brief Sets up the panes of this scene
 *
 * @param pObj Scene to set up
 * @param value Value passed to the scene setup
 * @param duration Value stored at 0x2C
 */
extern "C" void fn_8028BFD0(Unk8028BFD0Scene* pObj, int value, f32 duration) {
    pObj->mUnk14();

    pObj->mUnk2C = duration;
    pObj->mState = 0;

    fn_8028BE54(pObj, value);

    pObj->mpLayout->unbindAllAnmObj();

    fn_801C42FC(fn_801C4538(pObj, 0), fn_801C4528(pObj, 0));

    if (pObj->mUnk39 != 0) {
        fn_801C42FC(fn_801C4538(pObj, 4), fn_801C4528(pObj, 1));
        fn_801C42FC(fn_801C4538(pObj, 4), fn_801C4528(pObj, 2));
        fn_801C42FC(fn_801C4538(pObj, 4), fn_801C4528(pObj, 3));

        fn_801C41F0(fn_801C4538(pObj, 4));
    } else {
        fn_801C42FC(fn_801C4538(pObj, 5), fn_801C4528(pObj, 1));
        fn_801C42FC(fn_801C4538(pObj, 5), fn_801C4528(pObj, 2));
        fn_801C42FC(fn_801C4538(pObj, 5), fn_801C4528(pObj, 3));

        fn_801C41F0(fn_801C4538(pObj, 5));
    }

    fn_801C41F0(fn_801C4538(pObj, 0));

    if (fn_801BFD0C(pObj) == 0) {
        fn_801BFD48(pObj, 0x4000, 0);
    }
}

/**
 * @brief Steps the fade of this scene
 */
extern "C" void fn_8028C19C(Unk8028BFD0Scene* pObj) {
    fn_801BFD20(pObj);
}

/**
 * @brief Passes the call at 0x00 to the panes of this scene
 */
extern "C" void fn_8028C1A0(Unk8028BFD0Scene* pObj) {
    fn_801C4548(pObj);
}

/**
 * @brief Steps the state machine of this scene
 *
 * @param pObj Scene to step
 */
extern "C" void fn_8028C1A4(Unk8028BFD0Scene* pObj) {
    fn_8028BD00(pObj);

    switch (pObj->mState) {
    case 0: {
        if (((Unk8028BFD0Inner*)fn_801C4538(pObj, 0))->mpUnk4->mUnk5 & 1) {
            pObj->mState++;
        }
        break;
    }
    case 1: {
        if (pObj->mUnk2C < lbl_804C3E30) {
            fn_801BFD20(pObj);
            pObj->mState++;
        }
        break;
    }
    case 2: {
        if (((Unk8028BFD0Inner*)fn_801C4538(pObj, 1))->mpUnk4->mUnk5 & 1) {
            fn_801BFD20(pObj);
            pObj->mState++;
        }
        break;
    }
    case 3: {
        break;
    }
    }

    pObj->mUnk2C -= lbl_804C3E34;

    fn_801C45A0(pObj);
}

/**
 * @brief Resets the state of this scene
 *
 * @param pObj Scene to reset
 */
extern "C" void fn_8028C290(Unk8028BFD0Scene* pObj) {
    pObj->mState = 0;

    pObj->mpLayout->unbindAllAnmObj();

    fn_801C45A0(pObj);
}

/**
 * @brief Sets up the panes of this scene
 *
 * @param pObj Scene to set up
 */
extern "C" void fn_8028C2D0(Unk8028BFD0Scene* pObj) {
    fn_801C45D4(pObj, lbl_804BE7D8, lbl_804BE7DC);

    fn_801C43E4(pObj, 0, lbl_804BE7E0, -1);
    fn_801C43E4(pObj, 1, lbl_804BE7E4, -1);
    fn_801C43E4(pObj, 2, lbl_804BE7E8, -1);
    fn_801C43E4(pObj, 3, lbl_804BE7EC, -1);
    fn_801C43E4(pObj, 4, lbl_804BE7F0, -1);
    fn_801C43E4(pObj, 5, lbl_804BE7F4, -1);

    pObj->mUnk28();
}

/**
 * @brief Hides six panes of this scene
 */
extern "C" void fn_8028C390(Unk8028BFD0Scene* pObj) {
    fn_801C446C(pObj, 6, 0xF);
}

/**
 * @brief Destroys this scene
 *
 * @param pObj Scene to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_8028C39C(Unk8028BFD0Scene* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_801C4654(pObj, 0);

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}
