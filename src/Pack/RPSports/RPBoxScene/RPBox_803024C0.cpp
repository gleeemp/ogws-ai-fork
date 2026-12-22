#include <Pack/RPSports/RPBoxScene/RPBox_803001ECPriv.h>

extern "C" void fn_801BA284(void* pObj, void* pIn, f32 a, f32 b, f32 c);
extern "C" f32 fn_801EFA00(void* pObj, s32 arg);

// Extern Data
extern f32 lbl_804C5764;
extern f32 lbl_804C57C8;
extern u32 lbl_803C9C08[];

/**
 * @brief Global object read by fn_80304A3C
 */
struct Unk804BF958 {
    u8 pad00[0x68]; // at 0x00
    void* unk68;    // at 0x68
    u8 pad6C[0x24]; // at 0x6C
    void* unk90;    // at 0x90
};
extern Unk804BF958* lbl_804BF958;

extern "C" void fn_803048BC() {}

extern "C" void fn_803048C0(Mtx pMtx) {
    PSMTXIdentity(pMtx);
}

extern "C" f32 fn_80302A2C(const RPBoxRoot*) DECOMP_DONT_INLINE {
    return lbl_804C5764;
}

extern "C" void fn_803048C4(Unk803048C4Obj* pObj) {
    pObj->mpVt = (void**)lbl_803C9C08;
}

extern "C" s16 fn_803049DC(Unk80304A5C* pObj, u8 idx) {
    return pObj->mEntries[idx].mUnkC;
}

extern "C" u32 fn_80304914(Unk80304A5C* pObj, u8 idx) {
    return pObj->mEntries[idx].mUnkC == 0x18;
}

extern "C" void fn_80302A34(Unk803002A4* pObj) {
    pObj->mpUnk1C0->vf04();
}

extern "C" f32 fn_80304A3C(void*, s32 arg) {
    void* q = lbl_804BF958->unk68;
    if (q == NULL) {
        return lbl_804C57C8;
    }
    return fn_801EFA00(q, arg);
}
DECL_DTOR_TWIN(fn_80303CA4)
DECL_DTOR_TWIN(fn_80303CE4)
DECL_DTOR_TWIN(fn_80303D24)
DECL_DTOR_TWIN(fn_8030487C)
DECL_DTOR_TWIN(fn_803048D4)
extern "C" void fn_801F9390(void* pObj);
extern "C" void fn_801F8494();
extern "C" void fn_801F8F5C(void* pObj, s32 id);
extern "C" u32 fn_801F8DA8();
extern "C" void* fn_801F8D70();
extern "C" u32 fn_801F8D84();
extern f32 lbl_804C5730;
extern f32 lbl_804C5710;
//! Curve with a static destructor
RPBoxCurve lbl_804A9DA4(0.0f, 0.0f, 3.0f, 1.0f, 1.0f, 0.5f);
extern void* lbl_804BF740;

extern "C" void fn_803037E4(Unk803002A4* pObj) {
    f32 y = 0.0f;
    nw4r::math::VEC3 pos =
        reinterpret_cast<RPBoxBallBody*>(pObj->mpUnk1C0)->mPos;
    pos.y = y;
    pObj->unk10 = pos.x;
    pObj->unk20f = pos.y;
    pObj->unk30 = pos.z;
}

extern "C" void fn_80304488(Unk80304488* pObj, u8 idx,
                            const nw4r::math::VEC3& rPos,
                            const nw4r::math::VEC3& rUp, f32 width) {
    pObj->mPos[idx] = rPos;
    pObj->mUp[idx] = rUp;
    pObj->mWidth[idx] = width;
}

extern u8 lbl_804BF6B4;

static inline void Follow(nw4r::math::VEC3& rValue,
                          const nw4r::math::VEC3& rTarget, f32 t) {
    rValue.x = Lerp(rValue.x, rTarget.x, t);
    rValue.y = Lerp(rValue.y, rTarget.y, t);
    rValue.z = Lerp(rValue.z, rTarget.z, t);
}

/**
 * @brief Moves the glove trail towards one setting and reads how far it lags
 */
