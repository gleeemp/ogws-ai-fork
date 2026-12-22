#include <Pack/RPSports/RPBoxScene/RPBox_803001ECPriv.h>

extern "C" void fn_802D8BFC(void* pObj);
extern "C" void fn_802D8E28(void* pObj);

/**
 * @brief Object initialized by fn_803001EC
 */
struct Unk803001EC {
    u8 pad00[0x20]; // at 0x00
    u32 unk20;      // at 0x20
    f32 unk24;      // at 0x24
    f32 unk28;      // at 0x28
    f32 unk2C;      // at 0x2C
    f32 unk30;      // at 0x30
    f32 unk34;      // at 0x34
    f32 unk38;      // at 0x38
};

extern "C" void fn_803001EC(Unk803001EC* pObj) {
    pObj->unk20 = 0;
    pObj->unk38 = 0.0f;
    pObj->unk34 = 0.0f;
    pObj->unk30 = 0.0f;
    pObj->unk2C = 0.0f;
    pObj->unk28 = 0.0f;
    pObj->unk24 = 0.0f;
}

extern "C" void fn_80300318(void* pObj) {
    fn_802D8BFC(pObj);
}

extern "C" void fn_80301B9C(void* pObj) {
    fn_802D8E28(pObj);
}

extern "C" void fn_803022C8() {}

extern "C" s32 fn_803022CC() {
    return 0;
}

extern "C" s32 fn_80302314() {
    return 3;
}

extern "C" u32 fn_8030030C(Unk803002A4* pObj) {
    return (pObj->unk394 >> 7) & 1;
}

extern "C" void fn_80301B50(Unk803002A4* pObj, f32 x) {
    Unk801C0D90Cam* pCam = pObj->mpUnk140;
    pCam->m90 += x * pCam->m0;
}

DECL_DTOR_TWIN(fn_80302248)
DECL_DTOR_TWIN(fn_80302288)
DECL_DTOR_TWIN(fn_803022D4)

// Extern Data
extern const f32 lbl_804C5688;
extern const f32 lbl_804C5698;
extern const f32 lbl_804C56A4;
extern const s8 lbl_804C4E08[];
extern "C" f32 fn_802D97B0(void* pObj);
extern "C" void fn_802FCE9C(void* pA, void* pB, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);

//! Lean, width and lift table of the body
const f32 lbl_803914D8[21] = {0.0f, 0.0f,  0.0f, 0.8f, 0.2f, 0.8f, 1.5f,
                              1.0f, 2.0f,  2.5f, 2.0f, 3.0f, 2.0f, 3.0f,
                              1.0f, 3.0f,  1.0f, 2.0f, 0.05f, 0.0f, 0.0f};

//! Shoulder offset and the two bones of an arm
const Vec lbl_8039152C = {0.75f, -0.625f, 0.0f};
static const Vec sUpperArm = {0.0f, -2.125f, 0.0f};
static const Vec sForeArm = {0.0f, -1.75f, 0.0f};

const f32 lbl_80391550[8] = {8.0f, 4.0f, 4.0f, 4.0f, 0.2f, 8.0f, 0.0f, 1.0f};

//! Tuning values of the arms
f32 lbl_804A9CC8[21];

