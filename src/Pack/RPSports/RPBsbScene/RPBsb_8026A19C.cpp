#include <Pack/RPSports/RPBsbScene.h>
#include <Pack/RPSports/RPBsbScene/RPBsbAreaHit.h>
#include <Pack/RPSports/RPBsbScene/RPBsbField.h>
#include <Pack/RPSports/RPBsbScene/RPBsbMotion.h>
#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoardData.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026C834.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80260314.h>
#include <Pack/RPUtility/RPUtlVec3.h>
#include <revolution/MTX/vec.h>
#include <Pack/types_pack.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <nw4r/math.h>

typedef f32 Mtx34[3][4];

struct BsbMtx {
    f32 m[16]; // at 0x0
};

struct BsbMtxOut {
    BsbMtx mtx; // at 0x0
    u32 w;      // at 0x40
};

class UnkAA3CInner {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
};

struct BsbMtxFlat {
    f32 m0;  // at 0x00
    f32 m1;  // at 0x04
    f32 m2;  // at 0x08
    f32 m3;  // at 0x0C
    f32 m4;  // at 0x10
    f32 m5;  // at 0x14
    f32 m6;  // at 0x18
    f32 m7;  // at 0x1C
    f32 m8;  // at 0x20
    f32 m9;  // at 0x24
    f32 m10; // at 0x28
    f32 m11; // at 0x2C
    f32 m12; // at 0x30
    f32 m13; // at 0x34
    f32 m14; // at 0x38
    f32 m15; // at 0x3C
    u32 w;   // at 0x40
};

class UnkAA3C {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual BsbMtxFlat v50(void* pArg);
    virtual void v54();
    virtual void v58();
    virtual s32 v5C(void* pArg);
};

struct BigA0 {
    u32 w[40];
};

struct BsbCountBlock;
extern "C" s32 fn_8026B250(BsbCountBlock* pCount, s32 start, s32 count); /* static */

struct BsbAnimSrc {
    u8 pad_00[0x18]; // at 0x0
    f32 weight;      // at 0x18
};

struct BsbBA9CSub {
    u8 pad_00[0x180]; // at 0x0
    s32 field_0x180;  // at 0x180
};

struct BsbBA9CObj {
    u8 pad_00[0x4];       // at 0x0
    BsbAnimSrc* pAnim;    // at 0x4
    u8 pad_08[0x4];       // at 0x8
    RPBsbAreaHitTarget* mpUnkC;  // at 0xC
    RPBsbAreaHitTarget* mpUnk10; // at 0x10
    u8 pad_14[0x20];      // at 0x14
    s32 field_0x34;       // at 0x34
    u8 pad_38[0xC];       // at 0x38
    BsbBA9CSub* field_44; // at 0x44
    u8 pad_48[0x30];      // at 0x48
    s32 field_0x78;       // at 0x78
    u8 pad_7C[0x8];       // at 0x7C
    f32 field_0x84;       // at 0x84
};

struct BsbProbTable {
    f32 p[5];
};

struct BsbBDC8Arg2 {
    u8 pad_00[0x4]; // at 0x0
    s32 field_4;    // at 0x4
};

struct BsbBDC8Obj {
    u8 pad_00[0x4];     // at 0x0
    BsbAnimSrc* pAnim;  // at 0x4
    u8 pad_08[0x44];    // at 0x8
    u8* field_4C;       // at 0x4C
    s32 field_50;       // at 0x50
    s32 field_54;       // at 0x54
    u8 pad_58[0x20];    // at 0x58
    s32 field_78;       // at 0x78
};

struct BsbCounter {
    u8 pad_00[0x8]; // at 0x0
    u32 count;      // at 0x8
};

struct BsbCounterTable {
    u8 pad_000[0x180];    // at 0x0
    BsbCounter* pCounter; // at 0x180
};

struct BsbC0B4Obj {
    u8 pad_00[0x4];          // at 0x0
    BsbAnimSrc* pFade;       // at 0x4
    u8 pad_08[0x3C];         // at 0x8
    BsbCounterTable* pTable; // at 0x44
};

struct BsbWeightTable {
    union {
        u32 w[40];  // at 0x0
        f32 v[8][5]; // at 0x0
    };
};

struct BsbBallMove;

// Declarations of functions and data defined in other units
extern "C" void fn_801BF1CC(const void* pOut, const void* pA, const void* pB);
extern "C" void fn_801BF32C(void* pOut, const void* pIn, f32 scale);
extern "C" void fn_801BEB00(Mtx34 pMtx, f32 rx, f32 ry, f32 rz);
extern "C" f32 fn_801BEB1C(f32 max);
extern "C" void fn_801BEB18(Mtx34 pMtx);
extern "C" void fn_801BEC50(void* pOut, Mtx34 pMtx, const void* pVec);
extern "C" void fn_8025C0AC(void* pOut, const void* pA, const void* pB, f32 f);
extern "C" void fn_802539B8(RPBsbField* pDst, RPBsbField* pSrc);
extern "C" void fn_80253060(Vec* pOut, RPBsbFieldData* pData);
extern "C" void fn_8026C1B4(void* pObj, void* pArg);
extern "C" void fn_8026C0B4(void* pObj, void* pArg);
extern "C" void fn_8026C3A0(void* pObj, void* pArg);
extern "C" void fn_80253EB4(void* pObj);
extern "C" void fn_80253BBC(void* pObj);
extern "C" void fn_80253D34(void* pObj, const void* pArg);
extern "C" void fn_802699BC(void* pObj, u8 arg);
extern const u32 lbl_8038CDE8[];
extern "C" s32 fn_802656BC(s32 handle, s32 idx);
extern "C" s32 fn_8026BA00(BsbBA9CObj* pObj);
extern "C" s32 fn_801BEBC0(s32 idx);
extern const BsbProbTable lbl_8038CE88;
extern "C" s32 fn_802685B0(MotionObj* pObj, RPBsbField* pField);
extern "C" void fn_80254AD0(const void* pOut, const void* pData);
extern s32 lbl_804BE2D8;
extern "C" void* fn_80254340(void* pObj);
extern "C" void fn_8026A7CC(void* pOut, void* pObj, u8* pVec);
extern "C" void fn_8025FF4C(void* pObj);
extern "C" void fn_8026AA3C(void* pObj);
extern "C" void fn_8026AD3C(Unk803C5F58* pObj, f32 f);
extern u32 lbl_803C5F58[];
extern "C" f32 fn_80259EF4(void* pObj);
extern "C" void fn_8025A04C(void* pObj);
extern "C" u32 fn_80260024(MotionObj* pObj);
extern "C" u32 fn_80260054(MotionObj* pObj);
extern "C" void fn_80259FFC(void* pMotion, const f32* pVec);
extern "C" void fn_8025FF94(const void* pOut, void* pUnk44, BOOL unk);
extern void* lbl_804BF698;
extern f32 lbl_804BF7F0;
extern "C" char lbl_803980A8[];
extern "C" char lbl_8039808C[];
extern u8 lbl_803C5FB8[];
extern u8 lbl_803C6090[];
extern u8 lbl_803C60A8[];
extern "C" void* fn_801F8E7C(void* pObj, s32 arg);
extern "C" s32 fn_801F8DB4();
extern const f32 lbl_804BE2F8;
extern const f32 lbl_804BE2FC;
extern const f32 lbl_804BE304;
extern "C" void fn_8026C834(void* pObj, u8 arg, s32 count);
extern "C" void fn_8025A244(void* pObj, f32 f);
struct Unk803C5F58;
extern "C" void fn_8026D358(Unk803C5F58* pObj, f32* pWeight) DECOMP_DONT_INLINE;
extern "C" void fn_8026A350(BsbBallMove* pOut, void*, const BsbState* pState);
extern "C" void fn_8026A19C(void* pOut, void*, u8* pIn, f32);

// Tuning values
f32 lbl_804BE240 = -0.7f;
f32 lbl_804BE244 = 1.0f;
f32 lbl_804BE248 = -0.7f;
f32 lbl_804BE24C = 1.0f;
f32 lbl_804BE250 = 2.2f;
f32 lbl_804BE254 = 0.1f;
f32 lbl_804BE258 = 1.0f;
f32 lbl_804BE25C = -0.6f;
f32 lbl_804BE260 = -0.3f;
f32 lbl_804BE264 = 2.3f;
f32 lbl_804BE268 = 0.1f;
f32 lbl_804BE26C = 0.001f;
f32 lbl_804BE270 = 0.008f;
f32 lbl_804BE274 = 1.4f;
f32 lbl_804BE278 = 0.005f;
f32 lbl_804BE27C = 0.02f;
f32 lbl_804BE280 = 0.01f;
f32 lbl_804BE284 = 0.02f;
f32 lbl_804BE288 = 20.0f;
f32 lbl_804BE28C = 15.0f;
f32 lbl_804BE290 = 140.0f;
f32 lbl_804BE294 = 10.0f;
f32 lbl_804BE298 = 1.5f;
f32 lbl_804BE29C = 7.0f;
f32 lbl_804BE2A0 = 4.5f;
f32 lbl_804BE2A4 = 0.2f;
f32 lbl_804BE2A8 = 0.8f;
f32 lbl_804BE2AC = 0.6f;
f32 lbl_804BE2B0 = 1.5f;
f32 lbl_804BE2B4 = 0.5f;
f32 lbl_804BE2B8 = 2.5f;
f32 lbl_804BE2BC = 15.0f;
f32 lbl_804BE2C0 = 0.4f;
f32 lbl_804BE2C4 = 0.9f;
f32 lbl_804BE2C8 = 0.7f;
f32 lbl_804BE2CC = 0.9f;
f32 lbl_804BE2D0 = 1.1f;
f32 lbl_804BE2D4 = 1.2f;
f32 lbl_804BE2DC = 1.0f;
f32 lbl_804BE2E0 = -5.0f;
f32 lbl_804BE2E4 = 0.01f;
f32 lbl_804BE2E8 = 0.01f;
f32 lbl_804BE2EC = 0.01f;