// TODO(fork): 77.4% the code of the two setting vectors: retail keeps their
// float copies and the blend in volatile registers
extern "C" void fn_80303DB4(Unk80304488* pObj, int idx, f32 step) {
    f32 rate = pObj->mUnkC0 * lbl_804BDC30;
    nw4r::math::VEC3 goal0(pObj->mUnkC4[idx].mValue[0].x,
                           pObj->mUnkC4[idx].mValue[0].y,
                           pObj->mUnkC4[idx].mValue[0].z);
    Follow(pObj->mUnk68, goal0, rate);
    nw4r::math::VEC3 goal1(pObj->mUnkC4[idx].mValue[1].x,
                           pObj->mUnkC4[idx].mValue[1].y,
                           pObj->mUnkC4[idx].mValue[1].z);
    Follow(pObj->mUnk74, goal1, rate);

    nw4r::math::VEC3 first(nw4r::math::FAbs(pObj->mPos[0].x), pObj->mPos[0].y,
                           pObj->mPos[0].z);
    nw4r::math::VEC3 second(nw4r::math::FAbs(pObj->mPos[1].x), pObj->mPos[1].y,
                            pObj->mPos[1].z);
    nw4r::math::VEC3 sum = pObj->mPos[0] + pObj->mPos[1];

    f32 lean = Ratio(sum.y, -0.8f, 1.0f);
    sum.y = Lerp(-1.0f, 1.0f, lean);
    nw4r::math::VEC3 diff = first - second;

    f32 spreadX = Ratio(nw4r::math::FAbs(diff.x), 0.0f, pObj->mUnkA8);
    f32 spreadY = Ratio(nw4r::math::FAbs(diff.y), 0.0f, pObj->mUnkAC);
    nw4r::math::VEC3 keep(1.0f - spreadX, 1.0f - spreadY, 0.0f);
    nw4r::math::VEC3 look(0.5f * sum.y * keep.y, 0.5f * diff.y,
                          0.5f * sum.x * keep.x);

    f32 nearX = Ratio(nw4r::math::FAbs(diff.x), 0.0f, pObj->mUnkB4);
    f32 nearY = Ratio(nw4r::math::FAbs(diff.y), 0.0f, pObj->mUnkB8);
    nw4r::math::VEC3 rest(1.0f - nearX, 1.0f - nearY, 0.0f);
    nw4r::math::VEC3 move(0.5f * sum.x * rest.x, 0.0f,
                          0.5f * -sum.y * rest.y);

    pObj->mUnk5C.x = Lerp(pObj->mUnk5C.x, look.x, 1.0f);
    pObj->mUnk5C.y = Lerp(pObj->mUnk5C.y, look.y, 1.0f);
    pObj->mUnk5C.z = Lerp(pObj->mUnk5C.z, look.z, 1.0f);
    pObj->mUnk50.x = Lerp(pObj->mUnk50.x, move.x, step);
    pObj->mUnk50.z = Lerp(pObj->mUnk50.z, move.z, step);

    f32 side = pObj->mUnk38.z > 0.0f ? pObj->mUnkA0 : pObj->mUnkA4;
    pObj->mUnk50.y = pObj->mUnk9C * nw4r::math::FAbs(pObj->mUnk50.x) +
                     pObj->mUnk50.z * side;

    pObj->mUnk44.x = pObj->mUnk5C.x * pObj->mUnk74.x;
    pObj->mUnk44.y = pObj->mUnk5C.y * pObj->mUnk74.y;
    pObj->mUnk44.z = pObj->mUnk5C.z * pObj->mUnk74.z;
    pObj->mUnk38.x = pObj->mUnk50.x * pObj->mUnk68.x;
    pObj->mUnk38.y = pObj->mUnk50.y * pObj->mUnk68.y;
    pObj->mUnk38.z = pObj->mUnk50.z * pObj->mUnk68.z;

    if (lbl_804BF6B4) {
        pObj->mpDraw->unk10(&pObj->mUnk38);
    }

    nw4r::math::VEC3Sub(&pObj->mUnk80, &pObj->mUnk38,
                        pObj->mpDraw->unk20(pObj->mUnk13C));

    f32 x = Ratio(nw4r::math::FAbs(pObj->mUnk80.x), pObj->mUnk140.x,
                  pObj->mUnk14C.x);
    pObj->mUnk80.x = (pObj->mUnk80.x > 0.0f ? 1.0f : -1.0f) * x;
    f32 y = Ratio(nw4r::math::FAbs(pObj->mUnk80.y), pObj->mUnk140.y,
                  pObj->mUnk14C.y);
    pObj->mUnk80.y = (pObj->mUnk80.y > 0.0f ? 1.0f : -1.0f) * y;
    f32 z = Ratio(nw4r::math::FAbs(pObj->mUnk80.z), pObj->mUnk140.z,
                  pObj->mUnk14C.z);
    pObj->mUnk80.z = (pObj->mUnk80.z > 0.0f ? 1.0f : -1.0f) * z;

    pObj->mUnk94 = Ratio(nw4r::math::VEC3Len(&pObj->mUnk80), 0.5f, 2.0f);

    pObj->mUnk8C = pObj->mWidth[0] > pObj->mWidth[1] ? pObj->mWidth[0]
                                                     : -pObj->mWidth[1];
    f32 width = Ratio(nw4r::math::FAbs(pObj->mUnk8C), 0.0f, 1.0f);
    pObj->mUnk8C = (pObj->mUnk8C > 0.0f ? 1.0f : -1.0f) * width;
}

extern u32 lbl_803C9BF8[];
extern "C" void* fn_801BB57C(void* pObj, s32 num);

/**
 * @brief Builds a glove trail with its drawing object
 */
