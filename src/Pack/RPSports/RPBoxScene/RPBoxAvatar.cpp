#include <Pack/RPSports/RPBoxScene/RPBoxCurve.h>
#include <Pack/types_pack.h>

#include <egg/gfxe/eggScreen.h>
#include <Pack/RPGraphics/RPGrpCaptureTexture.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpTexture.h>
#include <nw4r/math.h>
#include <Pack/RPUtility/RPUtlRandom.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <egg/gfxe/eggDrawGX.h>
#include <egg/gfxe/eggStateGX.h>
#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>
#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPKernel/RPSysKokeshiLocation.h>
#include <Pack/RPKernel/RPSysMiddleDB.h>
#include <Pack/RPKernel/RPSysMiddleDBGenInfo.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPSports/RPBoxScene/RPBoxAvatar.h>
#include <Pack/RPSports/RPBoxScene/RPBoxBall.h>
#include <Pack/RPSports/RPBoxScene/RPBoxScene.h>
#include <Pack/RPGraphics/RPGrpDrawPathDOF.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPUtility/RPUtlDohMath.h>

// Extern Functions
// TODO(fork): R13 kept: fn_802F42E4 and fn_802F5598 are the deleting destructors
// MWCC emits for the classes of this unit that derive from RP_DEBUG_STUB_1 and
// declare no destructor of their own; their body is "destroy the base with
// freeFlag 0, then free". `p->~T()` passes -1 and `delete p` passes 1, and the
// class that owns each one cannot be declared from here yet: the `delete` that
// made the compiler emit it sits in a function of this unit still open
// (fn_802F3EEC for lbl_803C9718).
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, int freeFlag);

// Extern Data
extern const f32 lbl_804C5224;
extern const f32 lbl_804C536C;
extern u8 lbl_803C9860[];
extern Unk802F4F40Scene* lbl_804BF958;

// Extern Functions
extern "C" void fn_802E958C(void* pObj);

extern "C" void fn_802F243C() {}
extern "C" void fn_802F2628() {}
extern "C" void fn_802F3388() {}
extern "C" void fn_802F3BC0() {}
extern "C" void fn_802F3CF4() {}
extern "C" void fn_802F3E4C() {}
extern "C" void fn_802F3E50() {}
extern "C" void fn_802F3EE8() {}
extern "C" void fn_802F4340() {}
extern "C" void fn_802F47AC() {}
extern "C" void fn_802F4F3C() {}
extern "C" void fn_802F5748() {}

extern "C" int fn_802F4204() {
    return 2;
}

extern "C" int fn_802F424C() {
    return 1;
}

extern "C" int fn_802F4294() {
    return 3;
}

extern "C" int fn_802F42DC() {
    return 0;
}

