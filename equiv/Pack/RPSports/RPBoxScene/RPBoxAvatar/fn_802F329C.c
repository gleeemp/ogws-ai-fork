// Behaviour-equivalent tier: the boxing avatar camera's reset, one more camera
// of this unit placed from the pose its neighbours start at.
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPSports/RPBoxScene/RPBoxAvatar.h>

#include <egg/gfxe/eggScreen.h>

// Extern Functions
extern "C" void fn_802E958C(Unk802F25F4Cam* pObj);

// Extern Data
extern "C" u32 sTVMode__Q23EGG6Screen;

/**
 * @brief What a reset camera starts at
 */
struct Unk802F329CState {
    u16 mUnk00;    // at 0x0
    u16 mUnk02;    // at 0x2
    u16 mUnk04;    // at 0x4
    u16 mUnk06;    // at 0x6
    f32 mUnk08;    // at 0x8
    f32 mUnk0C;    // at 0xC
    u32 mUnk10;    // at 0x10
    char unk14[4]; // at 0x14
    u16 mUnk18;    // at 0x18
};

/**
 * @brief Resets the boxing avatar camera to its default pose
 */
extern "C" void fn_802F329C(Unk802F25F4Cam* pObj) {
    Unk802F329CState* pState = (Unk802F329CState*)((u8*)pObj + 0x224);

    pState->mUnk00 = 0u;
    pState->mUnk02 = 0u;
    pState->mUnk04 = 0xFFFF;
    pState->mUnk06 = 0xFFFF;
    pState->mUnk08 = 0.0f;
    pState->mUnk0C = 0.0f;
    pState->mUnk10 = 0u;
    pState->mUnk18 = 0u;

    fn_802E958C(pObj);

    pObj->mUp.x = 0.5f;
    pObj->mUp.y = 0.5f;
    pObj->mUp.z = 0.0f;
    pObj->mForward.x = 0.0f;
    pObj->mForward.y = 0.0f;
    pObj->mForward.z = 0.0f;
    pObj->mRotation.x = 10.0f;
    pObj->mRotation.y = 1.0f;

    // Start position of the avatar camera
    pObj->mPosition.x = -18.0f;
    pObj->mPosition.y = 4.7f;
    pObj->mPosition.z = -14.0f;

    pObj->mUp.x = 0.0f;
    pObj->mUp.y = 1.0f;
    pObj->mUp.z = 0.0f;
    pObj->mTarget.x = 0.0f;
    pObj->mTarget.y = 8.0f;
    pObj->mTarget.z = -1.0f;

    *(f32*)((u8*)pObj + 0x21C) =
        (sTVMode__Q23EGG6Screen == EGG::Screen::TV_MODE_STD) ? 32.0f : 28.0f;
}