extern "C" Unk80304488* fn_80304604(Unk80304488* pObj) {
    pObj->mpUnkVtbl = lbl_803C9BF8;
    pObj->mUnk9C = 0.5f;
    pObj->mUnkA0 = 0.8f;
    pObj->mUnkA4 = 0.6f;
    pObj->mUnkA8 = 0.8f;
    pObj->mUnkAC = 1.0f;
    pObj->mUnkB0 = 1.0f;
    pObj->mUnkB4 = 1.2f;
    pObj->mUnkB8 = 1.0f;
    pObj->mUnkBC = 1.0f;
    pObj->mUnkC0 = 0.05f;
    pObj->mUnk13C = 6;

    const Vec unk140 = {0.6f, 0.0f, 0.6f};
    pObj->mUnk140.x = unk140.x;
    pObj->mUnk140.y = unk140.y;
    pObj->mUnk140.z = unk140.z;
    const Vec unk14C = {0.1f, 4.0f, 1.0f};
    pObj->mUnk14C.x = unk14C.x;
    pObj->mUnk14C.y = unk14C.y;
    pObj->mUnk14C.z = unk14C.z;

    const Unk80304604Pair unkC4 = {{{1.0f, 1.0f, 1.0f}, {1.0f, 1.0f, 1.0f}}};
    pObj->mUnkC4[0] = unkC4;
    const Unk80304604Pair unkDC = {{{0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 1.0f}}};
    pObj->mUnkC4[1] = unkDC;
    const Unk80304604Pair unkF4 = {{{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f}}};
    pObj->mUnkC4[2] = unkF4;
    const Unk80304604Pair unk10C = {{{0.0f, 0.4f, 0.0f}, {0.05f, 2.0f, 0.05f}}};
    pObj->mUnkC4[3] = unk10C;
    const Unk80304604Pair unk124 = {{{0.5f, 1.0f, 0.5f}, {0.5f, 1.0f, 0.5f}}};
    pObj->mUnkC4[4] = unk124;

    void* pDraw = ::operator new(0x14);
    if (pDraw != NULL) {
        pDraw = fn_801BB57C(pDraw, 0x3C);
    }
    pObj->mpDraw = static_cast<Unk803044D0Draw*>(pDraw);
    return pObj;
}

extern "C" void fn_803044D0(Unk80304488* pObj) {
    for (int i = 0; i < 2; i++) {
        pObj->mPos[i] = RPUtlDohMath::VEC3_ZERO;
        pObj->mUp[i] = RPUtlDohMath::AXIS_YP;
        pObj->mWidth[i] = 0.0f;
    }

    pObj->mUnk38 = pObj->mUnk44 = pObj->mUnk50 = pObj->mUnk5C = pObj->mUnk80 =
        RPUtlDohMath::VEC3_ZERO;
    pObj->mUnk68.x = pObj->mUnk68.y = pObj->mUnk68.z = 1.0f;
    pObj->mUnk74.x = pObj->mUnk74.y = pObj->mUnk74.z = 1.0f;

    pObj->mpDraw->unk0C();

    pObj->mUnk8C = pObj->mUnk90 = 0.0f;
}
extern "C" const nw4r::math::VEC3 lbl_803915AC;
extern "C" void fn_801BA41C(RPBoxBallBody* pCam,
                            const nw4r::math::VEC3& rDiff,
                            const nw4r::math::VEC3& rDir, f32 a, f32 b);

// TODO(fork): 83.2% register and load order around the camera kick
extern "C" void fn_80302AFC(RPBoxRoot* pObj, const nw4r::math::VEC3* pPos,
                            const nw4r::math::VEC3* pDir, f32 power,
                            f32 zoomRate, f32 speedRate) {
    f32 t = power * 0.05f;
    pObj->mUnk240 = 0.0f;
    pObj->mUnk244 = 16.0f * power;
    pObj->mUnk248 = 20.0f * power;
    pObj->mUnk23C = 0.0f;

    if (t < 0.0f) {
        t = 0.0f;
    } else if (t > 1.0f) {
        t = 1.0f;
    }

    f32 a = t * speedRate;
    f32 b = t * zoomRate;
    f32 speed = 0.1f * (1.0f - a) + 0.22f * a;
    f32 kick = 6.0f * (1.0f - b) + 12.0f * b;

    nw4r::math::VEC3 diff(pPos->x - pObj->mpCamera->mPos.x,
                          pPos->y - pObj->mpCamera->mPos.y,
                          pPos->z - pObj->mpCamera->mPos.z);
    fn_801BA41C(pObj->mpCamera, diff, *pDir, 0.0f, speed);

    nw4r::math::VEC3& rForce = pObj->mpCamera->mForce;
    rForce.x += pDir->x * kick;
    rForce.y += pDir->y * kick;
    rForce.z += pDir->z * kick;
}

/**
 * @brief Swaying value driven by fn_803024C0
 */
struct Unk803024C0 {
    char unk0[0x4];   // at 0x0
    f32 mValue;       // at 0x4
    char unk8[0x4];   // at 0x8
    f32 mPhase;       // at 0xC
    char unk10[0x4];  // at 0x10
    f32 mRate[2];     // at 0x14
    f32 mSplit[2];    // at 0x1C
    f32 mAmpRise[2];  // at 0x24, 0x28
    f32 mAmpFall[2];  // at 0x2C, 0x30
    f32 mJitter;      // at 0x34
    char unk38[0x8];  // at 0x38
    f32 mOffset;      // at 0x40
};

