#include <Pack/RPSports/RPBoxScene/RPBox_802F1CEC.h>

#include <Pack/RPGraphics/RPGrpDrawPathDOF.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPSports/RPBoxScene/RPBoxAvatar.h>
#include <Pack/RPSports/RPBoxScene/RPBoxCurve.h>
#include <Pack/RPSports/RPBoxScene/RPBoxScene.h>
#include <Pack/RPUtility/RPUtlDohMath.h>
#include <Pack/RPUtility/RPUtlRandom.h>

#include <egg/gfxe/eggScreen.h>
#include <nw4r/math.h>

extern Unk802F4F40Scene* lbl_804BF958;
extern f32 lbl_804BDC30;
extern "C" void fn_802E958C(void* pObj);

/**
 * @brief Moves a value a part of the way to another
 */
static inline f32 Blend(f32 from, f32 to, f32 t) {
    return from * (1.0f - t) + to * t;
}

/**
 * @brief Wraps a value into the range from -1 to 1
 */
static inline f32 WrapUnit(f32 value) {
    while (value > 1.0f) {
        value -= 2.0f;
    }
    while (value < -1.0f) {
        value += 2.0f;
    }
    return value;
}

//! Moves a point of the shot towards where the camera is now; a ratio of
//! zero keeps the current point, one takes the new point
static inline void BlendPoint(nw4r::math::VEC3& rOut,
                              const nw4r::math::VEC3& rCurrent,
                              const nw4r::math::VEC3& rNext, f32 t) {
    if (t == 0.0f) {
        rOut = rCurrent;
    } else if (t == 1.0f) {
        rOut = rNext;
    } else {
        rOut.x = rCurrent.x + t * (rNext.x - rCurrent.x);
        rOut.y = rCurrent.y + t * (rNext.y - rCurrent.y);
        rOut.z = rCurrent.z + t * (rNext.z - rCurrent.z);
    }
}

//! Curve with a static destructor
static RPBoxCurve sShakeCurve(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f);

/**
 * @brief Creates a camera and starts it
 */
template <typename T> static inline T* CreateCamera() {
    T* pCam = new T();
    pCam->v18();
    return pCam;
}

void Unk803C9718::unk24() {}

Unk803C9718::Unk803C9718() : mpFollowCam(NULL) {}

/**
 * @brief Creates the five cameras of the boxing avatar
 */
void Unk803C9718::unk0C() {
    mpShotCam = CreateCamera<Unk803C97B8Cam>();
    mpShakeCam = CreateCamera<Unk803C9794Cam>();
    mpFollowCam = CreateCamera<Unk803C9740Cam>();

    for (int i = 0; i < 2; i++) {
        mpPlayerCams[i] = CreateCamera<Unk803C9770Cam>();
    }
}

void Unk803C9718::unk10() {}

/**
 * @brief Resets the cameras
 */
void Unk803C9718::unk14() {
    mpShotCam->Reset();
    mpShakeCam->Reset();
    mpFollowCam->Reset();
    for (int i = 0; i < 2; i++) {
        mpPlayerCams[i]->Reset();
    }
}

void Unk803C9718::unk18() {}
void Unk803C9718::unk1C() {}

/**
 * @brief Updates the cameras
 */
void Unk803C9718::unk20() {
    mpShotCam->Update();
    mpShakeCam->Update();
    mpFollowCam->Update();
    for (int i = 0; i < 2; i++) {
        mpPlayerCams[i]->Update();
    }
}

void Unk802F25F4Cam::v18() {}

void Unk802F25F4Cam::Reset() {
    mShotState.Reset();
    mUnk23C = 0;
    fn_802E958C(this);
}

//! Fixed camera shots of the boxing scene: poses (position, rotation and
//! distance) and view matrices (target, position and up vectors)
static const UnkBlock1C sShot0 = {
    {0.0f, 0.0f, 0.0f}, {10.0f, 20.2f, 0.0f}, -26.0f};
static const UnkBlock1C sShot1 = {
    {-7.0f, 3.7f, -7.0f}, {-19.0f, 44.0f, 0.0f}, -200.0f};
static const UnkBlock1C sShot2 = {
    {-18.0f, 3.7f, -0.9f}, {-10.0f, 89.0f, 0.0f}, -70.0f};
static const UnkBlock1C sShot3 = {
    {-7.0f, 3.7f, -7.0f}, {-19.0f, 44.0f, 0.0f}, -200.0f};
