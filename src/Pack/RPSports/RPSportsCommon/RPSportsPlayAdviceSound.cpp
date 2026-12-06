#include <decomp/decomp.h>
#include <types.h>

#include <Pack/RPKernel/RPSysController.h>

/**
 * @brief Sound advice state
 */
struct Unk801EB5BC {
    u32 mUnk00;    // at 0x0
    u32 mUnk04;    // at 0x4
    u32 mUnk08;    // at 0x8
    u32 mUnk0C;    // at 0xC
    u8 mUnk10;     // at 0x10
    u8 mUnk11;     // at 0x11
};

/**
 * @brief Initializes the sound advice state
 *
 * @param pObj State to initialize
 * @param value Value to write
 */
extern "C" void fn_801EB5BC(Unk801EB5BC* pObj, u32 value) {
    pObj->mUnk04 = value;
    pObj->mUnk00 = value;
    pObj->mUnk08 = value;
    pObj->mUnk10 = 1;
    pObj->mUnk11 = 0;
    pObj->mUnk0C = 0;
}

/**
 * @brief Marks the sound advice as playing
 *
 * @param pObj State to update
 * @param value Value to write
 */
extern "C" void fn_801EB5E0(Unk801EB5BC* pObj, u32 value) {
    pObj->mUnk08 = value;
    pObj->mUnk10 = 1;
    pObj->mUnk11 = 1;
}

/**
 * @brief Member function pointer target
 */
class CPtmfTarget {
public:
    void Method();
};

typedef void (CPtmfTarget::*Ptmf)();

/**
 * @brief Advice state machine data
 */
struct Unk801EB5F4 {
    s32 m0;           // at 0x0
    s32 m4;           // at 0x4
    s32 m8;           // at 0x8
    s32 mC;           // at 0xC
    u8 m10;           // at 0x10
    u8 m11;           // at 0x11
    u8 mPad12[2];
    CPtmfTarget* m14; // at 0x14
    Ptmf* m18;        // at 0x18
    Ptmf* m1C;        // at 0x1C
    Ptmf* m20;        // at 0x20
    u32 m24;          // at 0x24
};

extern "C" void fn_801EB680(Unk801EB5F4* pState) DECOMP_DONT_INLINE;
extern "C" void fn_801EB6E0(Unk801EB5F4* pState) DECOMP_DONT_INLINE;
extern "C" void fn_801EB740(Unk801EB5F4* pState) DECOMP_DONT_INLINE;

/**
 * @brief Initializes the state machine data
 *
 * @param pState State data
 * @param pTarget Member function target
 * @param count Number of states
 */
extern "C" Unk801EB5F4* fn_801EB498(Unk801EB5F4* pState, CPtmfTarget* pTarget, u32 count) DECOMP_DONT_INLINE {
    pState->m24 = count;
    pState->m14 = pTarget;
    pState->m18 = new Ptmf[pState->m24];
    pState->m1C = new Ptmf[pState->m24];
    pState->m20 = new Ptmf[pState->m24];

    for (s32 i = 0; i < (s32)pState->m24; i++) {
        pState->m18[i] = NULL;
        pState->m1C[i] = NULL;
        pState->m20[i] = NULL;
    }

    return pState;
}

/**
 * @brief Stores two member function pointers at the specified state
 *
 * @param pState State data
 * @param pEnter Enter function
 * @param pLeave Leave function
 * @param index State index
 */
extern "C" void fn_801EB578(Unk801EB5F4* pState, const Ptmf& rEnter, const Ptmf& rLeave, u32 index) DECOMP_DONT_INLINE {
    pState->m18[index] = rEnter;
    pState->m1C[index] = rLeave;
}

/**
 * @brief Runs the state machine for one step
 *
 * @param pState State data
 */
extern "C" void fn_801EB5F4(Unk801EB5F4* pState) {
    if (pState->m10 != 0) {
        if (pState->m11 != 0) {
            fn_801EB680(pState);
        }

        pState->m4 = pState->m0;
        pState->m0 = pState->m8;
        pState->m10 = 0;
        pState->mC = 0;
        fn_801EB740(pState);
    }

    fn_801EB6E0(pState);

    if (pState->mC < 0x7FFFFFFF) {
        pState->mC++;
    }
}

/**
 * @brief Calls the first member function pointer of the current state
 *
 * @param pState State data
 */
extern "C" void fn_801EB680(Unk801EB5F4* pState) DECOMP_DONT_INLINE {
    if (pState->m20[pState->m0] != NULL) {
        (pState->m14->*pState->m20[pState->m0])();
    }
}

/**
 * @brief Calls the second member function pointer of the current state
 *
 * @param pState State data
 */
extern "C" void fn_801EB6E0(Unk801EB5F4* pState) DECOMP_DONT_INLINE {
    if (pState->m1C[pState->m0] != NULL) {
        (pState->m14->*pState->m1C[pState->m0])();
    }
}