struct Unk803024C0Gauge {
    char unk0[0x1C]; // at 0x0
    f32 mValue;      // at 0x1C
};

struct Unk803024C0Owner {
    char unk0[0xD8];           // at 0x0
    Unk803024C0Gauge* mpGauge; // at 0xD8
};

// TODO(fork): 93.6% register order of the two interpolations
extern "C" void fn_803024C0(Unk803024C0* pObj, Unk803024C0Owner* pOwner) {
    f32 t = 1.0f - pOwner->mpGauge->mValue;
    pObj->mPhase += Lerp(pObj->mRate[0], pObj->mRate[1], t) * lbl_804BDC30;

    if (pObj->mPhase > 2.0f) {
        pObj->mPhase -= 2.0f;
        pObj->mOffset +=
            pObj->mJitter * (2.0f * (RPUtlRandom::getF32() - 0.5f));
    }

    f32 split = Lerp(pObj->mSplit[0], pObj->mSplit[1], t);
    f32 phase = pObj->mPhase;
    if (phase > 1.0f) {
        phase -= 1.0f;
    }

    f32 angle;
    f32 amp;
    if (phase <= split) {
        angle = phase / split;
        amp = Lerp(pObj->mAmpRise[0], pObj->mAmpFall[0], t);
    } else {
        angle = 1.0f + (phase - split) / (1.0f - split);
        amp = Lerp(pObj->mAmpRise[1], pObj->mAmpFall[1], t);
    }

    pObj->mValue = amp * nw4r::math::SinRad(3.1415927f * angle);
}

extern "C" const nw4r::math::VEC3 lbl_80391570[5];

static inline void LerpVec(nw4r::math::VEC3& rOut,
                           const nw4r::math::VEC3& rFrom,
                           const nw4r::math::VEC3& rTo, f32 t) {
    if (t == 0.0f) {
        rOut = rFrom;
    } else if (t == 1.0f) {
        rOut = rTo;
    } else {
        rOut.x = rFrom.x + t * (rTo.x - rFrom.x);
        rOut.y = rFrom.y + t * (rTo.y - rFrom.y);
        rOut.z = rFrom.z + t * (rTo.z - rFrom.z);
    }
}

// TODO(fork): 84.6% the table accesses and the vector lerps load in
// another order
extern "C" void fn_8030264C(RPBoxRoot* pObj, const nw4r::math::VEC3* pDir) {
    const nw4r::math::VEC3* pTable = lbl_80391570;

    if (pObj->mUnk1EC >= 0.0f) {
        pObj->mUnk1EC += lbl_804BDC30;
        if (pObj->mUnk1EC >= pObj->mUnk1F0) {
            pObj->mUnk1EC = -1.0f;
            return;
        }

        f32 blend = reinterpret_cast<RPBoxBallCurve*>(&lbl_804A9DA4)
                        ->Calc(
            pObj->mUnk1EC / pObj->mUnk1F0);
        if (blend < 0.0f) {
            blend = 0.0f;
        } else if (blend > 1.0f) {
            blend = 1.0f;
        }

        pObj->mUnk1E0.x =
            pObj->mUnk1F4.x * (1.0f - blend) + pObj->mUnk200.x * blend;
        pObj->mUnk1E0.y =
            pObj->mUnk1F4.y * (1.0f - blend) + pObj->mUnk200.y * blend;
        pObj->mUnk1E0.z =
            pObj->mUnk1F4.z * (1.0f - blend) + pObj->mUnk200.z * blend;
        LerpVec(pObj->mUnk20C, pObj->mUnk218, pObj->mUnk224, blend);
        return;
    }

    LerpVec(pObj->mUnk1E0, pObj->mUnk1E0, RPUtlDohMath::VEC3_ZERO,
            0.05f * lbl_804BDC30);
    LerpVec(pObj->mUnk20C, pObj->mUnk20C, RPUtlDohMath::VEC3_ZERO,
            0.05f * lbl_804BDC30);

    f32 strength = 0.0f;
    f32 amount = nw4r::math::FAbs(pDir->z);
    if (amount > 0.0f) {
        f32 sign = pDir->z > 0.0f ? 1.0f : -1.0f;
        const nw4r::math::VEC3& rFrom = pTable[1];
        const nw4r::math::VEC3& rTo = pTable[2];
        strength = amount;

        pObj->mUnk200.x = rFrom.x * (1.0f - amount) + rTo.x * amount;
        pObj->mUnk200.y = rFrom.y * (1.0f - amount) + rTo.y * amount;
        pObj->mUnk200.z =
            sign * (rFrom.z * (1.0f - amount) + rTo.z * amount);
    }

    if (strength > 0.0f) {
        pObj->mUnk1F0 = 12.0f * (1.0f - strength) + 20.0f * strength;
        pObj->mUnk1EC = 0.0f;
        pObj->mUnk1F4 = pObj->mUnk1E0;

        f32 sign = pDir->z > 0.0f ? 1.0f : -1.0f;
        const nw4r::math::VEC3& rFrom = pTable[3];
        const nw4r::math::VEC3& rTo = pTable[4];
        f32 y = sign * (rFrom.y * (1.0f - strength) + rTo.y * strength);
        f32 z = sign * (rFrom.z * (1.0f - strength) + rTo.z * strength);

        pObj->mUnk218 = pObj->mUnk20C;
        pObj->mUnk224.x = 0.0f;
        pObj->mUnk224.y = y;
        pObj->mUnk224.z = z;
    }
}

