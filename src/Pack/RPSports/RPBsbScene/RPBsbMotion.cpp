#include <egg/core.h>
#include <types.h>

#include <Pack/RPSports/RPBsbScene/RPBsbMotion.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80260314.h>
#include <Pack/RPUtility/RPUtlVec3.h>
#include <Pack/RPUtility/RPUtlObject.h>

// Extern Functions
extern "C" void* fn_8025EB90(void* pObj, int freeFlag);
extern "C" void* fn_8025A4D4(void* pObj, int freeFlag);
extern "C" Unk80259C14* fn_8025A428(Unk80259C14* pObj);
extern "C" void fn_80259C14(Unk80259C14* pObj, EGG::CoreController* pController,
                           int count);
extern "C" void fn_8025A270(Unk80259C14* pObj);
extern "C" void fn_80257470(Vec* pDst, int unused, int index);
extern "C" f32 fn_802734E0(RPBsbSoundObject* pObj, s32 arg4, s32 arg5,
                          f32 farg);
extern "C" void* fn_801BFE4C(void* pObj);
extern "C" void fn_801BFD20(void* pObj);

// Extern Data
extern u32 lbl_803C5AB0[];
extern u32 lbl_803C5BE8[];
extern f32 lbl_804C3664;

/**
 * @brief Starts the animation at the object at offset 0x5C
 */
extern "C" void fn_80260300(Unk80260314Obj* pObj) {
    f32 value = lbl_804C3664;
    fn_802734E0(pObj->mpSound5C, 9, 0, value);
}

/**
 * @brief Copies a vector from the object at offset 0x58
 */
extern "C" void fn_802602F8(Vec* pDst, Unk80260314Obj* pObj, int index) {
    fn_80257470(pDst, pObj->mUnk58, index);
}

/**
 * @brief Constructor
 */
extern "C" Unk80260314UtlObj* fn_8026029C(Unk80260314UtlObj* pObj,
                                         RPSysEffect* pEffect) {
    fn_801BFE4C(pObj);

    *(void**)pObj = lbl_803C5BE8;
    pObj->mUnk14 = 0;
    pObj->mUnk18 = 0.0f;
    pObj->mpUnk1C = pEffect;
    return pObj;
}

/**
 * @brief Object of this unit that extends the node
 *
 * TODO(fork): placeholder name, taken from the destructor's address.
 */
class Unk80260244 : public Unk803C17F8 {
public:
    virtual ~Unk80260244(); // at 0x8
};

/**
 * @brief Destructor
 */
Unk80260244::~Unk80260244() {}

/**
 * @brief Advances the state machine by one frame
 */
extern "C" int fn_802601B0(Unk80260314UtlObj* pObj) {
    switch (pObj->mUnk14) {
    case 0:
        if (pObj->mUnk18 < 0.0f) {
            pObj->mUnk18 = 0.0f;
            pObj->mUnk14++;
        }
        break;
    case 1:
        pObj->mpUnk1C->create();
        fn_801BFD20(pObj);
        break;
    }

    pObj->mUnk18 -= 1.0f;
    return 0;
}

/**
 * @brief Constructor
 */
extern "C" MotionObj* fn_80260150(MotionObj* pObj) {
    pObj->mChannel = 0;
    *(void**)pObj = lbl_803C5AB0;
    pObj->mpUnk08 = NULL;
    pObj->mUnk0C = 0;

    Unk80259C14* pAlloc = (Unk80259C14*)::operator new(0x44);
    if (pAlloc != NULL) {
        pAlloc = fn_8025A428(pAlloc);
    }

    pObj->mpUnk08 = pAlloc;
    return pObj;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" MotionObj* fn_80260110(MotionObj* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }

    return pObj;
}

/**
 * @brief Releases the object at offset 0x8 and clears the field at 0xC
 */
