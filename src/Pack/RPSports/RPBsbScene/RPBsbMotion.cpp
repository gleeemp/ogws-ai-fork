#include <egg/core.h>
#include <types.h>

// Forward declarations
class UnkMotionObj;

// Extern Functions
extern "C" void* fn_8025EB90(void* pObj, int freeFlag);
extern "C" void* fn_8025A4D4(void* pObj, int freeFlag);
extern "C" void* fn_8025A428();
extern "C" void fn_80259C14(void* pObj, void* pController, int count);
extern "C" void fn_8025A270(void* pObj);
extern "C" void fn_80257470(void* pDst, int unused, int index);
extern "C" void fn_802734E0(void* pObj, int arg1, f32 arg2, int arg3);
extern "C" void* fn_801BFE0C(void* pObj, int arg1);
extern "C" void* fn_801BFE4C(void* pObj);
extern "C" void fn_801BFD20(void* pObj);
extern "C" void __dl__FPv(void* pMem);
extern "C" void* __nw__FUl(u32 size);

// Extern Data
extern u32 lbl_803C5AB0[];
extern u32 lbl_803C5BE8[];
extern f32 lbl_804C3664;

/**
 * @brief Object holding a controller channel and related state
 */
struct MotionObj {
    u8 pad_00[0x4]; // at 0x0
    int mChannel;  // at 0x4
    void* mpUnk08; // at 0x8
    int mUnk0C;     // at 0xC
};

/**
 * @brief Object with a state and a timer
 */
struct MotionStateObj {
    u32 unk0;         // at 0x0
    u32 unk4;         // at 0x4
    u8 pad_08[0xC];   // at 0x8
    int mState;       // at 0x14
    f32 mTimer;       // at 0x18
    UnkMotionObj* mp; // at 0x1C
};

/**
 * @brief Object with a virtual function table
 */
class UnkMotionObj {
public:
    virtual void vfn_0();
    virtual void vfn_1();
    virtual void vfn_2();
    virtual void vfn_3();
};

/**
 * @brief Thunk to the destructor at a negative offset
 */
extern "C" void* fn_8025FF34(void* pObj, int freeFlag) {
    return fn_8025EB90((u8*)pObj - 0x2C, freeFlag);
}

/**
 * @brief Thunk to the destructor at a negative offset
 */
extern "C" void* fn_8025FF3C(void* pObj, int freeFlag) {
    return fn_8025A4D4((u8*)pObj - 0x164, freeFlag);
}

/**
 * @brief Thunk to the destructor at a negative offset
 */
extern "C" void* fn_8025FF44(void* pObj, int freeFlag) {
    return fn_8025EB90((u8*)pObj - 0x164, freeFlag);
}

/**
 * @brief Starts a power frame rumble on the controller of this object
 *
 * @param pObj Object holding the controller channel
 * @param frame Number of frames
 */
extern "C" void fn_8025FF4C(MotionObj* pObj, int frame) {
    EGG::CoreControllerMgr::instance()
        ->getNthController(pObj->mChannel)
        ->startPowerFrameRumble(1.0f, frame, false);
}


/**
 * @brief Reads an acceleration vector from the controller of this object
 *
 * @param pDst Destination vector
 * @param pObj Object holding the controller channel
 * @param index Status index, or 0 for the current status
 */
extern "C" void fn_8025FF94(Vec* pDst, MotionObj* pObj, int index) {
    if (index == 0) {
        EGG::CoreController* pController =
            EGG::CoreControllerMgr::instance()->getNthController(pObj->mChannel);
        EGG::CoreStatus* pStatus = pController->getCoreStatus();
        f32 x;
        f32 y;
        f32 z;
        z = pStatus->acc.z;
        y = pStatus->acc.y;
        x = pStatus->acc.x;
        pDst->x = x;
        pDst->y = y;
        pDst->z = z;
    } else {
        EGG::CoreController* pController =
            EGG::CoreControllerMgr::instance()->getNthController(pObj->mChannel);
        EGG::CoreStatus* pStatus = pController->getCoreStatus(index);
        f32 x;
        f32 y;
        f32 z;
        z = pStatus->acc.z;
        y = pStatus->acc.y;
        x = pStatus->acc.x;
        pDst->x = x;
        pDst->y = y;
        pDst->z = z;
    }
}