/**
 * @brief Places the camera matrix; the callers own the work matrices
 */
static inline void UpdateMtx(RPBoxRoot* pObj, Mtx camera, Mtx view, Mtx mtx) {
    pObj->mpCamera->unk18(reinterpret_cast<nw4r::math::MTX34*>(camera));
    camera[2][3] = 0.0f;
    camera[0][3] = 0.0f;

    PSMTXCopy(pObj->mViewMtx, view);
    PSMTXConcat(camera, view, mtx);
    PSMTXCopy(pObj->mLocalMtx, pObj->mWork.mIn);
    fn_802FC7F8(&pObj->mWork);
    PSMTXConcat(mtx, pObj->mWork.mOffset, mtx);
    PSMTXConcat(pObj->mpPlayer->mMtx, mtx, pObj->mMtx);

    nw4r::math::VEC3 pos(pObj->mMtx[0][3], pObj->mMtx[1][3],
                         pObj->mMtx[2][3]);
    Mtx* pModelMtx = &pObj->mpPlayer->mpUnkE4->mMtx;
    f32 blend = 1.0f - pObj->mUnk260;

    Quaternion result;
    Quaternion from;
    Quaternion to;
    C_QUATMtx(&from, pObj->mMtx);
    C_QUATMtx(&to, *pModelMtx);
    C_QUATSlerp(&from, &to, &result, blend);
    PSMTXQuat(pObj->mMtx, &result);

    pObj->mMtx[0][3] = pos.x;
    pObj->mMtx[1][3] = pos.y;
    pObj->mMtx[2][3] = pos.z;
}

static inline f32 AdvanceTimer(f32 timer, f32 rate) {
    return rate * lbl_804BDC30 + timer;
}

static inline f32 ScaleRate(f32 value, f32 rate) {
    return value * rate;
}

static inline void PullBack(RPBoxRoot* pObj, const nw4r::math::VEC3& rDir,
                            f32 stretch, f32 rate) {
    nw4r::math::VEC3 force = rDir * ScaleRate(rate, stretch);
    force.x = pObj->mpCamera->mVelocity.x * rate + force.x;
    force.y = pObj->mpCamera->mVelocity.y * rate + force.y;
    force.z = pObj->mpCamera->mVelocity.z * rate + force.z;
    nw4r::math::VEC3Add(&pObj->mpCamera->mForce, &force,
                        &pObj->mpCamera->mForce);
}

static inline bool IsStopped(f32 timer) {
    return timer < 0.0f;
}

/**
 * @brief Runs the camera body of one frame and places the camera
 */
// TODO(fork): 98.0% register allocation in the neck spring and the damping
extern "C" void fn_80302C38(RPBoxRoot* pObj) {
    f32 inverse;
    static const f32 sDamp[2] = {0.99f, 0.95f};

    nw4r::math::VEC3 gravity(0.0f, -0.05f, 0.0f);
    nw4r::math::VEC3TransformNormal(
        &gravity,
        reinterpret_cast<const nw4r::math::MTX34*>(pObj->mpPlayer->mMtx14C),
        &gravity);

    RPBoxBallBody* pCam = pObj->mpCamera;
    nw4r::math::VEC3Add(&pCam->mForce, &gravity, &pCam->mForce);

    nw4r::math::VEC3 pos = pCam->mPos;
    nw4r::math::VEC3 dir =
        pObj->mpCamera->mPos - nw4r::math::VEC3(0.0f, 0.0f, 0.0f);
    dir.x = dir.z = 0.0f;

    f32 length = nw4r::math::VEC3Len(&dir);
    if (length > 0.0f) {
        inverse = 1.0f / length;
        length -= 5.1f;

        if (length < 0.0f) {
            dir.x *= inverse;
            dir.y *= inverse;
            dir.z *= inverse;

            PullBack(pObj, dir, length, -1.0f);
        }
    }

    f32 spinDamp = sDamp[1];
    pObj->mpCamera->mVelocity *= sDamp[0];
    pObj->mpCamera->mRotSpeed *= spinDamp;
    pObj->mpCamera->unk10(lbl_804BDC2C * lbl_804BDC30);

    pObj->mpCamera->mVelocity.x = ScaleRate(pObj->mpCamera->mVelocity.x, 1.0f);
    pObj->mpCamera->mVelocity.z = ScaleRate(pObj->mpCamera->mVelocity.z, 1.0f);

    bool guard = false;
    RPBoxRootBoxer* pPlayer = pObj->mpPlayer;
    if ((pPlayer->mpUnkF4->mFlags & 0x1000) &&
        (pPlayer->mpUnkF0->mFlags & 0x1000)) {
        guard = true;
    }

    if (!IsStopped(pObj->mUnk23C)) {
        pObj->mUnk23C = AdvanceTimer(pObj->mUnk23C, 1.0f);
        if (pObj->mUnk23C >= pObj->mUnk244) {
            pObj->mUnk23C = -1.0f;
            pObj->mUnk244 = -1.0f;
        }
    }

    if (IsStopped(pObj->mUnk23C) && pObj->mState.mState == 0) {
        f32 step = lbl_804BDC2C * lbl_804BDC30;
        f32 turnRate = ScaleRate(1.0f, 0.1f * step);
        f32 returnRate = ScaleRate(1.0f, 0.03f * step);

        f32 punchTime = pObj->mUnk240;
        if (punchTime < 0.0f) {
            if (!(pObj->mUnk268 & 1) && guard) {
                pObj->mpCamera->mPos.x =
                    Lerp(pObj->mpCamera->mPos.x, 0.0f, returnRate);
                pObj->mpCamera->mPos.z =
                    Lerp(pObj->mpCamera->mPos.z, 0.0f, returnRate);
            }
        } else {
            pObj->mUnk240 = AdvanceTimer(pObj->mUnk240, 1.0f);
            pObj->mpCamera->mPos.x = pos.x;
            pObj->mpCamera->mPos.z = pos.z;
            if (pObj->mUnk240 >= pObj->mUnk248) {
                pObj->mUnk240 = -1.0f;
            }
        }

        if (!(pObj->mUnk268 & 1)) {
            C_QUATSlerp(&pObj->mpCamera->mRot,
                        reinterpret_cast<const Quaternion*>(
                            &RPUtlDohMath::QUAT_IDENT),
                        &pObj->mpCamera->mRot, turnRate);
        }
    }

    C_QUATSlerp(
        reinterpret_cast<const Quaternion*>(&RPUtlDohMath::QUAT_IDENT),
        &pObj->mpCamera->mRot, &pObj->mpCamera->mRot, pObj->mUnk260);

    Mtx view;
    Mtx mtx;
    Mtx camera;
    UpdateMtx(pObj, camera, view, mtx);
}

