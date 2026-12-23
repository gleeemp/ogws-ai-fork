#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPSports/RPBowScene/RPBowSceneObjects.h>
#include <Pack/RPKernel.h>
#include <Pack/RPGraphics/RPGrpCamera.h>
#include <nw4r/math.h>
#include <revolution/MTX/mtx.h>

// The object this unit operates on is Unk803CA910
// (include/Pack/RPSports/RPBowScene/RPBowSceneObjects.h).

// Declarations of functions defined in other units
extern "C" void fn_8031641C(void* pObj, f32 value);
extern "C" void fn_803165D8(void* pObj);
extern "C" void fn_80348158(void* pObj);

/**
 * @brief Forwards state changes to the objects of the scene
 *
 * @param arg0 Unknown
 * @param state New state
 */
void Unk803CA910::VF_0x10(u32 arg0, s32 state) {
    if (state == 2) {
        fn_8031641C(mpSceneObjectManager, 1.0f);
    }

    if (arg0 == 1 && state == 3) {
        fn_803165D8(mpSceneObjectManager);
    }

    if (arg0 == 3 && state == 3) {
        fn_80348158(mpTrack);
    }
}

/**
 * @brief Unused
 */
void Unk803CA910::VF_0x14() {}

/**
 * @brief Sets up the identifier list of the object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8034C8D4(Unk803CA910* pObj, void* a, void* b, void* c, void* d,
                            Bowling::NpcLaneDataHolder* e,
                            Bowling::LaneContext* f) {
    pObj->mpSceneObjectManager = (Bowling::SceneObjectManager*)a;
    pObj->mpTrack = (Unk803CA1C8*)b;
    pObj->mpCamera = (RPGrpCamera*)c;
    pObj->mpScreen = (RPGrpScreen*)d;
    pObj->unkPtr_0x18 = e;
    pObj->unkPtr_0x1C = f;
    pObj->field_0x20 = 1;
}

/**
 * @brief Destructor
 */
Unk803CA910::~Unk803CA910() {}

// Declarations of functions defined in other units
extern "C" void fn_8031FDC4(void* pObj, s32 arg0, s32 arg1);
extern "C" void fn_80316B08(void* pObj, s32 index, u8 value);
extern "C" void fn_80316C04(void* pObj, s32 value);

namespace Bowling {
void fn_80327330(LaneContext* pCtx, PinStatus* pStatus);
void ResetPinSetterState(LaneContext* pCtx, u8 state);
} // namespace Bowling

/**
 * @brief Resets the pins of a lane
 *
 * @param pArg Unknown
 * @param count Number of pins
 */
void Unk803CA910::VF_0x08(u32, u32, u8* pArg, u32, s32 count) {
    if (count < 0) {
        count = 9;
    }

    if (count >= 10) {
        count = 9;
    }

    fn_8031FDC4(unkPtr_0x18, 0, 1);
    fn_80316B08(mpSceneObjectManager, 0, *pArg);
    unkPtr_0x18->field_0x08 = 0;

    Bowling::PinStatus status;
    status.pinBits[0] = status.pinBits[1] = status.pinBits[2] = status.pinBits[3] = -1;
    status.pinCount = 10;

    s32 total = 0;
    for (s32 i = 1; i <= count + 3; i++) {
        total += i;
    }

    status.pinBits[0] = status.pinBits[1] = status.pinBits[2] = status.pinBits[3] = -1;
    status.pinCount = total;

    unkPtr_0x1C->field_0x294C = count + 3;
    Bowling::fn_80327330(unkPtr_0x1C, &status);
    Bowling::ResetPinSetterState(unkPtr_0x1C, 0);
    fn_80316C04(mpSceneObjectManager, 1);
}

// Declarations of functions defined in other units
extern "C" void fn_803484C0(Unk803CA1C8* pTrack);
extern "C" void fn_8031663C(Bowling::SceneObjectManager* pMgr,
                            RPGrpScreen* pScreen,
                            RPGrpCamera* pCamera);
extern "C" void fn_8033A558(void* pLane);
extern "C" void fn_8033FE5C(void* pDraw, s32 index,
                            const nw4r::math::MTX34& pMtx);
extern "C" void fn_8033FD0C(void* pDraw, s32 count);
extern "C" void system_halt(char* pFile, int line, char* pMsg, ...);
extern "C" char lbl_803980A8[];
extern "C" char lbl_8039808C[];
extern f32 lbl_804BCE80[];

/**
 * @brief Updates the camera, the lane state and the draw objects of the pins
 */
s32 Unk803CA910::VF_0x0C() {
    unkPtr_0x18->subData.field_0x14 = Bowling::gBowlingPhysicsData.field_1C;
    fn_803484C0(mpTrack);

    Unk803CA1C8* pTrack = mpTrack;
    mpCamera->mCameraType = (RPGrpCamera::ECameraType)pTrack->mMode;
    mpCamera->mPosition = pTrack->mPosition;
    mpCamera->mTarget = pTrack->mTarget;
    mpCamera->mUp = pTrack->mUp;

    RPGrpScreen* pScreen = mpScreen;
    f32 angle = pTrack->mAngle;
    pScreen->SetFovy(angle);

    mpCamera->CalcMatrix();
    fn_8031663C(mpSceneObjectManager, mpScreen, mpCamera);

    s32 total = 0;
    if (field_0x20 != 0) {
        for (s32 i = 1; i <= field_0x20 + 3; i++) {
            total += i;
        }
    }

    if (total == 0) {
        mpSceneObjectManager->entities.unkPtr_0x04->field_0x44 = 5;
    } else {
        Bowling::UnkBowSceneState* pState = mpSceneObjectManager->entities.unkPtr_0x04;
        pState->field_0x44 = 2;
        pState->field_0x4C = 0.5f * lbl_804BCE80[5];
    }

    fn_8033A558(unkPtr_0x1C);

    void* pDraw = mpSceneObjectManager->entities.unkPtr_0x10;
    s32 drawn = 0;
    for (s32 i = 0; i < 0x5B; i++) {
        if (!(i >= unkPtr_0x1C->pinCount
                  ? 0
                  : unkPtr_0x1C->pPinManager->pPinBodies[i]->isActive)) {
            continue;
        }
        if (i >= total) {
            continue;
        }
        // The matrix is a temporary of the call: it is built before VF_0x14 runs
        fn_8033FE5C(pDraw, (unkPtr_0x1C->VF_0x14(), drawn),
                    unkPtr_0x1C->GetPinWorldMatrix(i));
        drawn++;
    }

    fn_8033FD0C(pDraw, drawn);
    unkPtr_0x18->VF_0x10(NULL);
    return 0;
}