static const UnkBlock1C sShot4 = {
    {-18.0f, 3.7f, -0.9f}, {-10.0f, 89.0f, 0.0f}, -70.0f};
static const nw4r::math::_MTX33 sView0 = {
    {{0.0f, 79.0f, -10.0f, 0.0f, 66.0f, 96.0f, 0.0f, 0.0f, 0.0f}}};
static const nw4r::math::_MTX33 sView1 = {
    {{0.0f, 5.89f, 16.0f, 0.0f, 5.69f, 17.981f, 0.0f, 0.0f, 0.0f}}};
static const UnkBlock1C sShot5 = {
    {0.0f, -0.5f, 0.0f}, {3.0f, -38.0f, 0.0f}, -26.0f};
static const UnkBlock1C sShot6 = {
    {0.0f, -0.5f, 0.0f}, {-25.0f, -20.0f, 0.0f}, -27.0f};
static const UnkBlock1C sShot7 = {
    {0.0f, -0.5f, 0.0f}, {10.0f, 0.0f, 0.0f}, -25.0f};
static const UnkBlock1C sShot8 = {
    {0.0f, 27.0f, 0.0f}, {-15.0f, 44.0f, 0.0f}, -218.75f};
static const UnkBlock1C sShot9 = {
    {-1.0f, -1.5f, 0.0f}, {-0.52f, -24.0f, 0.0f}, -30.0f};
static const UnkBlock1C sShot10 = {
    {-1.0f, -2.5f, 0.0f}, {-0.52f, -18.0f, 0.0f}, -29.0f};

//! Screen offset of the sound position
static const nw4r::math::_VEC2 sSoundOffset = {20.0f, 0.0f};

extern "C" void fn_802E8CD4(void* pObj, u8 player, u32 type,
                            nw4r::math::VEC3* pOut);
extern "C" f32 fn_802E8C80(void* pObj, u32 index);
extern "C" void fn_802E8C00(Unk802E9604Cam* pObj, nw4r::math::VEC3* pDst,
                            const nw4r::math::VEC3* pSrc,
                            const nw4r::math::VEC2* pOffset);
extern "C" void fn_802E9388(Unk802E9604Cam* pObj, const UnkBlock1C* pSrc);
extern "C" void fn_802E92F0(Unk802E9604Cam* pObj, const UnkBlock1C* pSrc);
extern "C" void fn_802E9474(Unk802E9604Cam* pObj, u16 arg1, u32 arg2);
extern "C" void fn_802E9334(Unk802E9604Cam* pObj,
                            const nw4r::math::MTX33* pSrc);
extern "C" void fn_802E93CC(Unk802E9604Cam* pObj,
                            const nw4r::math::MTX33* pSrc);
extern "C" void fn_802E9420(Unk802E9604Cam* pObj);

/**
 * @brief Advances the camera state and updates its view
 */
void Unk802F25F4Cam::Update() {
    mShotState.Calc(1.0f);

    v1C(mShotState.mState, mShotState.GetTimer());

    if ((int)mUnk178 != 1 && (mUnk23E & 1) == 0 && !mUnk218) {
        mShotState.mNextState = 0;
    }
    Unk802E9604Cam::Update();
    mUnk23E &= ~1;
}
void Unk803C97B8Cam::v18() {}

/**
 * @brief Resets the camera and places it for the boxing scene
 */
void Unk803C97B8Cam::Reset() {
    mShotState.Clear();
    mShotState.mNextState = 0;
    mShotState.mState = 0;
    mUnk23C = 0;
    fn_802E958C(this);

    mPosition.x = -18.0f;
    mPosition.y = 4.7f;
    mPosition.z = -14.0f;
    mUp.x = 0.0f;
    mUp.y = 1.0f;
    mUp.z = 0.0f;
    mTarget.x = 0.0f;
    mTarget.y = 8.0f;
    mTarget.z = -1.0f;
}

/**
 * @brief Sends the camera to one of its fixed shots
 */