extern "C" f32 fn_802DBC14(RPBoxRootBoxer* pBoxer);
extern "C" int fn_802D98BC(RPBoxRootBoxer* pBoxer, int arg);

static inline void SetTrans(Mtx mtx, const nw4r::math::VEC3& rPos) {
    PSMTXTrans(mtx, rPos.x, rPos.y, rPos.z);
}

/**
 * @brief Calculates one frame of the camera rig
 */
extern "C" void fn_80303214(RPBoxRoot* pObj) {
    RPBoxRootBoxer* pBoxer = pObj->mpPlayer;
    pObj->mUnk24C = fn_802DBC14(pBoxer);
    pObj->mState.Calc(lbl_804BDC30);
    f32 timer = pObj->mState.mTimer;

    switch (pObj->mState.mState) {
    case 0:
        pObj->mUnk260 = 1.0f;
        break;
    case 1:
        if (timer == 0.0f) {
            pObj->mUnk268 = 0;
            pObj->mUnk25C = 1.0f;
            if (pObj->mUnk264 < 0.1f) {
                pObj->mUnk264 = 0.1f;
            }
        }

        pObj->mUnk25C -= 0.1f * ScaleRate(pObj->mUnk264, lbl_804BDC30);
        if (pObj->mUnk25C <= 1.0f) {
            pObj->mUnk268 |= 1;
        }
        if (pObj->mUnk25C <= 0.8f) {
            pObj->mUnk268 |= 8;
        }
        if (pObj->mUnk25C <= 0.9f) {
            pObj->mUnk268 |= 4;
        }
        if (pObj->mUnk25C <= 0.8f) {
            pObj->mUnk268 |= 2;
        }
        if (pObj->mUnk25C < 0.0f) {
            pObj->mUnk25C = 0.0f;
            pObj->mState.mNextState = ERPBoxState_2;
        }
        pObj->mUnk260 = 0.0f;
        break;
    case 2:
        pObj->mUnk260 = 0.0f;
        break;
    case 3:
        if (timer == 0.0f) {
            pObj->mUnk25C = 0.0f;
        }

        pObj->mUnk25C += 0.01f * ScaleRate(pObj->mUnk26C, lbl_804BDC30);
        if (pObj->mUnk25C >= 0.1f) {
            pObj->mUnk268 &= ~1;
        }
        if (pObj->mUnk25C >= 0.8f) {
            pObj->mUnk268 &= ~8;
        }
        if (pObj->mUnk25C >= 0.6f) {
            pObj->mUnk268 &= ~4;
        }
        if (pObj->mUnk25C >= 0.1f) {
            pObj->mUnk268 &= ~2;
        }
        if (pObj->mUnk25C >= 1.0f) {
            pObj->mUnk25C = 1.0f;
            pObj->mState.mNextState = ERPBoxState_4;
        }
        pObj->mUnk260 = pObj->mUnk25C;
        break;
    case 4:
        pObj->mUnk260 = 1.0f;
        break;
    }

    fn_803024C0(reinterpret_cast<Unk803024C0*>(pObj->mpShake),
                reinterpret_cast<Unk803024C0Owner*>(pBoxer));
    pObj->mUnk1D4.x = pObj->mpShake->mPos.x;
    pObj->mUnk1D4.y = pObj->mpShake->mPos.y;
    pObj->mUnk1D4.z = pObj->mpShake->mPos.z;
    pObj->mUnk1CC = Lerp(pObj->mUnk1CC, pObj->mUnk1D0, 1.0f);

    if (fn_802D98BC(pBoxer, 14)) {
        pObj->mUnk1EC = -1.0f;
    }

    Unk80304488* pStance = pBoxer->mpUnkCC;
    fn_8030264C(pObj, &pStance->mUnk80);

    f32 ratio = ScaleRate(ScaleRate(0.06f, pObj->mpPlayer->mUnk118),
                          lbl_804BDC30);
    Approach(pObj->mUnkC4, pBoxer->mpUnkCC->mUnk38, ratio);

    f32 depth = 2.0f * (pObj->mUnkC4.z * lbl_80391570[0].z);
    f32 rise = pObj->mUnkC4.y < 0.0f ? 5.0f : lbl_80391570[0].y;
    SetTrans(pObj->mViewMtx,
             nw4r::math::VEC3(4.0f * (pObj->mUnkC4.x * lbl_80391570[0].x),
                              pObj->mUnkC4.y * rise, depth));

    Mtx rot;
    pObj->mUnk270 = Lerp(pObj->mUnk270, pObj->mpPlayer->mpUnkCC->mUnk8C, 0.0f);
    PSMTXRotRad(rot, 'y', 3.1415927f * pObj->mUnk270);
    PSMTXConcat(pObj->mViewMtx, rot, pObj->mViewMtx);

    nw4r::math::VEC3 offset = pObj->mUnk1D4 + pObj->mUnk1E0;
    offset.y += pObj->mUnk1CC;
    PSMTXTrans(pObj->mLocalMtx, offset.x, offset.y, offset.z);

    Mtx view;
    Mtx mtx;
    Mtx camera;
    UpdateMtx(pObj, camera, view, mtx);

    pObj->mUnk1D0 = 0.0f;
}

