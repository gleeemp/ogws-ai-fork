#include <types.h>

/**
 * @brief Entry of the six-slot state array
 */
struct RPBsbEntry {
    u32 mState;     // at 0x0
    u8 mPad04[0x18]; // at 0x4
};

/**
 * @brief State holder referenced by the scene object
 */
struct RPBsbState {
    u8 mPad00[0xC];         // at 0x0
    RPBsbEntry mEntries[6]; // at 0xC
};

/**
 * @brief Scene object owning the state above
 */
struct RPBsbSceneObject {
    u8 mPad00[0x18];    // at 0x0
    RPBsbState* mState; // at 0x18
};

// Extern Functions
extern "C" void fn_801BFD20();
extern "C" void fn_8027D9BC(RPBsbSceneObject* pThis);

/**
 * @brief Resets the animation state
 */
extern "C" void fn_8027D3EC(RPBsbSceneObject* pThis) {
    u8* pBytes = (u8*)pThis;

    *(u32*)(pBytes + 0xC) = 0;
    *(f32*)(pBytes + 0x18) = 0.0f;
}

/**
 * @brief Clears the state of every entry
 */
extern "C" void fn_8027DB78(RPBsbSceneObject* pThis) {
    RPBsbState* pState = pThis->mState;

    pState->mEntries[0].mState = 0;
    pState->mEntries[1].mState = 0;
    pState->mEntries[2].mState = 0;
    pState->mEntries[3].mState = 0;
    pState->mEntries[4].mState = 0;
    pState->mEntries[5].mState = 0;
}

/**
 * @brief Forwards to the base class virtual
 */
extern "C" void fn_8027DB9C() {
    fn_801BFD20();
}

/**
 * @brief Runs the update and reports no error
 */
extern "C" int fn_8027DBA0(RPBsbSceneObject* pThis) {
    fn_8027D9BC(pThis);
    return 0;
}

/**
 * @brief Clears the state of every entry
 */
extern "C" void fn_8027DBC4(RPBsbSceneObject* pThis) {
    RPBsbState* pState = pThis->mState;

    pState->mEntries[0].mState = 0;
    pState->mEntries[1].mState = 0;
    pState->mEntries[2].mState = 0;
    pState->mEntries[3].mState = 0;
    pState->mEntries[4].mState = 0;
    pState->mEntries[5].mState = 0;
}

/**
 * @brief Stub
 */
extern "C" void fn_8027DBE8() {}

/**
 * @brief Stub
 */
extern "C" void fn_8027DBEC() {}

// Extern Data
extern u8 lbl_803C6BB8[];
extern u8 lbl_804A8758[];

// Extern Functions
extern "C" void fn_801C46AC(void* pObj);
extern "C" void fn_801BEA7C(void* pObj);
extern "C" void __register_global_object(void* pObj, void* pDtor, void* pChain);
extern "C" void __destroy_arr(void* pObj, void* pDtor, int size, int count);
extern "C" void fn_801BFE0C(void* pObj, s32 freeFlag);
extern "C" void __dl__FPv(void* pMem);

/**
 * @brief Constructor
 */
extern "C" u8* fn_8027D300(u8* pThis) {
    fn_801C46AC(pThis);

    *(f32*)(pThis + 0x2C) = 0.0f;
    *(void**)(pThis + 0x0) = lbl_803C6BB8;
    *(u32*)(pThis + 0x34) = 0;
    *(u32*)(pThis + 0x38) = 0;
    *(u32*)(pThis + 0x3C) = 0;
    *(u32*)(pThis + 0x40) = 0;
    *(u32*)(pThis + 0x48) = 0;
    *(u32*)(pThis + 0x44) = 0;
    *(u32*)(pThis + 0x4C) = 0;

    return pThis;
}

/**
 * @brief Destroys this object and optionally frees it
 */
extern "C" void* fn_8027DBF0(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        __destroy_arr((u8*)pObj + 0x4C, (void*)fn_801BEA7C, 0xC, 4);
        __destroy_arr((u8*)pObj + 0x1C, (void*)fn_801BEA7C, 0xC, 4);
        fn_801BFE0C(pObj, 0);

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}