/**
 * @brief Returns the trigger state of the controller of this object
 */
extern "C" u32 fn_80260024(MotionObj* pObj) {
    return EGG::CoreControllerMgr::instance()
        ->getNthController(pObj->mChannel)
        ->getCoreStatus()
        ->getTrigger();
}

/**
 * @brief Returns the hold state of the controller of this object
 */
extern "C" u32 fn_80260054(MotionObj* pObj) {
    return EGG::CoreControllerMgr::instance()
        ->getNthController(pObj->mChannel)
        ->getCoreStatus()
        ->getHold();
}

/**
 * @brief Updates the read length and the assigned controller
 */
extern "C" void fn_80260084(MotionObj* pObj) {
    EGG::CoreController* pController =
        EGG::CoreControllerMgr::instance()->getNthController(pObj->mChannel);

    int readLength = pController->getReadLength();
    pObj->mUnk0C = readLength;

    if (pObj->mpUnk08 != NULL) {
        fn_80259C14(pObj->mpUnk08, pController, readLength);
    }
}

/**
 * @brief Releases the object at offset 0x8 and clears the field at 0xC
 */
extern "C" void fn_802600D8(MotionObj* pObj) {
    fn_8025A270(pObj->mpUnk08);
    pObj->mUnk0C = 0;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_80260110(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        __dl__FPv(pObj);
    }

    return pObj;
}

/**
 * @brief Constructor
 */
extern "C" void* fn_80260150(void* pObj) {
    *(u32*)((u8*)pObj + 0x4) = 0;
    *(u32*)((u8*)pObj + 0x0) = (u32)lbl_803C5AB0;
    *(u32*)((u8*)pObj + 0x8) = 0;
    *(u32*)((u8*)pObj + 0xC) = 0;

    void* pAlloc = __nw__FUl(0x44);
    if (pAlloc != NULL) {
        pAlloc = fn_8025A428();
    }

    *(void**)((u8*)pObj + 0x8) = pAlloc;
    return pObj;
}

/**
 * @brief Advances the state machine by one frame
 */
extern "C" int fn_802601B0(MotionStateObj* pObj) {
    switch (pObj->mState) {
    case 0:
        if (pObj->mTimer < 0.0f) {
            pObj->mTimer = 0.0f;
            pObj->mState++;
        }
        break;
    case 1:
        pObj->mp->vfn_1();
        fn_801BFD20(pObj);
        break;
    }

    pObj->mTimer -= 1.0f;
    return 0;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_80260244(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        fn_801BFE0C(pObj, 0);

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Constructor
 */
extern "C" void* fn_8026029C(void* pObj, UnkMotionObj* pObj2) {
    fn_801BFE4C(pObj);

    *(u32*)((u8*)pObj + 0x0) = (u32)lbl_803C5BE8;
    *(u32*)((u8*)pObj + 0x14) = 0;
    *(f32*)((u8*)pObj + 0x18) = 0.0f;
    *(UnkMotionObj**)((u8*)pObj + 0x1C) = pObj2;
    return pObj;
}

/**
 * @brief Copies a vector from the object at offset 0x58
 */
extern "C" void fn_802602F8(void* pDst, u8* pSrc, int index) {
    fn_80257470(pDst, *(int*)(pSrc + 0x58), index);
}


/**
 * @brief Starts the animation at the object at offset 0x5C
 */
extern "C" void fn_80260300(u8* pObj) {
    f32 value = lbl_804C3664;
    fn_802734E0(*(void**)(pObj + 0x5C), 9, value, 0);
}