extern "C" void fn_803030DC(RPBoxRoot* pObj) {
    Mtx camera;
    Mtx mtx;
    Mtx view;
    UpdateMtx(pObj, camera, view, mtx);
}

// TODO(fork): 98.0% load order around the camera body reset
extern "C" void fn_80303964(RPBoxRoot* pObj) {
    RPBoxCameraSway* pShake = pObj->mpShake;
    pShake->mUnkC = 0.0f;
    pShake->mUnk10 = 1.0f;
    pShake->mPos = RPUtlDohMath::VEC3_ZERO;
    pShake->mUnk40 = 0.0f;

    PSMTXIdentity(pObj->mMtx4);
    PSMTXIdentity(pObj->mViewMtx);
    PSMTXIdentity(pObj->mLocalMtx);
    PSMTXIdentity(pObj->mMtx94);
    PSMTXIdentity(pObj->mMtx);

    pObj->mState.mNextState = ERPBoxState_None;
    pObj->mState.mPrevState = ERPBoxState_None;
    pObj->mState.mLastState = ERPBoxState_None;
    pObj->mState.mLastTimer = 0.0f;
    pObj->mState.mTimer = 0.0f;
    pObj->mState.mUnk18 = 0;
    pObj->mState.mNextState = ERPBoxState_0;
    pObj->mState.mState = ERPBoxState_0;
    pObj->mUnk1EC = -1.0f;
    pObj->mUnk1F0 = 0.0f;
    pObj->mUnk1E0 = pObj->mUnk200 = pObj->mUnk1F4 = RPUtlDohMath::VEC3_ZERO;
    pObj->mUnk23C = pObj->mUnk240 = -1.0f;
    pObj->mUnk244 = pObj->mUnk248 = 0.0f;
    pObj->mUnk24C = 1.0f;
    pObj->mUnk20C = pObj->mUnk218 = pObj->mUnk224 = RPUtlDohMath::VEC3_ZERO;
    pObj->mUnkC4 = RPUtlDohMath::VEC3_ZERO;
    pObj->mUnk230 = RPUtlDohMath::VEC3_ZERO;
    pObj->mUnk1D4 = RPUtlDohMath::VEC3_ZERO;

    fn_802FCA2C(&pObj->mWork);
    pObj->mpCamera->unk0C();
    pObj->mpCamera->mPos.y = 5.1f;
    pObj->mpCamera->mMass = 2.0f;
    pObj->mpCamera->mInvMass = 0.5f;
    f32 velocityZ = lbl_803915AC.z;
    f32 velocityY = lbl_803915AC.y;
    fn_801BA6B0(pObj->mpCamera, lbl_803915AC.x, velocityY,
                velocityZ, 1.0f);

    pObj->mUnk1D0 = 0.0f;
    pObj->mUnk1C8 = 1.0f;
    pObj->mUnk1CC = 0.0f;
    pObj->mUnk25C = 1.0f;
    pObj->mUnk260 = 1.0f;
    pObj->mUnk26C = 0.0f;
    pObj->mUnk264 = 0.0f;
    pObj->mUnk268 = 0;
    pObj->mUnk250 = RPUtlDohMath::VEC3_ZERO;
    pObj->mUnk270 = 0.0f;
}