// TODO(fork): 99.7% registers: the pose of case 8 is built into the float
// registers one number below retail's, which no order of its locals changes.
void Unk803C97B8Cam::v1C(u32 shot, f32 time) {
    switch (shot) {
    case 1:
        if (time == 0.0f) {
            const UnkBlock1C& rShot = sShot1;
            UnkBlock1C start = rShot;
            start.mDistance -= 5.0f;
            fn_802E9388(this, &start);
            fn_802E92F0(this, &rShot);
            fn_802E9474(this, 61, 0);
        } else if (time == 60.0f) {
            fn_802E9420(this);
            fn_802E92F0(this, &sShot2);
            fn_802E9474(this, 261, 3);
        } else if (time == 320.0f) {
            const UnkBlock1C& rShot = sShot2;
            UnkBlock1C end = rShot;
            end.mDistance += 5.0f;
            fn_802E9420(this);
            fn_802E92F0(this, &end);
            fn_802E9474(this, 100, 0);
        }
        break;

    case 2:
        if (time == 0.0f) {
            fn_802E93CC(this, static_cast<const nw4r::math::MTX33*>(&sView0));
            fn_802E9334(this, static_cast<const nw4r::math::MTX33*>(&sView0));
            fn_802E9474(this, 100, 0);
        } else if (time == 99.0f) {
            fn_802E93CC(this, static_cast<const nw4r::math::MTX33*>(&sView0));
            fn_802E9334(this, static_cast<const nw4r::math::MTX33*>(&sView1));
            fn_802E9474(this, 200, 1);
        }
        break;

    case 3:
    case 4:
        if (time == 0.0f) {
            int player = 0;
            if (lbl_804BF958->mpUnkAC->mUnk38 == 2 &&
                lbl_804BF958->mpUnkAC->mUnk0 == 1) {
                player = 1;
            }

            f32 sign = -1.0f;
            nw4r::math::VEC3 position;
            fn_802E8CD4(this, player, 1, &position);

            UnkBlock1C from = shot == 3 ? sShot5
                                              : sShot6;
            from.mPosition.x += position.x;
            from.mPosition.y += position.y;
            from.mPosition.z += position.z;
            f32 angle = fn_802E8C80(this, player);
            from.mRotation.y = sign * from.mRotation.y + angle;

            UnkBlock1C to;
            to = from;
            to.mDistance += shot == 3 ? 3.0f : 1.0f;
            to.mRotation.x += shot == 3 ? 8.0f : 1.0f;

            fn_802E9388(this, &from);
            fn_802E92F0(this, &to);
            fn_802E9474(this, shot == 3 ? 120 : 100, 2);
        }
        break;

    case 5:
        if (time == 0.0f) {
            int type = 1;
            int mode = lbl_804BF958->mpUnkAC->mUnk38;
            if (mode == 3) {
                type = 4;
            }

            int player = mode != 1;
            f32 sign = player == 0 ? -1.0f : 1.0f;
            nw4r::math::VEC3 position;
            fn_802E8CD4(this, player, type, &position);

            UnkBlock1C from = sShot7;
            from.mPosition.x += position.x;
            from.mPosition.y += position.y;
            from.mPosition.z += position.z;

            if (type == 4) {
                from.mRotation.y = 0.0f;
            } else {
                f32 angle = fn_802E8C80(this, player);
                from.mRotation.y = sign * from.mRotation.y + angle;
            }

            UnkBlock1C to;
            to = from;
            to.mDistance += 1.0f;
            to.mRotation.x += 2.0f;
            to.mRotation.y *= mode == 1 ? 1.0f : -1.0f;

            fn_802E9420(this);
            fn_802E92F0(this, &to);
            fn_802E9474(this, 110, 1);
        }
        break;

    case 7:
        fn_802E93CC(this, static_cast<const nw4r::math::MTX33*>(&sView1));
        fn_802E9334(this, static_cast<const nw4r::math::MTX33*>(&sView1));
        fn_802E9474(this, 1, 1);
        break;

    case 8: {
        f32 turn = 0.03f * time;
        const UnkBlock1C& rShot = sShot8;

        mUnk218 = true;

        nw4r::math::VEC3 position;
        nw4r::math::VEC3 rotation;
        rotation.y = rShot.mRotation.y;
        position.x = rShot.mPosition.x;
        position.y = rShot.mPosition.y;
        position.z = rShot.mPosition.z;
        rotation.x = rShot.mRotation.x;
        rotation.z = rShot.mRotation.z;

        rotation.y = turn;
        position.x = 70.0f * nw4r::math::SinDeg(-90.0f + rotation.y);
        position.z = 70.0f * nw4r::math::CosDeg(-90.0f + rotation.y);

        mTarget = position;
        mRotation = rotation;
        mDistance = rShot.mDistance;
        mCameraType = RPGrpCamera::ECameraType_Orbit;
        break;
    }

    case 9:
        if (time == 0.0f) {
            nw4r::math::VEC3 position;
            fn_802E8CD4(this, 0, 1, &position);

            const UnkBlock1C& rFrom = sShot9;
            UnkBlock1C from;
            from.mPosition.x = rFrom.mPosition.x + position.x;
            from.mPosition.y = rFrom.mPosition.y + position.y;
            from.mPosition.z = rFrom.mPosition.z + position.z;
            from.mRotation.x = rFrom.mRotation.x;
            from.mRotation.y = rFrom.mRotation.y;
            from.mRotation.z = rFrom.mRotation.z;
            f32 angle = fn_802E8C80(this, mUnk220);
            from.mRotation.y += angle;
            from.mDistance = rFrom.mDistance;

            const UnkBlock1C& rTo = sShot10;
            UnkBlock1C to;
            to.mPosition.x = rTo.mPosition.x + position.x;
            to.mPosition.y = rTo.mPosition.y + position.y;
            to.mPosition.z = rTo.mPosition.z + position.z;
            to.mRotation.x = rTo.mRotation.x;
            to.mRotation.y = rTo.mRotation.y;
            to.mRotation.z = rTo.mRotation.z;
            angle = fn_802E8C80(this, mUnk220);
            to.mRotation.y += angle;
            to.mDistance = rTo.mDistance;

            fn_802E9388(this, &from);
            fn_802E92F0(this, &to);
            fn_802E9474(this, 60, 1);
        }
        break;

    case 0:
    case 6:
    case 10:
    case 11:
        break;
    }
}
void Unk803C9794Cam::v18() {}