// Swing and throw tables, one row per kind of ball: the value at the start and the end of the action
static f32 sPower5E58[4][2] = {{3.0f, 4.3428f}, {3.0f, 4.0f}, {2.8f, 4.0f}, {2.8f, 4.0f}};
static f32 sTurn5E78[4][3] = {
    {-0.028f, 0.0f, 0.028f},
    {-0.026f, 0.0f, 0.026f},
    {-0.095f, -0.07f, -0.045f},
    {0.04f, 0.065f, 0.09f},
};
static f32 sRise5EA8[4][2] = {{0.01f, -0.04f}, {0.01f, 0.005f}, {0.055f, -0.02f}, {0.02f, -0.02f}};
static f32 sTime5EC8[4][2] = {{-1.0f, -1.0f}, {40.0f, 27.0f}, {-1.0f, -1.0f}, {-1.0f, -1.0f}};
static f32 sPower5EE8[4][2] = {{3.0f, 4.4f}, {3.0f, 3.3f}, {2.8f, 4.0f}, {2.8f, 4.0f}};
static f32 sTurn5F08[4][3] = {
    {-0.014f, 0.0f, 0.014f},
    {-0.015f, 0.0f, 0.015f},
    {-0.058f, -0.047f, -0.036f},
    {0.036f, 0.047f, 0.058f},
};
static f32 sRise5F38[4][2] = {{0.01f, -0.04f}, {0.02f, 0.01f}, {0.02f, -0.01f}, {0.02f, -0.01f}};

// Static vectors of the unit
static RPUtlVec3 sVec74F4(-1.0f, -0.025f, -0.945f);
static RPUtlVec3 sVec750C(-1.0f, 0.042f, -0.89f);
static RPUtlVec3 sVec7524(2.0f, 0.0f, -2.0f);
static RPUtlVec3 sVec753C(0.0f, 0.0f, 0.0f);
static RPUtlVec3 sVec7554(0.0f, 0.0f, 0.0f);
static RPUtlVec3 sVec756C(0.0f, 0.0f, 0.0f);
static RPUtlVec3 sVec7584(-1.0f, -0.025f, -0.947f);
static RPUtlVec3 sVec759C(-1.0f, 0.042f, -0.887f);
static RPUtlVec3 sVec75B4(3.2f, 11.3f, 4.0f);
static RPUtlVec3 sVec75CC(2.7f, 0.0f, -2.7f);
static RPUtlVec3 sVec75E4(1.0f, -0.2f, 1.0f);
static RPUtlVec3 sSpinAxes7608[2] = {
    RPUtlVec3(1.0f, 0.0f, 1.0f),
    RPUtlVec3(1.0f, -0.2f, 1.0f),
};
static RPUtlVec3 sAxes7680[4][2] = {
    RPUtlVec3(1.0f, 0.0f, -1.0f),
    RPUtlVec3(2.0f, 0.0f, -2.0f),
    RPUtlVec3(0.1f, 0.0f, -0.1f),
    RPUtlVec3(0.1f, 0.0f, -0.1f),
    RPUtlVec3(0.0f, 1.0f, 0.0f),
    RPUtlVec3(1.0f, 2.0f, -1.0f),
    RPUtlVec3(1.0f, -1.0f, -1.0f),
    RPUtlVec3(1.0f, -2.0f, -1.0f),
};

// TODO(fork): 0x78 bytes no function here refers to (0x804A76E0)
u8 lbl_804A76E0[0x78];

//! Value at a fraction of the way from the first to the second one of a table's row
static inline f32 BsbLerp(const f32* pRow, f32 t) {
    return t * (pRow[1] - pRow[0]) + pRow[0];
}

static inline f32 BsbBlend(f32 in, f32 base, f32 outLow, f32 outHigh) {
    f32 result = 0.0f;
    f32 abs = __fabsf(in);

    if (abs > lbl_804BE2A0) {
        f32 t = (abs - lbl_804BE2A0) / (lbl_804BE29C - lbl_804BE2A0);

        if (t > 1.0f) {
            t = 1.0f;
        } else if (t < 0.0f) {
            t = 0.0f;
        }

        result = t * (outHigh - outLow) + outLow;

        if (base < 0.0f) {
            result *= -1.0f;
        }
    }

    return result;
}

/**
 * @brief Ball movement the functions below work out (0x40 bytes)
 */
struct BsbBallMove {
    Vec unk00; // at 0x0 (velocity)
    Vec unk0C; // at 0xC (spin)
    Vec unk18; // at 0x18
    Vec unk24; // at 0x24
    Vec unk30; // at 0x30
    f32 unk3C; // at 0x3C (time, -1 for none)

    void Clear() {
        unk3C = -1.0f;
        unk00.x = unk00.y = unk00.z = 0.0f;
        unk0C.x = unk0C.y = unk0C.z = 0.0f;
        unk18.x = unk18.y = unk18.z = 0.0f;
        unk24.x = unk24.y = unk24.z = 0.0f;
        unk30.x = unk30.y = unk30.z = 0.0f;
    }
};

static f32 BsbInterp(const f32* pRow, f32 t) {
    s32 i = (s32)t;
    s32 j = i;
    f32 frac = 0.0f;

    if (i < 4) {
        j = i + 1;
        frac = t - (f32)i;
    }
    return frac * (pRow[j] - pRow[i]) + pRow[i];
}

/**
 * @brief Counts the state of a step in the counter block of its object
 *
 * TODO(fork): placeholder name for the counter block; no symbol names it.
 */
struct BsbCountBlock {
    u8 unk00[0x4C]; // at 0x0
    s32 mUnk4C[6]; // at 0x4C (the first switch and the value buckets)
    s32 mUnk64[4]; // at 0x64
};

/**
 * @brief Object with the fields set by the scene initialization functions
 */
struct Unk8026D800 {
    char pad0[0x18];  // at 0x0
    f32 unk18;        // at 0x18
    s32 unk1C;        // at 0x1C
    s32 unk20;        // at 0x20
    char pad24[0x8];  // at 0x24
    s32 unk2C;        // at 0x2C
    s32 unk30;        // at 0x30
    char pad34[0x4];  // at 0x34
    s32 unk38;        // at 0x38
    u8 unk3C;         // at 0x3C
    u8 unk3D;         // at 0x3D
    char pad3E[0x2];  // at 0x3E
    f32 unk40;        // at 0x40
};

/**
 * @brief Player state read for the raw stick vector
 */
struct Unk8026D574 {
    u8 pad_00[0x4]; // at 0x0
    s32 channel;    // at 0x4
    void* pMotion;  // at 0x8
    s32 count;      // at 0xC
};

/**
 * @brief Object read by fn_8026DFB0
 */
struct Unk8026DFB0Arg {
    u8 pad_00[0x34]; // at 0x0
    s32 field_0x34;  // at 0x34
    s32 field_0x38;  // at 0x38
    u8 pad_3C[0xF5 - 0x3C];
    u8 field_0xF5; // at 0xF5
};

/**
 * @brief Object written by fn_8026DFB0
 */
struct Unk8026DFB0 {
    u8 pad_00[0x8]; // at 0x0
    void* unk8;     // at 0x8
    u8 pad_0C[0x19];
    u8 unk25; // at 0x25
    u8 unk26; // at 0x26
};

// Data used by the scene update functions below

s32 lbl_804BE2F0 = 3;
s32 lbl_804BE2F4 = 10;

// Functions called by the scene update functions below

/**
 * @brief Object at Unk803C5FB8's 0x8
 *
 * TODO(fork): placeholder name; only the word at 0x54 is reached.
 */
struct Unk8026D830Obj8 {
    char unk00[0x54]; // at 0x0
    void* unk54;      // at 0x54
};

/**
 * @brief Returns one
 */
extern "C" s32 fn_8026E0D4() {
    return 1;
}

/**
 * @brief Unused stub
 */
extern "C" void fn_8026E0D0() {}

/**
 * @brief Returns the float constant
 */
extern "C" f32 fn_8026E0C8() {
    return 0.0f;
}

/**
 * @brief Returns zero
 */
