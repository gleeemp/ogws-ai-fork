#include <Pack/RPSports/RPBoxScene/RPBoxGlovePriv.h>

class Unk802F25F4Cam;

/**
 * @brief Destroys the object and frees it when requested
 */
extern "C" void* fn_802E9650(void* pObj, s32 size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Initialises the glove camera's state fields
 */
extern "C" void fn_802E9474(Unk802E9604Cam* pObj, u16 arg1, u32 arg2) {
    f32 value = 0.0f;

    pObj->mUnk17C = arg2;
    pObj->mUnk20C = value;
    pObj->mUnk210 = arg1;
    pObj->mUnk208 = value;
    pObj->mUnk178 = 1;
}

/**
 * @brief Copies a pose into the glove camera and marks it initialised
 */
extern "C" void fn_802E92F0(Unk802E9604Cam* pObj, const UnkBlock1C* pSrc) {
    pObj->mUnk1EC = *pSrc;
    pObj->mUnk1C4 = 1;
}

/**
 * @brief Copies a pose into the glove camera and marks it initialised
 */
extern "C" void fn_802E9388(Unk802E9604Cam* pObj, const UnkBlock1C* pSrc) {
    pObj->mUnk1A8 = *pSrc;
    pObj->mUnk180 = 1;
}


/**
 * @brief Returns the facing angle of the indexed boxer, in degrees
 */
extern "C" f32 fn_802E8C80(Unk802F25F4Cam*, u32 index) {
    UnkBoxer* pBoxer = static_cast<UnkBoxScene*>(lbl_804BF958)
                           ->mpMgr->mpPlayers[static_cast<u8>(index)];
    f32 x = pBoxer->mMtx._22;
    f32 y = pBoxer->mMtx._02;
    f32 angle = nw4r::math::Atan2FIdx(y, x);

    return 0.024543693f * angle / 3.1415927f * 180.0f;
}

/**
 * @brief Copies a pose matrix into the glove camera and clears its flag
 */
extern "C" void fn_802E9334(Unk802E9604Cam* pObj,
                            const nw4r::math::MTX33* pSrc) {
    pObj->mUnk1C8 = *pSrc;
    pObj->mUnk1C4 = 0;
}

/**
 * @brief Copies a pose matrix into the glove camera and clears its flag
 */
extern "C" void fn_802E93CC(Unk802E9604Cam* pObj,
                            const nw4r::math::MTX33* pSrc) {
    pObj->mUnk184 = *pSrc;
    pObj->mUnk180 = 0;
}

/**
 * @brief Builds the glove camera's target matrix from its own state
 */
extern "C" void fn_802E9420(Unk802E9604Cam* pObj) {
    pObj->mUnk184._00 = pObj->mTarget.x;
    pObj->mUnk184._01 = pObj->mTarget.y;
    pObj->mUnk184._02 = pObj->mTarget.z;
    pObj->mUnk184._10 = pObj->mPosition.x;
    pObj->mUnk184._11 = pObj->mPosition.y;
    pObj->mUnk184._12 = pObj->mPosition.z;
    pObj->mUnk184._20 = pObj->mUp.x;
    pObj->mUnk184._21 = pObj->mUp.y;
    pObj->mUnk184._22 = pObj->mUp.z;
    pObj->mUnk180 = 0;
}

/**
 * @brief Resets the glove camera
 */
extern "C" void fn_802E958C(Unk802E9604Cam* pObj) {
    f32 value;

    pObj->Identity();
    value = 0.0f;

    pObj->mUnk1C4 = 2;
    pObj->mUnk180 = 2;
    pObj->mUnk17C = 0;
    pObj->mUnk20C = value;
    pObj->mUnk210 = 0;
    pObj->mUnk208 = value;
    pObj->mUnk178 = 1;
    pObj->mUnk218 = false;

    value = (EGG::Screen::GetTVMode() == 0) ? 50.0f : 45.0f;
    pObj->mUnk21C = value;
}

//! Moves a position along an axis // fabricated
static inline void AddScaled(nw4r::math::VEC3* pOut, const nw4r::math::VEC3& v, f32 s) {
    pOut->x = v.x * s + pOut->x;
    pOut->y = v.y * s + pOut->y;
    pOut->z = v.z * s + pOut->z;
}

/**
 * @brief Gets the position of part of a boxer
 */
extern "C" void fn_802E8CD4(void* pObj, u8 player, u32 type,
                            nw4r::math::VEC3* pOut) {
    UnkBoxer* pBoxer = static_cast<UnkBoxScene*>(lbl_804BF958)
                           ->mpMgr->mpPlayers[player];

    switch (type) {
    case 0: {
        *pOut = pBoxer->mpHead->mpHolder->mPos;
        UnkBoxHead* pHead = pBoxer->mpHead;
        pOut->x = pHead->mMtx._03;
        pOut->y = pHead->mMtx._13;
        pOut->z = pHead->mMtx._23;

        nw4r::math::VEC3 axis;
        axis.x = pHead->mMtx._01;
        axis.y = pHead->mMtx._11;
        axis.z = pHead->mMtx._21;
        AddScaled(pOut, axis, -2.0f);
        break;
    }
    case 1: {
        nw4r::math::VEC3 offset(0.0f, 8.2f, 0.0f);
        PSMTXMultVec(pBoxer->mMtx, offset, *pOut);
        break;
    }
    case 2: {
        nw4r::math::MTX34 mtx;
        fn_802E4270(pBoxer->mpGlove, &mtx);
        pOut->x = mtx._03;
        pOut->y = mtx._13;
        pOut->z = mtx._23;

        nw4r::math::VEC3 axis;
        axis.x = mtx._01;
        axis.y = mtx._11;
        axis.z = mtx._21;
        AddScaled(pOut, axis, -2.0f);
        break;
    }
    case 5:
        *pOut = pBoxer->mpArms[0]->mpHolder->mPos;
        break;
    case 6:
        *pOut = pBoxer->mpArms[1]->mpHolder->mPos;
        break;
    case 7:
        *pOut = pBoxer->mpTorso->mpHolder->mPos;
        break;
    case 3: {
        nw4r::math::VEC3 a;
        nw4r::math::VEC3 b;
        fn_802E8CD4(pObj, 0, 0, &a);
        fn_802E8CD4(pObj, 1, 0, &b);
        nw4r::math::VEC3Add(pOut, &a, &b);
        nw4r::math::VEC3Scale(pOut, pOut, 0.5f);
        break;
    }
    case 4: {
        nw4r::math::VEC3 a;
        nw4r::math::VEC3 b;
        fn_802E8CD4(pObj, 0, 1, &a);
        fn_802E8CD4(pObj, 1, 1, &b);
        nw4r::math::VEC3Add(pOut, &a, &b);
        nw4r::math::VEC3Scale(pOut, pOut, 0.5f);
        break;
    }
    }
}

/**
 * @brief Converts a world position to screen space, offsets it and converts it back
 */
extern "C" void fn_802E8C00(const Unk802E9604Cam* pObj, nw4r::math::VEC3* pDst,
                            const nw4r::math::VEC3* pSrc,
                            const nw4r::math::VEC3* pOffset) {
    nw4r::math::VEC3 v;

    pObj->GetWorldToScreen(&v, *pSrc, pObj->mpUnk214);
    v.x += pOffset->x;
    v.y += pOffset->y;
    pObj->GetScreenToWorld(pDst, v, pObj->mpUnk214);
}

// Extern Functions
extern "C" void fn_802E8F4C(nw4r::math::MTX34* pMtx, f32 value, u32 arg1,
                            u32* pArg2, u32* pArg3);

/**
 * @brief Advances the glove's shadow blend timer
 */
void Unk802E9604Cam::Update() {
    switch (mUnk178) {
    case 0:
        break;
    case 1:
        if (!mUnk218) {
            mCameraType = ECameraType_Anm;

            f32 step = lbl_804BDC30;
            mUnk20C += step;

            if (mUnk20C >= mUnk210) {
                mUnk178 = 0;
                mUnk20C = mUnk210;
                mUnk208 = 1.0f;
            } else {
                mUnk208 = mUnk20C / mUnk210;
            }

            nw4r::math::MTX34 mtx;
            fn_802E8F4C(&mtx, mUnk208, mUnk17C, &mUnk180, &mUnk1C4);
            PSMTXCopy(mtx, mAnmViewMtx);
        }
        break;
    }

    mUnk218 = false;
    CalcMatrix();
}

// Extern Functions

//! Easing curves of the glove fade
static RPBoxCurve sFadeCurve0(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f);

static RPBoxCurve sFadeCurve1(0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);

static RPBoxCurve sFadeCurve2(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);

/**
 * @brief Constructor
 */
Unk802E9604Cam::Unk802E9604Cam() : mpUnk214(NULL), mUnk21C(45.0f) {}

//! A camera placement, in one of three forms
struct UnkViewSpec {
    s32 mType;                 // at 0x0
    Vec mTarget;               // at 0x4
    Vec mPos;                  // at 0x10
    u8 unk1C[0x28 - 0x1C];     // at 0x1C
    Vec mCenter;               // at 0x28
    nw4r::math::VEC3 mAngle;   // at 0x34
    f32 mDistance;             // at 0x40
};

/**
 * @brief Blends the view matrices of two camera placements
 */
// TODO(fork): 95.4% the easing curves are static objects of retail's unit, so
// their address is not hoisted here; 0x10 more stack
extern "C" void fn_802E8F4C(nw4r::math::MTX34* pMtx, f32 t, u32 mode,
                            u32* pFrom, u32* pTo) {
    const UnkViewSpec* pSpecs[2] = {
        reinterpret_cast<const UnkViewSpec*>(pFrom),
        reinterpret_cast<const UnkViewSpec*>(pTo)};
    nw4r::math::MTX34 mtx[2];

    for (s32 i = 0; i < 2; i++) {
        RPGrpCamera camera;

        switch (pSpecs[i]->mType) {
        case 0: {
            camera.mCameraType = RPGrpCamera::ECameraType_LookAt;

            nw4r::math::VEC3 pos = pSpecs[i]->mPos;
            camera.mPosition = pos;

            nw4r::math::VEC3 target = pSpecs[i]->mTarget;
            camera.mTarget = target;

            camera.mUp.x = 0.0f;
            camera.mUp.y = 1.0f;
            camera.mUp.z = 0.0f;
            break;
        }
        case 1: {
            camera.mCameraType = RPGrpCamera::ECameraType_Orbit;

            nw4r::math::VEC3 center = pSpecs[i]->mCenter;
            camera.mTarget = center;

            camera.mRotation = nw4r::math::VEC3(pSpecs[i]->mAngle.x,
                                                pSpecs[i]->mAngle.y,
                                                pSpecs[i]->mAngle.z);
            camera.mDistance = pSpecs[i]->mDistance;
            break;
        }
        case 2:
            camera.Identity();
            break;
        }

        camera.CalcMatrix();
        PSMTXCopy(camera.mViewMtx, mtx[i]);
    }

    switch (mode) {
    case 0:
        break;
    case 1:
        t = sFadeCurve0.Eval(t);
        break;
    case 2:
        t = sFadeCurve1.Eval(t);
        break;
    case 3:
        t = sFadeCurve2.Eval(t);
        break;
    }

    if (t <= 0.0f) {
        PSMTXCopy(mtx[0], *pMtx);
    } else if (t >= 1.0f) {
        PSMTXCopy(mtx[1], *pMtx);
    } else {
        nw4r::math::QUAT from;
        nw4r::math::QUAT to;
        nw4r::math::QUAT blend;
        nw4r::math::VEC3 pos;

        pos.z = (1.0f - t) * mtx[0]._23 + t * mtx[1]._23;
        pos.y = (1.0f - t) * mtx[0]._13 + t * mtx[1]._13;
        pos.x = (1.0f - t) * mtx[0]._03 + t * mtx[1]._03;

        C_QUATMtx(from, mtx[0]);
        C_QUATMtx(to, mtx[1]);
        C_QUATSlerp(from, to, blend, t);
        PSMTXQuat(*pMtx, blend);

        pMtx->_03 = pos.x;
        pMtx->_13 = pos.y;
        pMtx->_23 = pos.z;
    }
}