/**
 * @brief Resets the camera and its shot parameters
 */
void Unk803C9794Cam::Reset() {
    mShotState.Clear();
    mShotState.mNextState = 0;
    mShotState.mState = 0;
    mUnk23C = 0;
    fn_802E958C(this);

    mUnk250 = 0.5f;
    mUnk24C = 0.5f;
    mUnk258 = 0.0f;
    mUnk254 = 0.0f;
    mUnk260 = 0.0f;
    mUnk25C = 0.0f;
    mUnk240 = 10.0f;
    mUnk244 = 1.0f;
    mPosition.x = -18.0f;
    mPosition.y = 4.7f;
    mPosition.z = -14.0f;
    mUp.x = 0.0f;
    mUp.y = 1.0f;
    mUp.z = 0.0f;
    mTarget.x = 0.0f;
    mTarget.y = 8.0f;
    mTarget.z = -1.0f;
    mUnk264.x = 0.0f;
    mUnk264.y = 8.0f;
    mUnk264.z = -1.0f;
    mUnk21C =
        (EGG::Screen::GetTVMode() == EGG::Screen::TV_MODE_STD) ? 32.0f : 28.0f;
}

/**
 * @brief Places the camera around the boxer for the shaking sandbag shots
 */
// TODO(fork): 97.98% registers: the frame (0x1d0) and every stack slot match;
// what is left is the allocator's choice of float and integer registers around
// the shake block (retail keeps the shake curve in f27 and the blends in
// f28/f29, ours puts them in f27/f28/f29 in another order) and the two stores
// retail makes through the addresses of pos.y and pos.z, whose early address
// computation no source shape reproduced (helper, pointer and alias forms all
// fold back to immediate stores).
void Unk803C9794Cam::v1C(u32 shot, f32 time) {
    if (lbl_804BF958->mpB0->mState.mState != EUnk802F6CD8State_Shake) {
        return;
    }

    mCameraType = RPGrpCamera::ECameraType_LookAt;
    mUnk218 = true;

    if (time == 0.0f) {
        switch (shot) {
        case 1: {
            mUnk254 = 0.0f;

            f32 value = RPUtlRandom::getF32();
            mUnk258 = Blend(0.25f, 0.42f, value);

            value = RPUtlRandom::getF32();
            mUnk260 = Blend(0.25f, 0.42f, value);

            if (RPUtlRandom::getF32() > 0.5f) {
                mUnk258 = 1.0f - mUnk258;
                mUnk260 = 1.0f - mUnk260;
            }

            mUnk24C = RPUtlRandom::getF32();
            mUnk250 = RPUtlRandom::getF32();
            mUnk244 =
                (RPUtlRandom::getF32() - 0.5f > 0.0f) ? 1.0f : -1.0f;
            mUnk248 = RPUtlRandom::getF32();
            break;
        }

        case 2: {
            mUnk248 = 0.0f;
            mUnk250 = 0.5f;
            mUnk24C = 0.5f;
            mUnk244 *= -1.0f;
            break;
        }
        }

        f32 sign;
        f32 value = mUnk254;
        while (nw4r::math::FAbs(WrapUnit(value - mUnk254)) <= 0.1f) {
            sign = (RPUtlRandom::getF32() - 0.5f > 0.0f) ? 1.0f : -1.0f;
            value = (sign < 0.0f ? 0.15f : 0.2f) *
                    (sign * RPUtlRandom::getF32());
        }
        mUnk254 = value;

        value = RPUtlRandom::getF32();
        sign = (RPUtlRandom::getF32() - 0.5f > 0.0f) ? 1.0f : -1.0f;
        mUnk25C = WrapUnit(0.1f * (sign * value) + mUnk254);
        mUnk240 = 45.0f;
    }

    Unk802F6CD8* pSandbag = lbl_804BF958->mpB0;
    f32 shake = sShakeCurve.Eval(
        pSandbag->mShakeTimer / static_cast<f32>(pSandbag->mShakeFrames));

    f32 base = mUnk24C;
    f32 f30 = WrapUnit(shake * WrapUnit(mUnk250 - base) + base);
    f32 f28 = Blend(0.0f, 0.5f, mUnk248);
    f32 f29 = Blend(1.0f, 0.6f, nw4r::math::FAbs(f30 - 0.5f) / 0.5f);

    nw4r::math::VEC3 positions[2];
    nw4r::math::VEC3 screenPos[2];
    nw4r::math::VEC3 viewPos[2];
    nw4r::math::VEC3 diff;
    nw4r::math::VEC3 pos;

    for (int i = 0; i < 2; i++) {
        fn_802E8CD4(this, static_cast<u8>(i), 2, &positions[i]);
        GetWorldToScreen(&screenPos[i], positions[i], mpUnk214);
        PSMTXMultVec(mViewMtx, positions[i], viewPos[i]);
    }

    nw4r::math::VEC3 viewDiff;
    VEC3Sub(&viewDiff, &viewPos[0], &viewPos[1]);
    f32 depthDiff = nw4r::math::FAbs(viewPos[0].z - viewPos[1].z);

    if (time > 0.0f) {
        nw4r::math::VEC3 screenDiff;
        VEC3Sub(&screenDiff, &screenPos[0], &screenPos[1]);
        f32 screenLen =
            nw4r::math::VEC2Len((const nw4r::math::VEC2*)&screenDiff);

        f32 ratio;
        if (screenLen <= 10.0f) {
            ratio = 0.0f;
        } else if (screenLen >= 1000.0f) {
            ratio = 1.0f;
        } else {
            ratio = (screenLen - 10.0f) / 990.0f;
        }

        mUnk240 =
            0.9f * mUnk240 +
            0.1f * (Blend(8.0f, 100.0f, ratio) * f29);
    }

    f32 t = Blend(0.4f, 0.6f, f30);
    BlendPoint(pos, positions[0], positions[1], t);

    VEC3Sub(&diff, &positions[0], &positions[1]);
    nw4r::math::VEC3* pDiff = nw4r::math::VEC3Normalize(&diff, &diff);

    nw4r::math::MTX34 mtx;
    if (pDiff != NULL) {
        mtx.m[0][0] = pDiff->x;
        mtx.m[1][0] = pDiff->y;
        mtx.m[2][0] = pDiff->z;
    }
    if (&RPUtlDohMath::AXIS_YP != NULL) {
        mtx.m[0][1] = RPUtlDohMath::AXIS_YP.x;
        mtx.m[1][1] = RPUtlDohMath::AXIS_YP.y;
        mtx.m[2][1] = RPUtlDohMath::AXIS_YP.z;
    }
    RPUtlDohMath::MTX34Normalize(&mtx, &mtx, RPUtlDohMath::AxisOrder_YX);

    f32 pivotX = mUnk254;
    f32 angleX = WrapUnit(mUnk25C - pivotX);
    angleX = WrapUnit(shake * angleX + pivotX);

    f32 pivotY = mUnk258;
    f32 angleY = WrapUnit(mUnk260 - pivotY);
    angleY = WrapUnit(shake * angleY + pivotY);

    nw4r::math::MTX34 rotX;
    nw4r::math::MTX34 rotY;
    f32 yaw = mUnk244 * angleY;
    PSMTXRotRad(rotX, 'x', 180.0f * angleX * 0.017453292f);
    PSMTXRotRad(rotY, 'y', 180.0f * yaw * 0.017453292f);
    PSMTXConcat(mtx, rotY, mtx);
    PSMTXConcat(mtx, rotX, mtx);

    diff.x = mtx.m[0][2];
    diff.y = mtx.m[1][2];
    diff.z = mtx.m[2][2];

    nw4r::math::VEC3 offset;
    VEC3Sub(&offset, &mUnk264, &pos);
    f32 dist = nw4r::math::VEC3Len(&offset);

    if (time > 0.0f) {
        if (dist > 1.0f) {
            pos.x = mUnk264.x + (pos.x - mUnk264.x) * 0.9f;
            pos.y = mUnk264.y + (pos.y - mUnk264.y) * 0.9f;
            pos.z = mUnk264.z + (pos.z - mUnk264.z) * 0.9f;
        } else {
            pos.x = mUnk264.x + (pos.x - mUnk264.x) * 0.2f;
            pos.y = mUnk264.y + (pos.y - mUnk264.y) * 0.2f;
            pos.z = mUnk264.z + (pos.z - mUnk264.z) * 0.2f;
        }
    } else {
        mUnk264 = pos;
    }

    mTarget = mUnk264;

    f32 distance = 45.0f * f28 + mUnk240;
    nw4r::math::VEC3 newPos;
    newPos.x = mTarget.x + diff.x * distance;
    newPos.y = mTarget.y + diff.y * distance;
    newPos.z = mTarget.z + diff.z * distance;
    if (newPos.y <= 2.0f) {
        newPos.y = 2.0f;
    }

    if (time > 0.0f) {
        newPos.x = mPosition.x + (newPos.x - mPosition.x) * 0.02f;
        newPos.y = mPosition.y + (newPos.y - mPosition.y) * 0.02f;
        newPos.z = mPosition.z + (newPos.z - mPosition.z) * 0.02f;
    }
    mPosition = newPos;

    RPGrpDrawPathDOF* pDrawPath = RPGrpModelManager::GetCurrent()
                                      ->GetDrawPathManager(0)
                                      ->GetDrawPathDOF();
    nw4r::math::VEC3 dir;
    VEC3Sub(&dir, &mTarget, &mPosition);
    pDrawPath->mpDOF->SetFocusDepth(nw4r::math::VEC3Len(&dir));
    f32 focusRange = depthDiff * 1.4f;
    if (focusRange < 30.0f) {
        focusRange = 30.0f;
    }
    pDrawPath->mpDOF->SetFocusRange(focusRange);
}
void Unk803C9770Cam::v18() {}