/**
 * @brief Calls the third member function pointer of the current state
 *
 * @param pState State data
 */
extern "C" void fn_801EB740(Unk801EB5F4* pState) DECOMP_DONT_INLINE {
    if (pState->m18[pState->m0] != NULL) {
        (pState->m14->*pState->m18[pState->m0])();
    }
}

/**
 * @brief Controller check result
 */
enum EControllerState {
    EControllerState_Idle = 0,       //!< Waiting for a request
    EControllerState_Waiting = 1,    //!< Waiting for the information
    EControllerState_Ready = 2,      //!< Information is available
    EControllerState_LowBattery = 3, //!< Battery is low
};

/**
 * @brief Controller check state
 */
struct Unk801EB7A0 {
    s32 mController; // at 0x0
    s32 mState;      // at 0x4
    s32 mCounter;    // at 0x8
};

/**
 * @brief Checks the state of one controller
 *
 * @param pObj Check state
 * @return Controller state (0: idle, 1: waiting, 2: ready, 3: low battery)
 */
extern "C" s32 fn_801EB7A0(Unk801EB7A0* pObj) {
    RPSysCoreController* pController = RP_GET_CORE_CTRL(pObj->mController);

    switch (pObj->mState) {
    case 0: {
        if (pController->requestCoreInfoAsync()) {
            pObj->mState = 1;
            pObj->mCounter = 0;
        }
        break;
    }
    case 1: {
        RPSysCoreInfo& rInfo = pController->getCoreInfo();

        if (rInfo.isInfoFailed()) {
            return rInfo.isLowBattery() ? EControllerState_LowBattery : EControllerState_Ready;
        }

        if (++pObj->mCounter > 0x258) {
            pObj->mCounter = 0;
            pObj->mState = 0;
        }
        break;
    }
    }

    return pObj->mState;
}

/**
 * @brief Creates the layout and animation objects of the advice screen
 *
 * @param pObj Advice layout object
 * @param arg Owning object
 */
extern "C" u8 lbl_80387510[];
extern "C" u32 lbl_80387500[4];
extern "C" void fn_801C4034(void* arg, const char* pName, void* pValue);
extern "C" void* create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
    void* pHeap, void* pAccessor, const char* pName);
extern "C" void* createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
    void* pLayout, void* pHeap, void* pAccessor, const char* pName);

struct Unk801EB2C0 {
    u8 pad_00[0x4];    // at 0x0
    void* mpAccessor;  // at 0x4
    u8 pad_08[0x8];    // at 0x8
    void* mpLayout;    // at 0x10
    void* mpAnmObj[4]; // at 0x14
};

extern "C" void fn_801EB2C0(Unk801EB2C0* pObj, void* arg) {
    fn_801C4034(arg, (const char*)(lbl_80387510 + 0xD2), pObj->mpAccessor);

    pObj->mpLayout = create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        NULL, pObj->mpAccessor, (const char*)(lbl_80387510 + 0xE1));

    u32 names[4];
    u32* pName = lbl_80387500;
    for (int i = 0; i < 4; i++) {
        names[i] = *pName++;
    }

    pName = names;
    for (int i = 0; i < 4; i++) {
        pObj->mpAnmObj[i] =
            createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
                pObj->mpLayout, NULL, pObj->mpAccessor, (const char*)*pName);
        pName++;
    }
}

/**
 * @brief Advice layout object
 */
struct Unk801EB388 {
    void* mVtable;        // at 0x0
    void* mAccessor;      // at 0x4
    Unk801EB5F4* mState;  // at 0x8
};

/**
 * @brief Enter/leave handler table of the advice state machine
 */
struct HandlerTable {
    Ptmf entries[14];
};

// Declarations of data defined in this unit
extern u32 lbl_803C2660[];
extern HandlerTable lbl_80387458;
extern Ptmf __ptmf_null;

// Declarations of functions defined in other units
extern "C" void* fn_801C4074(void* pObj);
extern "C" void* __nw__FUl(u32 size);

/**
 * @brief Constructor
 *
 * @param pObj Object
 */
extern "C" Unk801EB388* fn_801EB388(Unk801EB388* pObj) {
    fn_801C4074(pObj);

    pObj->mVtable = lbl_803C2660;

    Unk801EB5F4* pState = (Unk801EB5F4*)__nw__FUl(0x28);
    if (pState != NULL) {
        pState = fn_801EB498(pState, (CPtmfTarget*)pObj, 7);
    }
    pObj->mState = pState;

    HandlerTable handlers = lbl_80387458;
    Ptmf null = __ptmf_null;
    handlers.entries[0] = null;
    handlers.entries[1] = null;
    handlers.entries[12] = null;
    handlers.entries[13] = null;

    Ptmf* pEntry = handlers.entries;
    for (s32 i = 0; i < 7; i++) {
        fn_801EB578(pObj->mState, pEntry[0], pEntry[1], i);
        pEntry += 2;
    }

    return pObj;
}