extern "C" void* fn_802F41C4(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void* fn_802F420C(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void* fn_802F4254(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void* fn_802F429C(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void fn_802F573C(Unk802F573CObj* pObj) {
    pObj->mUnk4 = lbl_804C536C;
}

extern "C" void fn_802F574C(Unk802F573CObj* pObj, s32 value) {
    pObj->mUnk0 = value;
    pObj->mpVtbl = lbl_803C9860;
}

extern "C" void* fn_802F42E4(RP_DEBUG_STUB_1* pObj, int size) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }

        if (size > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void* fn_802F5598(RP_DEBUG_STUB_1* pObj, int size) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }

        if (size > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void* fn_802F5664(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void* fn_802F5760(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void fn_802F4F40(Unk802F55F4Obj* pObj) {
    if ((lbl_804BF958->mpUnkB4->mUnk44 & 0x4) == 0) {
        return;
    }
    pObj->mUnk2A8 = -1;
    pObj->mUnk2AA = 0;
}

extern "C" void fn_802F25F4(Unk802F25F4Cam* pObj) {
    pObj->mShotState.Reset();
    pObj->mUnk23C = 0;
    fn_802E958C(pObj);
}

extern "C" void fn_802F3CC0(Unk802F25F4Cam* pObj) {
    pObj->mShotState.Reset();
    pObj->mUnk23C = 0;
    fn_802E958C(pObj);
}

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

extern RPBoxCurve lbl_804A992C;
extern "C" void fn_802E8CD4(void* pObj, u8 player, u32 type,
                            nw4r::math::VEC3* pOut);
extern "C" char lbl_803C4B9C[];
extern "C" char lbl_803C4BA8[];
extern "C" void system_halt(char* pFile, int line, char* pMsg, ...);

/**
 * @brief Places the camera around the boxer for the shaking sandbag shots
 */
// TODO(fork): 91.5% registers: the random loop, the curve evaluation and the
// blend sections differ in float register assignment and scheduling
extern "C" void fn_802F262C(Unk803C9794Cam* pObj, int arg, f32 time) {
    if (lbl_804BF958->mpB0->mState != 1) {
        return;
    }

    pObj->mCameraType = RPGrpCamera::ECameraType_LookAt;
    pObj->mUnk218 = true;

    if (time == 0.0f) {
        switch (arg) {
        case 1: {
            pObj->mUnk254 = 0.0f;

            f32 value = RPUtlRandom::getF32();
            pObj->mUnk258 = Blend(0.25f, 0.42f, value);

            value = RPUtlRandom::getF32();
            pObj->mUnk260 = Blend(0.25f, 0.42f, value);

            if (RPUtlRandom::getF32() > 0.5f) {
                pObj->mUnk258 = 1.0f - pObj->mUnk258;
                pObj->mUnk260 = 1.0f - pObj->mUnk260;
            }

            pObj->mUnk24C = RPUtlRandom::getF32();
            pObj->mUnk250 = RPUtlRandom::getF32();
            pObj->mUnk244 =
                (RPUtlRandom::getF32() - 0.5f > 0.0f) ? 1.0f : -1.0f;
            pObj->mUnk248 = RPUtlRandom::getF32();
            break;
        }

        case 2: {
            pObj->mUnk248 = 0.0f;
            pObj->mUnk250 = 0.5f;
            pObj->mUnk24C = 0.5f;
            pObj->mUnk244 = -1.0f * pObj->mUnk244;
            break;
        }
        }

        f32 angle = pObj->mUnk254;
        f32 sign;
        f32 value;
        do {
            sign = (RPUtlRandom::getF32() - 0.5f > 0.0f) ? 1.0f : -1.0f;
            value = (sign < 0.0f ? 0.15f : 0.2f) *
                    (sign * RPUtlRandom::getF32());
        } while (nw4r::math::FAbs(WrapUnit(value - pObj->mUnk254)) <= 0.1f);
        pObj->mUnk254 = value;

        value = RPUtlRandom::getF32();
        sign = (RPUtlRandom::getF32() - 0.5f > 0.0f) ? 1.0f : -1.0f;
        pObj->mUnk25C = WrapUnit(0.1f * (sign * value) + angle);
        pObj->mUnk240 = 45.0f;
    }

    Unk802F6CD8* pSandbag = lbl_804BF958->mpB0;
    f32 shake = lbl_804A992C.Eval(
        pSandbag->mShakeTimer / static_cast<f32>(pSandbag->mShakeFrames));

    f32 f30 = WrapUnit(shake * WrapUnit(pObj->mUnk250 - pObj->mUnk24C) +
                       pObj->mUnk24C);
    f32 f28 = Blend(0.0f, 0.5f, pObj->mUnk248);
    f32 f29 = Blend(1.0f, 0.6f, nw4r::math::FAbs(f30 - 0.5f) / 0.5f);

    nw4r::math::VEC3 positions[2];
    nw4r::math::VEC3 screenPos[2];
    nw4r::math::VEC3 viewPos[2];

    for (int i = 0; i < 2; i++) {
        fn_802E8CD4(pObj, static_cast<u8>(i), 2, &positions[i]);
        pObj->GetWorldToScreen(&screenPos[i], positions[i], pObj->mpUnk214);
        PSMTXMultVec(pObj->mViewMtx, positions[i], viewPos[i]);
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

        pObj->mUnk240 =
            0.9f * pObj->mUnk240 +
            0.1f * (Blend(8.0f, 100.0f, ratio) * f29);
    }

    f32 t = Blend(0.4f, 0.6f, f30);
    nw4r::math::VEC3 pos;
    BlendPoint(pos, positions[0], positions[1], t);

    nw4r::math::VEC3 diff;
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

    f32 angleX = WrapUnit(pObj->mUnk25C - pObj->mUnk254);
    angleX = WrapUnit(shake * angleX + pObj->mUnk254);

    f32 angleY = WrapUnit(pObj->mUnk260 - pObj->mUnk258);
    angleY = WrapUnit(shake * angleY + pObj->mUnk258);

    nw4r::math::MTX34 rotX;
    nw4r::math::MTX34 rotY;
    f32 yaw = pObj->mUnk244 * angleY;
    PSMTXRotRad(rotX, 'x', 180.0f * angleX * 0.017453292f);
    PSMTXRotRad(rotY, 'y', 180.0f * yaw * 0.017453292f);
    PSMTXConcat(mtx, rotY, mtx);
    PSMTXConcat(mtx, rotX, mtx);

    diff.x = mtx.m[0][2];
    diff.y = mtx.m[1][2];
    diff.z = mtx.m[2][2];

    nw4r::math::VEC3 offset;
    VEC3Sub(&offset, &pObj->mUnk264, &pos);
    f32 dist = nw4r::math::VEC3Len(&offset);

    if (time > 0.0f) {
        if (dist > 1.0f) {
            pos.x = Blend(pObj->mUnk264.x, pos.x, 0.9f);
            pos.y = Blend(pObj->mUnk264.y, pos.y, 0.9f);
            pos.z = Blend(pObj->mUnk264.z, pos.z, 0.9f);
        } else {
            pos.x = Blend(pObj->mUnk264.x, pos.x, 0.2f);
            pos.y = Blend(pObj->mUnk264.y, pos.y, 0.2f);
            pos.z = Blend(pObj->mUnk264.z, pos.z, 0.2f);
        }
    } else {
        pObj->mUnk264 = pos;
    }

    pObj->mTarget = pObj->mUnk264;

    f32 distance = 45.0f * f28 + pObj->mUnk240;
    nw4r::math::VEC3 newPos;
    newPos.x = pObj->mTarget.x + diff.x * distance;
    newPos.y = pObj->mTarget.y + diff.y * distance;
    newPos.z = pObj->mTarget.z + diff.z * distance;
    if (newPos.y <= 2.0f) {
        newPos.y = 2.0f;
    }

    if (time > 0.0f) {
        newPos.x = Blend(pObj->mPosition.x, newPos.x, 0.02f);
        newPos.y = Blend(pObj->mPosition.y, newPos.y, 0.02f);
        newPos.z = Blend(pObj->mPosition.z, newPos.z, 0.02f);
    }
    pObj->mPosition = newPos;

    RPGrpDrawPathDOF* pDrawPath = RPGrpModelManager::GetCurrent()
                                      ->GetDrawPathManager(0)
                                      ->GetDrawPathDOF();
    nw4r::math::VEC3 dir;
    VEC3Sub(&dir, &pObj->mTarget, &pObj->mPosition);
    f32 focusDepth = nw4r::math::VEC3Len(&dir);
    f32 focusRange = depthDiff * 1.4f;
    if (focusRange < 30.0f) {
        focusRange = 30.0f;
    }
    pDrawPath->mpDOF->mFocusDepth = focusDepth;
    if (!(focusRange > 0.0f)) {
        system_halt(lbl_803C4BA8, 0x77, lbl_803C4B9C);
    }
    pDrawPath->mpDOF->mFocusRange = focusRange;
}

extern "C" void fn_802F57A0(Unk802F57A0Obj* pObj, f32 f1, u16 a, u16 b, u16 c) {
    f32 value = pObj->mUnk00;
    pObj->mUnk0C = 2;
    pObj->mUnk10 = 0;
    pObj->mUnk04 = value;
    pObj->mUnk08 = f1;
    pObj->mUnk12 = a;
    pObj->mUnk14 = b;
    pObj->mUnk16 = c;
}

struct Unk80390D00 {
    f32 unk0;  // at 0x0
    u16 unk4;  // at 0x4
    u16 unk6;  // at 0x6
    u16 unk8;  // at 0x8
    u16 unkA;  // at 0xA
};

extern const Unk80390D00 lbl_80390D00[];

extern const f32 lbl_804C5230;
extern const f32 lbl_804C5234;
extern const f32 lbl_804C522C;
extern const f32 lbl_804C5258;
extern const f32 lbl_804C52C0;
extern const f32 lbl_804C52C4;
extern const f32 lbl_804C5294;
extern f32 lbl_804C52B4;
extern const f32 lbl_804C52B8;
extern const f32 lbl_804C52BC;
extern const f32 lbl_804C5304;
extern const f32 lbl_804C5368;
extern u8 lbl_803C9718[];
extern u8 lbl_803C9828[];
extern u8 lbl_803C9850[];
extern s32 lbl_804BDC0C;
extern f32 lbl_804BDC30;
extern u8 lbl_804BF615;
extern "C" void fn_801C2A20(void* pObj);

extern "C" Unk802F4180Obj* fn_802F4180(Unk802F4180Obj* pObj) {
    fn_801C2A20(pObj);
    pObj->mUnk18 = 0;
    pObj->mpVtbl = lbl_803C9718;
    return pObj;
}

extern "C" Unk802F55F4Obj* fn_802F55F4(Unk802F55F4Obj* pObj) {
    fn_801C2A20(pObj);
    f32 value = lbl_804C5304;
    pObj->mpVtbl = lbl_803C9828;
    pObj->mpUnk2E8 = lbl_803C9850;
    pObj->mAnm.Clear();
    return pObj;
}

extern "C" void fn_802F4758(Unk802F55F4Obj* pObj) {
    if ((pObj->mFlags & 1) == 0) {
        return;
    }
    if (lbl_804BDC0C != 2) {
        return;
    }
    RPGrpModel* pModel = pObj->mpModels[pObj->mUnk2A4];
    if (lbl_804BF615 != 1) {
        pModel->mFlags |= 1;
    } else {
        pModel->mFlags &= ~1;
    }
}

extern "C" void* fn_802F3D78(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

//! Fields fn_802F3EEC fills
// fabricated: the owner is not modelled yet; the disassembly only shows five
// pointers.
struct Unk802F3EEC_Self {
    u8 pad00[0x10];          // at 0x00
    Unk802F25F4Cam* unk10;   // at 0x10
    Unk802F25F4Cam* unk14;   // at 0x14
    Unk802F25F4Cam* unk18;   // at 0x18
    Unk802F25F4Cam* unk1C[2]; // at 0x1C
};

/**
 * @brief Creates a camera and starts it
 */
template <typename T> static inline T* CreateCamera() {
    T* pCam = new T();
    pCam->v18();
    return pCam;
}

/**
 * @brief Creates the five camera objects of the boxing avatar
 */
// TODO(fork): 97.8% registers: only the numbering of saved registers differs
extern "C" void fn_802F3EEC(Unk802F3EEC_Self* pSelf) {
    pSelf->unk10 = CreateCamera<Unk803C97B8Cam>();
    pSelf->unk14 = CreateCamera<Unk803C9794Cam>();
    pSelf->unk18 = CreateCamera<Unk803C9740Cam>();

    for (int i = 0; i < 2; i++) {
        pSelf->unk1C[i] = CreateCamera<Unk803C9770Cam>();
    }
}

//! Curve with a static destructor
RPBoxCurve lbl_804A992C(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f);

//! Base of the sub-objects reached through the pointers below
struct Unk802F3DB8Base {
    u8 pad_00[0x174]; // at 0x000
};

//! Sub-object of the pointers below, slot 0x14
class Unk802F3DB8Sub : public Unk802F3DB8Base {
public:
    virtual void v08(); // at 0x08
    virtual void v0C(); // at 0x0C
    virtual void v10(); // at 0x10
    virtual void v14(); // at 0x14
};

/**
 * @brief Object operated on by this unit
 */
struct Unk802F3DB8 {
    u8 pad00[0x10];           // at 0x00
    Unk802F3DB8Sub* unk10;    // at 0x10
    Unk802F3DB8Sub* unk14;    // at 0x14
    Unk802F3DB8Sub* unk18;    // at 0x18
    Unk802F3DB8Sub* unk1C[2]; // at 0x1C
};

/**
 * @brief Calls the slot at 0x14 of the four sub-objects
 */
extern "C" void fn_802F3DB8(Unk802F3DB8* pObj) {
    pObj->unk10->v14();
    pObj->unk14->v14();
    pObj->unk18->v14();
    for (int i = 0; i < 2; i++) {
        pObj->unk1C[i]->v14();
    }
}

//! Sub-object of the pointers below, slot 0x10
class Unk802F3E54Sub : public Unk802F3DB8Base {
public:
    virtual void v08(); // at 0x08
    virtual void v0C(); // at 0x0C
    virtual void v10(); // at 0x10
};

/**
 * @brief Object operated on by this unit
 */
struct Unk802F3E54 {
    u8 pad00[0x10];           // at 0x00
    Unk802F3E54Sub* unk10;    // at 0x10
    Unk802F3E54Sub* unk14;    // at 0x14
    Unk802F3E54Sub* unk18;    // at 0x18
    Unk802F3E54Sub* unk1C[2]; // at 0x1C
};

/**
 * @brief Calls the slot at 0x10 of the four sub-objects
 */
extern "C" void fn_802F3E54(Unk802F3E54* pObj) {
    pObj->unk10->v10();
    pObj->unk14->v10();
    pObj->unk18->v10();
    for (int i = 0; i < 2; i++) {
        pObj->unk1C[i]->v10();
    }
}

//! @brief Restarts an object with the given end value and frame numbers
static inline void Play(Unk802F57A0Obj* pObj, f32 end, u16 a, u16 b, u16 c) {
    pObj->mUnk0C = 2;
    pObj->mUnk10 = 0;
    pObj->mUnk04 = pObj->mUnk00;
    pObj->mUnk08 = end;
    pObj->mUnk12 = a;
    pObj->mUnk14 = b;
    pObj->mUnk16 = c;
}

/**
 * @brief Fills an object from the entry of the table at the given index
 */
extern "C" void fn_802F57CC(Unk802F57A0Obj* pObj, s32 index) {
    Play(pObj, lbl_80390D00[index].unk0, lbl_80390D00[index].unk4,
         lbl_80390D00[index].unk6, lbl_80390D00[index].unk8);
}

/**
 * @brief Advances the value of a small object and clamps it by its state
 */
extern "C" void fn_802F56A4(Unk802F573CObj* pObj, f32 delta) {
    pObj->mUnk4 += delta * lbl_804BDC30;

    switch (pObj->mUnk0) {
    case 0:
        if (pObj->mUnk4 > lbl_804C5368) {
            pObj->mUnk4 = lbl_804C5368;
        } else if (pObj->mUnk4 < lbl_804C536C) {
            pObj->mUnk4 = lbl_804C536C;
        }
        return;
    case 1:
        while (pObj->mUnk4 > lbl_804C5368) {
            pObj->mUnk4 -= lbl_804C5368;
        }
        while (pObj->mUnk4 < lbl_804C536C) {
            pObj->mUnk4 += lbl_804C5368;
        }
        return;
    }
}

/**
 * @brief Resets the camera and places it for the boxing scene
 */
// TODO(fork): 91.8% scheduling: order of the reset stores
extern "C" void fn_802F3B24(Unk802F25F4Cam* pObj) {
    pObj->mShotState.Reset();
    pObj->mUnk23C = 0;
    fn_802E958C(pObj);

    pObj->mPosition.x = -18.0f;
    pObj->mPosition.y = 4.7f;
    pObj->mPosition.z = -14.0f;
    pObj->mUp.x = 0.0f;
    pObj->mUp.y = 1.0f;
    pObj->mUp.z = 0.0f;
    pObj->mTarget.x = 0.0f;
    pObj->mTarget.y = 8.0f;
    pObj->mTarget.z = -1.0f;
}

/**
 * @brief Resets the camera and its follow state
 */
// TODO(fork): 88.2% scheduling: order of the reset stores
extern "C" void fn_802F23B4(Unk803C9740Cam* pObj) {
    pObj->mShotState.Reset();
    pObj->mUnk23C = 0;
    fn_802E958C(pObj);

    pObj->mShot.Reset();
}

//! Pose block the camera helpers take: seven floats
// fabricated: the shared UnkBlock1C types the words as u32 for its copy, this
// function builds the block from float values.
struct Unk802F2440Block {
    f32 unk00; // at 0x00
    f32 unk04; // at 0x04
    f32 unk08; // at 0x08
    f32 unk0C; // at 0x0C
    f32 unk10; // at 0x10
    f32 unk14; // at 0x14
    f32 unk18; // at 0x18
};

//! Fixed camera shots of the boxing scene: poses (position, rotation and
//! distance) and view matrices (target, position and up vectors)
struct Unk80390B30Table {
    Unk802F2440Block mShots[5];       // at 0x0
    nw4r::math::MTX33 mViews[2];      // at 0x8C
    Unk802F2440Block mMoreShots[6];   // at 0xD4
    f32 unk17C;                       // at 0x17C
};
extern const Unk80390B30Table lbl_80390B30;
extern nw4r::math::VEC2 lbl_804C5218;
extern "C" void fn_802E8CD4(void* pObj, u8 player, u32 type,
                            nw4r::math::VEC3* pOut);
extern "C" f32 fn_802E8C80(void* pObj, u32 index);
extern "C" void fn_802E8C00(Unk802E9604Cam* pObj, nw4r::math::VEC3* pDst,
                            const nw4r::math::VEC3* pSrc,
                            const nw4r::math::VEC2* pOffset);
extern "C" void fn_802E9388(Unk802E9604Cam* pObj, const Unk802F2440Block* pSrc);
extern "C" void fn_802E92F0(Unk802E9604Cam* pObj, const Unk802F2440Block* pSrc);
extern "C" void fn_802E9474(Unk802E9604Cam* pObj, u16 arg1, u32 arg2);
extern "C" void fn_802E9334(Unk802E9604Cam* pObj,
                            const nw4r::math::MTX33* pSrc);
extern "C" void fn_802E93CC(Unk802E9604Cam* pObj,
                            const nw4r::math::MTX33* pSrc);
extern "C" void fn_802E9420(Unk802E9604Cam* pObj);

/**
 * @brief Rebuilds the camera pose from the boxer's position and angle
 */
// TODO(fork): 99.5% registers: the pose block is passed as a fabricated float
// struct, and the last register assignment differs.
extern "C" void fn_802F2440(Unk802F25F4Cam* pObj, int arg, f32 f1) {
    switch (arg) {
    case 1:
        if (lbl_804C5224 == f1) {
            nw4r::math::VEC3 v;
            fn_802E8CD4(pObj, pObj->mUnk220, 1, &v);

            Unk802F2440Block block;
            block.unk00 = v.x;
            block.unk04 = v.y;
            block.unk08 = v.z;
            block.unk0C = lbl_80390B30.mShots[0].unk0C;
            block.unk10 = lbl_80390B30.mShots[0].unk10;
            block.unk14 = lbl_80390B30.mShots[0].unk14;

            f32 scale = (pObj->mUnk220 == 0) ? lbl_804C5234 : lbl_804C5230;
            f32 angle = fn_802E8C80(pObj, pObj->mUnk220);
            block.unk10 = block.unk10 * scale + angle;
            block.unk18 = lbl_80390B30.mShots[0].unk18;

            pObj->mTarget = v;
            nw4r::math::VEC3 tmp;
            tmp.x = block.unk0C;
            tmp.y = block.unk10;
            tmp.z = block.unk14;
            pObj->mRotation = tmp;
            pObj->mDistance = block.unk18;
            pObj->mCameraType = RPGrpCamera::ECameraType_Orbit;

            pObj->CalcMatrix();

            nw4r::math::VEC2 offset;
            offset = lbl_804C5218;
            f32 scale2 = (pObj->mUnk220 == 0) ? lbl_804C5230 : lbl_804C5234;
            offset.x = offset.x * scale2;

            fn_802E8C00(pObj, &v, &v, &offset);

            block.unk00 = v.x;
            block.unk04 = v.y;
            block.unk08 = v.z;
            fn_802E9388(pObj, &block);
            fn_802E92F0(pObj, &block);
            fn_802E9474(pObj, 0, 1);
        }
    }
}

/**
 * @brief Sends the camera to one of its fixed shots
 */
// TODO(fork): 86.8% register allocation: retail keeps the table and the shot
// pointers in r27-r31 and orders the pose sums of cases 5 and 9 differently
extern "C" void fn_802F338C(Unk802F25F4Cam* pObj, u32 shot, f32 time) {
    const Unk80390B30Table& rTable = lbl_80390B30;

    switch (shot) {
    case 1:
        if (time == 0.0f) {
            const Unk802F2440Block& rShot = rTable.mShots[1];
            Unk802F2440Block start = rShot;
            start.unk18 -= 5.0f;
            fn_802E9388(pObj, &start);
            fn_802E92F0(pObj, &rShot);
            fn_802E9474(pObj, 61, 0);
        } else if (time == 60.0f) {
            fn_802E9420(pObj);
            fn_802E92F0(pObj, &rTable.mShots[2]);
            fn_802E9474(pObj, 261, 3);
        } else if (time == 320.0f) {
            const Unk802F2440Block& rShot = rTable.mShots[2];
            Unk802F2440Block end = rShot;
            end.unk18 += 5.0f;
            fn_802E9420(pObj);
            fn_802E92F0(pObj, &end);
            fn_802E9474(pObj, 100, 0);
        }
        break;

    case 2:
        if (time == 0.0f) {
            fn_802E93CC(pObj, &rTable.mViews[0]);
            fn_802E9334(pObj, &rTable.mViews[0]);
            fn_802E9474(pObj, 100, 0);
        } else if (time == 99.0f) {
            fn_802E93CC(pObj, &rTable.mViews[0]);
            fn_802E9334(pObj, &rTable.mViews[1]);
            fn_802E9474(pObj, 200, 1);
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
            fn_802E8CD4(pObj, player, 1, &position);

            Unk802F2440Block from = shot == 3 ? rTable.mMoreShots[0]
                                              : rTable.mMoreShots[1];
            from.unk00 += position.x;
            from.unk04 += position.y;
            from.unk08 += position.z;
            f32 angle = fn_802E8C80(pObj, player);
            from.unk10 = sign * from.unk10 + angle;

            Unk802F2440Block to = from;
            to.unk18 += shot == 3 ? 3.0f : 1.0f;
            to.unk0C += shot == 3 ? 8.0f : 1.0f;

            fn_802E9388(pObj, &from);
            fn_802E92F0(pObj, &to);
            fn_802E9474(pObj, shot == 3 ? 120 : 100, 2);
        }
        break;

    case 5:
        if (time == 0.0f) {
            u32 type = 1;
            int mode = lbl_804BF958->mpUnkAC->mUnk38;
            if (mode == 3) {
                type = 4;
            }

            int player = mode != 1;
            f32 sign = player != 0 ? 1.0f : -1.0f;
            nw4r::math::VEC3 position;
            fn_802E8CD4(pObj, player, type, &position);

            Unk802F2440Block from = rTable.mMoreShots[2];
            from.unk00 += position.x;
            from.unk04 += position.y;
            from.unk08 += position.z;

            if (type == 4) {
                from.unk10 = 0.0f;
            } else {
                f32 angle = fn_802E8C80(pObj, player);
                from.unk10 = sign * from.unk10 + angle;
            }

            Unk802F2440Block to = from;
            to.unk18 += 1.0f;
            to.unk0C += 2.0f;
            to.unk10 *= mode == 1 ? 1.0f : -1.0f;

            fn_802E9420(pObj);
            fn_802E92F0(pObj, &to);
            fn_802E9474(pObj, 110, 1);
        }
        break;

    case 7:
        fn_802E93CC(pObj, &rTable.mViews[1]);
        fn_802E9334(pObj, &rTable.mViews[1]);
        fn_802E9474(pObj, 1, 1);
        break;

    case 8: {
        f32 turn = 0.03f * time;
        const Unk802F2440Block& rShot = rTable.mMoreShots[3];

        pObj->mUnk218 = true;

        nw4r::math::VEC3 position;
        nw4r::math::VEC3 rotation;
        rotation.y = rShot.unk10;
        position.x = rShot.unk00;
        position.y = rShot.unk04;
        position.z = rShot.unk08;
        rotation.x = rShot.unk0C;
        rotation.z = rShot.unk14;

        rotation.y = turn;
        position.x = 70.0f * nw4r::math::SinDeg(-90.0f + rotation.y);
        position.z = 70.0f * nw4r::math::CosDeg(-90.0f + rotation.y);

        pObj->mTarget = position;
        pObj->mRotation = rotation;
        pObj->mDistance = rShot.unk18;
        pObj->mCameraType = RPGrpCamera::ECameraType_Orbit;
        break;
    }

    case 9:
        if (time == 0.0f) {
            nw4r::math::VEC3 position;
            fn_802E8CD4(pObj, 0, 1, &position);

            const Unk802F2440Block& rFrom = rTable.mMoreShots[4];
            Unk802F2440Block from;
            from.unk00 = rFrom.unk00 + position.x;
            from.unk04 = rFrom.unk04 + position.y;
            from.unk08 = rFrom.unk08 + position.z;
            from.unk0C = rFrom.unk0C;
            from.unk10 = rFrom.unk10;
            from.unk14 = rFrom.unk14;
            f32 angle = fn_802E8C80(pObj, pObj->mUnk220);
            from.unk10 += angle;
            from.unk18 = rFrom.unk18;

            const Unk802F2440Block& rTo = rTable.mMoreShots[5];
            Unk802F2440Block to;
            to.unk00 = rTo.unk00 + position.x;
            to.unk04 = rTo.unk04 + position.y;
            to.unk08 = rTo.unk08 + position.z;
            to.unk0C = rTo.unk0C;
            to.unk10 = rTo.unk10;
            to.unk14 = rTo.unk14;
            angle = fn_802E8C80(pObj, pObj->mUnk220);
            to.unk10 += angle;
            to.unk18 = rTo.unk18;

            fn_802E9388(pObj, &from);
            fn_802E92F0(pObj, &to);
            fn_802E9474(pObj, 60, 1);
        }
        break;

    case 0:
    case 6:
    case 10:
    case 11:
        break;
    }
}

/**
 * @brief Resets the camera and its shot parameters
 */
// TODO(fork): 94.6% scheduling: order of the reset stores
extern "C" void fn_802F329C(Unk803C9794Cam* pObj) {
    pObj->mShotState.Reset();
    pObj->mUnk23C = 0;
    fn_802E958C(pObj);

    pObj->mUnk250 = 0.5f;
    pObj->mUnk24C = 0.5f;
    pObj->mUnk258 = 0.0f;
    pObj->mUnk254 = 0.0f;
    pObj->mUnk260 = 0.0f;
    pObj->mUnk25C = 0.0f;
    pObj->mUnk240 = 10.0f;
    pObj->mUnk244 = 1.0f;
    pObj->mPosition.x = -18.0f;
    pObj->mPosition.y = 4.7f;
    pObj->mPosition.z = -14.0f;
    pObj->mUp.x = 0.0f;
    pObj->mUp.y = 1.0f;
    pObj->mUp.z = 0.0f;
    pObj->mTarget.x = 0.0f;
    pObj->mTarget.y = 8.0f;
    pObj->mTarget.z = -1.0f;
    pObj->mUnk264.x = 0.0f;
    pObj->mUnk264.y = 8.0f;
    pObj->mUnk264.z = -1.0f;
    pObj->mUnk21C =
        (EGG::Screen::GetTVMode() == EGG::Screen::TV_MODE_STD) ? 32.0f : 28.0f;
}

/**
 * @brief Advances the camera state and updates its view
 */
// TODO(fork): 94% register: retail loads the shot number twice, once to copy
// it and once for the call.
extern "C" void fn_802F3BC4(Unk802F25F4Cam* pObj) {
    u16 prev = pObj->mShotState.mNextState;
    pObj->mShotState.mLastTimer = pObj->mShotState.mTimer;
    if (prev != 0xFFFF) {
        u16 cur = pObj->mShotState.mState;
        if (prev != cur) {
            pObj->mShotState.mLastState = cur;
            pObj->mShotState.mState = prev;
        }
        pObj->mShotState.mNextState = 0xFFFF;
    }

    if (pObj->mShotState.mState != pObj->mShotState.mLastState) {
        pObj->mShotState.mPrevState = pObj->mShotState.mLastState;
        pObj->mShotState.mLastTimer = 0.0f;
        pObj->mShotState.mTimer = 0.0f;
        pObj->mShotState.mUnk18 = 0;
    } else {
        pObj->mShotState.mTimer += lbl_804C5230;
    }
    pObj->mShotState.mLastState = pObj->mShotState.mState;

    pObj->v1C(pObj->mShotState.mState, pObj->mShotState.mTimer);

    if ((int)pObj->mUnk178 != 1 && (pObj->mUnk23E & 1) == 0 && !pObj->mUnk218) {
        pObj->mShotState.mNextState = 0;
    }
    pObj->Unk802E9604Cam::Update();
    pObj->mUnk23E &= ~1;
}

extern "C" f32 fn_80304A3C(void* pObj, u32 arg);


/**
 * @brief Selects the avatar model by the fight state and resets its animation
 */
// TODO(fork): 99.4% register: register numbers only
extern "C" void fn_802F4F68(Unk802F55F4Obj* pObj) {
    pObj->mUnk2A4 = 0;

    Unk802F4F40Scene* pScene = lbl_804BF958;
    if (pScene->mpUnkAC->mUnk0 == 0 || pScene->mpUnkAC->mUnk0 == 7) {
        f32 value = fn_80304A3C(pScene->mpUnk9C->mpUnk438, 0);
        if (value < 400.0f) {
            pObj->mUnk2A4 = 0;
        } else if (value < 900.0f) {
            pObj->mUnk2A4 = 1;
        } else {
            pObj->mUnk2A4 = 2;
        }
    } else if (pScene->mpUnkAC->mUnk0 == 1) {
        pObj->mUnk2A4 = 2;
    }

    pObj->mAnm.Reset();
    pObj->mUnk2C8 = 2;
    pObj->mUnk2B4 = 0.0f;
    pObj->mUnk2B0 = 0.0f;
    pObj->mUnk2C0 = 0.0f;
    pObj->mUnk2BC = 0.0f;
    pObj->mUnk2B8 = 0.0f;
    pObj->mUnk2C4 = 0.0f;

    pObj->mpModels[pObj->mUnk2A4]->GetModelAnm()->Start(
        RPGrpModelAnm::Anm_Chr, 0, 0.0f);
}

extern "C" void* fn_802CA910(const char* pName);
extern const char* lbl_803C9810[];
extern const char* lbl_803C981C[];
extern u16 lbl_804C52E8[2];
extern u16 lbl_804C52EC[2];
extern u16 lbl_804C52F0[2];
extern u16 lbl_804C52F4[2];
extern u8 lbl_804BF615;
extern s32 lbl_804BDC0C;

/**
 * @brief Eases a gauge down toward its target, or jumps up to it
 */
static inline f32 SmoothGauge(f32 current, f32 target) {
    if (current >= target) {
        return current * 0.95f + target * 0.05f;
    }
    return target;
}

/**
 * @brief Random number of frames below a limit
 */
static inline f32 RandomFrames(f32 limit) {
    f32 frames = limit * RPUtlRandom::getF32();
    return frames;
}

/**
 * @brief Blends the avatar model into an animation
 */
static inline void BlendAnm(Unk802F55F4Obj* pObj, u32 frames) {
    if (pObj->mAnm.mTimer >= static_cast<f32>(frames) &&
        pObj->mUnk2C8 != pObj->mAnm.mState) {
        pObj->mpModels[pObj->mUnk2A4]->GetModelAnm()->StartBlend(
            RPGrpModelAnm::Anm_Chr, static_cast<u16>(pObj->mAnm.mState),
            pObj->mUnk2C4, static_cast<f32>(frames));
        pObj->mUnk2C8 = pObj->mAnm.mState;
    }
}

extern "C" void fn_802ECB84(void* pObj, u32 id);
extern "C" void fn_802ECC40(void* pObj, u8 id, f32 volume);
extern "C" f32 fn_802CACB8(Unk802F4F40Scene* pScene);
extern RPBoxBallModelList* lbl_804BF6B8;
extern f32 lbl_804BDC30;

/**
 * @brief Updates the avatar's gauges, animation and sounds for a frame
 */
// TODO(fork): 94.2% registers and scheduling in the inlined state update, the
// blend and the model list append
extern "C" void fn_802F47B0(Unk802F55F4Obj* pObj) {
    pObj->mUnk2B0 -= 0.001f;
    pObj->mUnk2B8 -= 0.001f;
    pObj->mUnk2BC *= 0.9f;

    if (pObj->mUnk2B0 < 0.0f) {
        pObj->mUnk2B0 = 0.0f;
    }
    if (pObj->mUnk2B8 < 0.0f) {
        pObj->mUnk2B8 = 0.0f;
    }
    if (pObj->mUnk2BC < 0.0f) {
        pObj->mUnk2BC = 0.0f;
    }
    if (pObj->mUnk2AA != 0) {
        pObj->mUnk2AA--;
    }

    Unk802F4F40Local* pLocal = lbl_804BF958->mpUnkB4;
    if (pLocal->mUnk32 != 0 && (pLocal->mUnk44 & 1)) {
        u8 type = pLocal->mUnk3B;

        if (pObj->mUnk2AA == 0) {
            if (type == 2) {
                fn_802ECB84(lbl_804BF958->mpSound, 1);
                pObj->mUnk2AA = 120;
            } else if (type == 3 || type == 4) {
                fn_802ECB84(lbl_804BF958->mpSound, 0);
                pObj->mUnk2AA = 120;
            }
        }

        if (type == 1) {
            pObj->mUnk2B0 += 0.04f;
            pObj->mUnk2B8 += 0.04f;
            pObj->mUnk2BC += 0.32f;
        } else if (type == 2) {
            pObj->mUnk2B0 += 0.05f;
            pObj->mUnk2B8 += 0.05f;
            pObj->mUnk2BC += 0.4f;
        } else if (type == 3) {
            pObj->mUnk2B0 += 0.1f;
            pObj->mUnk2B8 += 0.1f;
            pObj->mUnk2BC += 0.8f;
        } else if (type == 4) {
            pObj->mUnk2B0 += 0.2f;
            pObj->mUnk2B8 += 0.2f;
            pObj->mUnk2BC += 1.6f;
        }
    }

    f32 bonus = 0.0f;
    if (lbl_804BF958->mpUnkB4->mUnk33 != 0) {
        pObj->mUnk2B0 = 1.0f;
        pObj->mUnk2B8 = 1.0f;
    }
    if (lbl_804BF958->mpUnkB4->mUnk3A != 0) {
        pObj->mUnk2B0 += 0.02f;
        pObj->mUnk2B8 += 0.02f;
    }

    if (lbl_804BF958->mpUnkB4->mUnk40 >= 600) {
        if (pObj->mUnk2A8 == -1) {
            pObj->mUnk2A8 = 500.0f + RandomFrames(500.0f);
        }
        if (--pObj->mUnk2A8 == 0) {
            fn_802ECB84(lbl_804BF958->mpSound, 2);
            pObj->mUnk2A8 = -1;
        }
    } else {
        pObj->mUnk2A8 = -1;
    }

    f32 level = pObj->mUnk2B0 + bonus + 0.1f * lbl_804BF958->mpUnkAC->mUnkCC +
                0.05f * lbl_804BF958->mpUnkB4->mUnk3C;
    if (level < 0.0f) {
        level = 0.0f;
    } else if (level > 1.0f) {
        level = 1.0f;
    }
    pObj->mUnk2B4 = SmoothGauge(pObj->mUnk2B4, level);

    level = bonus + (pObj->mUnk2B8 + pObj->mUnk2BC) +
            0.1f * lbl_804BF958->mpUnkAC->mUnkCC +
            0.05f * lbl_804BF958->mpUnkB4->mUnk3C;
    if (level < 0.0f) {
        level = 0.0f;
    } else if (level > 1.0f) {
        level = 1.0f;
    }
    pObj->mUnk2C0 = SmoothGauge(pObj->mUnk2C0, level);

    if (lbl_804BF958->mpUnkAC->mUnk4 == 9) {
        pObj->mUnk2C0 = 1.0f;
        pObj->mUnk2B4 = 1.0f;
    }
    if (lbl_804BF958->mpUnkA0->mUnk4 == 10) {
        pObj->mUnk2B4 = 1.0f;
        pObj->mUnk2C0 = 1.0f;
    }

    pObj->mAnm.Calc(lbl_804BDC30);

    switch (pObj->mAnm.GetState()) {
    case 0:
        if (pObj->mUnk2C0 >= 0.3f) {
            pObj->mAnm.mNextState = 1;
        }
        break;
    case 1:
        if (pObj->mUnk2C0 >= 0.8f) {
            pObj->mAnm.mNextState = 2;
        } else if (pObj->mUnk2C0 < 0.3f) {
            pObj->mAnm.mNextState = 0;
        }
        break;
    case 2:
        if (pObj->mUnk2C0 < 0.8f) {
            pObj->mAnm.mNextState = 1;
        }
        break;
    }

    BlendAnm(pObj, 8);

    pObj->mUnk2C4 += fn_802CACB8(lbl_804BF958);
    if (pObj->mUnk2C4 >=
        static_cast<f32>(
            pObj->mpModels[pObj->mUnk2A4]->GetModelAnm()->GetNumFrame(
                RPGrpModelAnm::Anm_Chr, 0))) {
        pObj->mUnk2C4 = 0.0f;
    }

    pObj->mpModels[pObj->mUnk2A4]->GetModelAnm()->SetFrame(
        RPGrpModelAnm::Anm_Chr, 0, pObj->mUnk2C4);
    pObj->mpModels[pObj->mUnk2A4]->GetModelAnm()->SetFrame(
        RPGrpModelAnm::Anm_Chr, 1, pObj->mUnk2C4);
    pObj->mpModels[pObj->mUnk2A4]->GetModelAnm()->SetFrame(
        RPGrpModelAnm::Anm_Chr, 2, pObj->mUnk2C4);

    pObj->mpModels[pObj->mUnk2A4]->UpdateFrame();
    pObj->mpModels[pObj->mUnk2A4]->Calc();

    RPBoxBallModelList* pList = lbl_804BF6B8;
    pList->mpModels[pList->mNum++] = pObj->mpModels[pObj->mUnk2A4];

    fn_802ECC40(lbl_804BF958->mpSound, pObj->mUnk2A4, pObj->mUnk2B4);
}

/**
 * @brief Creates the avatar models and their animations
 */
// TODO(fork): most left is the string pool: retail addresses these names from a
// pool that starts with strings of functions not written yet.
extern "C" void fn_802F5084(Unk802F55F4Obj* pObj) {
    RPGrpHandle handle = RPGrpModelResManager::GetCurrent()->CreateData(
        RPGrpModelResManager::Type_ResFile, fn_802CA910("G3D/box_avatar.bres"));

    for (int i = 0; i < 3; i++) {
        RPGrpModel* pModel = RPGrpModel::Construct(handle, lbl_803C9810[i], 3, 0, 0);
        pObj->mpModels[i] = pModel;
        pModel->unk3 = 2;

        RPGrpTexture texture(pObj->mpCapTexture);
        pObj->mpModels[i]->ReplaceTexture("box_avatar_dummy", texture, true);

        pObj->mpModels[i]->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_Chr, 3);
        for (int j = 0; j < 3; j++) {
            pObj->mpModels[i]->GetModelAnm()->RegistFromResFile(
                RPGrpModelAnm::Anm_Chr, static_cast<u8>(j), handle,
                (const char*)lbl_803C981C[j]);
        }
    }

    for (int i = 0; i < 2; i++) {
        Unk802F5084Pair* pPair = i == 0 ? pObj->mPairs0 : pObj->mPairs1;
        for (int j = 0; j < lbl_804C52E8[i]; j++) {
            pPair->mpUnk0->v0C(0);
            pPair->mpUnk4->v0C(0);
            pPair++;
        }
    }
}

/**
 * @brief Creates the Mii database, the capture texture and the face icons
 */
extern "C" void fn_802F5220(Unk802F55F4Obj* pObj) {
    RPSysMiddleDBGenInfo dbInfo;
    dbInfo.SetType(RFLMiddleDBType_HiddenNewer);
    dbInfo.SetSize(84);
    pObj->mpMiddleDB = new RPSysMiddleDB(&dbInfo);

    RPSysKokeshiLocation location;
    location.SetDataSource(RFLDataSource_Middle);
    location.SetMiddleDB(pObj->mpMiddleDB);

    pObj->mIconSize[0] = lbl_804BF958->mpScreen->GetWidth() / 8;
    pObj->mIconSize[1] = lbl_804BF958->mpScreen->GetWidth() / 16;

    pObj->mpCapTexture =
        new RPGrpCaptureTexture(lbl_804BF958->mpScreen, GX_TF_RGB5A3);
    pObj->mpCapTexture->GetCapTexture()->setWrapS(GX_REPEAT);
    pObj->mpCapTexture->GetCapTexture()->setWrapT(GX_REPEAT);

    RPSysKokeshiGenInfo info;
    info.SetGenType(RPSysKokeshiManager::GenType_Friend);
    info.SetLocation(location);

    for (int i = 0; i < 2; i++) {
        Unk802F5084Pair* pPair = i == 0 ? pObj->mPairs0 : pObj->mPairs1;

        info.SetIconWidth(pObj->mIconSize[i]);
        info.SetIconHeight(pObj->mIconSize[i]);
        info.SetIconMipMap(true);
        info.SetIconBGType(RFLIconBG_Direct);
        GXColor color = {128, 128, 128, 0};
        info.SetIconBGColor(color);

        for (int j = 0; j < lbl_804C52E8[i]; j++) {
            RPSysKokeshiIcon* pIcon = new RPSysKokeshiIcon(&info);
            pPair[j].mpUnk0 = reinterpret_cast<Unk802F5084Item*>(pIcon);

            RPSysKokeshiGenInfo iconInfo = pIcon->GetGenInfo();
            iconInfo.SetGenType(RPSysKokeshiManager::GenType_Direct);
            iconInfo.SetIconWidth(8);
            iconInfo.SetIconHeight(8);
            iconInfo.SetIconMipMap(true);
            iconInfo.SetIconBGType(RFLIconBG_Direct);
            GXColor iconColor = {128, 128, 128, 0};
            iconInfo.SetIconBGColor(iconColor);
            iconInfo.SetIconView(RPSysKokeshiManager::IconView_Back);
            pPair[j].mpUnk4 = reinterpret_cast<Unk802F5084Item*>(
                new RPSysKokeshiIcon(&iconInfo));
        }
    }
}

//! Whether the timer of the shot passed a time with its last step
static inline bool IsPassed(const RPUtlState<s32>& rState, f32 time) {
    return rState.mLastTimer < time && time <= rState.mTimer;
}

/**
 * @brief Picks the shot of the camera and moves it
 */
// TODO(fork): 95.5% register: the state registers of the inlined Calc, the
// paired single order of the first two shots and the order of two random
// numbers of the other shots differ
extern "C" void fn_802F1CEC(Unk803C9740Cam* pObj, int mode, f32 time) {
    switch (mode) {
    case 1: {
        bool passed = false;

        for (int i = 1; i <= 11; i++) {
            if (IsPassed(pObj->mShot, 100.0f * i)) {
                passed = true;
                break;
            }
        }

        if (time == 0.0f || passed) {
            int shot = 4.0f * RPUtlRandom::getF32();
            if (shot != pObj->mShot.mPrevState) {
                pObj->mShot.mNextState = shot;
            }
        }

        pObj->mShot.Calc(lbl_804BDC30);

        f32 ratio = 0.5f * lbl_804BDC30;

        if (pObj->mShot.mTimer == 0.0f) {
            pObj->mShot.mUnk18 =
                RPUtlRandom::getF32() - 0.5f > 0.0f ? 1.0f : -1.0f;

            nw4r::math::VEC3 rotation = pObj->mRotation;
            rotation.y = 360.0f * RPUtlRandom::getF32();
            ratio = 1.0f;
            pObj->mRotation = rotation;
        }

        switch (pObj->mShot.mState) {
        case 0:
        case 1: {
            nw4r::math::VEC3 center;
            nw4r::math::VEC3 diff;
            nw4r::math::VEC3 first;
            nw4r::math::VEC3 second;
            fn_802E8CD4(pObj, 0, 1, &first);
            fn_802E8CD4(pObj, 1, 1, &second);

            nw4r::math::VEC3Add(&center, &first, &second);
            nw4r::math::VEC3Sub(&diff, &first, &second);
            center *= 0.5f;
            f32 length = PSVECMag(diff);

            BlendPoint(center, pObj->mTarget, center, ratio);

            nw4r::math::VEC3 rotation;
            rotation.x = pObj->mRotation.x;
            rotation.y = pObj->mRotation.y;
            rotation.z = pObj->mRotation.z;
            rotation.x = pObj->mShot.mState == 0 ? -40.0f : -20.0f;
            rotation.y += 0.1f * pObj->mShot.mUnk18;

            pObj->mCameraType = RPGrpCamera::ECameraType_Orbit;
            pObj->mTarget = center;
            pObj->mRotation = rotation;

            f32 distance = pObj->mShot.mState == 0 ? 25.0f : 14.0f;
            if (distance < length) {
                distance = length;
            }
            pObj->mDistance = -distance;
            break;
        }

        case 2:
        case 3: {
            u32 player = pObj->mShot.mState != 2;

            if (pObj->mShot.mTimer == 0.0f) {
                pObj->mDistance =
                    -8.0f * (0.2f * RPUtlRandom::getF32() + 1.0f);

                nw4r::math::VEC3 rotation;
                rotation.x = 10.0f * (2.0f * (RPUtlRandom::getF32() - 0.5f));
                f32 height = 120.0f * RPUtlRandom::getF32();
                f32 angle = fn_802E8C80(pObj, player);
                rotation.y = angle + (height - 60.0f);
                rotation.z = 0.0f;
                pObj->mRotation = rotation;
            }

            nw4r::math::VEC3 position;
            fn_802E8CD4(pObj, player, 0, &position);
            position.y += 4.0f;
            BlendPoint(position, pObj->mTarget, position, ratio);
            pObj->mTarget = position;
            break;
        }
        }

        pObj->mCameraType = RPGrpCamera::ECameraType_Orbit;
        pObj->mUnk218 = true;
        break;
    }

    case 2:
        break;
    }
}

//! Builds the matrix of a square of the given side length at (x, y)
static inline void MakeQuadMtx(nw4r::math::MTX34& rMtx, f32 size, f32 x,
                               f32 y) {
    PSMTXScale(rMtx, size, size, 1.0f);
    PSMTXTransApply(rMtx, rMtx, x, y, 0.0f);
}

/**
 * @brief Draws the face icons into the capture texture
 */
extern "C" void fn_802F438C(Unk802F55F4Obj* pObj) {
    if (lbl_804BF615 == 0 && lbl_804BDC0C == 3) {
        RPGrpScreen* pScreen = RPGrpRenderer::GetCurrentScreen();

        for (int i = 0; i < 2; i++) {
            Unk802F5084Pair* pPair = i == 0 ? pObj->mPairs0 : pObj->mPairs1;
            f32 size = pObj->mIconSize[i];

            for (int j = 0; j < lbl_804C52F0[i]; j++) {
                f32 maskSize = 8.0f;
                f32 colorSize = 4.0f;
                f32 y = pScreen->GetHeight() / 2.0f - lbl_804C52F4[i] -
                        size * j - size;

                for (int k = 0; k < lbl_804C52EC[i]; k++) {
                    f32 x = size * k + -pScreen->GetWidth() / 2.0f;

                    nw4r::math::MTX34 mtx;
                    MakeQuadMtx(mtx, size, x, y);

                    int index = j * lbl_804C52EC[i] + k;
                    RPGrpTexture icon(reinterpret_cast<RPSysKokeshiIcon*>(
                                          pPair[index].mpUnk0)
                                          ->GetResTIMG());
                    RPGrpTexture mask(reinterpret_cast<RPSysKokeshiIcon*>(
                                          pPair[index].mpUnk4)
                                          ->GetResTIMG());

                    GXLoadTexObj(&icon.GetTexObj(), GX_TEXMAP0);
                    EGG::StateGX::GXSetAlphaUpdate_(true);
                    EGG::DrawGX::BeginDrawScreen(false, true, false);
                    EGG::DrawGX::SetBlendMode(EGG::DrawGX::BLEND_NONE);
                    EGG::DrawGX::DrawDL(EGG::DrawGX::DL_SCREEN_TEXTURE, mtx,
                                        EGG::DrawGX::WHITE);
                    EGG::StateGX::GXSetAlphaUpdate_(false);

                    MakeQuadMtx(mtx, maskSize, x, y);
                    GXColor color = {255, 255, 255, 255};
                    GXLoadTexObj(&mask.GetTexObj(), GX_TEXMAP0);
                    EGG::DrawGX::DrawDL(EGG::DrawGX::DL_SCREEN_TEXTURE, mtx,
                                        color);

                    MakeQuadMtx(mtx, colorSize, x + size - colorSize, y);
                    GXColor favorite = reinterpret_cast<RPSysKokeshiIcon*>(
                                           pPair[index].mpUnk0)
                                           ->GetFavoriteColor();
                    favorite.a = 255;
                    EGG::DrawGX::BeginDrawScreen(false, false, false);
                    EGG::DrawGX::DrawDL(EGG::DrawGX::DL_SCREEN, mtx, favorite);
                }
            }
        }

        pObj->mpCapTexture->Capture();
    }
}