void Unk803C9770Cam::Reset() {
    mShotState.Reset();
    mUnk23C = 0;
    fn_802E958C(this);
}

/**
 * @brief Rebuilds the camera pose from the boxer's position and angle
 */
void Unk803C9770Cam::v1C(u32 shot, f32 time) {
    switch (shot) {
    case 1:
        if (0.0f == time) {
            nw4r::math::VEC3 v;
            fn_802E8CD4(this, mUnk220, 1, &v);

            UnkBlock1C block;
            block.mPosition.x = v.x;
            block.mPosition.y = v.y;
            block.mPosition.z = v.z;
            block.mRotation.x = sShot0.mRotation.x;
            block.mRotation.y = sShot0.mRotation.y;
            block.mRotation.z = sShot0.mRotation.z;

            f32 scale = (mUnk220 == 0) ? -1.0f : 1.0f;
            f32 angle = fn_802E8C80(this, mUnk220);
            block.mRotation.y = block.mRotation.y * scale + angle;
            block.mDistance = sShot0.mDistance;

            mTarget = v;
            nw4r::math::VEC3 tmp;
            tmp.x = block.mRotation.x;
            tmp.y = block.mRotation.y;
            tmp.z = block.mRotation.z;
            mRotation = tmp;
            SetDistance(block.mDistance);
            mCameraType = RPGrpCamera::ECameraType_Orbit;

            CalcMatrix();

            nw4r::math::VEC2 offset;
            offset = static_cast<const nw4r::math::VEC2&>(sSoundOffset);
            f32 scale2 = (mUnk220 == 0) ? 1.0f : -1.0f;
            offset.x = offset.x * scale2;

            fn_802E8C00(this, &v, &v, &offset);

            block.mPosition.x = v.x;
            block.mPosition.y = v.y;
            block.mPosition.z = v.z;
            fn_802E9388(this, &block);
            fn_802E92F0(this, &block);
            fn_802E9474(this, 0, 1);
        }
    }
}