extern "C" void fn_802600D8(MotionObj* pObj) {
    fn_8025A270(pObj->mpUnk08);
    pObj->mUnk0C = 0;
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
 * @brief Returns the hold state of the controller of this object
 */
extern "C" u32 fn_80260054(MotionObj* pObj) {
    return EGG::CoreControllerMgr::instance()
        ->getNthController(pObj->mChannel)
        ->getCoreStatus()
        ->getHold();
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
 * @brief Thunk to the destructor at a negative offset
 */
extern "C" void* fn_8025FF44(void* pObj, int freeFlag) {
    return fn_8025EB90((u8*)pObj - 0x164, freeFlag);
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
extern "C" void* fn_8025FF34(void* pObj, int freeFlag) {
    return fn_8025EB90((u8*)pObj - 0x2C, freeFlag);
}

// Extern Data
extern f32 lbl_804BDFBC;
extern f32 lbl_804BDFEC;
extern f32 lbl_804BDFF0;

// Static vectors of the unit
static RPUtlVec3 sVec69B4(0.0f, 0.0f, 0.0f);
static RPUtlVec3 sVec69CC(0.875f, 0.0f, 0.25f);
static RPUtlVec3 sVec69E4(-12.0f, 0.0f, 12.0f);
static RPUtlVec3 sVec69FC(3.0f, 2.0f, 1.0f);
static RPUtlVec3 sVec6AA4(-1.0f, 0.0f, 1.0f);
static RPUtlVec3 sVec6ABC(0.0f, 0.0f, 0.0f);
static RPUtlVec3 sVec6AD4(0.0f, 0.0f, 0.0f);
static RPUtlVec3 sVec6B4C(lbl_804BDFEC, lbl_804BDFBC, lbl_804BDFF0);
static RPUtlVec3 sVec6B64(lbl_804BDFF0, lbl_804BDFBC, lbl_804BDFEC);
//! Middle of the two ends above // fabricated
f32 lbl_804BF7A8 = 0.5f * (lbl_804BDFEC + lbl_804BDFF0);
static RPUtlVec3 sVec6B7C(2.0f, 5.0f, 2.0f);
static RPUtlVec3 sVec6B94(-3.8729f, 9.8281f, -1.576f);
static RPUtlVec3 sVec6BAC(0.0f, 0.0f, 0.0f);
//! Bat poses over a swing
static nw4r::math::MTX34 sPoses[15] = {
    nw4r::math::MTX34(0.0f, 0.0f, 0.0f, 0.0f,
                   0.0f, 0.0f, 0.0f, 0.0f,
                   0.0f, 0.0f, 0.0f, 0.0f),
    nw4r::math::MTX34(0.0f, 0.0f, 0.0f, 0.0f,
                   0.0f, 0.0f, 0.0f, 0.0f,
                   0.0f, 0.0f, 0.0f, 0.0f),
    nw4r::math::MTX34(0.0f, 0.0f, 0.0f, 0.0f,
                   0.0f, 0.0f, 0.0f, 0.0f,
                   0.0f, 0.0f, 0.0f, 0.0f),
    nw4r::math::MTX34(0.0f, 0.0f, 0.0f, 0.0f,
                   0.0f, 0.0f, 0.0f, 0.0f,
                   0.0f, 0.0f, 0.0f, 0.0f),
    nw4r::math::MTX34(0.0f, 0.0f, 0.0f, 0.0f,
                   0.0f, 0.0f, 0.0f, 0.0f,
                   0.0f, 0.0f, 0.0f, 0.0f),
    nw4r::math::MTX34(0.0f, 0.0f, 0.0f, 0.0f,
                   0.0f, 0.0f, 0.0f, 0.0f,
                   0.0f, 0.0f, 0.0f, 0.0f),
    nw4r::math::MTX34(0.187f, -0.981f, 0.059f, 5.9f,
                   0.299f, 0.0f, -0.954f, 7.6f,
                   0.936f, 0.196f, 0.294f, -0.8f),
    nw4r::math::MTX34(0.74f, -0.6f, 0.303f, 6.5f,
                   0.372f, -0.011f, -0.928f, 7.8f,
                   0.56f, 0.8f, 0.215f, -0.3f),
    nw4r::math::MTX34(0.942f, 0.088f, -0.323f, 7.907f,
                   -0.323f, -0.013f, -0.946f, 8.0f,
                   -0.087f, 0.996f, 0.016f, 1.465f),
    nw4r::math::MTX34(0.65f, 0.614f, -0.448f, 10.002f,
                   -0.567f, 0.001f, -0.823f, 8.3f,
                   -0.505f, 0.789f, 0.349f, 2.121f),
    nw4r::math::MTX34(0.41f, 0.835f, -0.368f, 10.885f,
                   -0.717f, 0.045f, -0.695f, 8.4f,
                   -0.564f, 0.549f, 0.617f, 0.679f),
    nw4r::math::MTX34(0.248f, 0.95f, -0.189f, 11.261f,
                   -0.822f, 0.103f, -0.561f, 8.4f,
                   -0.513f, 0.294f, 0.806f, -0.665f),
    nw4r::math::MTX34(0.198f, 0.98f, 0.002f, 11.4f,
                   -0.905f, 0.183f, -0.384f, 8.5f,
                   -0.376f, 0.074f, 0.924f, -1.7f),
    nw4r::math::MTX34(0.246f, 0.948f, 0.202f, 11.5f,
                   -0.902f, 0.3f, -0.311f, 8.4f,
                   -0.355f, -0.106f, 0.929f, -2.4f),
    nw4r::math::MTX34(0.325f, 0.874f, 0.361f, 11.7f,
                   -0.913f, 0.389f, -0.12f, 8.4f,
                   -0.246f, -0.291f, 0.925f, -2.8f),
};
static RPUtlVec3 sVec6E94;
static RPUtlVec3 sVec6EDC(3.0f, 0.5f, 3.0f);
static RPUtlVec3 sVec6EF4(0.3f, 0.84f, 0.1f);
