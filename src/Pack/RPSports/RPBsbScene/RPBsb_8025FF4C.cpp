#include <egg/core.h>
#include <types.h>

#include <Pack/RPSports/RPBsbScene/RPBsbMotion.h>

// Extern Functions
extern "C" Unk80259C14* fn_8025A428(Unk80259C14* pObj);
extern "C" void fn_80259C14(Unk80259C14* pObj, EGG::CoreController* pController,
                            int count);
extern "C" void fn_8025A270(Unk80259C14* pObj);

/**
 * @brief Constructor
 */
MotionObj::MotionObj() : mChannel(0), mpUnk08(NULL), mUnk0C(0) {
    Unk80259C14* pAlloc = (Unk80259C14*)::operator new(0x44);
    if (pAlloc != NULL) {
        pAlloc = fn_8025A428(pAlloc);
    }

    mpUnk08 = pAlloc;
}

/**
 * @brief Destructor
 */
MotionObj::~MotionObj() {}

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