void Unk803C9740Cam::v18() {}

/**
 * @brief Resets the camera and its follow state
 */
void Unk803C9740Cam::Reset() {
    mShotState.Clear();
    mShotState.mNextState = 0;
    mShotState.mState = 0;
    mUnk23C = 0;
    fn_802E958C(this);

    mShot.Reset();
}

//! Whether the timer of the shot passed a time with its last step
static inline bool IsPassed(const RPUtlState<s32>& rState, f32 time) {
    return rState.mLastTimer < time && time <= rState.mTimer;
}

/**
 * @brief Picks the shot of the camera and moves it
 */
// TODO(fork): 99.89% registers: the two-word state swap of the inlined Calc
// reads its states in the other pair of registers
void Unk803C9740Cam::v1C(u32 mode, f32 time) {
    switch (mode) {
    case 1: {
        bool passed = false;

        for (int i = 1; i <= 11; i++) {
            if (IsPassed(mShot, 100.0f * i)) {
                passed = true;
                break;
            }
        }

        if (time == 0.0f || passed) {
            int shot = 4.0f * RPUtlRandom::getF32();
            if (shot != mShot.mPrevState) {
                mShot.mNextState = shot;
            }
        }

        mShot.Calc(lbl_804BDC30);

        f32 ratio = 0.5f * lbl_804BDC30;
        f32 timer = mShot.GetTimer();

        if (timer == 0.0f) {
            mShot.mUnk18 =
                RPUtlRandom::getF32() - 0.5f > 0.0f ? 1.0f : -1.0f;

            nw4r::math::VEC3 rotation = mRotation;
            rotation.y = 360.0f * RPUtlRandom::getF32();
            ratio = 1.0f;
            mRotation = rotation;
        }

        switch (mShot.mState) {
        case 0:
        case 1: {
            nw4r::math::VEC3 center;
            nw4r::math::VEC3 diff;
            nw4r::math::VEC3 first;
            nw4r::math::VEC3 second;
            fn_802E8CD4(this, 0, 1, &first);
            fn_802E8CD4(this, 1, 1, &second);

            nw4r::math::VEC3Add(&center, &first, &second);
            nw4r::math::VEC3Scale(&center, &center, 0.5f);
            nw4r::math::VEC3Sub(&diff, &first, &second);
            f32 length = PSVECMag(diff);

            BlendPoint(center, mTarget, center, ratio);

            nw4r::math::VEC3 rotation;
            rotation.x = mRotation.x;
            rotation.y = mRotation.y;
            rotation.z = mRotation.z;
            rotation.x = mShot.mState == 0 ? -40.0f : -20.0f;
            rotation.y += 0.1f * mShot.mUnk18;

            mCameraType = RPGrpCamera::ECameraType_Orbit;
            mTarget = center;
            mRotation = rotation;

            f32 distance = mShot.mState == 0 ? 25.0f : 14.0f;
            if (distance < length) {
                distance = length;
            }
            mDistance = -distance;
            break;
        }

        case 2:
        case 3: {
            u32 player = mShot.mState != 2;

            if (timer == 0.0f) {
                mDistance =
                    -8.0f * (0.2f * RPUtlRandom::getF32() + 1.0f);

                nw4r::math::VEC3 rotation;
                f32 roll = RPUtlRandom::getF32() - 0.5f;
                rotation.x = 10.0f * (2.0f * roll);
                f32 height = 120.0f * RPUtlRandom::getF32();
                f32 angle = fn_802E8C80(this, player);
                rotation.y = angle + (height - 60.0f);
                rotation.z = 0.0f;
                mRotation = rotation;
            }

            nw4r::math::VEC3 position;
            fn_802E8CD4(this, player, 0, &position);
            position.y += 4.0f;
            BlendPoint(position, mTarget, position, ratio);
            mTarget = position;
            break;
        }
        }

        mCameraType = RPGrpCamera::ECameraType_Orbit;
        mUnk218 = true;
        break;
    }

    case 2:
        break;
    }
}