extern u32 lbl_803C9BD0[];
extern u32 lbl_803C9BE8[];

/**
 * @brief Builds the camera rig with its sway and its simulated camera body
 */
// TODO(fork): the camera body is made with new, so its vtable store names
// RPBoxBallBody where the unit table still has lbl_803C1720
extern "C" RPBoxRoot* fn_80303B9C(RPBoxRoot* pRoot, RPBoxRootBoxer* pBoxer) {
    pRoot->mpPlayer = pBoxer;
    pRoot->mpUnkVtbl = lbl_803C9BD0;
    pRoot->mWork.mpUnkVtbl = lbl_803C90A0;
    pRoot->mpShake = NULL;
    pRoot->mState.mpUnkVtbl = lbl_803C9BE8;
    pRoot->mState.mState = pRoot->mState.mLastState =
        pRoot->mState.mPrevState = pRoot->mState.mNextState = ERPBoxState_None;
    pRoot->mState.mTimer = pRoot->mState.mLastTimer = 0.0f;
    pRoot->mState.mUnk18 = 0;
    pRoot->mpCamera = NULL;

    pRoot->mpShake = new RPBoxCameraSway;
    pRoot->mpCamera = new RPBoxBallBody;
    return pRoot;
}

extern "C" void fn_80303828(RPBoxRoot* pObj) {
    fn_80303964(pObj);
    Mtx view;
    Mtx mtx;
    Mtx camera;
    UpdateMtx(pObj, camera, view, mtx);
}

extern "C" u32 fn_80304930(Unk80304A5C* pObj, u8 idx) {
    u32 result;
    s16 id = pObj->mEntries[idx].mUnkC;
    if (id == -1) {
        fn_801F9390(lbl_804BF740);
        fn_801F8494();
    } else {
        fn_801F8F5C(lbl_804BF958->unk90, (u16)id);
        result = fn_801F8DA8() == 1;
    }
    return result;
}

extern "C" void* fn_803049EC(Unk80304A5C* pObj, u8 idx) {
    Unk80304930Entry* pEntry = &pObj->mEntries[idx];
    if (pEntry->mUnk8 & 1) {
        return pEntry->mpModel->unk68;
    }
    fn_801F8F5C(lbl_804BF958->unk90, (u16)pEntry->mUnkC);
    return fn_801F8D70();
}

extern "C" s32 fn_80304990(Unk80304A5C* pObj, u8 idx) {
    s16 id = pObj->mEntries[idx].mUnkC;
    if (id != -1) {
        fn_801F8F5C(lbl_804BF958->unk90, id);
        return (s16)fn_801F8D84();
    }
    return -1;
}

extern "C" void fn_80304A5C(Unk80304A5C* pObj, u8 idx, Unk80304A5COut* pOut) {
    pOut->mUnk00 = pObj->mEntries[idx].mpModel->mUnkA4;
    pOut->mpUnk04 = pObj->mEntries[idx].mpModel->mpUnkA8;
    pOut->mUnk10 = pObj->mEntries[idx].mpModel->mUnkAC;
    pOut->mUnk14 = pObj->mEntries[idx].mpModel->mUnkB0;
    pOut->mpUnk04->mpUnk38 = pObj->mpUnk74[pObj->mUnk7C];
    pObj->mpUnk74[pObj->mUnk7C]->Clear();
    pObj->mUnk7C++;
    if (pObj->mUnk7C >= 2) {
        pObj->mUnk7C = 0;
    }
}

extern "C" void fn_80304B04(Unk80304A5C* pObj) {
    pObj->mUnk7C = 0;
    for (s32 i = 0; i < 2; i++) {
        pObj->mpUnk74[i]->Clear();
    }
}

extern "C" void fn_80302A48(Unk803002A4* pObj, u8* pArg, nw4r::math::VEC3* pVec) {
    if (pObj->unk170 == 2) {
        return;
    }
    f32 z, y, x;
    x = pVec->x;
    y = pVec->y;
    z = pVec->z;
    pObj->unk230 = x;
    pObj->unk234 = y;
    pObj->unk238 = z;
    if (PSVECMag((Vec*)&pObj->unk230) > lbl_804C5730) {
        nw4r::math::VEC3 out;
        nw4r::math::VEC3TransformNormal(&out, (const nw4r::math::MTX34*)(pArg + 0x14C),
                                        (const nw4r::math::VEC3*)&pObj->unk230);
        fn_801BA284(pObj->mpUnk1C0, &out, lbl_804C5730, lbl_804C5730, lbl_804C5710);
        pObj->unk230 = RPUtlDohMath::VEC3_ZERO.x;
        pObj->unk234 = RPUtlDohMath::VEC3_ZERO.y;
        pObj->unk238 = RPUtlDohMath::VEC3_ZERO.z;
    }
}