extern "C" s32 fn_8026E0C0() {
    return 0;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_8026E080(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Initializes the object's state fields
 *
 * @param pObj Object to initialize
 */
extern "C" void fn_8026E04C(Unk8026D800* pObj) {
    f32 zero = 0.0f;

    pObj->unk1C = 0;
    pObj->unk18 = zero;
    pObj->unk20 = 1;
    pObj->unk40 = zero;
    pObj->unk2C = 0;
    pObj->unk30 = 0;
    pObj->unk38 = 0;
    pObj->unk3C = 0;
    pObj->unk3D = 0;
}

/**
 * @brief Initializes the object's state fields
 *
 * @param pObj Object to initialize
 */
extern "C" void fn_8026E020(Unk8026D800* pObj) {
    f32 zero = 0.0f;

    pObj->unk1C = 0;
    pObj->unk18 = zero;
    pObj->unk20 = 1;
    pObj->unk40 = zero;
    pObj->unk2C = 1;
    pObj->unk3C = 0;
    pObj->unk3D = 0;
}

/**
 * @brief Copies the argument's state into the object
 *
 * @param pObj Object to update
 * @param pArg Object to read
 */
extern "C" void fn_8026DFB0(Unk8026DFB0* pObj, Unk8026DFB0Arg* pArg) {
    pObj->unk8 = pArg;
    pObj->unk25 = pArg->field_0xF5;
    if (pArg->field_0x34 == 1) {
        fn_801F8E7C(lbl_804BF730->mpUnk90, pArg->field_0x38);
        if (fn_801F8DB4() == 0) {
            pObj->unk26 = 0;
        } else {
            pObj->unk26 = 1;
        }
    }
}

/**
 * @brief Sets the object's state index
 *
 * @param pObj Object to update
 * @param state New state index
 */
extern "C" void fn_8026DFA0(Unk8026D800* pObj, s32 state) {
    pObj->unk38 = state;
    pObj->unk2C = 0;
}

/**
 * @brief Works out how the ball moves after the action in the specified state
 *
 * @param[out] pOut Movement
 * @param pState State of the action
 */
extern "C" void fn_8026DB8C(BsbBallMove* pOut, void*, const BsbState* pState) {
    Mtx34 mtx;
    Vec dir;
    Vec offset;
    Vec axis;
    Vec jitter;
    Vec spin;
    Vec v;
    Vec tmp1;
    Vec tmp2;
    Vec tmp3;
    Vec out;
    Vec tmp4;
    Vec tmp5;

    f32 t = pState->mUnk00;
    s32 idx = pState->mUnk04;
    s32 ang = pState->mUnk08;
    u8 mirror = pState->mUnk0D;
    u8 flag = pState->mUnk0E;

    f32 power = BsbLerp(sPower5E58[idx], t);

    dir = *(Vec*)&sVec7584;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    dir.y = BsbLerp(sRise5EA8[idx], t);
    if (flag != 0) {
        fn_801BF1CC(&tmp1, &sVec759C, &sVec7584);
        offset = tmp1;
    }
    dir.x += offset.x;
    dir.y += offset.y;
    dir.z += offset.z;
    PSVECNormalize(&dir, &dir);

    if (mirror != 0) {
        if (ang == 0) {
            ang = 2;
        } else if (ang == 2) {
            ang = 0;
        }
    }
    f32 turn = sTurn5E78[idx][ang];
    fn_801BEB18(mtx);
    fn_801BEB00(mtx, 0.0f, turn, 0.0f);
    fn_801BEC50(&tmp2, mtx, &dir);
    dir = tmp2;

    fn_8025C0AC(&tmp3, &sAxes7680[idx][0], &sAxes7680[idx][1], t);
    axis = tmp3;
    f32 time = BsbLerp(sTime5EC8[idx], t);
    if (mirror != 0) {
        axis.y *= -1.0f;
        f32 x = dir.x;
        dir.x = dir.z;
        dir.z = x;
    }

    jitter.x = 0.0f;
    jitter.y = 0.0f;
    jitter.z = 0.0f;
    jitter.x = fn_801BEB1C(lbl_804BE27C) - 0.5f * lbl_804BE27C;
    jitter.y = fn_801BEB1C(lbl_804BE280) - 0.5f * lbl_804BE280;
    jitter.z = fn_801BEB1C(lbl_804BE284) - 0.5f * lbl_804BE284;
    dir.x -= jitter.x;
    dir.y -= jitter.y;
    dir.z -= jitter.z;

    pOut->Clear();
    fn_801BF32C(&out, &dir, power);
    pOut->unk00 = out;
    pOut->unk0C = axis;
    pOut->unk3C = time;

    f32 amount = pState->mUnk10;
    spin.x = 0.0f;
    spin.y = 0.0f;
    spin.z = 0.0f;
    switch (idx) {
    case 2:
    case 3:
        spin.y = lbl_804BE278 * (axis.y * amount);
        pOut->unk30 = spin;
        pOut->unk24.x = pOut->unk24.y = pOut->unk24.z = 0.0f;
        break;
    case 1:
        pOut->unk30.x = pOut->unk30.y = pOut->unk30.z = 0.0f;
        fn_8025C0AC(&tmp4, &sSpinAxes7608[0], &sSpinAxes7608[1], t);
        v = tmp4;
        fn_801BF32C(&tmp5, &v, 0.01f * amount + 1.0f);
        pOut->unk24 = tmp5;
        break;
    }
}

/**
 * @brief Constructs the object and stores the argument
 *
 * @param pObj Object to construct
 * @param pArg Argument stored at 0x44
 */
extern "C" void fn_8026DB18(Unk803C5FB8* pObj, void* pArg) {
    f32 zero = 0.0f;

    pObj->mUnk04 = 0;
    pObj->mUnk08 = 0;
    pObj->mUnk0C = 0;
    pObj->mUnk10 = 0;
    pObj->mpUnk14 = NULL;
    pObj->mUnk18 = zero;
    pObj->mUnk1C = 0;
    pObj->mUnk20 = 1;
    pObj->mUnk24 = 0;
    pObj->mUnk25 = 0;
    pObj->mUnk26 = 0;
    pObj->mUnk28 = zero;
    pObj->mUnk2C = 0;
    pObj->mUnk30 = 0;
    pObj->mUnk34 = 0;
    pObj->mUnk38 = 0;
    pObj->mUnk3C = 0;
    pObj->mUnk3D = 0;
    pObj->mUnk40 = zero;
    *(void**)pObj = lbl_803C5FB8;
    pObj->mpUnk44 = (Unk8026D574*)pArg;
    pObj->mUnk48 = 0;
    pObj->mUnk4C = 0;
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 * @return Destroyed object
 */
extern "C" void* fn_8026DAD8(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Advances the scene's shot state machine and hands the pose matrix on
 *
 * @param pObj Scene object
 * @param f Time step
 */
extern "C" void fn_8026D830(Unk803C5FB8* pObj, f32 f) {
    BsbMtxFlat mtx;
    RPBsbField* p14 = pObj->mpUnk14;

    mtx.m15 = -1.0f;
    mtx.m2 = 0.0f;
    mtx.m1 = 0.0f;
    mtx.m0 = 0.0f;
    mtx.m5 = 0.0f;
    mtx.m4 = 0.0f;
    mtx.m3 = 0.0f;
    mtx.m8 = 0.0f;
    mtx.m7 = 0.0f;
    mtx.m6 = 0.0f;
    mtx.m11 = 0.0f;
    mtx.m10 = 0.0f;
    mtx.m9 = 0.0f;
    mtx.m14 = 0.0f;
    mtx.m13 = 0.0f;
    mtx.m12 = 0.0f;

    if (pObj->mUnk38 != 1) {
        return;
    }
    if (p14 == NULL) {
        return;
    }

    switch (pObj->mUnk2C) {
    case 0:
        break;
    case 1: {
        pObj->unk60();

        Vec dir;
        Vec v;
        fn_8025FF94(&v, pObj->mpUnk44, 0);
        dir = v;

        if (PSVECMag(&dir) > lbl_804BE2B8 && pObj->unk54() != 0) {
            pObj->mUnk3C = 1;
            p14->VF_14();
            fn_80253EB4(p14);
            fn_80253BBC(p14);
            Unk8026D830Obj8* p8 = (Unk8026D830Obj8*)(void*)pObj->mUnk08;
            p8->unk54 = p14;
            fn_802699BC(p8, pObj->mUnk26);
            fn_8025A244(pObj->mpUnk44->pMotion,
                        2.0f);
            pObj->mUnk40 = 0.0f;
            pObj->mUnk2C += 1;
            return;
        }
        break;
    }
    case 2: {
        if (pObj->mUnk40 > lbl_804BE2BC) {
            fn_8026D358((Unk803C5F58*)pObj, &pObj->mUnk18);
            pObj->unk5C(&pObj->mUnk18);
            mtx = pObj->unk50(&pObj->mUnk18);
            fn_80253D34(p14, (f32*)&mtx);
            pObj->mpUnk14 = NULL;
            pObj->mUnk2C = 0;
        }
        pObj->mUnk40 += f;
        break;
    }
    }
}

/**
 * @brief Unused stub
 */
extern "C" void fn_8026D82C() {}

/**
 * @brief Initializes the object's state fields
 *
 * @param pObj Object to initialize
 */
extern "C" void fn_8026D800(Unk8026D800* pObj) {
    f32 zero = 0.0f;

    pObj->unk1C = 0;
    pObj->unk18 = zero;
    pObj->unk20 = 1;
    pObj->unk40 = zero;
    pObj->unk2C = 1;
    pObj->unk3C = 0;
    pObj->unk3D = 0;
}

/**
 * @brief Writes the controller's raw stick vector to the output vector
 *
 * @param pOut Output vector
 * @param pObj Object
 * @param unk Unknown flag
 */
extern "C" void fn_8026D7F8(f32* pOut, Unk803C5FB8* pObj, BOOL unk) {
    fn_8025FF94(pOut, pObj->mpUnk44, unk);
}

/**
 * @brief Reads the stick vector at a fraction of the recorded samples, newest first
 *
 * @param pObj Object holding the samples
 * @param f Fraction of the sample count
 * @return Stick vector
 */
extern "C" nw4r::math::VEC3 fn_8026D774(Unk803C5FB8* pObj, f32 f) {
    s32 n = pObj->mpUnk44->count;
    s32 idx = n - (s32)((f32)n * f) - 1;

    if (idx < 0) {
        idx = 0;
    } else if (idx > n - 1) {
        idx = n - 1;
    }

    return pObj->unk2C(idx);
}

/**
 * @brief Finds the motion key that brackets the given value and returns its
 * normalized position
 *
 * @param pObj Object
 * @param value Value to bracket
 * @return Normalized key position, or the maximum when no key brackets it
 */
extern "C" f32 fn_8026D5DC(Unk803C5FB8* pObj, f32 value) {
    s32 count = pObj->mpUnk44->count;

    f32 prev = 0.0f;
    f32 result = 99.9f;

    for (s32 i = 0; i < count; i++) {
        nw4r::math::VEC3 vec = pObj->unk2C(count - 1 - i);
        f32 cur = vec.z;

        if (cur > value) {
            if (pObj->unk54()) {
                if (i == 0) {
                    result = 0.0f;
                    break;
                }

                f32 denom = cur - prev;
                f32 t;
                if (denom == 0.0f) {
                    t = 0.5f;
                } else {
                    t = (value - prev) / denom;
                }

                if (t > 1.0f) {
                    t = 1.0f;
                } else if (t < 0.0f) {
                    t = 0.0f;
                }

                f32 step = 1.0f / (f32)(count - 1);
                result = step * (f32)(i - 1) + t * step;
                break;
            }
        }

        prev = cur;
    }

    return result;
}

/**
 * @brief Stores the specified vector in the object's motion
 *
 * @param pObj Object
 * @param pVec Vector
 */
extern "C" void fn_8026D5D0(Unk803C5FB8* pObj, const f32* pVec) {
    fn_80259FFC(pObj->mpUnk44->pMotion, pVec);
}

/**
 * @brief Returns the object's motion progress, normalized to 0..1
 *
 * @param pObj Object
 */
extern "C" f32 fn_8026D570(Unk803C5FB8* pObj) {
    f32 progress = (fn_80259EF4(pObj->mpUnk44->pMotion) - lbl_804BE2C0) /
                   (lbl_804BE2C4 - lbl_804BE2C0);

    if (progress > 1.0f) {
        progress = 1.0f;
    } else if (progress < 0.0f) {
        progress = 0.0f;
    }

    return progress;
}

/**
 * @brief Gets the current pose state of the object
 *
 * @param pObj Object
 */
extern "C" void fn_8026D564(Unk803C5F58* pObj) {
    fn_8025A04C(pObj->mpUnk44->mpUnk08);
}

/**
 * @brief Handles the controller input for the action state machine
 *
 * @param pObj Object
 * @return Selected action, or -1 when none was chosen
 */
extern "C" s32 fn_8026D414(Unk803C5F58* pObj) {
    MotionObj* pMotion = pObj->mpUnk44;
    s32 selected = -1;

    u32 trig = fn_80260024(pMotion);
    u32 hold = fn_80260054(pMotion);

    s32 isZero = pObj->mpUnk04->mUnk14 == 0;
    bool changed = false;

    if (trig & 0x8) {
        selected = 1;
        changed = true;
    }
    if (trig & 0x2) {
        selected = 0;
        if (isZero) {
            selected = 2;
        }
        changed = true;
    }
    if (trig & 0x4) {
        selected = 1;
        changed = true;
    }
    if (trig & 0x1) {
        selected = 2;
        if (isZero) {
            selected = 0;
        }
        changed = true;
    }

    s32 state = 0;
    if (hold & 0x800) {
        state = 3;
    }
    if (hold & 0x400) {
        state = 2;
    }
    if ((hold & 0x800) && (hold & 0x400)) {
        state = 1;
    }

    pObj->mUnk1C = state;

    if (trig & 0x200) {
        pObj->mUnk26 = 0;
        changed = true;
    }
    if (trig & 0x100) {
        changed = true;
        pObj->mUnk26 = 1;
    }

    if (selected > -1) {
        pObj->mUnk20 = selected;
    }

    if (changed) {
        pObj->unk58(4);
    }

    return selected;
}

/**
 * @brief Picks the swing strength bucket for the current pose weight
 *
 * @param pObj Object
 * @param pWeight[out] Bucket weight
 */
extern "C" void fn_8026D358(Unk803C5F58* pObj, f32* pWeight) {
    f32 value = fn_80259EF4(pObj->mpUnk44->mpUnk08);

    s32 index;
    if (value > lbl_804BE2D4) {
        index = 4;
    } else if (value > lbl_804BE2D0) {
        index = 3;
    } else if (value > lbl_804BE2CC) {
        index = 2;
    } else {
        index = (value > lbl_804BE2C8) ? 1 : 0;
    }

    f32 weights[5] = {0.0f, 0.25f, 0.5f, 0.75f, 1.0f};

    *pWeight = weights[index];
}

/**
 * @brief Gets the current blend value of the object
 *
 * @param pObj Object
 * @param arg Swing input
 * @return Blend value
 */
// TODO(fork): 98.93% registers: the random-value block's FPR allocation and fadds operand order differ.
extern "C" f32 fn_8026D0DC(Unk803C5F58* pObj, f32 arg) {
    Unk80282BC8Arg* pArg = pObj->mpUnk04;
    f32 result = 0.0f;

    switch (pArg->mUnk10) {
    case 0: {
        s32 index = fn_801BEBC0(0x15);

        if (index >= 6 && index < 0xE) {
            if (index >= 0xA) {
                index -= 4;
            }
        } else if (index >= 0xE) {
            index -= 4;
        }

        f32 rand = fn_801BEB1C(0.1f);
        f32 value = 0.1f * (f32)index + lbl_804BE240 + rand;

        if (value > lbl_804BE244) {
            value = lbl_804BE244;
        } else if (value < lbl_804BE240) {
            value = lbl_804BE240;
        }

        f32 blend = BsbBlend(arg, value, lbl_804BE2A4, lbl_804BE2A8);

        result = value + blend;

        if (pObj->mpUnk10->mpUnk50->mState.mUnk04 == 1) {
            if (result < 0.0f) {
                result *= -1.0f;
            }
            result += lbl_804BE250;
        }
        break;
    }
    case 2: {
        s32 index = fn_801BEBC0(0x15);

        if (index >= 6 && index < 0xE) {
            if (index >= 0xA) {
                index -= 4;
            }
        } else if (index >= 0xE) {
            index -= 4;
        }

        f32 rand = fn_801BEB1C(0.1f);
        result = 0.1f * (f32)index + lbl_804BE240 + rand;

        if (result > lbl_804BE244) {
            result = lbl_804BE244;
        } else if (result < lbl_804BE240) {
            result = lbl_804BE240;
        }

        if (pObj->mpUnk10->mpUnk50->mState.mUnk04 == 1) {
            if (result < 0.0f) {
                result *= -1.0f;
            }
        }
        break;
    }
    case 1:
        result = (lbl_804BE260 - lbl_804BE25C) * fn_801BEB1C(1.0f) + lbl_804BE25C;
        break;
    case 3:
        result = 0.2f;
        break;
    }

    return result;
}

/**
 * @brief Remaps a normalized blend weight above the half-way point
 *
 * @param arg0 First factor
 * @param arg1 Second factor
 * @return Remapped weight
 */
extern "C" f32 fn_8026D0B0(f32 arg0, f32 arg1) {
    f32 value = arg0 * arg1;

    if (value < 0.5f) {
        return 0.0f;
    }

    return 0.8f * (value - 0.5f) / 0.5f;
}

/**
 * @brief Gets the neutral blend weight
 *
 * @return Blend weight
 */
extern "C" f32 fn_8026D0A8(void) {
    return 1.0f;
}

/**
 * @brief Updates a state machine against a blend weight
 *
 * @param pObj Object
 * @param pState State
 * @return One when the state was updated
 */
extern "C" s32 fn_8026CF68(Unk803C5F58* pObj, u8* pState) {
    f32 value = fn_801BEB1C(1.0f);

    if (*(s32*)(pState + 0x4) == 1) {
        if (value <= 0.2f) {
            *(s32*)(pState + 0x4) = 0;
            *(s32*)(pState + 0x8) = 1;
            *(f32*)pState *= 0.4f;
            pObj->mUnk3D = 1;
            return 1;
        }
    } else {
        u8 flag = pState[0xD];
        f32 limit = (pObj->mpUnk04->mUnk14 == 0) ? 0.1f : 0.2f;

        if (value <= limit) {
            if (flag != 0) {
                if (*(s32*)(pState + 0x4) == 2 && *(s32*)(pState + 0x8) == 2) {
                    *(s32*)(pState + 0x8) = 1;
                }
                if (*(s32*)(pState + 0x4) == 3 && *(s32*)(pState + 0x8) == 0) {
                    *(s32*)(pState + 0x8) = 1;
                }
            } else {
                if (*(s32*)(pState + 0x4) == 2 && *(s32*)(pState + 0x8) == 0) {
                    *(s32*)(pState + 0x8) = 1;
                }
                if (*(s32*)(pState + 0x4) == 3 && *(s32*)(pState + 0x8) == 2) {
                    *(s32*)(pState + 0x8) = 1;
                }
            }
            return 1;
        }
    }

    return 0;
}

extern "C" void fn_8026CF60(Unk803C5F58* pObj) {
    fn_8025FF4C(pObj->mpUnk44);
}

extern "C" s32 fn_8026CF58(void) {
    return 1;
}

extern "C" void* fn_8026CEA0(void* pObj) {
    u8* pSelf = (u8*)pObj;
    f32 zero = 0.0f;

    *(s32*)(pSelf + 0x4) = 0;
    *(s32*)(pSelf + 0x8) = 0;
    *(s32*)(pSelf + 0xC) = 0;
    *(s32*)(pSelf + 0x10) = 0;
    *(s32*)(pSelf + 0x14) = 0;
    *(f32*)(pSelf + 0x18) = zero;
    *(s32*)(pSelf + 0x1C) = 0;
    *(s32*)(pSelf + 0x20) = 1;
    *(u8*)(pSelf + 0x24) = 0;
    *(u8*)(pSelf + 0x25) = 0;
    *(u8*)(pSelf + 0x26) = 0;
    *(f32*)(pSelf + 0x28) = zero;
    *(s32*)(pSelf + 0x2C) = 0;
    *(s32*)(pSelf + 0x30) = 0;
    *(s32*)(pSelf + 0x34) = 0;
    *(s32*)(pSelf + 0x38) = 0;
    *(u8*)(pSelf + 0x3C) = 0;
    *(u8*)(pSelf + 0x3D) = 0;
    *(f32*)(pSelf + 0x40) = zero;
    *(u32**)pSelf = lbl_803C5F58;
    *(s32*)(pSelf + 0x44) = 0;
    *(s32*)(pSelf + 0x48) = 0;
    *(f32*)(pSelf + 0x7C) = zero;
    *(f32*)(pSelf + 0x80) = zero;

    u8* pNew;
    if ((pNew = (u8*)::operator new(0x94)) != NULL) {
        pNew = (u8*)fn_80254340(pNew);
    }
    *(u8**)(pSelf + 0x48) = pNew;

    return pSelf;
}

extern "C" s32 fn_8026CE60(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg1 > 0)) {
        ::operator delete((void*)arg0);
    }
    return arg0;
}

extern "C" void fn_8026CE4C(Unk803C5F58* pObj, f32 f) {
    if (pObj->mUnk38 == 0) {
        fn_8026AD3C(pObj, f);
    } else {
        fn_8026AA3C(pObj);
    }
}

extern "C" void fn_8026CE48(void) {}

extern "C" void fn_8026CDE0(Unk803C5F58* pObj) {
    f32 zero = 0.0f;

    pObj->mUnk1C = 0;
    pObj->mUnk18 = zero;
    pObj->mUnk20 = 1;
    pObj->mUnk40 = zero;
    pObj->mUnk2C = 0;
    pObj->mUnk30 = 0;
    pObj->mUnk38 = 0;
    pObj->mUnk3C = 0;
    pObj->mUnk3D = 0;
    pObj->mUnk74 = 0;
    pObj->mUnk78 = 0;
    pObj->mUnk84 = zero;
    pObj->mUnk4C = 0;
    pObj->mUnk50 = 0;
    pObj->mUnk54 = 0;
    pObj->mUnk58 = 0;
    pObj->mUnk5C = 0;
    pObj->mUnk60 = 0;
    pObj->mUnk64 = 0;
    pObj->mUnk68 = 0;
    pObj->mUnk6C = 0;
    pObj->mUnk70 = 0;
}

extern "C" void fn_8026CDA8(void* pObj) {
    u8* pSelf = (u8*)pObj;
    f32 value = 99.9f;
    f32 zero = 0.0f;

    *(f32*)(pSelf + 0x18) = zero;
    *(s32*)(pSelf + 0x1C) = 0;
    *(s32*)(pSelf + 0x20) = 1;
    *(f32*)(pSelf + 0x40) = zero;
    *(s32*)(pSelf + 0x2C) = 1;
    *(u8*)(pSelf + 0x3C) = 0;
    *(u8*)(pSelf + 0x3D) = 0;
    *(f32*)(pSelf + 0x7C) = value;
    *(f32*)(pSelf + 0x80) = zero;
}

extern "C" void fn_8026CD88(void* pObj) {
    u8* pSelf = (u8*)pObj;
    f32 zero = 0.0f;

    *(u8*)(pSelf + 0x3C) = 0;
    *(f32*)(pSelf + 0x40) = zero;
    *(s32*)(pSelf + 0x30) = 1;
    *(u8*)(pSelf + 0x3D) = 0;
}

extern "C" void fn_8026CD74(void* pObj) {
    // TODO(fork): R4 kept, the same three stores over the object's head as
    // fn_8026CD60 (0x0 is the table pointer), so there is no typed member.
    u8* pSelf = (u8*)pObj;
    f32 zero = 0.0f;

    *(f32*)(pSelf + 0x8) = zero;
    *(f32*)(pSelf + 0x4) = zero;
    *(f32*)(pSelf + 0x0) = zero;
}

extern "C" void fn_8026CD60(void* pObj) {
    // TODO(fork): R4 kept, the three stores land on 0x0/0x4/0x8, where this
    // class keeps its table pointer and the setup-argument pointer, so no
    // typed member covers them: retail zeroes a VEC3 over the object's head.
    u8* pSelf = (u8*)pObj;
    f32 zero = 0.0f;

    *(f32*)(pSelf + 0x8) = zero;
    *(f32*)(pSelf + 0x4) = zero;
    *(f32*)(pSelf + 0x0) = zero;
}

extern "C" f32 fn_8026CD58(Unk803C5F58* pObj) {
    return pObj->mUnk7C;
}

extern "C" void fn_8026CD54(void) {}

/**
 * @brief Gets the blended swing strength of an object
 *
 * @param pObj Object
 * @return Blended strength
 */
extern "C" f32 fn_8026CB98(void* pObj) {
    u8* pSelf = (u8*)pObj;

    f32 max = 1.0f;
    f32 valueA = *(f32*)(*(u8**)(pSelf + 0x4) + 0x18);
    if (valueA > max) {
        valueA = max;
    } else if (valueA < 0.0f) {
        valueA = 0.0f;
    }

    f32 valueB = *(f32*)(*(u8**)(pSelf + 0x4) + 0x18);
    if (valueB > 1.0f) {
        valueB = 1.0f;
    } else if (valueB < 0.0f) {
        valueB = 0.0f;
    }

    f32 ratio = 1.0f -
                (f32)(*(s32*)(pSelf + 0x78)) /
                    (40.0f * valueB + 20.0f);
    if (ratio > 1.0f) {
        ratio = 1.0f;
    } else if (ratio < 0.0f) {
        ratio = 0.0f;
    }

    f32 power = 0.01f * (120.0f * (ratio * valueA));
    if (power > 1.2f) {
        power = 1.2f;
    } else if (power < 0.8f) {
        power = 0.8f;
    }

    s32 handle = *(s32*)(*(u8**)(pSelf + 0x44) + 0x180);
    s32 index = fn_802656BC(handle, *(s32*)(pSelf + 0x34)) -
                fn_802656BC(handle, *(s32*)(pSelf + 0x34) ^ 1);
    if (index < 0) {
        index = 0;
    } else if (index > 4) {
        index = 4;
    }

    f32 weights[5] = {0.0f, 0.0f, 0.1f, 0.25f, 0.5f};

    if (fn_801BEB1C(1.0f) < weights[index]) {
        power *= lbl_804BE2B4;
    }

    return power;
}

extern "C" f32 fn_8026CB90(void) {
    return 0.0f;
}

extern "C" f32 fn_8026CAF0(Unk803C5F58* pObj, f32 value) {
    f32 result = BsbBlend(value, pObj->mUnk84, lbl_804BE2AC, lbl_804BE2B0);
    f32 sum = pObj->mUnk84 + result;

    if ((pObj->mpUnk10->mpUnk50->mState.mUnk04 == 1) && (sum < 0.0f)) {
        sum *= -1.0f;
    }

    return sum;
}

extern "C" f32 fn_8026CAA8(Unk803C5F58* pObj) {
    f32 value = pObj->mpUnk04->mUnk18;

    if (value > 1.0f) {
        value = 1.0f;
    } else if (value < 0.0f) {
        value = 0.0f;
    }

    return 0.01f * (9.0f * (1.0f - value) + 1.0f);
}

extern "C" f32 fn_8026CA6C(Unk803C5F58* pObj) {
    f32 value = pObj->mpUnk04->mUnk18;

    if (value > 1.0f) {
        value = 1.0f;
    } else if (value < 0.0f) {
        value = 0.0f;
    }

    return 0.2f * value + 0.9f;
}

extern "C" f32 fn_8026C9BC(void* pObj) {
    f32 value = *(f32*)(*(u8**)((u8*)pObj + 0x4) + 0x18);

    if (value > 1.0f) {
        value = 1.0f;
    } else if (value < 0.0f) {
        value = 0.0f;
    }

    s32 scaled = (s32)(value * lbl_804BE288 + lbl_804BE28C);
    f32 ratio = (f32)(*(s32*)((u8*)pObj + 0x74) - scaled) / (f32)scaled;

    if (ratio > 1.0f) {
        ratio = 1.0f;
    } else if (ratio < 0.0f) {
        ratio = 0.0f;
    }

    return ratio;
}

extern "C" void fn_8026C9B8(void) {}

/**
 * @brief Sets up the camera of the object
 *
 * @param pObj Object
 * @param arg1 Mode byte
 * @param arg2 Field of view
 */
extern "C" void fn_8026C834(void* pObj, u8 arg1, s32 arg2) {
    u8* pSelf = (u8*)pObj;
    BsbMtxFlat mtx;
    BsbMtxFlat tmp;

    mtx.m15 = -1.0f;
    mtx.m2 = 0.0f;
    mtx.m1 = 0.0f;
    mtx.m0 = 0.0f;
    mtx.m5 = 0.0f;
    mtx.m4 = 0.0f;
    mtx.m3 = 0.0f;
    mtx.m8 = 0.0f;
    mtx.m7 = 0.0f;
    mtx.m6 = 0.0f;
    mtx.m11 = 0.0f;
    mtx.m10 = 0.0f;
    mtx.m9 = 0.0f;
    mtx.m14 = 0.0f;
    mtx.m13 = 0.0f;
    mtx.m12 = 0.0f;

    pSelf[0x24] = arg1;
    *(f32*)(pSelf + 0x18) = (f32)arg2;

    fn_8026A7CC(&tmp, pSelf, pSelf + 0x18);

    mtx = tmp;

    u8* p14 = *(u8**)(pSelf + 0x14);

    fn_80253EB4(p14);
    fn_80253BBC(p14);
    fn_80253D34(p14, (f32*)&mtx);

    u8* p8 = *(u8**)(pSelf + 0x8);
    *(u8**)(p8 + 0x54) = p14;
    fn_802699BC(p8, *(u8*)(pSelf + 0x26));
}

extern "C" void fn_8026C63C(Unk803C5F58* pObj, f32 f) {
    BsbMtxOut mtx;
    BsbMtxOut out;
    void* handle;
    f32 zero = 0.0f;
    f32 negOne = -1.0f;

    mtx.mtx.m[2] = zero;
    mtx.mtx.m[15] = negOne;
    mtx.mtx.m[1] = zero;
    mtx.mtx.m[0] = zero;
    mtx.mtx.m[5] = zero;
    mtx.mtx.m[4] = zero;
    mtx.mtx.m[3] = zero;
    mtx.mtx.m[8] = zero;
    mtx.mtx.m[7] = zero;
    mtx.mtx.m[6] = zero;
    mtx.mtx.m[11] = zero;
    mtx.mtx.m[10] = zero;
    mtx.mtx.m[9] = zero;
    mtx.mtx.m[14] = zero;
    mtx.mtx.m[13] = zero;
    mtx.mtx.m[12] = zero;

    if (f <= 0.333f) {
        pObj->mUnk18 = zero;
        pObj->mUnk1C = 0;
        pObj->mUnk20 = 1;
    } else if (f <= 0.666f) {
        pObj->mUnk18 = fn_801BEB1C(0.2f);
        pObj->mUnk1C = fn_801BEBC0(4);
        pObj->mUnk20 = fn_801BEBC0(3);
        if (pObj->mUnk1C == 1) {
            pObj->mUnk1C = 0;
        }
    } else {
        pObj->mUnk18 = fn_801BEB1C(0.9f);
        pObj->mUnk1C = fn_801BEBC0(4);
        pObj->mUnk20 = fn_801BEBC0(3);
    }

    fn_8026A350((BsbBallMove*)&out, pObj, (const BsbState*)&pObj->mUnk18);
    mtx.mtx.m[0] = out.mtx.m[0];
    mtx.mtx.m[1] = out.mtx.m[1];
    mtx.mtx.m[2] = out.mtx.m[2];
    mtx.mtx.m[3] = out.mtx.m[3];
    mtx.mtx.m[4] = out.mtx.m[4];
    mtx.mtx.m[5] = out.mtx.m[5];
    mtx.mtx.m[6] = out.mtx.m[6];
    mtx.mtx.m[7] = out.mtx.m[7];
    mtx.mtx.m[8] = out.mtx.m[8];
    mtx.mtx.m[9] = out.mtx.m[9];
    mtx.mtx.m[10] = out.mtx.m[10];
    mtx.mtx.m[11] = out.mtx.m[11];
    mtx.mtx.m[12] = out.mtx.m[12];
    mtx.mtx.m[13] = out.mtx.m[13];
    mtx.mtx.m[14] = out.mtx.m[14];
    mtx.mtx.m[15] = out.mtx.m[15];
    mtx.w = out.w;

    handle = pObj->mpUnk14;
    fn_80253EB4(handle);
    fn_80253BBC(handle);
    fn_80253D34(handle, &mtx);
    Unk80260314Obj* pObj08 = pObj->mpUnk08;
    pObj08->mpUnk54 = (Unk80260314Model*)handle;
    fn_802699BC(pObj08, pObj->mUnk26);
}

// TODO(fork): 99.75% scheduling: the -1.0f store to mtx.mtx.m[15] is emitted before mtx[2]; mwcc hoists it
extern "C" void fn_8026C4DC(u8* pObj) {
    BsbMtxOut mtx;
    BsbMtxOut out;
    void* handle;

    mtx.mtx.m[2] = 0.0f;
    mtx.mtx.m[1] = 0.0f;
    mtx.mtx.m[0] = 0.0f;
    mtx.mtx.m[5] = 0.0f;
    mtx.mtx.m[4] = 0.0f;
    mtx.mtx.m[3] = 0.0f;
    mtx.mtx.m[8] = 0.0f;
    mtx.mtx.m[7] = 0.0f;
    mtx.mtx.m[6] = 0.0f;
    mtx.mtx.m[11] = 0.0f;
    mtx.mtx.m[10] = 0.0f;
    mtx.mtx.m[9] = 0.0f;
    mtx.mtx.m[14] = 0.0f;
    mtx.mtx.m[13] = 0.0f;
    mtx.mtx.m[12] = 0.0f;
    mtx.mtx.m[15] = -1.0f;

    fn_8026A19C(&out, pObj, pObj + 0x18, -1.0f);
    mtx.mtx.m[0] = out.mtx.m[0];
    mtx.mtx.m[1] = out.mtx.m[1];
    mtx.mtx.m[2] = out.mtx.m[2];
    mtx.mtx.m[3] = out.mtx.m[3];
    mtx.mtx.m[4] = out.mtx.m[4];
    mtx.mtx.m[5] = out.mtx.m[5];
    mtx.mtx.m[6] = out.mtx.m[6];
    mtx.mtx.m[7] = out.mtx.m[7];
    mtx.mtx.m[8] = out.mtx.m[8];
    mtx.mtx.m[9] = out.mtx.m[9];
    mtx.mtx.m[10] = out.mtx.m[10];
    mtx.mtx.m[11] = out.mtx.m[11];
    mtx.mtx.m[12] = out.mtx.m[12];
    mtx.mtx.m[13] = out.mtx.m[13];
    mtx.mtx.m[14] = out.mtx.m[14];
    mtx.mtx.m[15] = out.mtx.m[15];
    mtx.w = out.w;

    handle = *(void**)(pObj + 0x14);
    fn_80253EB4(handle);
    fn_80253BBC(handle);
    fn_80253D34(handle, &mtx);
    u8* pField = *(u8**)(pObj + 0x8);
    *(void**)(pField + 0x54) = handle;
    fn_802699BC(pField, *(u8*)(pObj + 0x26));
}

extern "C" s32 fn_8026C4D4(void) {
    return 1;
}

extern "C" void fn_8026C3A0(void* pObj_, void* pArg) {
    BsbC0B4Obj* pObj = (BsbC0B4Obj*)pObj_;
    BsbState* pState = (BsbState*)pArg;
    BsbWeightTable table;
    s32 row;
    f32 weight = pObj->pFade->weight;

    if (weight > 1.0f) {
        weight = 1.0f;
    } else if (weight < 0.0f) {
        weight = 0.0f;
    }

    if (pState->mUnk04 == 2) {
        row = 0;
    } else if (pState->mUnk04 == 3) {
        row = 1;
    } else if (pState->mUnk04 == 1) {
        row = 2;
    } else {
        pState->mUnk10 = 0.0f;
        return;
    }

    *(BsbWeightTable*)&table = *(BsbWeightTable*)lbl_8038CDE8;
    f32 t = 4.0f * weight;
    pState->mUnk10 = fn_801BEB1C(BsbInterp(table.v[row], t));
}

extern "C" void fn_8026C1B4(void* pObj_, void* pArg) {
    BsbC0B4Obj* pObj = (BsbC0B4Obj*)pObj_;
    BsbState* pState = (BsbState*)pArg;
    BsbWeightTable table;
    f32 out[4];
    f32 weight = pObj->pFade->weight;

    if (weight > 1.0f) {
        weight = 1.0f;
    } else if (weight < 0.0f) {
        weight = 0.0f;
    }

    s32 n = 0;
    *(BsbWeightTable*)&table = *(BsbWeightTable*)lbl_8038CDE8;
    f32 t = 4.0f * weight;

    for (; n < 4; n++) {
        out[n] = BsbInterp(table.v[4 + n], t);
    }

    f32 value = fn_801BEB1C(100.0f);
    s32 idx = 0;
    f32 sum = 0.0f;

    for (s32 i = 0; i < 4; i++) {
        sum += out[i];
        if (value <= sum) {
            break;
        }
        idx = i + 1;
    }
    if (idx >= 4) {
        idx = 0;
    }
    pState->mUnk04 = idx;
}

extern "C" void fn_8026C0B4(void* pObj_, void* pState_) {
    BsbC0B4Obj* pObj = (BsbC0B4Obj*)pObj_;
    BsbState* pState = (BsbState*)pState_;
    f32 weight = pObj->pFade->weight;
    BsbCounter* pCounter = pObj->pTable->pCounter;

    if (weight > 1.0f) {
        weight = 1.0f;
    } else if (weight < 0.0f) {
        weight = 0.0f;
    }

    s32 count = pCounter->count;
    f32 value = fn_801BEB1C(1.0f);
    f32 limit;

    if ((u32)count <= 1) {
        limit = 0.4f * (1.0f - weight) + 0.5f;
    } else {
        limit = (f32)count / 4.0f;
    }

    if (value <= limit) {
        pState->mUnk08 = 1;
        return;
    }
    if (fn_801BEBC0(2) == 0) {
        pState->mUnk08 = 0;
        return;
    }
    pState->mUnk08 = 2;
}

/**
 * @brief Ends the action of an object once the fade of its model has run out
 *
 * @param pObj Object stepping through the action
 * @param pState Action state of the object
 * @return Whether the action ended
 */
extern "C" s32 fn_8026BF88(Unk803C5F58* pObj, BsbState* pState) {
    f32 weight = pObj->mpUnk04->mUnk18;

    if (weight > 1.0f) {
        weight = 1.0f;
    } else if (weight < 0.0f) {
        weight = 0.0f;
    }

    s32 span = (s32)(weight * lbl_804BE288 + lbl_804BE28C);
    s32 diff = pObj->mUnk74 - span;
    f32 ratio = (f32)diff / (f32)span;

    if (ratio > 1.0f) {
        ratio = 1.0f;
    } else if (ratio < 0.0f) {
        ratio = 0.0f;
    }

    f32 threshold = ratio;
    threshold *= 0.9f;

    if (fn_801BEB1C(1.0f) <= threshold) {
        pState->mUnk00 = 0.3f;
        pState->mUnk04 = 0;
        pState->mUnk08 = 1;
        pObj->mUnk3D = 1;
        return 1;
    }
    return 0;
}

extern "C" bool fn_8026BDC8(BsbBDC8Obj* pObj, s32 arg1, BsbBDC8Arg2* arg2) {
    bool flag = (arg2->field_4 - 1) == 0;
    f32 f4 = pObj->pAnim->weight;
    if (f4 > 1.0f) {
        f4 = 1.0f;
    } else if (f4 < 0.0f) {
        f4 = 0.0f;
    }
    f32 t = (f32)pObj->field_78 / ((40.0f * f4) + 20.0f);
    f32 f3 = 1.0f - t;
    if (f3 > 1.0f) {
        f3 = 1.0f;
    } else if (f3 < 0.0f) {
        f3 = 0.0f;
    }
    f32 f5 = pObj->pAnim->weight;
    if (f5 > 1.0f) {
        f5 = 1.0f;
    } else if (f5 < 0.0f) {
        f5 = 0.0f;
    }

    f32 f31;
    if (flag) {
        u8* pEnd = pObj->field_4C + (pObj->field_54 + pObj->field_50);
        f32 ratio = 1.0f;
        if (pEnd != NULL) {
            ratio = (f32)pObj->field_50 / (f32)(s32)pEnd;
        }
        f32 prod = ratio * (f3 * (0.5f + f5));
        f31 = 100.0f * prod;
    } else if (arg1 != 0) {
        f31 = 50.0f * (1.0f - f3 * f5);
    } else {
        f31 = 60.0f * (f3 * f5);
    }

    if (f31 > 100.0f) {
        f31 = 100.0f;
    } else if (f31 < 0.0f) {
        f31 = 0.0f;
    }
    return fn_801BEB1C(100.0f) < f31;
}

/**
 * @brief Tests whether the pose of the field stays inside the controller's box
 *
 * @param pObj Object stepping through the action
 * @return 1 when the pose is inside the box, 0 when it left it or no try is left
 */
extern "C" s32 fn_8026BCDC(Unk803C5F58* pObj) DECOMP_DONT_INLINE {
    const RPBsbFieldData* pData = pObj->mpUnk48->mpData;
    RPBsbField* pField = pObj->mpUnk48;
    MotionObj* pMotion = pObj->mpUnk44;
    s32 i = 0;

    while (i < lbl_804BE2D8) {
        pField->VF_18(lbl_804BE2DC);
        if (fn_802685B0(pMotion, pField) != 0) {
            return 1;
        }
        Vec v[2];
        fn_80254AD0(&v[0], pData);
        v[1] = v[0];
        if (v[1].x + v[1].z < 2.0f * lbl_804BE2E0) {
            return 0;
        }
        i++;
    }
    return 0;
}

extern "C" void fn_8026BA9C(BsbBA9CObj* pObj, s32 arg1) {
    f32 probs[5];
    f32 f31 = pObj->pAnim->weight;

    if (f31 > 1.0f) {
        f31 = 1.0f;
    } else if (f31 < 0.0f) {
        f31 = 0.0f;
    }
    f32 f4 = pObj->pAnim->weight;
    if (f4 > 1.0f) {
        f4 = 1.0f;
    } else if (f4 < 0.0f) {
        f4 = 0.0f;
    }
    f32 f30 = 1.0f - ((f32)pObj->field_0x78 / ((40.0f * f4) + 20.0f));
    if (f30 > 1.0f) {
        f30 = 1.0f;
    } else if (f30 < 0.0f) {
        f30 = 0.0f;
    }

    s32 sub = pObj->field_44->field_0x180;
    s32 diff = fn_802656BC(sub, pObj->field_0x34) - fn_802656BC(sub, pObj->field_0x34 ^ 1);
    if (diff < 0) {
        diff = 0;
    } else if (diff > 4) {
        diff = 4;
    }

    *(BsbProbTable*)probs = lbl_8038CE88;

    f32 f29 = probs[diff];
    f29 += fn_801BEB1C(lbl_804BE254);
    if (f29 > 1.0f) {
        f29 = 1.0f;
    } else if (f29 < 0.0f) {
        f29 = 0.0f;
    }

    if (arg1 != 0) {
        f29 += -((f31 * f30) - 1.0f);
        if (f29 > 1.0f) {
            f29 = 1.0f;
        } else if (f29 < 0.0f) {
            f29 = 0.0f;
        }
    }

    f32 x = fn_801BEBC0(2) == 0 ? lbl_804BE24C * f29 : lbl_804BE248 * f29;

    if (fn_8026BA00(pObj) != 0) {
        x *= 0.5f;
    }

    pObj->field_0x84 = x;
}

/**
 * @brief Tells whether the two targets' counters match the pair of states
 *
 * @param pObj Object whose target at 0xC and target at 0x10 are compared
 * @return 1 when the counters match, 0 otherwise
 */
extern "C" s32 fn_8026BA00(BsbBA9CObj* pObj) {
    RPBsbAreaHitTarget* p10 = pObj->mpUnk10;
    s32 v1C = p10->mpUnk50->mUnk1C;
    u8 f5_10 = p10->mUnkF5;
    s32 v20 = p10->mpUnk50->mUnk20;

    if (pObj->mpUnkC->mUnkF5 != 0) {
        if (f5_10 != 0) {
            if (v20 == 2 && v1C == 2) {
                return 1;
            }
        } else if (v20 == 2 && v1C == 3) {
            return 1;
        }
    } else if (p10->mUnkF5 != 0) {
        if (v20 == 0 && v1C == 3) {
            return 1;
        }
    } else if (v20 == 0 && v1C == 2) {
        return 1;
    }
    return 0;
}

/**
 * @brief Adds one to the counters the step and its value select
 *
 * @param pCount Counter block
 * @param pState State of the step
 */
// TODO(fork): 99.38% registers: only register colours of the middle block differ.
extern "C" void fn_8026B900(BsbCountBlock* pCount, BsbState* pState) {
    f32 value;
    s32 kind;
    s32 index;

    switch (pState->mUnk08) {
    case 2:
        pCount->mUnk4C[0]++;
        break;
    case 1:
        pCount->mUnk4C[1]++;
        break;
    case 0:
        pCount->mUnk4C[2]++;
        break;
    }

    value = pState->mUnk00;
    if (value < 0.3f) {
        index = 3;
    } else if (value < 0.7f) {
        index = 4;
    } else {
        index = 5;
    }
    kind = pState->mUnk04;
    pCount->mUnk4C[index]++;

    switch (kind) {
    case 0:
        pCount->mUnk64[0]++;
        return;
    case 1:
        pCount->mUnk64[1]++;
        return;
    case 2:
        pCount->mUnk64[2]++;
        return;
    case 3:
        pCount->mUnk64[3]++;
        return;
    }
}

/**
 * @brief Fills the action state of an object from its index
 *
 * @param pState State to fill
 * @param arg1 Action index
 */
extern "C" void fn_8026B790(BsbState* pState, BsbCountBlock* pCount) {
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;

    pState->mUnk00 = 0.0f;
    pState->mUnk04 = 0;
    pState->mUnk08 = 1;
    pState->mUnk0C = 0;
    pState->mUnk0D = 0;
    pState->mUnk0E = 0;
    pState->mUnk10 = 0.0f;
    temp_r3 = fn_8026B250(pCount, 0, 3);
    switch (temp_r3) {
    case 0:
        pState->mUnk08 = 2;
        break;
    case 1:
        pState->mUnk08 = 1;
        break;
    case 2:
        pState->mUnk08 = 0;
        break;
    }
    temp_r3_2 = fn_8026B250(pCount, 3, 3);
    switch (temp_r3_2) {
    case 3:
        pState->mUnk00 = 0.0f;
        break;
    case 4:
        pState->mUnk00 = 0.5f;
        break;
    case 5:
        pState->mUnk00 = 1.0f;
        break;
    }
    temp_r3_3 = fn_8026B250(pCount, 6, 4);
    switch (temp_r3_3) {
    case 6:
        pState->mUnk04 = 0;
        return;
    case 7:
        pState->mUnk04 = 1;
        return;
    case 8:
        pState->mUnk04 = 2;
        return;
    case 9:
        pState->mUnk04 = 3;
        return;
    }
}

/**
 * @brief Picks one of a run of counters in proportion to their values
 *
 * @param pCount Counter block
 * @param start First counter index
 * @param count Number of counters
 * @return Selected counter index
 */
extern "C" s32 fn_8026B250(BsbCountBlock* pCount, s32 start, s32 count) {
    s32 sum = 0;
    f32 weights[6];

    for (s32 i = start; i < start + count; i++) {
        sum += pCount->mUnk4C[i];
    }

    if (sum == 0) {
        for (s32 i = 0; i < count; i++) {
            weights[i] = 1.0f / (f32)count;
        }
    } else {
        for (s32 i = 0; i < count; i++) {
            weights[i] = (f32)pCount->mUnk4C[i] / (f32)sum;
        }
    }

    f32 value = fn_801BEB1C(1.0f);
    f32 cumulative = 0.0f;
    for (s32 i = 0; i < count - 1; i++) {
        cumulative += weights[i];
        if (value < cumulative) {
            break;
        }
        start++;
    }

    return start;
}

/**
 * @brief Updates the action state of an object for one frame
 *
 * @param pObj Object to update
 * @param f Frame delta
 */
extern "C" void fn_8026AD3C(Unk803C5F58* pObj, f32 f) {
    Unk803C5F58Obj10* p10 = pObj->mpUnk10;
    RPBsbField* pField = pObj->mpUnk14;

    switch (pObj->mUnk2C) {
    case 0:
        pObj->mUnk7C = 99.9f;
        break;
    case 1: {
        pObj->mUnk7C = 99.9f;
        if (p10->mUnk485 != 0) {
            BsbState* pOther = &p10->mpUnk50->mState;

            fn_802539B8(pObj->mpUnk48, pField);
            if (fn_8026BDC8((BsbBDC8Obj*)pObj, fn_8026BCDC(pObj),
                            (BsbBDC8Arg2*)pOther)) {
                pObj->mUnk2C = 0;
            } else {
                BsbState state;
                BsbState temp;
                Vec dir;

                fn_80253060(&dir, pField->mpData);
                pObj->mUnk40 = lbl_804BE290 / PSVECMag(&dir) - lbl_804BE294;
                pObj->mUnk40 = pObj->mUnk40 +
                               (fn_801BEB1C(2.0f * lbl_804BE298) -
                                lbl_804BE298 - 1.0f);

                state.mUnk00 = 0.0f;
                state.mUnk04 = 0;
                state.mUnk08 = 1;
                state.mUnk0C = 0;
                state.mUnk0D = 0;
                state.mUnk0E = 0;
                state.mUnk10 = 0.0f;
                fn_8026B790(&temp, (BsbCountBlock*)pObj);
                state = temp;

                s32 matches = 0;
                if (pOther->mUnk08 == state.mUnk08) {
                    matches++;
                }
                if (pOther->mUnk04 == state.mUnk04) {
                    matches++;
                }

                s32 otherBucket;
                if (pOther->mUnk00 < 0.3f) {
                    otherBucket = 3;
                } else if (pOther->mUnk00 < 0.7f) {
                    otherBucket = 4;
                } else {
                    otherBucket = 5;
                }

                s32 stateBucket;
                if (state.mUnk00 < 0.3f) {
                    stateBucket = 3;
                } else if (state.mUnk00 < 0.7f) {
                    stateBucket = 4;
                } else {
                    stateBucket = 5;
                }
                if (otherBucket == stateBucket) {
                    matches++;
                }

                f32 weight = pObj->mpUnk04->mUnk18;
                if (weight > 1.0f) {
                    weight = 1.0f;
                } else if (weight < 0.0f) {
                    weight = 0.0f;
                }
                f32 weight2 = pObj->mpUnk04->mUnk18;
                if (weight2 > 1.0f) {
                    weight2 = 1.0f;
                } else if (weight2 < 0.0f) {
                    weight2 = 0.0f;
                }
                f32 ratio = 1.0f -
                            (f32)pObj->mUnk78 / (40.0f * weight2 + 20.0f);
                if (ratio > 1.0f) {
                    ratio = 1.0f;
                } else if (ratio < 0.0f) {
                    ratio = 0.0f;
                }
                f32 factor = 0.5f * ((f32)matches / 3.0f) + 0.5f;
                f32 chance = factor * (60.0f * (ratio * weight) + 40.0f);
                if (chance > 100.0f) {
                    chance = 100.0f;
                } else if (chance < 0.0f) {
                    chance = 0.0f;
                }

                if (!(fn_801BEB1C(100.0f) <= chance)) {
                    f32 w = pObj->mpUnk04->mUnk18;
                    if (w > 1.0f) {
                        w = 1.0f;
                    } else if (w < 0.0f) {
                        w = 0.0f;
                    }
                    f32 w2 = pObj->mpUnk04->mUnk18;
                    if (w2 > 1.0f) {
                        w2 = 1.0f;
                    } else if (w2 < 0.0f) {
                        w2 = 0.0f;
                    }
                    f32 r = 1.0f -
                            (f32)pObj->mUnk78 / (40.0f * w2 + 20.0f);
                    if (r > 1.0f) {
                        r = 1.0f;
                    } else if (r < 0.0f) {
                        r = 0.0f;
                    }
                    f32 value = lbl_804BE258 * (1.0f - r * w) + 1.0f;
                    value = fn_801BEB1C(1.0f) < 0.5f ? value : -1.0f * value;
                    if (fn_8026BA00((BsbBA9CObj*)pObj) != 0) {
                        value *= 0.5f;
                    }
                    pObj->mUnk40 += value;
                    lbl_804BF7F0 = value;
                    fn_8026BA9C((BsbBA9CObj*)pObj, 1);
                } else {
                    fn_8026BA9C((BsbBA9CObj*)pObj, 0);
                    lbl_804BF7F0 = 0.0f;
                }
                pObj->mUnk2C++;
            }
            fn_8026B900((BsbCountBlock*)pObj, pOther);
        }
        break;
    }
    case 2:
        pObj->mUnk2C++;
        break;
    case 3: {
        pObj->mUnk7C = 99.9f;
        pObj->mUnk40 = pObj->mUnk40 - f;
        if (pObj->mUnk40 < 0.0f) {
            f32 value = -1.0f * pObj->mUnk40;
            if (value > 0.9f) {
                value = 0.9f;
            } else if (value < 0.0f) {
                value = 0.0f;
            }
            pObj->mUnk7C = value;
            pObj->mUnk78++;
            pObj->mUnk2C++;
        }
        break;
    }
    case 4:
        pObj->mUnk2C = 0;
        break;
    }
}

// TODO(fork): 98.39% registers: scratch register colours of the index and interpolation differ.
extern "C" void fn_8026AA3C(void* pObj) {
    u8* pSelf = (u8*)pObj;
    UnkAA3CInner* pInner = *(UnkAA3CInner**)(pSelf + 0x14);
    BsbMtxFlat mtx;
    f32 arr[40];
    f32 f30;
    f32 f31;
    f32 f4;
    f32 f5;
    f32 f3;
    f32 f2;
    s32 j;
    s32 i;
    f32 zero = 0.0f;
    f32 negOne = -1.0f;

    mtx.m2 = zero;
    mtx.m15 = negOne;
    mtx.m1 = zero;
    mtx.m0 = zero;
    mtx.m5 = zero;
    mtx.m4 = zero;
    mtx.m3 = zero;
    mtx.m8 = zero;
    mtx.m7 = zero;
    mtx.m6 = zero;
    mtx.m11 = zero;
    mtx.m10 = zero;
    mtx.m9 = zero;
    mtx.m14 = zero;
    mtx.m13 = zero;
    mtx.m12 = zero;

    if (pInner == NULL) {
        return;
    }
    switch (*(s32*)(pSelf + 0x2C)) {
    case 1:
        if (((UnkAA3C*)pObj)->v5C((void*)(pSelf + 0x18)) == 0) {
            f32 f0;
            f32 x;
            f32 prod;

            fn_8026C1B4(pObj, pSelf + 0x18);
            f31 = *(f32*)(*(u32*)(pSelf + 0x4) + 0x18);
            if (f31 > 1.0f) {
                f31 = 1.0f;
            } else if (f31 < 0.0f) {
                f31 = 0.0f;
            }
            f30 = 0.0f;
            prod = f31 * lbl_804BE274;
            f4 = f30 + fn_801BEB1C(prod - f30);
            f0 = 1.0f;
            switch (*(s32*)(pSelf + 0x1C)) {
            case 1:
                *(BigA0*)arr = *(BigA0*)lbl_8038CDE8;
                x = 4.0f * f31;
                i = (s32)x;
                j = i;
                f5 = 0.0f;
                if (i < 4) {
                    j = i + 1;
                    f5 = x - (f32)i;
                }
                f3 = arr[15 + i];
                f2 = arr[15 + j];
                f0 = 0.01f * (f5 * (f2 - f3) + f3) + 1.0f;
                break;
            }
            f4 = f4 * f0;
            *(f32*)(pSelf + 0x18) = f4;
            fn_8026C0B4(pObj, pSelf + 0x18);
            fn_8026C3A0(pObj, pSelf + 0x18);
        }
        mtx = ((UnkAA3C*)pObj)->v50((void*)(pSelf + 0x18));
        *(u8*)(pSelf + 0x3C) = 1;
        ((UnkAA3CInner*)pInner)->v14();
        fn_80253EB4(pInner);
        fn_80253BBC(pInner);
        fn_80253D34(pInner, &mtx);
        void* pField = *(void**)(pSelf + 0x8);
        *(u32*)((u8*)pField + 0x54) = (u32)pInner;
        fn_802699BC(pField, *(u8*)(pSelf + 0x26));
        *(s32*)(pSelf + 0x14) = 0;
        *(f32*)(pSelf + 0x40) = 0.0f;
        *(s32*)(pSelf + 0x74) = *(s32*)(pSelf + 0x74) + 1;
        *(s32*)(pSelf + 0x2C) = 0;
        break;
    case 0:
        break;
    default:
        break;
    }
}

// TODO(fork): 91.10% registers: prologue load scheduling and FPR allocation differ.
extern "C" void fn_8026A7CC(void* pOut, void*, u8* pIn) {
    Mtx34 mtx;
    Vec dir;
    Vec axis;
    Vec jit;
    Vec tmp;
    Vec out;
    f32 f31 = lbl_804BE268 * *(f32*)pIn + lbl_804BE264;
    u8 rot = pIn[0xC];
    u8 mirror = pIn[0xD];
    u8 flag = pIn[0xE];

    Vec* pDir;
    pDir = (Vec*)&sVec7584;
    if (flag != 0) {
        pDir = (Vec*)&sVec759C;
    }
    dir.x = pDir->x;
    pDir = (Vec*)&sVec7584;
    if (flag != 0) {
        pDir = (Vec*)&sVec759C;
    }
    dir.y = pDir->y;
    pDir = (Vec*)&sVec7584;
    if (flag != 0) {
        pDir = (Vec*)&sVec759C;
    }
    dir.z = pDir->z;
    dir.y = dir.y - lbl_804BE26C * *(f32*)pIn;
    axis = *(Vec*)&sVec75CC;
    if (mirror != 0) {
        f32 t = dir.x;
        dir.x = dir.z;
        axis.y *= -1.0f;
        dir.z = t;
    }
    fn_801BEB18(mtx);
    if (rot != 0) {
        fn_801BEB00(mtx, 0.0f, -lbl_804BE270, 0.0f);
    } else {
        fn_801BEB00(mtx, 0.0f, lbl_804BE270, 0.0f);
    }
    fn_801BEC50(&tmp, mtx, &dir);
    dir = tmp;
    jit.x = 0.0f;
    jit.y = 0.0f;
    jit.z = 0.0f;
    jit.x = fn_801BEB1C(lbl_804BE27C) - 0.5f * lbl_804BE27C;
    jit.y = fn_801BEB1C(lbl_804BE280) - 0.5f * lbl_804BE280;
    jit.z = fn_801BEB1C(lbl_804BE284) - 0.5f * lbl_804BE284;
    dir.x -= jit.x;
    dir.y -= jit.y;
    dir.z -= jit.z;
    ((BsbBallMove*)pOut)->Clear();
    fn_801BF32C(&out, &dir, f31);
    *(f32*)((u8*)pOut + 0x00) = out.x;
    *(f32*)((u8*)pOut + 0x04) = out.y;
    *(f32*)((u8*)pOut + 0x08) = out.z;
    *(f32*)((u8*)pOut + 0x0C) = axis.x;
    *(f32*)((u8*)pOut + 0x10) = axis.y;
    *(f32*)((u8*)pOut + 0x14) = axis.z;
}

/**
 * @brief Works out how the ball moves after the action in the specified state
 *
 * @param[out] pOut Movement
 * @param pState State of the action
 */
extern "C" void fn_8026A350(BsbBallMove* pOut, void*, const BsbState* pState) {
    Mtx34 mtx;
    Vec dir;
    Vec offset;
    Vec axis;
    Vec jitter;
    Vec tmp1;
    Vec tmp2;
    Vec tmp3;
    Vec out;

    f32 t = pState->mUnk00;
    s32 idx = pState->mUnk04;
    s32 ang = pState->mUnk08;
    u8 mirror = pState->mUnk0D;
    u8 flag = pState->mUnk0E;

    static RPUtlVec3 sAxes[4][2] = {
        RPUtlVec3(1.0f, 0.0f, -1.0f),
        RPUtlVec3(2.0f, 0.0f, -2.0f),
        RPUtlVec3(-0.1f, 0.0f, 0.1f),
        RPUtlVec3(-0.1f, 0.0f, 0.1f),
        RPUtlVec3(1.0f, 0.8f, -1.0f),
        RPUtlVec3(1.0f, 1.0f, -1.0f),
        RPUtlVec3(1.0f, -0.8f, -1.0f),
        RPUtlVec3(1.0f, -1.0f, -1.0f),
    };

    f32 power = BsbLerp(sPower5EE8[idx], t);

    dir = *(Vec*)&sVec7584;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    dir.y = BsbLerp(sRise5F38[idx], t);
    if (flag != 0) {
        fn_801BF1CC(&tmp1, &sVec759C, &sVec7584);
        offset = tmp1;
    }
    dir.x += offset.x;
    dir.y += offset.y;
    dir.z += offset.z;
    PSVECNormalize(&dir, &dir);

    if (mirror != 0) {
        if (ang == 0) {
            ang = 2;
        } else if (ang == 2) {
            ang = 0;
        }
    }
    f32 turn = sTurn5F08[idx][ang];
    fn_801BEB18(mtx);
    fn_801BEB00(mtx, 0.0f, turn, 0.0f);
    fn_801BEC50(&tmp2, mtx, &dir);
    dir = tmp2;

    fn_8025C0AC(&tmp3, &sAxes[idx][0], &sAxes[idx][1], t);
    axis = tmp3;
    if (mirror != 0) {
        axis.y *= -1.0f;
        f32 x = dir.x;
        dir.x = dir.z;
        dir.z = x;
    }

    jitter.x = 0.0f;
    jitter.y = 0.0f;
    jitter.z = 0.0f;
    jitter.x = fn_801BEB1C(lbl_804BE2E4) - 0.5f * lbl_804BE2E4;
    jitter.y = fn_801BEB1C(lbl_804BE2E8) - 0.5f * lbl_804BE2E8;
    jitter.z = fn_801BEB1C(lbl_804BE2EC) - 0.5f * lbl_804BE2EC;
    dir.x -= jitter.x;
    dir.y -= jitter.y;
    dir.z -= jitter.z;

    pOut->Clear();
    fn_801BF32C(&out, &dir, power);
    pOut->unk00 = out;
    pOut->unk0C = axis;
}

// TODO(fork): 95.63% scheduling: the top block load and store order differs.
extern "C" void fn_8026A19C(void* pOut, void*, u8* pIn, f32) {
    Vec off;
    Vec v;
    Vec axis;
    Vec tmp;
    Vec out;
    u8 flag = pIn[0xE];

    off.x = 0.0f;
    off.y = 0.0f;
    off.z = 0.0f;
    v = *(Vec*)&sVec7584;
    v.y = 0.0f;
    u8 mirror = pIn[0xD];
    f32 scale = 3.28f;
    if (flag) {
        fn_801BF1CC(&tmp, (Vec*)&sVec759C, (Vec*)&sVec7584);
        off = tmp;
    }
    v.x += off.x;
    v.y += off.y;
    v.z += off.z;
    PSVECNormalize(&v, &v);
    axis.x = 1.2f;
    axis.y = 0.0f;
    axis.z = -1.2f;
    if (mirror != 0) {
        axis.y *= -1.0f;
        f32 t = v.x;
        v.x = v.z;
        v.z = t;
    }
    f32 zero = 0.0f;
    f32 negOne = -1.0f;
    *(f32*)((u8*)pOut + 0x08) = zero;
    *(f32*)((u8*)pOut + 0x3C) = negOne;
    *(f32*)((u8*)pOut + 0x04) = zero;
    *(f32*)((u8*)pOut + 0x00) = zero;
    *(f32*)((u8*)pOut + 0x14) = zero;
    *(f32*)((u8*)pOut + 0x10) = zero;
    *(f32*)((u8*)pOut + 0x0C) = zero;
    *(f32*)((u8*)pOut + 0x20) = zero;
    *(f32*)((u8*)pOut + 0x1C) = zero;
    *(f32*)((u8*)pOut + 0x18) = zero;
    *(f32*)((u8*)pOut + 0x2C) = zero;
    *(f32*)((u8*)pOut + 0x28) = zero;
    *(f32*)((u8*)pOut + 0x24) = zero;
    *(f32*)((u8*)pOut + 0x38) = zero;
    *(f32*)((u8*)pOut + 0x34) = zero;
    *(f32*)((u8*)pOut + 0x30) = zero;
    fn_801BF32C(&out, &v, scale);
    *(f32*)((u8*)pOut + 0x00) = out.x;
    *(f32*)((u8*)pOut + 0x04) = out.y;
    *(f32*)((u8*)pOut + 0x08) = out.z;
    *(f32*)((u8*)pOut + 0x0C) = axis.x;
    *(f32*)((u8*)pOut + 0x10) = axis.y;
    *(f32*)((u8*)pOut + 0x14) = axis.z;
}