//! Reach, lift and pull of an arm over a punch
static RPBoxCurve sReachCurve(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
static RPBoxCurve sLiftCurve(0.0f, 0.0f, 6.0f, 1.0f, 0.0f, -6.0f);
static RPBoxCurve sPullCurve(0.0f, 0.0f, -3.0f, 1.0f, 0.0f, -8.0f);

static inline f32 VecLength(const Vec& rVec) { // fabricated
    return nw4r::math::FSqrt(rVec.x * rVec.x + rVec.y * rVec.y +
                             rVec.z * rVec.z);
}

f32 lbl_804BF980 = -lbl_8039152C.y;
f32 lbl_804BF984 = VecLength(sUpperArm);
f32 lbl_804BF988 = VecLength(sForeArm);

// More externs
extern "C" void fn_801C1084(void* pObj);
extern "C" void fn_802D8C18(void* pObj);
extern "C" void fn_802D8E0C(void* pObj);
extern "C" void fn_802D87F4(void* pObj, s32 id, s32 force, f32 value);
extern "C" void fn_802D8820(void* pObj, s32 value, f32 f);
extern const f32 lbl_804C5688;
extern const f32 lbl_804C5698;
extern const f32 lbl_804C56A4;

extern "C" void fn_803002A4(Unk803002A4* pObj, f32 value) {
    pObj->unk60 = 0;
    pObj->mUnkC4 = value;
    pObj->mUnk2C0 = 0.0f;
    pObj->mUnk35C = 0.0f;
    pObj->unk394 &= ~0x80;
}

extern "C" void fn_80300268(Unk803002A4* pObj, s32 enable) {
    if (enable != 0) {
        pObj->unk394 |= 0x20;
        fn_802D87F4(pObj, 1, 1, 0.1f);
    } else {
        pObj->unk394 &= ~0x20;
        fn_802D8820(pObj, 1, 1.0f);
    }
}

extern "C" void fn_803002CC(Unk803002A4* pObj, f32 value) {
    pObj->unk60 = 0;
    pObj->mUnkC4 = value;
    pObj->mUnk2C0 = value;
    pObj->mUnk35C = value;
    if (value > 0.0f) {
        pObj->unk394 |= 0x80;
    } else {
        pObj->unk394 &= ~0x80;
    }
}

extern "C" void fn_80301B1C(Unk803002A4* pObj) {
    fn_802D8C18(pObj);
    fn_801C1084(pObj->unk17C);
}

extern "C" void fn_80301B68(Unk803002A4* pObj) {
    fn_802D8E0C(pObj);
    pObj->unk1A4 = 0.0f;
}

/**
 * @brief Object whose vtable pointer sits at 0x144
 */
struct Unk80301BA0Base {
    u8 pad00[0x144]; // at 0x00
};
struct Unk80301BA0Obj : Unk80301BA0Base {
    virtual void V0();
    virtual void V1();
    virtual void V2(s32 arg);
};

extern "C" void fn_80301BA0(Unk803002A4* pObj, s32 arg) {
    ((Unk80301BA0Obj*)pObj)->V2(arg);
    pObj->unk394 &= ~0x80;
}

static inline RPBoxTorso* GetTorso(const RPBoxArm* pArm) {
    return reinterpret_cast<RPBoxTorso*>(pArm->mpBoxer->mpTorso);
}

static inline void GetColumn(const nw4r::math::MTX34& rMtx, int column,
                             nw4r::math::VEC3* pOut) {
    if (pOut != NULL) {
        pOut->x = rMtx.m[0][column];
        pOut->y = rMtx.m[1][column];
        pOut->z = rMtx.m[2][column];
    }
}

static inline void SetColumn(nw4r::math::MTX34& rMtx, int column,
                             const nw4r::math::VEC3* pVec) {
    if (pVec != NULL) {
        rMtx.m[0][column] = pVec->x;
        rMtx.m[1][column] = pVec->y;
        rMtx.m[2][column] = pVec->z;
    }
}

/**
 * @brief Holds the arm's glove below the shoulder until the arm is reset
 */
// TODO(fork): 89% the float registers of the offset and the shoulder column
extern "C" void fn_80301990(RPBoxArm* pArm) {
    if (!(pArm->mFlags & 0x20)) {
        nw4r::math::VEC3 pos;
        pos.y = lbl_8039152C.y;
        pos.z = lbl_8039152C.z;
        pos.x = lbl_8039152C.x + lbl_804C56A4;
        pos.x *= static_cast<f32>(lbl_804C4E08[pArm->mSide]);
        PSMTXMultVec(GetTorso(pArm)->mUnk33C, pos, pos);

        f32 length = -(lbl_804BF984 + lbl_804BF988);
        const nw4r::math::MTX34& rMtx = GetTorso(pArm)->mUnk3A4;
        nw4r::math::VEC3 up;
        up.x = rMtx._01;
        up.y = rMtx._11;
        up.z = rMtx._21;
        pos.x = up.x * length + pos.x;
        pos.y = up.y * length + pos.y;
        pos.z = up.z * length + pos.z;

        if (pos.y <= fn_802D97B0(pArm->mpBoxer)) {
            pos.y = fn_802D97B0(pArm->mpBoxer);
        }

        Mtx inv;
        PSMTXInverse(GetTorso(pArm)->mMtx, inv);
        PSMTXMultVec(inv, pos, pos);

        f32* pSub = pArm->mpUnk14C;
        pSub[5] = pos.x;
        pSub[6] = pos.y;
        pSub[7] = pos.z;
        f32 a = lbl_80391550[4];
        f32 b = lbl_80391550[5];
        fn_802FCE9C(pArm->mpUnk14C, pSub, a, b, a, b, lbl_804C5698,
                    lbl_80391550[6]);
    }
}

// Extern Functions
extern "C" void fn_802D8F34(void* pObj);
extern "C" void fn_801C1220(void* pObj, u8 idx, nw4r::math::VEC3* pVec, f32 value);
extern "C" void fn_802FD1A4(void* pObj);

// Extern Data
extern const f32 lbl_804C569C;
extern const f32 lbl_804C56D0;

/**
 * @brief Puts an arm back into its state at the start of a bout
 */
// TODO(fork): 94% the float registers of the constants
extern "C" void fn_80301BE4(RPBoxArm* pArm) {
    fn_802D8F34(pArm);
    pArm->mpRope->unk0C();
    fn_801BA6B0(pArm->mpRope, lbl_804C56D0, lbl_804C5698, lbl_804C56D0,
                lbl_804C5698);

    for (s32 i = 0; i < 3; i++) {
        nw4r::math::VEC3 vec(0.0f, 0.0f, 0.0f);
        f32 value = 0.0f;
        switch (i) {
        case 0:
            vec.y = lbl_804A9CC8[0];
            value = lbl_804A9CC8[1];
            break;
        case 1:
            vec.y = lbl_804A9CC8[2];
            value = lbl_804A9CC8[3];
            break;
        case 2:
            vec.y = lbl_804A9CC8[4];
            vec.z = lbl_804A9CC8[5];
            value = lbl_804A9CC8[6];
            break;
        }
        fn_801C1220(pArm->mpRope, static_cast<u8>(i), &vec, value);
    }

    const nw4r::math::MTX34& rMtx = pArm->mpBoxer->mMtx;
    nw4r::math::VEC3 facing(rMtx._02, rMtx._12, rMtx._22);
    pArm->mUnk184 = 0.0f;
    pArm->mUnk18C = 0.0f;
    pArm->mUnk194 = 0.0f;
    pArm->mUnk1A0 = 0.0f;
    pArm->mUnk198 = 0.0f;
    pArm->mUnk180 = 0.0f;
    pArm->mUnk190 = 1.0f;

    nw4r::math::VEC3 start(
        static_cast<f32>(lbl_804C4E08[pArm->mSide]),
        fn_802D97B0(pArm->mpBoxer), 0.0f);
    pArm->mPos = pArm->mUnk22C = pArm->mUnk1B4 = pArm->mUnk220 =
        pArm->mUnk238 = pArm->mUnk244 = start;
    pArm->mUnk1D8 = RPUtlDohMath::VEC3_ZERO;
    pArm->mDir = pArm->mUnk1E4 = facing;
    pArm->mUp = RPUtlDohMath::AXIS_YP;

    fn_802FCA2C(&pArm->mWork1);
    fn_802FCA2C(&pArm->mWork2);

    pArm->mUnk1F0 = pArm->mPos;
    pArm->mUnk1FC.z = 1.0f + pArm->mPos.z;
    pArm->mState.mNextState = ERPBoxState_None;
    pArm->mState.mState = ERPBoxState_None;
    pArm->mState.mPrevState = ERPBoxState_None;
    pArm->mState.mLastState = ERPBoxState_None;
    pArm->mState.mLastTimer = 0.0f;
    pArm->mState.mTimer = 0.0f;
    pArm->mState.mUnk18 = 0;
    pArm->mState.mNextState = ERPBoxState_0;
    pArm->mState.mState = ERPBoxState_0;

    nw4r::math::VEC3Sub(&pArm->mUnk208, &pArm->mUnk1FC, &pArm->mUnk1F0);
    PSVECNormalize(pArm->mUnk208, pArm->mUnk214);

    fn_802FD1A4(pArm->mpUnk14C);
    pArm->mpUnk14C[21] = 0.0f;
    pArm->mpUnk14C[23] = lbl_804C569C;
    pArm->mUnk1A4 = 0.0f;
    pArm->mFlags = 0;
    pArm->mFlags |= 0x20;
    fn_802D87F4(pArm, 1, 1, 0.1f);
}

// Extern Functions
extern "C" void fn_802D8FF8();
extern "C" void* fn_801C1314(void* pObj, s32 arg);
extern "C" void* fn_802FD228(void* pObj, u32 arg1, u32 arg2);
struct Unk80302090;
extern "C" void fn_80302090(Unk80302090* pObj, void* pArg);

// Extern Data
extern f32 lbl_804A9CC8[];
extern const f32 lbl_804C569C;
extern const f32 lbl_804C56A4;
extern const f32 lbl_804C56B0;
extern const f32 lbl_804C56B4;
extern const f32 lbl_804C56C0;
extern const f32 lbl_804C56C4;
extern const f32 lbl_804C56D0;
extern const f32 lbl_804C56D4;
extern const f32 lbl_804C56D8;
extern const f32 lbl_804C56DC;
extern const f32 lbl_804C56E0;
extern const f32 lbl_804C56E4;
extern const f32 lbl_804C56E8;
extern const f32 lbl_804C56EC;
extern const f32 lbl_804C56F0;

/**
 * @brief Inner object holding a value at 0x140
 */
struct Unk80301F0CSub {
    u8 pad00[0x140]; // at 0x00
    u32 unk140;      // at 0x140
};

/**
 * @brief Object at 0x0 of the object handled by fn_80301F0C
 */
struct Unk80301F0CWorld {
    u8 pad00[0xE4]; // at 0x00
    Unk80301F0CSub* unkE4; // at 0xE4
};

// TODO(fork): 92% retail loads the address of the parameters earlier
extern "C" void fn_80301F0C(Unk803002A4* pObj) {
    fn_802D8FF8();

    u8* pCam = (u8*)::operator new(0x10C);
    if (pCam != NULL) {
        pCam = (u8*)fn_801C1314(pCam, 3);
    }
    pObj->unk17C = pCam;
    pObj->mpUnk140 = (Unk801C0D90Cam*)pCam;
    fn_80302090((Unk80302090*)pCam, pObj);

    u8* pSub = (u8*)::operator new(0x64);
    if (pSub != NULL) {
        pSub = (u8*)fn_802FD228(pSub, (u32)pObj->mpUnk140,
                               ((Unk80301F0CWorld*)*(void**)pObj)->unkE4->unk140);
    }
    f32 v[3] = {0.0f, 0.0f, 0.0f};
    pObj->unk14C = (u32)pSub;

    *(f32*)lbl_804A9CC8 = lbl_804C56D4;
    lbl_804A9CC8[1] = lbl_804C56A4;
    lbl_804A9CC8[2] = lbl_804C56B0;
    lbl_804A9CC8[3] = lbl_804C56D8;
    lbl_804A9CC8[4] = lbl_804C56DC;
    lbl_804A9CC8[5] = lbl_804C56E0;
    lbl_804A9CC8[6] = lbl_804C56E4;
    lbl_804A9CC8[10] = lbl_804C56E8;
    lbl_804A9CC8[7] = v[0];
    lbl_804A9CC8[8] = v[1];
    lbl_804A9CC8[9] = v[2];
    lbl_804A9CC8[11] = lbl_804C56B4;
    lbl_804A9CC8[12] = lbl_804C5698;
    lbl_804A9CC8[13] = lbl_804C56EC;
    lbl_804A9CC8[14] = lbl_804C56F0;
    lbl_804A9CC8[15] = lbl_804C569C;
    lbl_804A9CC8[16] = lbl_804C56D0;
    lbl_804A9CC8[17] = lbl_804C56B4;
    lbl_804A9CC8[18] = lbl_804C56C4;
    lbl_804A9CC8[19] = lbl_804C56C0;
    lbl_804A9CC8[20] = lbl_804C5698;
}

struct Unk803037E4Vec {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

extern "C" void fn_80300214(Unk803002A4* pObj) {
    struct Sub {
        u32 unk0;  // at 0x0
        u16 unk4;  // at 0x4
        u8 unk6;   // at 0x6
        u8 pad7;   // at 0x7
        u16 unk8;  // at 0x8
        u16 padA;  // at 0xA
        u32 unkC;  // at 0xC
    };
    Sub* pSub = (Sub*)::operator new(0x10);
    pSub->unk0 = 0;
    pSub->unk6 = 1;
    pSub->unk8 = pObj->unk68;
    pSub->unkC = pObj->unk64;
    pObj->unk40 = pSub;
}

extern const f32 lbl_804C56A8;
extern "C" void fn_802D8C24(void* pObj);

/**
 * @brief Sets one local axis of a matrix (inlined by the retail build)
 */
static void SetBase(nw4r::math::MTX34* pMtx, s32 axis,
                    const nw4r::math::VEC3* pBase) {
    if (pBase != NULL) {
        pMtx->m[0][axis] = pBase->x;
        pMtx->m[1][axis] = pBase->y;
        pMtx->m[2][axis] = pBase->z;
    }
}

/**
 * @brief Points the upper and lower arm at their joints
 */
extern "C" void fn_80300648(RPBoxArm* pArm) {
    fn_802FC7F8(&pArm->mWork1);
    fn_802FC7F8(&pArm->mWork2);

    nw4r::math::VEC3 elbow;
    elbow.x = pArm->mWork1.mOffset[0][3];
    elbow.y = pArm->mWork1.mOffset[1][3];
    elbow.z = pArm->mWork1.mOffset[2][3];
    nw4r::math::VEC3 wrist;
    wrist.x = pArm->mWork2.mOffset[0][3];
    wrist.y = pArm->mWork2.mOffset[1][3];
    wrist.z = pArm->mWork2.mOffset[2][3];
    nw4r::math::VEC3 side;
    side.x = pArm->mMtx._00;
    side.y = pArm->mMtx._10;
    side.z = pArm->mMtx._20;
    nw4r::math::VEC3 upper;
    nw4r::math::VEC3Sub(&upper, &elbow, &wrist);
    PSVECNormalize(upper, upper);

    SetBase(&pArm->mWork1.mIn, RPUtlDohMath::AxisType_X, &side);
    SetBase(&pArm->mWork1.mIn, RPUtlDohMath::AxisType_Y, &upper);
    RPUtlDohMath::MTX34Normalize(&pArm->mWork1.mIn, &pArm->mWork1.mIn,
                                 RPUtlDohMath::AxisOrder_YX);

    nw4r::math::VEC3 lower;
    nw4r::math::VEC3Sub(&lower, &wrist, &pArm->mPos);
    PSVECNormalize(lower, lower);

    SetBase(&pArm->mWork2.mIn, RPUtlDohMath::AxisType_X, &side);
    SetBase(&pArm->mWork2.mIn, RPUtlDohMath::AxisType_Y, &lower);
    RPUtlDohMath::MTX34Normalize(&pArm->mWork2.mIn, &pArm->mWork2.mIn,
                                 RPUtlDohMath::AxisOrder_YX);

    fn_802FC7F8(&pArm->mWork1);
    fn_802FC7F8(&pArm->mWork2);
}

extern "C" void fn_8030031C(Unk803002A4* pObj) {
    fn_802D8C24(pObj);

    pObj->unk1A8 = pObj->unk114;
    pObj->unk1AC = pObj->unk124;
    pObj->unk1B0 = pObj->unk134;

    fn_80300648(reinterpret_cast<RPBoxArm*>(pObj));

    nw4r::math::VEC3Sub((nw4r::math::VEC3*)pObj->unk250, (nw4r::math::VEC3*)&pObj->unk1A8,
                        (nw4r::math::VEC3*)&pObj->unk1B4);

    if (pObj->unk13C & 0x1000) {
        if (!(pObj->unk394 & 0x10)) {
            f32 mag = PSVECMag((Vec*)pObj->unk250) * lbl_804C56A8;
            pObj->unk1A4 = mag;
            if (mag < 0.0f) {
                pObj->unk1A4 = 0.0f;
            } else if (mag > lbl_804C5698) {
                pObj->unk1A4 = lbl_804C5698;
            }
        } else {
            pObj->unk1A4 = 0.0f;
        }
        pObj->unk394 |= 0x10;
    } else {
        pObj->unk394 &= ~0x10;
        pObj->unk1A4 = 0.0f;
    }

    pObj->unk1B4 = pObj->unk1A8;
    pObj->unk1B8 = pObj->unk1AC;
    pObj->unk1BC = pObj->unk1B0;
}

extern u32 lbl_803C9B50[];
extern u32 lbl_803C9BC0[];
extern "C" void fn_802D8FFC(void* pObj, s32 arg);

extern "C" Unk803002A4* fn_803021B4(Unk803002A4* pObj, s32 arg1, s32 arg2) {
    fn_802D8FFC(pObj, arg1);
    pObj->unk144 = lbl_803C9B50;
    pObj->unk148 = arg2;
    pObj->unk16C = (u32)lbl_803C9BC0;
    pObj->unk154 = -1;
    pObj->unk15C = -1;
    pObj->unk158 = -1;
    pObj->unk150 = -1;
    pObj->unk164 = 0.0f;
    pObj->unk160 = 0.0f;
    pObj->unk168 = 0;
    pObj->unk17C = 0;
    pObj->unk2F4 = (u32)lbl_803C90A0;
    pObj->unk390 = (u32)lbl_803C90A0;
    return pObj;
}

extern u8 lbl_803C9BA0[];
extern "C" void fn_801C1220(void* pObj, u8 idx, nw4r::math::VEC3* pVec, f32 value);

/**
 * @brief Virtual table used by the elements of fn_80302090
 */
struct Unk80302090Vt {
    u8 pad00[0x0C];       // at 0x00
    void (*unk0C)(void*); // at 0x0C
};

/**
 * @brief Element allocated by fn_80302090
 */
struct Unk80302090Elem {
    u8 unk00;              // at 0x00
    u8 unk01;              // at 0x01
    u8 pad02[0x04 - 0x02]; // at 0x02
    s32 unk04;             // at 0x04
    f32 unk08;             // at 0x08
    f32 unk0C;             // at 0x0C
    f32 unk10;             // at 0x10
    f32 unk14;             // at 0x14
    f32 unk18;             // at 0x18
    f32 unk1C;             // at 0x1C
    u8 pad20[0x24 - 0x20]; // at 0x20
    f32 unk24;             // at 0x24
    f32 unk28;             // at 0x28
    f32 unk2C;             // at 0x2C
    f32 unk30;             // at 0x30
    f32 unk34;             // at 0x34
    f32 unk38;             // at 0x38
    u8 pad3C[0x40 - 0x3C]; // at 0x3C
    s32 unk40;             // at 0x40
    u8 pad44[0x5C - 0x44]; // at 0x44
    Unk80302090Vt* unk5C;  // at 0x5C
    void* unk60;           // at 0x60
    void* unk64;           // at 0x64
    u8 unk68;              // at 0x68
};

/**
 * @brief Element table owned by fn_80302090's object
 */
struct Unk80302090Entry {
    Unk80302090Elem* unk00; // at 0x00
    u8 pad04[0x3C - 0x04];  // at 0x04
};

/**
 * @brief Polymorphic element base, so the virtual call goes through r12
 */
struct Unk80302090ElemBase {
    u8 pad00[0x5C]; // at 0x00
};

struct Unk80302090ElemPoly : Unk80302090ElemBase {
    virtual void V0();
    virtual void V1();
};

/**
 * @brief Object handled by fn_80302090
 */
struct Unk80302090 {
    u8 pad00[0xE8];             // at 0x00
    u8 unkE8;                   // at 0xE8
    u8 padE9[0xEC - 0xE9];      // at 0xE9
    Unk80302090Entry* unkEC;    // at 0xEC
};

extern "C" void fn_80302090(Unk80302090* pObj, void* pArg) {
    f32 value = lbl_804C5688;
    for (s32 i = 0; i < pObj->unkE8; i++) {
        Unk80302090Elem* pElem = (Unk80302090Elem*)::operator new(0x6C);
        if (pElem != NULL) {
            pElem->unk00 = 0;
            pElem->unk01 = 1;
            pElem->unk04 = 0;
            pElem->unk08 = value;
            pElem->unk0C = value;
            pElem->unk10 = value;
            pElem->unk14 = value;
            pElem->unk18 = value;
            pElem->unk1C = value;
            pElem->unk38 = value;
            pElem->unk34 = value;
            pElem->unk30 = value;
            pElem->unk2C = value;
            pElem->unk28 = value;
            pElem->unk24 = value;
            pElem->unk40 = 0;
            pElem->unk60 = pObj;
            pElem->unk64 = pArg;
            pElem->unk68 = i;
            pElem->unk5C = (Unk80302090Vt*)lbl_803C9BA0;
        }
        pObj->unkEC[i].unk00 = pElem;
        pObj->unkEC[i].unk00->unk40 = i;
        ((Unk80302090ElemPoly*)pObj->unkEC[i].unk00)->V1();

        nw4r::math::VEC3 vec;
        vec.x = value;
        vec.y = value;
        vec.z = value;
        fn_801C1220(pObj, i, &vec, value);
    }
}

// Extern Functions
extern "C" s32 fn_801C0D90(void* pObj, Vec* pOut);
extern "C" void fn_802D8840(void* pObj, Vec* pVec, f32 a, f32 b, f32 c);
extern const s8 lbl_804C4E08[];
extern f32 lbl_804BF984;
extern f32 lbl_804BF988;

/**
 * @brief Component-wise vector difference
 */
static nw4r::math::VEC3 VecSub(const nw4r::math::VEC3& rA,
                               const nw4r::math::VEC3& rB) {
    return nw4r::math::VEC3(rA.x - rB.x, rA.y - rB.y, rA.z - rB.z);
}

// Extern Data
extern f32 lbl_804BF984;
extern f32 lbl_804BF988;

/**
 * @brief Writes the joint positions of the upper and lower arm
 */
static inline void SetJoints(RPBoxArm* pArm, const nw4r::math::VEC3& rUpper,
                             const nw4r::math::VEC3& rLower) {
    pArm->mWork1.mIn.m[0][3] = rUpper.x;
    pArm->mWork1.mIn.m[1][3] = rUpper.y;
    pArm->mWork1.mIn.m[2][3] = rUpper.z;
    pArm->mWork2.mIn.m[0][3] = rLower.x;
    pArm->mWork2.mIn.m[1][3] = rLower.y;
    pArm->mWork2.mIn.m[2][3] = rLower.z;
}

/**
 * @brief Keeps the glove within reach and solves the elbow
 *
 * @return Whether the glove had to be pulled in
 */
static inline bool SolveArm(RPBoxArm* pArm, nw4r::math::VEC3& rGlove) {
    f32 offsetX = lbl_8039152C.x;
    f32 offsetY = lbl_8039152C.y;
    f32 offsetZ = lbl_8039152C.z;
    nw4r::math::VEC3 offset(offsetX, offsetY, offsetZ);
    nw4r::math::VEC3 base;
    nw4r::math::VEC3 diff;
    nw4r::math::VEC3 elbow;
    nw4r::math::VEC3 upper;
    nw4r::math::VEC3 lower;
    bool clamped = false;
    offset.x *= static_cast<f32>(lbl_804C4E08[pArm->mSide]);
    PSMTXMultVec(GetTorso(pArm)->mUnk33C, offset, base);

    nw4r::math::VEC3Sub(&diff, &rGlove, &base);
    f32 mag = PSVECMag(diff);
    f32 max = lbl_804BF984 + lbl_804BF988;
    if (mag >= max) {
        f32 t = max / mag;
        clamped = true;
        rGlove.x = diff.x * t + base.x;
        rGlove.y = diff.y * t + base.y;
        rGlove.z = diff.z * t + base.z;
    }

    f32 dist;
    RPUtlDohMath::GetMidPoint(&elbow, &dist, pArm->mUnk1E4, base, rGlove,
                              lbl_804BF984, lbl_804BF988);
    upper.x = base.x;
    upper.y = base.y;
    upper.z = base.z;
    lower.x = elbow.x;
    lower.y = elbow.y;
    lower.z = elbow.z;
    SetJoints(pArm, upper, lower);
    return clamped;
}

/**
 * @brief Moves a held glove to where the body it is attached to has gone
 */
extern "C" void fn_80300420(RPBoxArm* pArm) {
    nw4r::math::VEC3 hit;
    if (fn_801C0D90(pArm->mpRope, hit) != 0) {
        fn_802D8840(pArm, hit, 0.01f, 0.1f, 1.0f);
        f32 strength = PSVECMag(hit);
        pArm->mUnk1A4 = pArm->mUnk1A4 > strength ? pArm->mUnk1A4 : strength;
    }

    if (SolveArm(pArm, pArm->mpHolder->mPos)) {
        pArm->mFlags |= 0x2;
    }

    pArm->mMtx._03 = pArm->mpHolder->mPos.x;
    pArm->mMtx._13 = pArm->mpHolder->mPos.y;
    pArm->mMtx._23 = pArm->mpHolder->mPos.z;
    pArm->mPos = pArm->mpHolder->mPos;
}

// Extern Functions
extern "C" f32 fn_802D976C(UnkBoxer* pBoxer);
extern "C" f32 fn_802D9790(UnkBoxer* pBoxer);
extern "C" void fn_802D8C94(RPBoxBodyPart* pPart, const Mtx mtx, f32 a, f32 b);
extern "C" void fn_802D8CE4(RPBoxBodyPart* pPart);
extern "C" void fn_801C116C(RPBoxRope* pRope, const nw4r::math::MTX34* pMtx);

/**
 * @brief Puts the first point of the arm's rope at the shoulder
 */
static inline void SetRopeRoot(RPBoxArm* pArm) {
    nw4r::math::VEC3 pos(pArm->mWork2.mIn.m[0][3], pArm->mWork2.mIn.m[1][3],
                         pArm->mWork2.mIn.m[2][3]);
    nw4r::math::MTX34 inv;
    PSMTXInverse(pArm->mMtx, inv);
    PSMTXMultVec(inv, pos, pArm->mpRope->mpPoints[0].mPos);
    fn_801C116C(pArm->mpRope, &pArm->mMtx);
}

/**
 * @brief Finds the point beside the shoulder that the glove reaches for
 */
static inline void CalcReachTarget(RPBoxArm* pArm) {
    RPBoxTorso* pTorso = GetTorso(pArm);

    nw4r::math::VEC3 side;
    nw4r::math::VEC3 shoulder;
    side.x = pTorso->mUnk374._00;
    side.y = pTorso->mUnk374._10;
    side.z = pTorso->mUnk374._20;
    shoulder.x = pTorso->mUnk374._03;
    shoulder.y = pTorso->mUnk374._13;
    shoulder.z = pTorso->mUnk374._23;

    const Vec* pLean = reinterpret_cast<const Vec*>(lbl_803914D8);
    f32 leanX = Ratio(pTorso->mUnk404.x, pLean[0].x, pLean[1].x);
    f32 leanZ = Ratio(pTorso->mUnk404.z, pLean[0].z, pLean[1].z);

    f32 top = fn_80302A2C(
        reinterpret_cast<const RPBoxRoot*>(pArm->mpBoxer->mpRoot));
    f32 height = Ratio(shoulder.y,
                       0.2f * fn_80302A2C(reinterpret_cast<const RPBoxRoot*>(
                                  pArm->mpBoxer->mpRoot)),
                       top);

    f32 sideSign = lbl_804C4E08[pArm->mSide];
    f32 widthX = Lerp(lbl_803914D8[9], lbl_803914D8[6], height);
    f32 widthZ = Lerp(lbl_803914D8[8], lbl_803914D8[11], leanZ);
    pArm->mUnk22C.x = shoulder.x + widthX * (sideSign * side.x);
    pArm->mUnk22C.y = fn_802D97B0(pArm->mpBoxer);
    pArm->mUnk22C.z =
        shoulder.z +
        widthZ * (static_cast<f32>(lbl_804C4E08[pArm->mSide]) * side.z);
}

/**
 * @brief Calculates one frame of an arm
 */
// TODO(fork): 85% the order of the stack slots and of the saved registers in
// the reach target, and the second half of the rope updates
extern "C" void fn_803007D0(RPBoxArm* pArm) {
    nw4r::math::MTX34 mtx;

    CalcReachTarget(pArm);

    nw4r::math::VEC3 torsoX;
    nw4r::math::VEC3 forward;
    GetColumn(GetTorso(pArm)->mUnk3A4, 0, &torsoX);
    GetColumn(GetTorso(pArm)->mUnk3A4, 2, &forward);
    f32 splay = static_cast<f32>(lbl_804C4E08[pArm->mSide]) * lbl_804A9CC8[10];
    forward.x += torsoX.x * splay;
    forward.y += torsoX.y * splay;
    forward.z += torsoX.z * splay;
    PSVECNormalize(forward, forward);

    Unk80304488* pTrail = reinterpret_cast<Unk80304488*>(pArm->mpBoxer->mpArm);
    f32 swing = -0.2f * pTrail->mUnk38.x;
    pArm->mUnk1E4.x = torsoX.x * swing + forward.x;
    pArm->mUnk1E4.y = torsoX.y * swing + forward.y;
    pArm->mUnk1E4.z = torsoX.z * swing + forward.z;
    PSVECNormalize(pArm->mUnk1E4, pArm->mUnk1E4);

    RPBoxRoot* pRoot = reinterpret_cast<RPBoxRoot*>(pArm->mpBoxer->mpRoot);
    nw4r::math::VEC3 rootX;
    nw4r::math::VEC3 rootY;
    nw4r::math::VEC3 rootZ;
    GetColumn(reinterpret_cast<const nw4r::math::MTX34&>(pRoot->mMtx), 0,
              &rootX);
    GetColumn(reinterpret_cast<const nw4r::math::MTX34&>(pRoot->mMtx), 1,
              &rootY);
    GetColumn(reinterpret_cast<const nw4r::math::MTX34&>(pRoot->mMtx), 2,
              &rootZ);

    nw4r::math::VEC3 aim(pArm->mUnk1E4);
    f32 rate = 0.1f * (lbl_804BDC2C * lbl_804BDC30);
    Approach(pArm->mDir, aim, rate);
    PSVECNormalize(pArm->mDir, pArm->mDir);

    nw4r::math::VEC3 work(pArm->mWork2.mOffset[0][1],
                          pArm->mWork2.mOffset[1][1],
                          pArm->mWork2.mOffset[2][1]);
    f32 tilt = 0.2f * nw4r::math::VEC3Dot(&work, &rootX);
    rootY.x += rootX.x * tilt;
    rootY.y += rootX.y * tilt;
    rootY.z += rootX.z * tilt;
    PSVECNormalize(rootY, rootY);

    Approach(pArm->mUp, rootY, 0.1f * (lbl_804BDC2C * lbl_804BDC30));
    PSVECNormalize(pArm->mUp, pArm->mUp);

    SetColumn(mtx, 1, &pArm->mUp);
    SetColumn(mtx, 2, &pArm->mDir);
    RPUtlDohMath::MTX34Normalize(&mtx, &mtx, RPUtlDohMath::AxisOrder_YZ);

    nw4r::math::VEC3 up;
    nw4r::math::VEC3 dir;
    GetColumn(mtx, 0, &up);
    GetColumn(mtx, 2, &dir);
    Approach(dir, up,
             static_cast<f32>(lbl_804C4E08[pArm->mSide]) * lbl_803914D8[18]);
    PSVECNormalize(dir, dir);
    SetColumn(mtx, 1, &pArm->mUp);
    SetColumn(mtx, 2, &dir);
    RPUtlDohMath::MTX34Normalize(&mtx, &mtx, RPUtlDohMath::AxisOrder_YZ);

    if (!(pArm->mFlags & 0x20)) {
        pArm->mState.mNextState = ERPBoxState_3;
    } else if (pArm->mState.mState == 3) {
        pArm->mState.mNextState = ERPBoxState_2;
    }
    pArm->mFlags |= 0x40;
    pArm->mState.Calc(lbl_804BDC2C * lbl_804BDC30);
    f32 timer = pArm->mState.mTimer;
    bool stop = false;

    SetRopeRoot(pArm);

    switch (pArm->mState.mState) {
    case 0:
        if (!(pArm->mFlags & 0x80)) {
            RPBoxArm* pOther = reinterpret_cast<RPBoxArm*>(
                pArm->mpBoxer->mpLegs[pArm->mSide == 0]);
            bool otherBusy = (pOther->mFlags & 0x40) != 0;
            bool punch = false;

            nw4r::math::VEC3 reach(lbl_8039152C.x, lbl_8039152C.y,
                                   lbl_8039152C.z);
            reach.x *= static_cast<f32>(lbl_804C4E08[pArm->mSide]);
            nw4r::math::VEC3 guard;
            PSMTXMultVec(GetTorso(pArm)->mUnk33C, reach, guard);
            nw4r::math::VEC3Sub(&guard, &pArm->mPos, &guard);

            nw4r::math::VEC3 move(pArm->mPos.x - pArm->mUnk1F0.x,
                                  pArm->mPos.y - pArm->mUnk1F0.y,
                                  pArm->mPos.z - pArm->mUnk1F0.z);
            f32 distance = nw4r::math::FSqrt(move.x * move.x + move.z * move.z);

            if (move.y >= 2.0f && !(pArm->mUnk138 & 0x1000)) {
                pArm->mState.mNextState = ERPBoxState_2;
            } else if (distance >= 0.2f) {
                punch = true;
            } else {
                pArm->mPos = pArm->mUnk1F0;
                nw4r::math::VEC3 target(pArm->mUnk22C.x - pArm->mPos.x,
                                        pArm->mUnk22C.y - pArm->mPos.y,
                                        pArm->mUnk22C.z - pArm->mPos.z);
                if (PSVECMag(target) > 0.0f) {
                    nw4r::math::VEC3 axisX;
                    nw4r::math::VEC3 axisY;
                    nw4r::math::VEC3 axisZ;
                    GetColumn(GetTorso(pArm)->mUnk374, 0, &axisX);
                    GetColumn(GetTorso(pArm)->mUnk374, 1, &axisY);
                    GetColumn(GetTorso(pArm)->mUnk374, 2, &axisZ);

                    const nw4r::math::VEC3& rLean = GetTorso(pArm)->mUnk404;
                    nw4r::math::VEC3 amount(
                        nw4r::math::FAbs(nw4r::math::VEC3Dot(&axisX, &target)),
                        nw4r::math::FAbs(nw4r::math::VEC3Dot(&axisY, &target)),
                        nw4r::math::FAbs(nw4r::math::VEC3Dot(&axisZ, &target)));
                    nw4r::math::VEC3 limit(
                        Lerp(lbl_803914D8[12], lbl_803914D8[15],
                             nw4r::math::FAbs(rLean.x)),
                        Lerp(lbl_803914D8[13], lbl_803914D8[16], rLean.y),
                        Lerp(lbl_803914D8[14], lbl_803914D8[17],
                             nw4r::math::FAbs(rLean.z)));
                    if (amount.x >= limit.x || amount.z >= limit.z) {
                        punch = true;
                    }
                }
            }

            if (punch && otherBusy) {
                pArm->mUnk220 = pArm->mPos;
                nw4r::math::VEC3 path(pArm->mUnk22C.x - pArm->mPos.x,
                                      pArm->mUnk22C.y - pArm->mPos.y,
                                      pArm->mUnk22C.z - pArm->mPos.z);
                f32 length = PSVECMag(path);
                f32 power = Ratio(length, 0.01f, 10.0f);
                pArm->mState.mNextState = ERPBoxState_1;
                pArm->mFlags &= ~0x40;
                pArm->mUnk188 = Lerp(0.1f, 0.7f, power) / length;
                pArm->mUnk18C = Lerp(1.2f, 2.1f, power);
                pArm->mUnk1A0 = Lerp(0.2f, 1.4f, power);
            }
        }
        break;
    case 1:
        if (timer == 0.0f) {
            pArm->mUnk194 = 0.0f;
            pArm->mUnk184 = 0.0f;
            pArm->mUnk198 = 0.0f;
        }
        pArm->mUnk184 += pArm->mUnk188 * (lbl_804BDC2C * lbl_804BDC30);
        if (pArm->mMode.mState == 1) {
            pArm->mState.mNextState = ERPBoxState_2;
        } else {
            if (pArm->mUnk184 <= 0.5f) {
                pArm->mFlags &= ~0x40;
            }
            if (pArm->mUnk184 >= 1.0f) {
                stop = true;
                pArm->mUnk184 = 1.0f;
                pArm->mUnk198 = 0.0f;
            }
            f32 progress = pArm->mUnk184;
            f32 lift = sLiftCurve.Eval(progress);
            f32 reach = sReachCurve.Eval(progress);
            pArm->mPos.x = Lerp(pArm->mUnk220.x, pArm->mUnk22C.x, reach);
            pArm->mPos.z = Lerp(pArm->mUnk220.z, pArm->mUnk22C.z, reach);
            pArm->mPos.y = Lerp(pArm->mUnk220.y, pArm->mUnk22C.y, lift) +
                           pArm->mUnk18C * lift;
            pArm->mUnk198 = pArm->mUnk1A0 * sPullCurve.Eval(progress);
        }
        break;
    case 2:
        if (pArm->mUnk138 & 0x1000) {
            stop = true;
        }
        fn_802D8820(pArm, 1, 1.0f);
        pArm->mFlags &= ~0x40;
        break;
    case 3:
        pArm->mFlags &= ~0x40;
        break;
    }

    if (stop) {
        pArm->mUnk1F0 = pArm->mPos;
        pArm->mUnk1FC = pArm->mpRope->mpPoints[2].mpHit->mPos;
        pArm->mUnk1FC.y = pArm->mUnk1F0.y = fn_802D97B0(pArm->mpBoxer);
        pArm->mState.mNextState = ERPBoxState_0;
        fn_802D87F4(pArm, 1, 1, 0.01f);
    }

    nw4r::math::VEC3 glove(pArm->mPos);
    if (SolveArm(pArm, glove)) {
        pArm->mFlags |= 0x4;
    } else {
        pArm->mFlags &= ~0x4;
    }

    mtx._03 = pArm->mPos.x;
    mtx._13 = pArm->mPos.y;
    mtx._23 = pArm->mPos.z;
    fn_80300648(pArm);
    fn_802D8CE4(pArm);
    UnkBoxer* pBoxer = pArm->mpBoxer;
    fn_802D8C94(pArm, mtx, fn_802D9790(pBoxer), fn_802D976C(pBoxer));

    C_QUATMtx(&pArm->mpHolder->mRot, mtx);
    pArm->mPos = pArm->mpHolder->mPos;
    if (pArm->mState.mState == 0) {
        pArm->mUnk1F0.x = pArm->mPos.x;
        pArm->mUnk1F0.z = pArm->mPos.z;
    }

    SetRopeRoot(pArm);
}
