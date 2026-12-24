#include <Pack/types_pack.h>
#include <Pack/RPSports/RPBoxScene/RPBoxGlove.h>
#include <Pack/RPSports/RPBoxScene/RPBoxState.h>
#include <Pack/RPUtility/RPUtlDohMath.h>
#include <nw4r/math.h>
#include <revolution/MTX/mtx.h>
#include <revolution/MTX/vec.h>

// Extern Functions
extern "C" void fn_801BA284(void* pObj, void* pIn, f32 a, f32 b, f32 c);
extern "C" void fn_802E4538(void* pObj, u16 value);

/**
 * @brief Scene settings reached through the global
 *
 * TODO(fork): placeholder name; only the fields this unit reads are known.
 */
struct Unk804BF958 {
    u8 pad00[0xAC];           // at 0x00
    void* unkAC;              // at 0xAC
    u8 padB0[0xB4 - 0xB0];    // at 0xB0
    RPBoxBallHitSource* unkB4; // at 0xB4
    u8 padB8[0xFC - 0xB8];    // at 0xB8
    u32 unkFC;                // at 0xFC
};
extern "C" Unk804BF958* lbl_804BF958;

/**
 * @brief Body constants in the neighbouring unit's data
 */
struct UnkBoxBodyData {
    u8 unk00[0x228];       // at 0x000
    UnkBoxPhys mHead;      // at 0x228
    Vec mHeadUnk248;       // at 0x248
    Vec mHeadUnk254;       // at 0x254
    Vec mTorsoUnk260;      // at 0x260
    Vec mTorsoUnk26C;      // at 0x26C
    UnkBoxPhys mTorso;     // at 0x278
};
extern "C" UnkBoxBodyData lbl_8038FBC8;

extern "C" f32 lbl_804BDC2C;
extern "C" f32 lbl_804BDC30;

extern "C" void fn_802D558C(RPBoxTorso* pThis) DECOMP_DONT_INLINE;
extern "C" void fn_802D5B3C(RPBoxTorso* pThis) DECOMP_DONT_INLINE;
extern "C" void fn_802D8848(RPBoxBodyPart* pThis,
                            const Mtx pMtx) DECOMP_DONT_INLINE;
extern "C" void fn_802D8C94(RPBoxBodyPart* pThis, const Mtx pMtx, f32 a,
                            f32 b) DECOMP_DONT_INLINE;
extern "C" void fn_802D8CE4(RPBoxBodyPart* pThis) DECOMP_DONT_INLINE;
extern "C" f32 fn_802D976C();
extern "C" f32 fn_802D9790();
extern "C" s32 fn_802D98BC(const void* pObj, s32 arg) DECOMP_DONT_INLINE;
extern "C" void fn_802FC7F8(void* pObj);
extern "C" void fn_802FCA2C(void* pObj);
extern "C" void fn_802FCA7C(nw4r::math::MTX34* pMtx,
                            const nw4r::math::MTX34* pParent, f32 maxTilt,
                            f32 maxTwist);
extern "C" void fn_801B9EC0(RPBoxBallBody* pBody,
                            const nw4r::math::VEC3& rForce,
                            const nw4r::math::VEC3& rPos, f32 a, f32 b, f32 c,
                            f32 d, f32 e);
extern "C" void fn_801C116C(RPBoxRope* pRope, const nw4r::math::MTX34* pMtx);
extern "C" void fn_801C1220(void* pObj, u8 idx, nw4r::math::VEC3* pVec,
                            f32 value);
extern "C" void fn_801BA6B0(void* pObj, f32 a, f32 b, f32 c, f32 mass);
extern "C" RPBoxBallUnk64* fn_802FD228(RPBoxBallUnk64* pObj,
                                       RPBoxBallBody* pBodyA,
                                       RPBoxBallBody* pBodyB);
extern "C" bool fn_802F8ED4(void* pObj, nw4r::math::VEC3* pPos);
extern "C" const f32 lbl_8038FBD4[];
extern "C" const f32 lbl_8038FBE8[];
extern "C" u8 lbl_803C1720[];
struct UnkBoxAttack;
extern "C" void fn_801BA41C(RPBoxBallBody* pBody,
                            const nw4r::math::VEC3& rPos,
                            const nw4r::math::VEC3& rForce, f32 a, f32 b);
extern "C" f32 fn_802FD2B8(void* pObj);
extern "C" bool fn_803057C0(UnkBoxStrength* pStrength, f32 a, f32 b);
extern "C" BOOL fn_802CB9C4(void* pObj);
extern "C" void fn_80302AFC(UnkBoxRoot* pRoot, nw4r::math::VEC3* pPos,
                            nw4r::math::VEC3* pVec, f32 a, f32 b, f32 c);
extern "C" s8 lbl_804C4E0C[2];
extern "C" BOOL fn_802E5AAC(void* pObj);
//! One curve of the unit and the destructor record after it
struct UnkBoxCurveSlot {
    RPBoxBallCurve mCurve; // at 0x0
    char unk1C[0x28 - 0x1C]; // at 0x1C
};
//! Curves: head nod, lean forward, lean back, twist, sway
extern "C" const UnkBoxCurveSlot lbl_804A96EC[5];
struct Unk802D7184;
extern "C" void fn_802D7184(Unk802D7184* pObj,
                            void* pArg) DECOMP_DONT_INLINE;
extern "C" void* fn_801C1314(void* pObj, s32 num);
extern "C" RPBoxTorsoUnk370* fn_803000BC(RPBoxTorsoUnk370* pObj);

static inline f32 Remap(f32 value, f32 lo, f32 hi);

/**
 * @brief Stores one axis of a vector into one column of a matrix
 */
static inline void SetMtxAxis(nw4r::math::MTX34* pMtx,
                              const nw4r::math::VEC3* pVec, int axis) {
    if (pVec != NULL) {
        pMtx->m[0][axis] = pVec->x;
        pMtx->m[1][axis] = pVec->y;
        pMtx->m[2][axis] = pVec->z;
    }
}

//! Reads one local axis (or the translation) of a matrix
static inline void GetColumn(const nw4r::math::MTX34& rMtx, int column,
                             nw4r::math::VEC3* pOut) {
    if (pOut != NULL) {
        pOut->x = rMtx.m[0][column];
        pOut->y = rMtx.m[1][column];
        pOut->z = rMtx.m[2][column];
    }
}

/**
 * @brief Moves a vector towards another one by a ratio
 */
inline void BlendVec(nw4r::math::VEC3* pOut, const nw4r::math::VEC3& rA,
                     const nw4r::math::VEC3& rB, f32 t) {
    if (0.0f == t) {
        *pOut = rA;
    } else if (1.0f == t) {
        *pOut = rB;
    } else {
        pOut->x = rA.x + t * (rB.x - rA.x);
        pOut->y = rA.y + t * (rB.y - rA.y);
        pOut->z = rA.z + t * (rB.z - rA.z);
    }
}

/**
 * @brief Does nothing
 */
extern "C" void fn_802D6190() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_802D72A8() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_802D8FF8() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_802D984C() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_802DA27C() {}

/**
 * @brief Forwards an object to fn_801BA284
 */
struct Unk802D8840 {
    u8 pad00[0x140]; // at 0x00
    void* unk140;    // at 0x140
};
extern "C" void fn_802D8840(Unk802D8840* pObj, void* pIn, f32 a, f32 b, f32 c) {
    fn_801BA284(pObj->unk140, pIn, a, b, c);
}

/**
 * @brief Returns the float at 0x138
 */
struct Unk802D97B0 {
    u8 pad00[0x138]; // at 0x00
    f32 unk138;     // at 0x138
};
extern "C" f32 fn_802D97B0(Unk802D97B0* pObj) {
    return pObj->unk138;
}

/**
 * @brief Forwards an object to fn_802E4538
 */
struct Unk802DA280 {
    u8 pad00[0xB8]; // at 0x00
    void* unkB8;    // at 0xB8
};
extern "C" void fn_802DA280(Unk802DA280* pObj, u16 value) {
    fn_802E4538(pObj->unkB8, value);
}

/**
 * @brief Clears the value at 0x138
 */
struct Unk802D8C18 {
    u8 pad00[0x138]; // at 0x00
    u32 unk138;     // at 0x138
};
extern "C" void fn_802D8C18(Unk802D8C18* pObj) {
    pObj->unk138 = 0;
}

/**
 * @brief Tests whether bit 8 of the flags at 0x1E is clear
 */
struct Unk802D97B8 {
    u8 pad00[0x1E]; // at 0x00
    u16 unk1E;      // at 0x1E
};
extern "C" bool fn_802D97B8(Unk802D97B8* pObj) {
    return !(pObj->unk1E & 0x100);
}

/**
 * @brief Tests whether the global's field at 0xFC is one
 */
extern "C" bool fn_802D9818() {
    return lbl_804BF958->unkFC == 1;
}

/**
 * @brief Adds a scaled value to a field of a sub-object
 */
struct Unk802D61FCSub {
    f32 unk00;      // at 0x00
    u8 pad04[0x8C]; // at 0x04
    f32 unk90;      // at 0x90
};
struct Unk802D61FC {
    u8 pad00[0x4F4];        // at 0x00
    Unk802D61FCSub* unk4F4; // at 0x4F4
};
extern "C" void fn_802D61FC(Unk802D61FC* pObj, f32 value) {
    Unk802D61FCSub* pSub = pObj->unk4F4;
    pSub->unk90 += value * pSub->unk00;
}

/**
 * @brief Clears flags and a field
 */
struct Unk802D6214 {
    u8 pad00[0x44]; // at 0x00
    u32 unk44;      // at 0x44
    u8 pad48[0x13C - 0x48]; // at 0x48
    u32 unk13C;     // at 0x13C
};
extern "C" void fn_802D6214(Unk802D6214* pObj) {
    pObj->unk13C = 0;
    pObj->unk44 &= ~0xC;
    pObj->unk44 &= ~0x20;
}

/**
 * @brief Sets bits in a pair of fields
 */
struct Unk802D7684 {
    u8 pad00[0x138]; // at 0x00
    u32 unk138;      // at 0x138
    u32 unk13C;      // at 0x13C
};
extern "C" void fn_802D7684(Unk802D7684* pObj, u32 value) {
    pObj->unk138 |= value;
    pObj->unk13C |= value;
}

/**
 * @brief Clears a field and calls a virtual function
 */
struct Unk802D7A94Pad {
    u8 pad00[0x5C]; // at 0x00
};
struct Unk802D7A94Sub : Unk802D7A94Pad {
    virtual void V0();
    virtual void V1();
    virtual void V2();
};
struct Unk802D7A94 {
    u8 pad00[0x138];         // at 0x00
    u32 unk138;             // at 0x138
    u8 pad13C[0x270 - 0x13C]; // at 0x13C
    Unk802D7A94Sub* unk270;  // at 0x270
};
extern "C" void fn_802D7A94(Unk802D7A94* pObj) {
    pObj->unk138 = 0;
    pObj->unk270->V2();
}

/**
 * @brief Sets bits in a pair of fields
 */
struct Unk802D8BFC {
    u8 pad00[0x138]; // at 0x00
    u32 unk138;      // at 0x138
    u32 unk13C;      // at 0x13C
};
extern "C" void fn_802D8BFC(Unk802D8BFC* pObj, u32 value) {
    pObj->unk138 |= value;
    pObj->unk13C |= value;
}

/**
 * @brief Clears flags and a field
 */
struct Unk802D8E0C {
    u8 pad00[0x44]; // at 0x00
    u32 unk44;      // at 0x44
    u8 pad48[0x13C - 0x48]; // at 0x48
    u32 unk13C;     // at 0x13C
};
extern "C" void fn_802D8E0C(Unk802D8E0C* pObj) {
    pObj->unk13C = 0;
    pObj->unk44 &= ~0xC;
    pObj->unk44 &= ~0x20;
}

/**
 * @brief Tests a flag bit when the argument is zero
 */
struct Unk802D7594 {
    u8 pad00[0x44]; // at 0x00
    u32 unk44;      // at 0x44
};
extern "C" bool fn_802D7594(Unk802D7594* pObj, s32 arg) {
    switch (arg) {
    case 0:
        return (pObj->unk44 & 0x4) != 0;
    default:
        return false;
    }
}

/**
 * @brief Tests a flag bit when the argument is zero
 */
struct Unk802D87D4 {
    u8 pad00[0x44]; // at 0x00
    u32 unk44;      // at 0x44
};
extern "C" bool fn_802D87D4(Unk802D87D4* pObj, s32 arg) {
    switch (arg) {
    case 0:
        return (pObj->unk44 & 0x4) != 0;
    default:
        return false;
    }
}

/**
 * @brief Clamps a field and sets a value
 */
struct Unk802D8820 {
    u8 pad00[0x28]; // at 0x00
    u32 unk28;      // at 0x28
    u8 pad2C[0x48 - 0x2C]; // at 0x2C
    f32 unk48;      // at 0x48
    u8 pad4C[0x5C - 0x4C]; // at 0x4C
    s32 unk5C;      // at 0x5C
};
extern "C" void fn_802D8820(Unk802D8820* pObj, s32 value, f32 f) {
    if (value <= pObj->unk5C) {
        pObj->unk5C = value;
    }
    pObj->unk28 = 1;
    pObj->unk48 = f;
}

//! Interpolates between two values
static inline f32 Lerp(f32 a, f32 b, f32 t) {
    return a * (1.0f - t) + b * t;
}

/**
 * @brief Interpolates between two constants
 */
extern "C" const f32 lbl_804C4DF0[2];
extern "C" const f32 lbl_804C4DF8[2];
extern "C" f32 fn_802D9790() {
    f32 a = lbl_804C4DF8[0];
    f32 x = lbl_804BDC30;
    return a * (1.0f - x) + lbl_804C4DF0[0] * x;
}

/**
 * @brief Forwards a set of values to fn_802FCE9C
 */
struct Unk802D7A70 {
    u8 pad00[0x18C]; // at 0x00
    f32 unk18C;      // at 0x18C
    f32 unk190;      // at 0x190
    f32 unk194;      // at 0x194
    u8 pad198[0x26C - 0x198]; // at 0x198
    void* unk26C;    // at 0x26C
};
extern "C" void fn_802FCE9C(void* pA, void* pB, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
extern "C" void fn_802D7A70(Unk802D7A70* pObj) {
    fn_802FCE9C(pObj->unk26C, pObj, pObj->unk18C, pObj->unk190, pObj->unk18C, pObj->unk190,
                1.0f, pObj->unk194);
}

/**
 * @brief Interpolates between two constants
 */
extern "C" f32 fn_802D976C() {
    f32 x = lbl_804BDC30;
    return Lerp(lbl_804C4DF8[0], lbl_804C4DF0[1], x);
}

/**
 * @brief Resets a state when the id changes or a flag is set
 */
struct Unk802D87F4 {
    u8 pad00[0x28]; // at 0x00
    s32 unk28;      // at 0x28
    u8 pad2C[0x48 - 0x2C]; // at 0x2C
    f32 unk48;      // at 0x48
    u8 pad4C[0x5C - 0x4C]; // at 0x4C
    s32 unk5C;      // at 0x5C
};
extern "C" void fn_802D87F4(Unk802D87F4* pObj, s32 id, s32 force, f32 value) {
    if (pObj->unk5C == id || force != 0) {
        pObj->unk28 = 0;
        pObj->unk5C = 8;
        pObj->unk48 = value;
    }
}

/**
 * @brief Frees the given object when a positive free flag is set
 */
extern "C" void* fn_802D72AC(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Releases the sub-objects
 */
struct Unk802DA288 {
    u8 pad00[0xB8]; // at 0x00
    void* unkB8;    // at 0xB8
    void* unkBC;    // at 0xBC
};
extern "C" void fn_802E45E0(void* pObj);
extern "C" void fn_802E467C(void* pObj);
extern "C" void fn_802E6A00(void* pObj);
extern "C" void fn_802DA288(Unk802DA288* pObj) {
    fn_802E45E0(pObj->unkB8);
    fn_802E467C(pObj->unkB8);
    fn_802E6A00(pObj->unkBC);
}

/**
 * @brief Tests a flag bit or a condition of the object
 */
struct Unk802D97CC {
    u8 pad00[0x1E]; // at 0x00
    u16 unk1E;      // at 0x1E
};
extern "C" bool fn_802D97CC(const Unk802D97CC* pObj) {
    return (pObj->unk1E & 0x10) != 0 || fn_802D98BC(pObj, 0x1D) != 0;
}

/**
 * @brief Copies a matrix and its third column into a vector
 */
struct Unk802D8338Sub {
    u8 pad00[0x11C]; // at 0x00
    Mtx unk11C;     // at 0x11C
};
struct Unk802D8338 {
    Unk802D8338Sub* unk00; // at 0x00
    u8 pad04[0x1AC - 0x04]; // at 0x04
    Vec unk1AC;     // at 0x1AC
    u8 pad1B8[0x23C - 0x1B8]; // at 0x1B8
    Mtx unk23C;     // at 0x23C
};
extern "C" void fn_802D8338(Unk802D8338* pObj) {
    PSMTXCopy(pObj->unk00->unk11C, pObj->unk23C);
    pObj->unk1AC.x = pObj->unk23C[0][2];
    pObj->unk1AC.y = pObj->unk23C[1][2];
    pObj->unk1AC.z = pObj->unk23C[2][2];
}

/**
 * @brief Calls a virtual function and forwards
 */
extern "C" void fn_802D8C94(RPBoxBodyPart* pThis, const Mtx pMtx, f32 a,
                            f32 b) {
    pThis->unk4C(a, b);
    fn_802D8848(pThis, pMtx);
}

/**
 * @brief Reads a vector and forwards it with constants
 */
extern "C" f32 lbl_804C4E00[2];
struct Unk802D5EB0 {
    u8 pad00[0x140]; // at 0x00
    void* unk140;    // at 0x140
    u8 pad144[0x4F4 - 0x144]; // at 0x144
    void* unk4F4;    // at 0x4F4
};
extern "C" s32 fn_801C0D90(void* pObj, void* pOut);
extern "C" void fn_802D5EB0(Unk802D5EB0* pObj) {
    f32 vec[2];
    if (fn_801C0D90(pObj->unk4F4, vec) != 0) {
        f32 b = lbl_804C4E00[1];
        fn_801BA284(pObj->unk140, vec, lbl_804C4E00[0], b, 1.0f);
    }
}

/**
 * @brief Resets and calls two sub-objects
 */
struct Unk802D6194 {
    u8 pad00[0x138]; // at 0x00
    u32 unk138;     // at 0x138
    u8 pad13C[0x4F4 - 0x13C]; // at 0x13C
    void* unk4F4;   // at 0x4F4
    Unk802D7A94Sub* unk4F8[2]; // at 0x4F8
};
extern "C" void fn_801C1084(void* pObj);
extern "C" void fn_802D6194(Unk802D6194* pObj) {
    pObj->unk138 = 0;
    fn_801C1084(pObj->unk4F4);
    for (int i = 0; i < 2; i++) {
        pObj->unk4F8[i]->V2();
    }
}

/**
 * @brief Runs scene logic for the current mode
 */
extern "C" s32 lbl_804BDC0C;
extern "C" u8 lbl_804BF615;
struct Unk802D9850 {
    u8 pad00[0x0C]; // at 0x00
    u16 unk0C;      // at 0x0C
    u8 pad0E[0xB8 - 0x0E]; // at 0x0E
    void* unkB8;    // at 0xB8
    void* unkBC;    // at 0xBC
};
extern "C" void fn_802E43EC(void* pObj);
extern "C" void fn_802E5B24(void* pObj, u8 value);
extern "C" void fn_802D9850(const Unk802D9850* pObj) {
    if ((pObj->unk0C & 1) == 0) {
        return;
    }
    switch (lbl_804BDC0C) {
    case 1:
        fn_802E43EC(pObj->unkB8);
        fn_802E5B24(pObj->unkBC, lbl_804BF615);
        break;
    case 7:
    case 8:
    case 10:
        break;
    }
}

/**
 * @brief Transforms a vector and stores the result
 */
struct Unk802D8C24Sub {
    u8 pad00[0x68]; // at 0x00
    f32 unk68;      // at 0x68
    f32 unk6C;      // at 0x6C
    f32 unk70;      // at 0x70
    u8 pad74[0xB4 - 0x74]; // at 0x74
    nw4r::math::VEC3 unkB4; // at 0xB4
};
struct Unk802D8C24 {
    u8 pad00[0x108];         // at 0x00
    nw4r::math::MTX34 unk108; // at 0x108
    u32 unk138;             // at 0x138
    u32 unk13C;             // at 0x13C
    Unk802D8C24Sub* unk140; // at 0x140
};
extern "C" void fn_802D8C24(Unk802D8C24* pObj) {
    nw4r::math::VEC3 vec;
    nw4r::math::VEC3TransformNormal(&vec, &pObj->unk108, &pObj->unk140->unkB4);
    pObj->unk108._03 = vec.x + pObj->unk140->unk68;
    pObj->unk108._13 = vec.y + pObj->unk140->unk6C;
    pObj->unk108._23 = vec.z + pObj->unk140->unk70;
}

/**
 * @brief Creates a sub-object
 */
struct Unk802D7520New {
    u32 unk00;  // at 0x00
    u16 unk04;  // at 0x04
    u8 unk06;   // at 0x06
    u8 pad07;   // at 0x07
    u16 unk08;  // at 0x08
    u8 pad0A[2]; // at 0x0A
    void* unk0C; // at 0x0C
};
struct Unk802D7520 {
    u8 pad00[0x40]; // at 0x00
    Unk802D7520New* unk40; // at 0x40
    u8 pad44[0x60 - 0x44]; // at 0x44
    u32 unk60;      // at 0x60
    void* unk64;    // at 0x64
};
extern "C" void fn_802D7520(Unk802D7520* pObj) {
    pObj->unk60 = 0;
    Unk802D7520New* pNew = (Unk802D7520New*)::operator new(0x10);
    pNew->unk00 = 0;
    pNew->unk04 = *(u8*)(*(u32*)pObj->unk64 + 0x18);
    pNew->unk06 = 2;
    pNew->unk08 = pObj->unk60 & 0xFF;
    pNew->unk0C = pObj->unk64;
    pObj->unk40 = pNew;
}

/**
 * @brief Adds a scaled value to a sub-object
 */
struct Unk802D7AB0 {
    void* unk00;    // at 0x00
    u8 pad04[0x140 - 0x04]; // at 0x04
    Unk802D61FCSub* unk140; // at 0x140
    u8 pad144[0x198 - 0x144]; // at 0x144
    f32 unk198;     // at 0x198
};
extern "C" void fn_802D7AB0(Unk802D7AB0* pObj, f32 value) {
    f32 scale;
    if (fn_802D98BC(pObj->unk00, 8) != 0) {
        scale = 1.0f;
    } else {
        scale = pObj->unk198;
    }
    Unk802D61FCSub* pSub = pObj->unk140;
    pSub->unk90 += scale * (value * pSub->unk00);
}

/**
 * @brief Forwards an offset position
 */
struct Unk802D78A8Sub {
    u8 pad00[0x20]; // at 0x00
    s32 unk20;      // at 0x20
    f32 unk24;      // at 0x24
    f32 unk28;      // at 0x28
    f32 unk2C;      // at 0x2C
    f32 unk30;      // at 0x30
    f32 unk34;      // at 0x34
    f32 unk38;      // at 0x38
};
struct Unk802D78A8 {
    u8 pad00[0x140]; // at 0x00
    void* unk140;    // at 0x140
    u8 pad144[0x270 - 0x144]; // at 0x144
    Unk802D78A8Sub* unk270; // at 0x270
};
extern "C" void fn_802D78A8(Unk802D78A8* pObj) {
    Unk802D78A8Sub* pSub = pObj->unk270;
    if (pSub->unk20 == 1) {
        Vec vec;
        vec.x = pSub->unk24 + pSub->unk30;
        vec.y = pSub->unk28 + pSub->unk34;
        vec.z = pSub->unk2C + pSub->unk38;
        f32 q = lbl_804C4E00[1];
        fn_801BA284(pObj->unk140, &vec, lbl_804C4E00[0], q, 1.0f);
    }
}

/**
 * @brief Constructs the object
 */
extern u8 lbl_803C8FF0[];
extern u8 lbl_803C9040[];
extern u8 lbl_803C904C[];
extern u8 lbl_803C90A0[];
struct Unk802D8FFC {
    void* unk00;  // at 0x00
    s32 unk04;    // at 0x04
    s32 unk08;    // at 0x08
    s32 unk0C;    // at 0x0C
    s32 unk10;    // at 0x10
    f32 unk14;    // at 0x14
    f32 unk18;    // at 0x18
    s32 unk1C;    // at 0x1C
    void* unk20;  // at 0x20
    s32 unk24;    // at 0x24
    s32 unk28;    // at 0x28
    s32 unk2C;    // at 0x2C
    s32 unk30;    // at 0x30
    f32 unk34;    // at 0x34
    f32 unk38;    // at 0x38
    s32 unk3C;    // at 0x3C
    void* unk40;  // at 0x40
    u8 pad44[0xF8 - 0x44]; // at 0x44
    void* unkF8;  // at 0xF8
    u8 padFC[0x140 - 0xFC]; // at 0xFC
    void* unk140; // at 0x140
    void* unk144; // at 0x144
};
extern "C" void fn_802D8FFC(Unk802D8FFC* pObj, void* arg) {
    f32 c = 0.0f;
    pObj->unk144 = lbl_803C8FF0;
    pObj->unk00 = arg;
    pObj->unk20 = lbl_803C904C;
    pObj->unk08 = -1;
    pObj->unk10 = -1;
    pObj->unk0C = -1;
    pObj->unk04 = -1;
    pObj->unk18 = c;
    pObj->unk14 = c;
    pObj->unk1C = 0;
    pObj->unk40 = lbl_803C9040;
    pObj->unk28 = -1;
    pObj->unk30 = -1;
    pObj->unk2C = -1;
    pObj->unk24 = -1;
    pObj->unk38 = c;
    pObj->unk34 = c;
    pObj->unk3C = 0;
    pObj->unkF8 = lbl_803C90A0;
    pObj->unk140 = 0;
}

/**
 * @brief Scales sub-object values and calls a virtual function
 */
struct Unk802D8B74SubBase {
    u8 pad00[0x74];        // at 0x00
    f32 unk74;             // at 0x74
    f32 unk78;             // at 0x78
    f32 unk7C;             // at 0x7C
    f32 unk80;             // at 0x80
    f32 unk84;             // at 0x84
    f32 unk88;             // at 0x88
    u8 pad8C[0xE4 - 0x8C]; // at 0x8C
};
struct Unk802D8B74Sub : Unk802D8B74SubBase {
    virtual void vf00();          // at 0x8
    virtual void vf01();          // at 0xC
    virtual void vf02(f32 value); // at 0x10
};
struct Unk802D8B74 {
    u8 pad00[0x140];        // at 0x00
    Unk802D8B74Sub* unk140; // at 0x140
};
extern "C" void fn_802D8B74(Unk802D8B74* pObj, f32 f1, f32 f2) {
    f32 k = 1.0f;

    pObj->unk140->unk74 *= f1;
    pObj->unk140->unk78 *= f1;
    pObj->unk140->unk7C *= f1;
    pObj->unk140->unk80 *= f2;
    pObj->unk140->unk84 *= f2;
    pObj->unk140->unk88 *= f2;

    pObj->unk140->vf02(k * (lbl_804BDC2C * lbl_804BDC30));
}

/**
 * @brief Updates the scene transform and state
 */
struct Unk802D5DE0Sub {
    u8 pad00[0x68]; // at 0x00
    f32 unk68;      // at 0x68
    f32 unk6C;      // at 0x6C
    f32 unk70;      // at 0x70
    u8 pad74[0xB4 - 0x74]; // at 0x74
    nw4r::math::VEC3 unkB4; // at 0xB4
};
struct Unk802D5DE0 {
    u8 pad00[0x44];  // at 0x00
    u32 unk44;       // at 0x44
    u8 pad48[0x4C - 0x48]; // at 0x48
    f32 unk4C;       // at 0x4C
    u8 pad50[0xC4 - 0x50]; // at 0x50
    f32 unkC4;       // at 0xC4
    u8 padC8[0x108 - 0xC8]; // at 0xC8
    nw4r::math::MTX34 unk108; // at 0x108
    u32 unk138;      // at 0x138
    u32 unk13C;      // at 0x13C
    Unk802D5DE0Sub* unk140; // at 0x140
    u8 pad144[0x1A8 - 0x144]; // at 0x144
    nw4r::math::MTX34 unk1A8; // at 0x1A8
    u8 pad1D8[0x208 - 0x1D8]; // at 0x1D8
    u8 unk208[0x34]; // at 0x208
    nw4r::math::MTX34 unk23C; // at 0x23C
    f32 unk26C;      // at 0x26C
    u8 pad270[0x3D4 - 0x270]; // at 0x270
    nw4r::math::MTX34 unk3D4; // at 0x3D4
};
extern "C" void fn_802D5DE0(Unk802D5DE0* pObj) {
    nw4r::math::VEC3 vec;
    VEC3TransformNormal(&vec, &pObj->unk108, &pObj->unk140->unkB4);
    pObj->unk108._03 = vec.x + pObj->unk140->unk68;
    pObj->unk108._13 = vec.y + pObj->unk140->unk6C;
    pObj->unk108._23 = vec.z + pObj->unk140->unk70;
    if ((pObj->unk44 & 0x40) == 0) {
        PSMTXCopy(pObj->unk108, pObj->unk3D4);
    }
    PSMTXConcat(pObj->unk108, pObj->unk1A8, pObj->unk23C);
    f32 f = pObj->unk4C;
    pObj->unk26C = Lerp(pObj->unkC4, 0.0f, f);
    fn_802FC7F8(pObj->unk208);
    fn_802D5B3C(reinterpret_cast<RPBoxTorso*>(pObj));
    fn_802D558C(reinterpret_cast<RPBoxTorso*>(pObj));
}

/**
 * @brief Sets the radius of the head's collision shape by mode
 */
extern "C" void fn_802D75B4(RPBoxHead* pThis, s32 mode) {
    switch (mode) {
    case 0:
        pThis->mpHit->SetRadius(pThis->mUnk148);
        break;
    case 2:
        pThis->mpHit->SetRadius(pThis->mUnk14C);
        break;
    case 1:
        pThis->mpHit->SetRadius(0.6f * pThis->mUnk148);
        break;
    }
    RPBoxHeadHit* pHit = pThis->mpHit;
    pHit->mUnk60 = mode;
    static_cast<RPBoxBallHitData*>(pHit->unk40)->mUnk8 = static_cast<u8>(mode);
}

struct Unk802D9830 {
    u8 pad00[0x1A]; // at 0x00
    s8 unk1A;       // at 0x1A
};
extern "C" bool fn_802D9830(Unk802D9830* pObj) {
    return pObj->unk1A == lbl_804BF615;
}

// best 98.2838% registers
// TODO(fork): 98.4% regalloc: a few registers
extern "C" void fn_802D8CE4(RPBoxBodyPart* pThis) {
    pThis->mUnk44 = (pThis->mUnk44 & ~0x3) | 0x2;
    pThis->mMode.Calc(1.0f);

    switch (pThis->mMode.mState) {
    case 0: {
        f32 x = pThis->mUnk4C - pThis->mUnk48 * (lbl_804BDC2C * lbl_804BDC30);
        pThis->mUnk4C = x;
        if (x <= 0.0f) {
            pThis->mUnk4C = 0.0f;
        }
        pThis->mUnk50 = -(pThis->mUnk4C - 2.0f) * pThis->mUnk4C;
        break;
    }
    case 1: {
        f32 x = pThis->mUnk4C + pThis->mUnk48 * (lbl_804BDC2C * lbl_804BDC30);
        pThis->mUnk4C = x;
        if (x >= 1.0f) {
            pThis->mUnk4C = 1.0f;
        }
        pThis->mUnk50 = pThis->mUnk4C * pThis->mUnk4C;
        break;
    }
    }
}

/**
 * @brief Fading part of a boxer
 *
 * TODO(fork): placeholder name; only the fields these functions read are known.
 */
struct Unk802D822C {
    u8 pad00[0x04];                     // at 0x00
    RPUtlStateBase<ERPBoxState> mState; // at 0x04
    u8 pad20[0x58 - 0x20];              // at 0x20
    f32 unk58;                          // at 0x58
};

//! Position of a value between two bounds, clamped to 0..1
// fabricated; TODO(fork): the double return only reproduces the frsp
static inline f64 Normalize(f32 x, f32 min, f32 max) {
    return x <= min ? 0.0f : x >= max ? 1.0f : (x - min) / (max - min);
}

/**
 * @brief Steps the fade
 */
extern "C" void fn_802D822C(RPBoxBodyPart* pThis) {
    Unk802D822C* pObj = reinterpret_cast<Unk802D822C*>(pThis);
    pObj->mState.Calc(lbl_804BDC30);
    f32 x = pObj->mState.mTimer;
    switch (pObj->mState.mState) {
    case ERPBoxState_0:
        break;
    case ERPBoxState_1: {
        f32 t = Normalize(x, 0.0f, 10.0f);
        pObj->unk58 = 1.0f - t * t * t * t;
        if (pObj->unk58 <= 0.0f) {
            pObj->unk58 = 0.0f;
            pObj->mState.mNextState = ERPBoxState_2;
        }
        break;
    }
    case ERPBoxState_2:
        pObj->mState.mNextState = ERPBoxState_0;
        break;
    }
}

/**
 * @brief Steps the fade
 */
extern "C" void fn_802D8E28(RPBoxBodyPart* pThis) {
    Unk802D822C* pObj = reinterpret_cast<Unk802D822C*>(pThis);
    pObj->mState.Calc(lbl_804BDC30);
    f32 x = pObj->mState.mTimer;
    switch (pObj->mState.mState) {
    case ERPBoxState_0:
        break;
    case ERPBoxState_1: {
        f32 t = Normalize(x, 0.0f, 10.0f);
        pObj->unk58 = 1.0f - t * t * t * t;
        if (pObj->unk58 <= 0.0f) {
            pObj->unk58 = 0.0f;
            pObj->mState.mNextState = ERPBoxState_2;
        }
        break;
    }
    case ERPBoxState_2:
        pObj->mState.mNextState = ERPBoxState_0;
        break;
    }
}

// best 81.1225% scheduling
#include <Pack/RPUtility/RPUtlDohMath.h>
#include <Pack/RPUtility/RPUtlFrameStep.h>
/**
 * @brief Puts a body part back into its initial state
 */
static inline void ResetBodyPart(RPBoxBodyPart* pPart) {
    fn_802FCA2C(&pPart->mUnk60);
    PSMTXIdentity(pPart->mMtx);
    pPart->mUnk4C = 0.0f;
    pPart->mAction.Reset(ERPBoxState_0);
    pPart->mMode.Reset(ERPBoxState_0);
    pPart->mUnk138 = 0;
    pPart->mUnk44 = 0;
    pPart->mUnk58 = 0.0f;
    pPart->mUnk50 = 0.0f;
    pPart->mUnk48 = 0.0f;
    pPart->mUnk54 = 1.0f;
    pPart->mUnkFC.x = RPUtlDohMath::VEC3_ZERO.x;
    pPart->mUnkFC.y = RPUtlDohMath::VEC3_ZERO.y;
    pPart->mUnkFC.z = RPUtlDohMath::VEC3_ZERO.z;
    pPart->mUnk5C = 8;
}

/**
 * @brief Resets a body part
 */
extern "C" void fn_802D8F34(RPBoxBodyPart* pThis) {
    ResetBodyPart(pThis);
}

struct Unk802D76A0Sub {
    u8 pad00[0x68];        // at 0x00
    nw4r::math::VEC3 unk68; // at 0x68
    u8 pad74[0xB4 - 0x74]; // at 0x74
    nw4r::math::VEC3 unkB4; // at 0xB4
};
struct Unk802D76A0 {
    u8 pad00[0x108];           // at 0x00
    nw4r::math::MTX34 unk108;  // at 0x108
    u8 pad138[0x140 - 0x138];  // at 0x138
    Unk802D76A0Sub* unk140;    // at 0x140
    u8 pad144[0x1E8 - 0x144];  // at 0x144
    nw4r::math::VEC3 unk1E8;   // at 0x1E8
    nw4r::math::VEC3 unk1F4;   // at 0x1F4
};
extern "C" void fn_802D76A0(Unk802D76A0* pObj) {
    nw4r::math::VEC3 diff;
    nw4r::math::VEC3 prev;
    nw4r::math::VEC3 vec;

    nw4r::math::VEC3TransformNormal(&vec, &pObj->unk108, &pObj->unk140->unkB4);
    pObj->unk108._03 = vec.x + pObj->unk140->unk68.x;
    pObj->unk108._13 = vec.y + pObj->unk140->unk68.y;
    pObj->unk108._23 = vec.z + pObj->unk140->unk68.z;

    nw4r::math::VEC3Sub(&diff, &pObj->unk140->unk68, &pObj->unk1F4);
    f32 magDiff = PSVECMag((Vec*)&diff);
    f32 magPrev = PSVECMag((Vec*)&pObj->unk1E8);
    if (magDiff > 0.0f) {
        nw4r::math::VEC3Scale(&diff, &diff, 1.0f / magDiff);
    }
    if (magPrev > 0.0f) {
        nw4r::math::VEC3Scale(&prev, &pObj->unk1E8, 1.0f / magPrev);
    }

    f32 dt = lbl_804BDC30;
    f32 t = 0.1f * dt;
    f32 blend = Lerp(magPrev, magDiff, t);
    if (0.0f == t) {
        pObj->unk1E8 = prev;
    } else if (1.0f == t) {
        pObj->unk1E8 = diff;
    } else {
        pObj->unk1E8.x = prev.x + t * (diff.x - prev.x);
        pObj->unk1E8.y = prev.y + t * (diff.y - prev.y);
        pObj->unk1E8.z = prev.z + t * (diff.z - prev.z);
    }

    f32 mag = PSVECMag((Vec*)&pObj->unk1E8);
    if (mag > 0.0f) {
        nw4r::math::VEC3Scale(&pObj->unk1E8, &pObj->unk1E8, blend / mag);
    }
    pObj->unk1F4.x = pObj->unk140->unk68.x;
    pObj->unk1F4.y = pObj->unk140->unk68.y;
    pObj->unk1F4.z = pObj->unk140->unk68.z;
}

struct Unk802D7184Vt {
    u8 pad00[0x0C];       // at 0x00
    void (*unk0C)(void*); // at 0x0C
};

struct Unk802D7184Elem {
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
    Unk802D7184Vt* unk5C;  // at 0x5C
    void* unk60;           // at 0x60
    void* unk64;           // at 0x64
    u8 unk68;              // at 0x68
};

struct Unk802D7184Entry {
    Unk802D7184Elem* unk00; // at 0x00
    u8 pad04[0x3C - 0x04];  // at 0x04
};

struct Unk802D7184ElemPolyBase {
    u8 pad00[0x5C]; // at 0x00
};

struct Unk802D7184ElemPoly : Unk802D7184ElemPolyBase {
    virtual void V0();
    virtual void V1();
};

struct Unk802D7184 {
    u8 pad00[0xE8];             // at 0x00
    u8 unkE8;                   // at 0xE8
    u8 padE9[0xEC - 0xE9];      // at 0xE9
    Unk802D7184Entry* unkEC;    // at 0xEC
};

extern u8 lbl_803C8F50[];
extern "C" void fn_802D7184(Unk802D7184* pObj, void* pArg) {
    f32 value = 0.0f;
    for (s32 i = 0; i < pObj->unkE8; i++) {
        Unk802D7184Elem* pElem = (Unk802D7184Elem*)::operator new(0x6C);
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
            pElem->unk5C = (Unk802D7184Vt*)lbl_803C8F50;
        }
        pObj->unkEC[i].unk00 = pElem;
        pObj->unkEC[i].unk00->unk40 = i;
        ((Unk802D7184ElemPoly*)pObj->unkEC[i].unk00)->V1();

        nw4r::math::VEC3 vec;
        vec.x = value;
        vec.y = value;
        vec.z = value;
        fn_801C1220(pObj, i, &vec, value);
    }
}

extern "C" void fn_802FD1A4(void* pObj);
/**
 * @brief Puts the head back into its initial state
 */
extern "C" void fn_802D8388(RPBoxHead* pThis) {
    ResetBodyPart(pThis);

    pThis->mpHolder->unk0C();
    pThis->mpHolder->SetMass(pThis->mPhys.mMass);
    fn_801BA6B0(pThis->mpHolder, pThis->mPhys.mUnk4.x, pThis->mPhys.mUnk4.y,
                pThis->mPhys.mUnk4.z, 1.0f);
    pThis->mpHolder->mUnkB4.y = -pThis->mUnk148;
    fn_802FD1A4(pThis->mpUnk26C);

    PSMTXIdentity(pThis->mUnk23C);
    PSMTXIdentity(pThis->mUnk20C);
    pThis->mUnk20C._13 = pThis->mUnk150;
    pThis->mUnk1B8.x = pThis->mUnk1B8.y = 0.0f;
    pThis->mUnk1B8.z = 1000.0f;
    PSVECNormalize((Vec*)&pThis->mUnk1B8, (Vec*)&pThis->mUnk1AC);

    pThis->mUnk19C = 1.0f;
    pThis->mUnk1A0 = 1.0f;
    pThis->mUnk1C4 = pThis->mUnk1D0 = pThis->mUnk1DC = RPUtlDohMath::VEC3_ZERO;
    pThis->mUnk1A4 = -1.0f;
    pThis->mUnk1A8 = 0;
    pThis->mUnk1F4 = pThis->mUnk1E8 = RPUtlDohMath::VEC3_ZERO;
    pThis->mUnk200 = RPUtlDohMath::VEC3_ZERO;
    pThis->mUnk1AC = RPUtlDohMath::AXIS_ZP;
}

/**
 * @brief Turns a vector by a quaternion
 */
static inline void RotateVec(nw4r::math::VEC3* pOut, const Quaternion& rQ,
                             const nw4r::math::VEC3& rV) {
    Quaternion t;
    t.x = rQ.w * rV.x + (rQ.y * rV.z - rQ.z * rV.y);
    t.y = rQ.w * rV.y + (-rQ.x * rV.z + rQ.z * rV.x);
    t.z = rQ.w * rV.z + (rQ.x * rV.y - rQ.y * rV.x);
    t.w = -rQ.x * rV.x - rQ.y * rV.y - rQ.z * rV.z;

    pOut->x = t.w * -rQ.x + (t.x * rQ.w + t.y * -rQ.z - t.z * -rQ.y);
    pOut->y = t.w * -rQ.y + (t.z * -rQ.x + (-t.x * -rQ.z + t.y * rQ.w));
    pOut->z = t.w * -rQ.z + (t.z * rQ.w + (t.x * -rQ.y - t.y * -rQ.x));
}

/**
 * @brief Carries the rigid body of a part along with its matrix
 */
// TODO(fork): 87.2% registers: RotateVec's product terms now accumulate in
// retail's order, which put fn_802D7B24 at 96% too. What is left is the float
// register map: retail keeps the quaternion's z in f27 and so saves five
// registers where we save four (its frame is 0x10 larger for that reason
// alone), and it reads the rotated vector's three translations of `pos` in the
// same order but assigns them f5, f3, f4; the velocity copy in the first branch
// reads mRotSpeed through the pointer it cached for mPos where we read it
// through the one it reloaded for the store
extern "C" void fn_802D8848(RPBoxBodyPart* pThis, const Mtx pMtx) {
    PSMTXCopy(pMtx, pThis->mUnk94);
    fn_802FC7F8(&pThis->mUnk60);

    nw4r::math::MTX34& rWorld = pThis->mUnkC8;
    nw4r::math::VEC3 pos;
    nw4r::math::VEC3 vec;
    nw4r::math::VEC3TransformNormal(&vec, &rWorld,
                                    &pThis->mpHolder->mUnkB4);
    pos.x = rWorld._03 - vec.x;
    pos.y = rWorld._13 - vec.y;
    pos.z = rWorld._23 - vec.z;
    Quaternion rot;
    C_QUATMtx(&rot, rWorld);

    if (0.0f == pThis->mUnk50) {
        pThis->mpHolder->mPos = pos;
        pThis->mpHolder->mRotSpeed = RPUtlDohMath::VEC3_ZERO;
        pThis->mpHolder->mVelocity = pThis->mpHolder->mRotSpeed;
        pThis->mpHolder->mRot = rot;
        PSMTXCopy(rWorld, pThis->mMtx);
    } else {
        C_QUATSlerp(&rot, &pThis->mpHolder->mRot, &rot, pThis->mUnk50);
        PSMTXQuat(pThis->mMtx, &rot);
        BlendVec(&pos, pos, pThis->mpHolder->mPos, pThis->mUnk50);

        nw4r::math::VEC3 offset;
        RotateVec(&offset, rot, pThis->mpHolder->mUnkB4);
        pThis->mMtx._03 = pos.x + offset.x;
        pThis->mMtx._23 = pos.z + offset.z;
        pThis->mMtx._13 = pos.y + offset.y;

        pThis->mpHolder->mRot = rot;
        pThis->mpHolder->mPos = pos;
    }
}

/**
 * @brief Poses the head after the torso's end
 */
// TODO(fork): 99% regalloc: float registers around the inlined fn_802D9790 and
// fn_802D976C. SetHitPos is fabricated.
static inline void SetHitPos(RPBoxHeadHit* pHit,
                             const nw4r::math::VEC3& rPos) {
    pHit->mPos = rPos;
}
extern "C" void fn_802D7920(RPBoxHead* pThis) {
    fn_802D8CE4(pThis);

    Mtx mtx;
    PSMTXCopy(pThis->mUnk23C, mtx);
    nw4r::math::VEC3 pos(0.0f, pThis->mUnk150, 0.0f);
    PSMTXMultVec(pThis->mpBoxer->mpTorso->mUnk270, pos, pos);
    mtx[0][3] = pos.x;
    mtx[1][3] = pos.y;
    mtx[2][3] = pos.z;
    fn_802D8C94(pThis, mtx, fn_802D9790(), fn_802D976C());

    fn_802FCA7C(&pThis->mMtx, &pThis->mpBoxer->mpTorso->mUnk270, 0.8f, 0.4f);
    C_QUATMtx(&pThis->mpHolder->mRot, pThis->mMtx);

    nw4r::math::VEC3 vec;
    nw4r::math::VEC3TransformNormal(&vec, &pThis->mMtx,
                                    &pThis->mpHolder->mUnkB4);
    pThis->mpHolder->mPos.x = pThis->mMtx._03 - vec.x;
    pThis->mpHolder->mPos.y = pThis->mMtx._13 - vec.y;
    pThis->mpHolder->mPos.z = pThis->mMtx._23 - vec.z;
    SetHitPos(pThis->mpHit, pThis->mpHolder->mPos);
}

/**
 * @brief Moves the two hit bodies with the torso
 *
 * @param pThis Torso
 */
// fabricated
static inline void UpdateHits(RPBoxTorso* pThis) {
    for (int i = 0; i < 2; i++) {
        nw4r::math::VEC3 pos(0.0f, i == 0 ? pThis->mUnk4B8 : pThis->mUnk4BC,
                             0.0f);
        if (i == 0) {
            PSMTXMultVec(pThis->mUnk1A8, pos, pos);
        }
        PSMTXMultVec(pThis->mMtx, pos, pos);
        pThis->mpHits[i]->mPos = pos;
        pThis->mpHits[i]->SetRadius(pThis->mUnk4B4);
    }
}

/**
 * @brief Poses the torso from the root and places its collision shapes
 */
extern "C" void fn_802D5F08(RPBoxTorso* pThis) {
    fn_802D8CE4(pThis);

    Mtx mtx;
    PSMTXConcat(pThis->mpBoxer->mpRoot->mMtx, pThis->mUnk178, mtx);
    RPBoxBallBody* pBody = pThis->mpHolder;
    UnkBoxRoot* pRoot = pThis->mpBoxer->mpRoot;
    f32 ratio = pRoot->mUnk260;
    nw4r::math::VEC3 rootPos;
    rootPos.x = pRoot->mMtx._03;
    rootPos.y = pRoot->mMtx._13;
    rootPos.z = pRoot->mMtx._23;
    BlendVec(&pBody->mPos, pBody->mPos, rootPos, ratio);
    fn_802D8C94(pThis, mtx, fn_802D9790(), fn_802D976C());

    fn_802FCA7C(&pThis->mMtx, &pThis->mpBoxer->mpRoot->mMtx, 0.9f, -1.0f);
    C_QUATMtx(&pThis->mpHolder->mRot, pThis->mMtx);
    if (pThis->mUnk44 & 0x40) {
        nw4r::math::VEC3 pos;
        pos.x = pThis->mUnk3D4._03;
        pos.y = pThis->mUnk3D4._13;
        pos.z = pThis->mUnk3D4._23;
        pThis->mpHolder->mPos.x = pos.x;
        pThis->mpHolder->mPos.z = pos.z;
    }

    PSMTXConcat(pThis->mMtx, pThis->mUnk1A8, pThis->mUnk23C);
    pThis->mUnk26C = Lerp(pThis->mUnkC4, 0.0f, pThis->mUnk4C);
    fn_802FC7F8(&pThis->mUnk208);
    fn_802D5B3C(pThis);
    fn_802D558C(pThis);
    fn_801C116C(pThis->mpRope, &pThis->mMtx);

    UpdateHits(pThis);
}

/**
 * @brief Turns the torso's second joint to face along the legs
 */
// TODO(fork): 99.2% registers: the instruction stream matches retail; the two leg
// bodies and the legs/spine slot pointers take each other's callee-saved registers.
extern "C" void fn_802D5B3C(RPBoxTorso* pThis) {
    RPBoxBallBody* pLegA = pThis->mpBoxer->mpLegs[0]->mpHolder;
    RPBoxBallBody* pLegB = pThis->mpBoxer->mpLegs[1]->mpHolder;
    nw4r::math::VEC3 side;
    GetColumn(pThis->mMtx, 0, &side);
    nw4r::math::VEC3 up;
    GetColumn(pThis->mMtx, 1, &up);

    nw4r::math::VEC3 legs;
    nw4r::math::VEC3Sub(&legs, &pLegA->mPos, &pLegB->mPos);
    f32 mag = PSVECMag(legs);
    if (mag > 0.0f) {
        legs *= 1.0f / mag;

        nw4r::math::VEC3 spine;
        nw4r::math::VEC3 mid;
        nw4r::math::VEC3Add(&mid, &pLegA->mPos, &pLegB->mPos);
        nw4r::math::VEC3Scale(&mid, &mid, 0.5f);
        nw4r::math::VEC3Sub(&spine, &pThis->mpHolder->mPos, &mid);
        mag = PSVECMag(spine);
        if (mag > 0.0f) {
            spine *= 1.0f / mag;
            BlendVec(&side, side, legs, 0.5f);
            BlendVec(&up, up, spine, 0.5f);
            PSVECNormalize(side, side);
            PSVECNormalize(up, up);
            SetMtxAxis(&pThis->mUnk308, &side, 0);
            SetMtxAxis(&pThis->mUnk308, &up, 1);
            RPUtlDohMath::MTX34Normalize(&pThis->mUnk308, &pThis->mUnk308,
                                         RPUtlDohMath::AxisOrder_XY);
        }
    }

    fn_802FCA7C(&pThis->mUnk308, &pThis->mMtx, 0.5f, 0.8f);
    pThis->mUnk308._03 = pThis->mpHolder->mPos.x;
    pThis->mUnk308._13 = pThis->mpHolder->mPos.y;
    pThis->mUnk308._23 = pThis->mpHolder->mPos.z;
    pThis->mUnk338 = Lerp(pThis->mUnkC4, 0.0f, pThis->mUnk4C);
    fn_802FC7F8(&pThis->mUnk2D4);
}

/**
 * @brief Takes a hit on a point of the torso's rope
 */
extern "C" void fn_802D72EC(RPBoxRopeHit* pThis, Unk803C9080* pOther,
                            const RPBoxBallContact* pContact, f32 scale) {
    const RPBoxBallHitData* pData =
        static_cast<RPBoxBallHitData*>(pOther->unk40);
    nw4r::math::VEC3 pos;
    nw4r::math::VEC3Add(&pos, &pThis->mPos, pContact->mpOffset);

    switch (pData->mKind) {
    case 0: {
        if (pData->mUnk6 > 3) {
            break;
        }
        RPBoxTorso* pTorso = pThis->mpTorso;
        nw4r::math::VEC3 force =
            pContact->mForce * (scale > 0.0f ? 1.0f : -1.0f);
        fn_801B9EC0(pTorso->mpHolder, force, pos, lbl_8038FBD4[0],
                    lbl_8038FBD4[1], lbl_8038FBD4[2], lbl_8038FBD4[3],
                    lbl_8038FBD4[4]);
        break;
    }
    case 1: {
        RPBoxTorso* pTorso = pThis->mpTorso;
        nw4r::math::VEC3 force =
            pContact->mForce * (scale > 0.0f ? 1.0f : -1.0f);
        fn_801B9EC0(pTorso->mpHolder, force, pos, lbl_8038FBE8[0],
                    lbl_8038FBE8[1], lbl_8038FBE8[2], lbl_8038FBE8[3],
                    lbl_8038FBE8[4]);

        if (pTorso->mpBoxer->mUnk74 == 4) {
            if (pTorso->unk44() == 1 &&
                pTorso->mpBoxer->mpRoot->mUnk170 == 2) {
                pTorso->mUnk44 |= 0x40;
            }
            if (!(pTorso->mUnk44 & 0x10)) {
                if (pTorso->unk44() == 1 || pTorso->unk44() == 0) {
                    if (!(pTorso->mpBoxer->mpHead->mUnk44 & 0x10) &&
                        !(pTorso->mpBoxer->mpTorso->mUnk44 & 0x10)) {
                        pTorso->mUnk44 |= 0x20;
                        pTorso->mpBoxer->mpHead->mUnk44 |= 0x10;
                        pTorso->mpBoxer->mpTorso->mUnk44 |= 0x10;
                    }
                }
                pTorso->mUnk44 |= 0x10;
            }
        }
        break;
    }
    // TODO(fork): these two empty cases only reproduce the compare tree
    case 2:
        return;
    case 3:
        break;
    }
}

/**
 * @brief Creates the head's body, joint and collision shape
 */
// TODO(fork): 94.3% regalloc: the two Vec copies and the physics copy still
// load field by field where retail addresses them from the base
extern "C" void fn_802D8598(RPBoxHead* pThis) {
    UnkBoxBodyData* pData = &lbl_8038FBC8;
    RPBoxBallBody* pBody =
        static_cast<RPBoxBallBody*>(::operator new(sizeof(RPBoxBallBody)));
    if (pBody != NULL) {
        *reinterpret_cast<void**>(&pBody->unkC0[0xE4 - 0xC0]) = lbl_803C1720;
    }
    pThis->mpHolder = pBody;
    pThis->mpHolder->unk0C();

    RPBoxBallUnk64* pJoint =
        static_cast<RPBoxBallUnk64*>(::operator new(0x64));
    if (pJoint != NULL) {
        pJoint = fn_802FD228(pJoint, pThis->mpHolder,
                             pThis->mpBoxer->mpTorso->mpHolder);
    }
    pThis->mpUnk26C = pJoint;

    pThis->mpHit = new RPBoxHeadHit(pThis);
    pThis->mpHit->unk0C();

    UnkBoxPhys phys = pData->mHead;
    pThis->mPhys = phys;
    pThis->mUnk148 = 2.55f;
    pThis->mUnk14C = 1.6f;
    pThis->mUnk150 = 2.5f;
    pThis->mUnk154 = 0.1f;
    pThis->mUnk178 = 0.15f;
    pThis->mUnk158 = 0.05f;
    Vec vec248 = pData->mHeadUnk248;
    pThis->mUnk15C = vec248;
    Vec vec254 = pData->mHeadUnk254;
    pThis->mUnk168 = vec254;
    pThis->mUnk174 = 15;
    pThis->mUnk176 = 25;
}

/**
 * @brief Turns the head towards whatever the boxer is watching
 */
extern "C" void fn_802DA2C8(UnkBoxer* pBoxer) {
    if (pBoxer->mUnk50 == 1 || pBoxer->mUnk50 == 8 || pBoxer->mUnk50 == 9) {
        pBoxer->mpHead->mUnk1A0 = 0.0f;
        return;
    }

    UnkBoxer* pPartner = pBoxer->mpPartner;
    if (pPartner != NULL) {
        f32 ratio = pBoxer->mpArm->mUnk8C;
        nw4r::math::VEC3 pos;
        if (0.0f != ratio) {
            if (ratio > 0.0f) {
                UnkBoxArm* pArm = pBoxer->mpArms[0];
                BlendVec(&pos, pArm->mUnk4B0, pArm->mUnk4BC,
                         pBoxer->mpGuard->mUnkC);
            } else {
                UnkBoxArm* pArm = pBoxer->mpArms[1];
                BlendVec(&pos, pArm->mUnk4B0, pArm->mUnk4BC,
                         pBoxer->mpGuard->mUnkC);
            }
        } else if (pBoxer->mUnk3CC > 0.0f &&
                   pBoxer->mpArms[pBoxer->mUnk3D4]->mUnk2F4 != 5) {
            pos = pBoxer->mpArms[pBoxer->mUnk3D4]->mUnk21C;
        } else {
            pos = pPartner->mpHead->mpHolder->mPos;
        }
        pBoxer->mpHead->SetLookTarget(&pos);
    } else if (pBoxer->mpUnk100 != NULL) {
        nw4r::math::VEC3 pos;
        if (fn_802F8ED4(pBoxer->mpUnk100, &pos)) {
            pBoxer->mpHead->SetLookTarget(&pos);
        } else {
            pBoxer->mpHead->mUnk1A0 = 0.0f;
        }
    }
}

/**
 * @brief Finds the offset of the nearest body part from a line
 */
extern "C" void fn_802D907C(UnkBoxer* pBoxer, nw4r::math::VEC3* pOut,
                            const nw4r::math::VEC3& rPos,
                            const nw4r::math::VEC3& rDir) {
    nw4r::math::VEC3 points[3];
    points[0] = pBoxer->mpHead->mpHit->mPos;
    points[1] = pBoxer->mpTorso->mpHits[0]->mPos;
    points[2] = pBoxer->mpTorso->mpHits[1]->mPos;

    f32 start;
    f32 best;
    best = 0.0f;
    start = 0.0f;
    nw4r::math::VEC3 result;
    for (int i = 0; i < 3; i++) {
        nw4r::math::VEC3 diff;
        nw4r::math::VEC3Sub(&diff, &points[i], &rPos);
        f32 along = nw4r::math::VEC3Dot(&rDir, &diff) - start;
        nw4r::math::VEC3 off;
        off.x = diff.x - along * rDir.x;
        off.y = diff.y - along * rDir.y;
        off.z = diff.z - along * rDir.z;
        f32 dist = PSVECMag(off);
        if (i == 0 || dist < best) {
            best = dist;
            result = diff;
        }
    }

    switch (pBoxer->mUnk14) {
    case 0:
    case 1:
        break;
    case 2:
        best = 100000.0f;
        start = 0.0f;
        for (int i = 0; i < 2; i++) {
            if (pBoxer->mpArms[i]->unk40(8)) {
                nw4r::math::VEC3 diff;
                nw4r::math::VEC3Sub(&diff, &pBoxer->mpArms[i]->mpHolder->mPos,
                                    &rPos);
                f32 along = nw4r::math::VEC3Dot(&rDir, &diff) - start;
                nw4r::math::VEC3 off;
                off.x = diff.x - along * rDir.x;
                off.y = diff.y - along * rDir.y;
                off.z = diff.z - along * rDir.z;
                f32 dist = PSVECMag(off);
                if (i == 0 || dist < best) {
                    best = dist;
                    result = diff;
                }
            }
        }
        break;
    }
    *pOut = result;
}

/**
 * @brief Builds the collision data of one point of the torso
 *
 * fabricated; TODO(fork): the null check retail emits around the whole body of
 * `new RPBoxTorsoHit` says the data is built in the constructor, and the stores
 * of its fields sit inside it, but nothing names this constructor. The
 * declaration is in RPBoxBody.h.
 */
RPBoxTorsoHit::RPBoxTorsoHit(RPBoxTorso* pOwner, u8 index) {
    RPBoxBallHitData* pData = new RPBoxBallHitData;
    pData->mKind = 0;
    pData->mId = pOwner->mpBoxer->mNo;
    pData->mUnk6 = 4;
    pData->mUnk8 = index;
    pData->mpOwner = pOwner;
    unk40 = pData;
}

/**
 * @brief Creates the torso's rope body and collision shapes
 */
// TODO(fork): 96.7% registers: retail keeps the three aggregate copies' own base
// pointer (addi r4, base, 0x26C; lwz r5, 4(r4)) where we read the same words
// through the pool base, so every scratch GPR of the block sits one lower; and
// the `mr` that sets up the hits loop's virtual call comes before the store in
// ours and after it in retail. Reading the members through a pointer local to
// the pool and copying them through an inline that takes their address were
// both measured: the first compiles alike, the second is far worse
extern "C" void fn_802D6DEC(RPBoxTorso* pThis) {
    Vec vec260 = lbl_8038FBC8.mTorsoUnk260;
    pThis->mUnk43C = vec260;
    pThis->mUnk448 = 1.0f;
    pThis->mUnk44C = -0.3f;
    pThis->mUnk474 = 0.1f;
    pThis->mUnk450 = 0.5f;
    pThis->mUnk454 = 2.0f;
    pThis->mUnk458 = 0.6f;
    Vec vec26C = lbl_8038FBC8.mTorsoUnk26C;
    pThis->mUnk468 = vec26C;
    pThis->mUnk478 = 0.15f;
    pThis->mUnk47C = 1.0f;
    pThis->mUnk480 = 0.2f;
    pThis->mUnk484 = 0.005f;
    pThis->mUnk488 = 0.9f;
    pThis->mUnk48C = 0.93f;
    pThis->mUnk490 = 0.01f;
    pThis->mUnk494 = 1.6f;
    pThis->mUnk498 = 1.6f;
    pThis->mUnk49C = 1.2f;
    pThis->mUnk4A0 = 0.2f;
    pThis->mUnk4A4 = 0.5f;
    pThis->mUnk4A8 = 0.69f;
    pThis->mUnk4AC = 0.0f;
    pThis->mUnk4B0 = -0.5f;
    pThis->mUnk4B4 = 1.3f;
    pThis->mUnk4B8 = 0.88f;
    pThis->mUnk4BC = 0.64f;
    pThis->mUnk4C0 = 0.7f;
    pThis->mUnk4C4 = 10;
    pThis->mUnk4C8 = 0.08f;
    pThis->mUnk4CC = 0.12f;
    pThis->mUnk4D0 = 0.1f;
    UnkBoxPhys phys = lbl_8038FBC8.mTorso;
    pThis->mPhys = phys;

    RPBoxRope* pRope = static_cast<RPBoxRope*>(::operator new(0x10C));
    if (pRope != NULL) {
        pRope = static_cast<RPBoxRope*>(fn_801C1314(pRope, 4));
    }
    pThis->mpRope = pRope;
    pThis->mpHolder = pRope;
    fn_802D7184(reinterpret_cast<Unk802D7184*>(pRope), pThis);

    for (int i = 0; i < 2; i++) {
        RPBoxTorsoHit* pHit = new RPBoxTorsoHit(pThis, static_cast<u8>(i));
        pThis->mpHits[i] = pHit;
        pHit->unk0C();
    }

    RPBoxTorsoUnk370* pUnk =
        static_cast<RPBoxTorsoUnk370*>(::operator new(0xB4));
    if (pUnk != NULL) {
        pUnk = fn_803000BC(pUnk);
    }
    pThis->mpUnk370 = pUnk;
    pUnk->unk0C();
}

/**
 * @brief Puts the torso back into its initial state
 */
// TODO(fork): 95.7% layout: retail's frame is 0x40 larger (dead constant
// spills in the tail) and the float registers differ
extern "C" void fn_802D6B18(RPBoxTorso* pThis) {
    ResetBodyPart(pThis);
    fn_802FCA2C(&pThis->mUnk2D4);
    fn_802FCA2C(&pThis->mUnk208);
    PSMTXIdentity(pThis->mUnk148);
    PSMTXIdentity(pThis->mUnk178);
    PSMTXIdentity(pThis->mUnk3A4);
    PSMTXIdentity(pThis->mUnk374);
    PSMTXIdentity(pThis->mUnk1A8);
    PSMTXIdentity(pThis->mUnk1D8);
    PSMTXIdentity(pThis->mUnk2A4);
    PSMTXIdentity(pThis->mUnk3D4);
    pThis->mUnk1D8._13 = 1.75f;
    pThis->mUnk434 = 1.0f;
    pThis->mState.Clear();
    pThis->mState.Reset(ERPBoxState_0);

    for (int i = 0; i < 4; i++) {
        nw4r::math::VEC3 pos(0.0f, 0.0f, 0.0f);
        f32 value = 0.0f;
        switch (i) {
        case 0:
            pos.x = pThis->mUnk4A0;
            pos.y = pThis->mUnk4A8;
            value = pThis->mUnk494;
            break;
        case 1:
            pos.x = -pThis->mUnk4A0;
            pos.y = pThis->mUnk4A8;
            value = pThis->mUnk494;
            break;
        case 2:
            pos.x = pThis->mUnk4A4;
            pos.y = pThis->mUnk4AC;
            value = pThis->mUnk498;
            break;
        case 3:
            pos.x = -pThis->mUnk4A4;
            pos.y = pThis->mUnk4AC;
            value = pThis->mUnk498;
            break;
        }
        fn_801C1220(pThis->mpRope, i, &pos, value);
    }
    pThis->mpRope->unk0C();

    f32 mass = pThis->mPhys.mMass;
    RPBoxBallBody* pHolder = pThis->mpHolder;
    pHolder->mMass = mass;
    pHolder->mInvMass = 1.0f / mass;
    fn_801BA6B0(pThis->mpHolder, pThis->mPhys.mUnk4.x, pThis->mPhys.mUnk4.y,
                pThis->mPhys.mUnk4.z, 1.0f);
    pThis->mUnk438 = 0.0f;
    pThis->mUnk410 = 1.0f;
    pThis->mUnk404 = RPUtlDohMath::VEC3_ZERO;
    pThis->mpUnk370->unk10(RPUtlDohMath::VEC3_ZERO, 1.0f, 2.5f, 3.2f, 0.0f);
}

//! Punch as the boxer it lands on reads it
struct UnkBoxAttack {
    u8 unk00[0x28];             // at 0x0
    f32 mUnk28;                 // at 0x28
    nw4r::math::VEC3 mUnk2C;    // at 0x2C
    u8 unk38[0x78 - 0x38];      // at 0x38
    u16 mCount;                 // at 0x78
    u8 unk7A[0xD0 - 0x7A];      // at 0x7A
    f32 mUnkD0;                 // at 0xD0
    u8 unkD4[0xE0 - 0xD4];      // at 0xD4
    f32 mUnkE0;                 // at 0xE0
    u8 unkE4[0xF0 - 0xE4];      // at 0xE4
    f32 mUnkF0;                 // at 0xF0
    u8 unkF4[0x110 - 0xF4];     // at 0xF4
    s32 mKind;                  // at 0x110
    u8 unk114[0x118 - 0x114];   // at 0x114
    nw4r::math::VEC3 mPos;      // at 0x118
    nw4r::math::VEC3 mDir;      // at 0x124
};

/**
 * @brief Lands a punch on a boxer
 */
// TODO(fork): 97.6% registers: retail's compare tree and the whole case body
// match, including its stack slots; what is left is the prologue's interleaving
// of the punch count with the saved-register stores, and the register the near
// call keeps its rate in (ours f21, retail the freed scale slot f31)
extern "C" bool fn_802D930C(UnkBoxer* pBoxer, UnkBoxAttack* pAttack, f32 a,
                            f32 b) {
    nw4r::math::VEC3 dir;
    nw4r::math::VEC3 pos;
    f32 scale;
    f32 power;
    bool knocked = false;
    f32 headRate = 1.0f;
    f32 bodyRate = 1.0f;
    f32 turnRate = 1.0f;
    f32 pushRate = 1.0f;

    f32 decay = 1.0f;
    for (int i = 0; i < pAttack->mCount; i++) {
        decay *= pBoxer->mUnk1D8;
    }

    switch (pBoxer->mUnk74) {
    case 10:
        headRate *= pBoxer->mUnk1C8;
        bodyRate *= pBoxer->mUnk1CC;
        break;
    case 2:
        headRate *= pBoxer->mUnk1D0;
        bodyRate *= pBoxer->mUnk1D4;
        break;
    }

    f32 extra = 0.0f;
    switch (pAttack->mKind) {
    // retail's tree sends the third punch kind into the same body
    case 3:
    case 4:
    case 8: {
        if (pAttack->mKind == 4) {
            scale = 0.5f;
        } else {
            scale = 1.0f;
        }
        f32 damage = pAttack->mUnk28 * pAttack->mUnkF0;
        f32 impact = pAttack->mUnkD0 * damage + pAttack->mUnkE0;
        pBoxer->mUnk1B8 = damage;
        power = 1.0f;
        if (impact > 0.0f) {
            pBoxer->mUnk78 = 2;
            pBoxer->mUnk98 = 1;
            pBoxer->mUnk3E0 = pBoxer->mUnk1F8;
            if (fn_802D98BC(pBoxer, 33) &&
                (lbl_804BF958->unkB4->mFlags & 1)) {
                f32 first, second;
                f32 total = pAttack->mUnkD0 * (pAttack->mUnk28 *
                                               pAttack->mUnkF0) +
                            pAttack->mUnkE0;
                first = total * fn_802FD2B8(pAttack);
                second = total * fn_802FD2B8(pAttack);
                knocked = fn_803057C0(pBoxer->mpStrength, scale * second,
                                      first);
            }
        }
        if (knocked && !fn_802CB9C4(lbl_804BF958->unkAC)) {
            extra = pBoxer->mpStrength->mUnk14;
        }

        f32 head = 4.0f * extra + headRate;
        RPBoxBallBody* pBody = pBoxer->mpUnk3E4->mpHolder;
        f32 dirRate = b * (bodyRate + extra);
        nw4r::math::VEC3 offset(
            pAttack->mPos.x - pBody->mPos.x,
            pAttack->mPos.y - pBody->mPos.y,
            pAttack->mPos.z - pBody->mPos.z);
        f32 rate = a * head;
        fn_801BA41C(pBody, offset, pAttack->mDir, 0.0f, dirRate);

        f32 dirX = pAttack->mDir.x;
        f32 dirY = pAttack->mDir.y;
        f32 dirZ = pAttack->mDir.z;
        pBody = pBoxer->mpUnk3E4->mpHolder;
        pBody->mForce.x += rate * dirX;
        pBody = pBoxer->mpUnk3E4->mpHolder;
        pBody->mForce.y += rate * dirY;
        pBody = pBoxer->mpUnk3E4->mpHolder;
        pBody->mForce.z += rate * dirZ;
        break;
    }
    case 1:
        power = pBoxer->mUnk364;
        turnRate = pBoxer->mUnk368;
        pushRate = pBoxer->mUnk36C;
        break;
    case 2:
        power = pBoxer->mUnk3B8;
        turnRate = pBoxer->mUnk3BC;
        pushRate = pBoxer->mUnk3C0;
        break;
    case 7:
        power = pBoxer->mUnk3A0;
        turnRate = pBoxer->mUnk3A4;
        pushRate = pBoxer->mUnk3A8;
        break;
    default:
        power = 0.0f;
        break;
    }

    f32 strength =
        power * (pAttack->mUnkD0 * (pAttack->mUnk28 * pAttack->mUnkF0) +
                 pAttack->mUnkE0);
    if (strength > 0.0f) {
        nw4r::math::VEC3TransformNormal(&dir, &pBoxer->mUnk14C,
                                        &pAttack->mUnk2C);
        PSMTXMultVec(pBoxer->mUnk14C, pAttack->mPos, pos);
        fn_80302AFC(pBoxer->mpRoot, &pos, &dir, strength,
                    turnRate * (4.0f * extra + headRate),
                    pushRate * bodyRate);
    }
    return knocked;
}

/**
 * @brief Sideways lean of a boxer from how long it has been moving
 */
static inline f32 BoxerLean(const UnkBoxer* pBoxer) {
    if (pBoxer->mUnk70 == 0) {
        f32 ratio = Remap(pBoxer->mUnk84, 0.0f, 30.0f);
        return 0.25f * ratio *
               lbl_804C4E0C[((pBoxer->mLook.mFlags >> 6) & 1) ^ 1];
    }
    return 0.0f;
}

/**
 * @brief Leans the torso's hit matrices after the boxer
 */
// TODO(fork): 94.89% registers: the frame, the slots and the instruction count
// are retail's; what is left is the float register map of the two paired-single
// projection blocks and of the head-lift blend, where retail loads the right
// operand of each difference first
extern "C" void fn_802D558C(RPBoxTorso* pThis) {
    nw4r::math::MTX34 mtx;
    nw4r::math::MTX34 inv;
    nw4r::math::MTX34 rot;
    nw4r::math::VEC3 pos;
    nw4r::math::VEC3 side;
    GetColumn(pThis->mMtx, 0, &side);
    nw4r::math::VEC3 up;
    GetColumn(pThis->mMtx, 1, &up);
    nw4r::math::VEC3 front;
    GetColumn(pThis->mMtx, 2, &front);

    PSMTXInverse(pThis->mMtx, inv);

    UnkBoxer* pBoxer = pThis->mpBoxer;
    nw4r::math::VEC3 boxerSide;
    GetColumn(pBoxer->mMtx, 0, &boxerSide);
    nw4r::math::VEC3 boxerUp;
    GetColumn(pBoxer->mMtx, 1, &boxerUp);
    nw4r::math::VEC3 boxerFront;
    GetColumn(pBoxer->mMtx, 2, &boxerFront);

    f32 lean = BoxerLean(pThis->mpBoxer);

    PSMTXRotAxisRad(rot, boxerUp, pThis->mUnk44C * (3.1415927f * lean));
    nw4r::math::VEC3 dir;
    nw4r::math::VEC3TransformNormal(&dir, &pThis->mpBoxer->mUnk14C, &up);
    pThis->mUnk404.x = up.x;
    pThis->mUnk404.z = up.z;

    f32 start = 0.0f;
    f32 along = nw4r::math::VEC3Dot(&boxerUp, &side) - start;
    side.x -= along * boxerUp.x;
    side.y -= along * boxerUp.y;
    side.z -= along * boxerUp.z;
    PSVECMag(side);
    PSVECNormalize(side, side);
    side.x += 0.5f * (boxerSide.x - side.x);
    side.y += 0.5f * (boxerSide.y - side.y);
    side.z += 0.5f * (boxerSide.z - side.z);

    f32 mag = PSVECMag(side);
    if (mag > 0.0f) {
        side *= 1.0f / mag;
        start = 0.0f;
        along = nw4r::math::VEC3Dot(&boxerUp, &front) - start;
        front.x -= along * boxerUp.x;
        front.y -= along * boxerUp.y;
        front.z -= along * boxerUp.z;
        mag = PSVECMag(front);
        if (mag > 0.0f) {
            front *= 1.0f / mag;
            SetMtxAxis(&mtx, &side, 0);
            SetMtxAxis(&mtx, &boxerUp, 1);
            SetMtxAxis(&mtx, &front, 2);

            nw4r::math::VEC3 lifted;
            lifted.x = pThis->mMtx._01;
            lifted.y = pThis->mMtx._11;
            lifted.z = pThis->mMtx._21;
            nw4r::math::VEC3 spine(pThis->mpBoxer->mpTorso->mMtx._01, pThis->mpBoxer->mpTorso->mMtx._11,
                                   pThis->mpBoxer->mpTorso->mMtx._21);
            nw4r::math::VEC3 bent(pThis->mpBoxer->mpTorso->mUnk33C._01, pThis->mpBoxer->mpTorso->mUnk33C._11,
                                  pThis->mpBoxer->mpTorso->mUnk33C._21);
            BlendVec(&lifted, spine, bent, 0.8f);
            PSVECNormalize(lifted, lifted);
            SetMtxAxis(&pThis->mUnk3A4, &side, 0);
            SetMtxAxis(&pThis->mUnk3A4, &lifted, 1);
            RPUtlDohMath::MTX34Normalize(&pThis->mUnk3A4, &pThis->mUnk3A4,
                                         RPUtlDohMath::AxisOrder_YX);
        }
    }

    PSMTXConcat(mtx, rot, mtx);

    f32 height = pThis->mUnk43C.y;
    pos.x = up.x * height + pThis->mpHolder->mPos.x;
    pos.y = up.y * height + pThis->mpHolder->mPos.y;
    pos.z = up.z * height + pThis->mpHolder->mPos.z;
    f32 sideOfs = pThis->mUnk43C.x * pThis->mpBoxer->mpArm->mUnk38;
    pos.x += boxerSide.x * sideOfs;
    pos.y += boxerSide.y * sideOfs;
    pos.z += boxerSide.z * sideOfs;
    f32 frontOfs = pThis->mUnk43C.z * pThis->mpBoxer->mpArm->mUnk40;
    pos.x += boxerFront.x * frontOfs;
    pos.y += boxerFront.y * frontOfs;
    pos.z += boxerFront.z * frontOfs;
    mtx._03 = pos.x;
    mtx._13 = pos.y;
    mtx._23 = pos.z;
    pThis->mUnk374 = mtx;
    pThis->mUnk404.y = 0.0f;

    pThis->mUnk3A4._03 = pThis->mpHolder->mPos.x;
    pThis->mUnk3A4._13 = pThis->mpHolder->mPos.y;
    pThis->mUnk3A4._23 = pThis->mpHolder->mPos.z;
}

/**
 * @brief Rotation that turns one direction part of the way to another
 */
static inline void MakeRotation(Quaternion* pOut,
                                const nw4r::math::VEC3& rFrom,
                                const nw4r::math::VEC3& rTo, f32 ratio) {
    nw4r::math::VEC3 axis;
    PSVECCrossProduct(rFrom, rTo, axis);
    f32 mag = PSVECMag(axis);
    if (mag <= RPUtlDohMath::FLOAT_EPSILON) {
        pOut->x = pOut->y = pOut->z = 0.0f;
        pOut->w = 1.0f;
    } else {
        f32 angle = nw4r::math::Atan2Rad(mag, nw4r::math::VEC3Dot(&rFrom, &rTo));
        f32 sin, cos;
        nw4r::math::SinCosRad(&sin, &cos, 0.5f * (ratio * angle));
        f32 scale = sin / mag;
        pOut->w = cos;
        pOut->x = axis.x * scale;
        pOut->y = axis.y * scale;
        pOut->z = axis.z * scale;
    }
}

/**
 * @brief Blends two values
 */
static inline f32 BlendValue(f32 a, f32 b, f32 t) {
    return a * (1.0f - t) + b * t;
}

/**
 * @brief Nods the head and turns it towards what it watches
 */
// TODO(fork): 96.02% registers: the frame matches retail's 0x150 and every
// instruction is the right shape; retail keeps one more saved GPR live (r30,
// the address of `dir`) across the two rotation calls and the float map of the
// inlined MakeRotation/RotateVec block differs
extern "C" void fn_802D7B24(RPBoxHead* pThis) {
    pThis->mUnk13C = 0;
    pThis->mUnk44 &= ~0xC;
    pThis->mUnk44 &= ~0x20;
    PSMTXIdentity(pThis->mUnk23C);

    if (fn_802D98BC(pThis->mpBoxer, 14)) {
        pThis->mUnk1A4 = -1.0f;
    }

    if (pThis->mUnk1A4 >= 0.0f) {
        pThis->mUnk1A4 += GetFrameStep();
        if (pThis->mUnk1A4 >= pThis->mUnk1A8) {
            pThis->mUnk1A4 = -1.0f;
        } else {
            f32 ratio = lbl_804A96EC[0].mCurve.Calc(pThis->mUnk1A4 / pThis->mUnk1A8);
            if (ratio < 0.0f) {
                ratio = 0.0f;
            } else if (ratio > 1.0f) {
                ratio = 1.0f;
            }
            pThis->mUnk1C4.x =
                BlendValue(pThis->mUnk1D0.x, pThis->mUnk1DC.x, ratio);
        }
    } else {
        f32 rate = pThis->mUnk158 * GetFrameStep();
        pThis->mUnk1C4.x = BlendValue(pThis->mUnk1C4.x, 0.0f, rate);

        UnkGloveArm* pArm = pThis->mpBoxer->mpArm;
        f32 lean = __fabsf(pArm->mUnk88);
        f32 amount = 0.0f;
        if (lean > 0.0f && __fabsf(pArm->mUnk40) > pThis->mUnk178) {
            f32 limit =
                pArm->mUnk88 < 0.0f ? pThis->mUnk168.x : pThis->mUnk168.y;
            f32 value = pThis->mUnk15C.x * (1.0f - lean) + limit * lean;
            pThis->mUnk1DC.x = value * (pArm->mUnk88 > 0.0f ? 1.0f : -1.0f);
            amount = __fabsf(pArm->mUnk88);
        }
        if (amount > 0.0f) {
            pThis->mUnk1A4 = 0.0f;
            pThis->mUnk1D0 = pThis->mUnk1C4;
            pThis->mUnk1A8 =
                pThis->mUnk174 * (1.0f - amount) + pThis->mUnk176 * amount;
        }
    }

    nw4r::math::VEC3 lean;
    lean.x = pThis->mpBoxer->mpTorso->mMtx._01;
    lean.y = 1.0f;
    lean.x *= 0.8f;
    lean.z = 0.0f;
    PSVECNormalize(lean, lean);
    pThis->mUnk23C._01 = lean.x;
    pThis->mUnk23C._11 = lean.y;
    pThis->mUnk23C._21 = lean.z;

    nw4r::math::VEC3 dir;
    nw4r::math::VEC3Sub(&dir, &pThis->mUnk1B8, &pThis->mpHolder->mPos);
    f32 mag = PSVECMag(dir);
    if (mag > 0.0f) {
        f32 scale = 1.0f / mag;
        dir.x *= scale;
        dir.y *= scale;
        dir.z *= scale;

        nw4r::math::VEC3 front;
        GetColumn(pThis->mpBoxer->mMtx, 2, &front);

        Quaternion rot;
        MakeRotation(&rot, front, dir, pThis->mUnk1A0);
        RotateVec(&dir, rot, front);

        Quaternion step;
        MakeRotation(&step, pThis->mUnk1AC, dir,
                     pThis->mUnk19C * (pThis->mUnk154 * GetFrameStep()));
        RotateVec(&pThis->mUnk1AC, step, pThis->mUnk1AC);
    }

    pThis->mUnk23C._02 = pThis->mUnk1AC.x;
    pThis->mUnk23C._12 = pThis->mUnk1AC.y;
    pThis->mUnk23C._22 = pThis->mUnk1AC.z;
    RPUtlDohMath::MTX34Normalize(&pThis->mUnk23C, &pThis->mUnk23C,
                                 RPUtlDohMath::AxisOrder_ZY);

    Mtx pitch;
    PSMTXRotRad(pitch, 'x', 3.1415927f * pThis->mUnk1C4.x);
    PSMTXConcat(pThis->mUnk23C, pitch, pThis->mUnk23C);
    Mtx identity;
    PSMTXIdentity(identity);
    PSMTXConcat(pThis->mUnk23C, identity, pThis->mUnk23C);

    nw4r::math::VEC3 offset(0.0f, pThis->mUnk150, 0.0f);
    PSMTXMultVec(pThis->mpBoxer->mpTorso->mUnk1A8, offset, offset);
    pThis->mpUnk26C->mOffset[1] = offset;
}

/**
 * @brief Maps a value from one range into [0, 1], clamped
 */
static inline f32 Remap(f32 value, f32 lo, f32 hi) {
    if (value <= lo) {
        return 0.0f;
    } else if (value >= hi) {
        return 1.0f;
    }
    return (value - lo) / hi;
}

/**
 * @brief Updates the torso's lean and carries its joints along
 */
// TODO(fork): 89.83% registers: complete and plausible body with retail's
// shapes; the frame is 0x10 under retail's 0x1e0 because our `pos` reuses the
// second translate slot retail keeps apart, the four curve reads each rebuild
// the table address where retail holds one base register, and the float map of
// the three curve blocks is what is left
extern "C" void fn_802D6230(RPBoxTorso* pThis) {
    pThis->mAction.Calc(GetFrameStep());
    switch (pThis->mAction.mState) {
    case 1: {
        f32 ratio = Remap(pThis->mAction.mTimer, 0.0f, 10.0f);
        pThis->mUnk58 = 1.0f - ratio * (ratio * (ratio * ratio));
        if (pThis->mUnk58 <= 0.0f) {
            pThis->mUnk58 = 0.0f;
            pThis->mAction.mNextState = ERPBoxState_2;
        }
        break;
    }
    case 2:
        pThis->mAction.mNextState = ERPBoxState_0;
        break;
    }

    pThis->mState.Calc(GetFrameStep());
    switch (pThis->mState.mState) {
    case 0:
        if (pThis->mState.mTimer >= pThis->mUnk4C4) {
            pThis->mUnk410 += pThis->mUnk4C8 * GetFrameStep();
            if (pThis->mUnk410 >= 1.0f) {
                pThis->mUnk410 = 1.0f;
            }
        }
        break;
    case 1:
        pThis->mUnk410 -= pThis->mUnk4CC * GetFrameStep();
        if (pThis->mUnk410 <= pThis->mUnk4D0) {
            pThis->mUnk410 = pThis->mUnk4D0;
        }
        break;
    }

    UnkGloveArm* pArm = pThis->mpBoxer->mpArm;
    f32 sway = lbl_804A96EC[4].mCurve.Calc(__fabsf(pArm->mUnk4C)) *
               (pArm->mUnk4C > 0.0f ? 1.0f : -1.0f);
    f32 twist = lbl_804A96EC[3].mCurve.Calc(__fabsf(pArm->mUnk48)) *
                (pArm->mUnk48 > 0.0f ? 1.0f : -1.0f);
    nw4r::math::VEC3 bend(pArm->mUnk44, twist, sway);
    if (bend.x > 0.0f) {
        bend.x = lbl_804A96EC[1].mCurve.Calc(bend.x);
    } else {
        bend.x = -lbl_804A96EC[2].mCurve.Calc(-bend.x);
    }

    nw4r::math::VEC3 up(pThis->mUnk458 * bend.z, 1.0f,
                        -pThis->mUnk450 * bend.x);
    PSVECNormalize(up, up);
    nw4r::math::VEC3 front(pThis->mUnk454 * bend.y, 0.0f, 1.0f);
    PSVECNormalize(front, front);

    nw4r::math::MTX34 pose;
    pose._03 = pose._13 = pose._23 = 0.0f;
    SetMtxAxis(&pose, &RPUtlDohMath::AXIS_XP, 0);
    SetMtxAxis(&pose, &up, 1);
    SetMtxAxis(&pose, &front, 2);
    RPUtlDohMath::MTX34Normalize(&pose, &pose, RPUtlDohMath::AxisOrder_YZ);

    nw4r::math::MTX34 yaw;
    PSMTXRotRad(yaw, 'y', 3.1415927f * BoxerLean(pThis->mpBoxer));
    yaw._03 = 0.0f;
    yaw._13 = 0.0f;
    yaw._23 = 0.25f;

    f32 rate = pThis->mUnk474 * GetFrameStep();
    nw4r::math::VEC3 trans(pThis->mUnk148._03, pThis->mUnk148._13,
                           pThis->mUnk148._23);
    Quaternion from;
    C_QUATMtx(&from, pThis->mUnk148);
    Quaternion to;
    C_QUATMtx(&to, pose);
    Quaternion out;
    C_QUATSlerp(&from, &to, &out, rate);
    PSMTXQuat(pThis->mUnk148, &out);
    pThis->mUnk148._03 = trans.x;
    pThis->mUnk148._13 = trans.y;
    pThis->mUnk148._23 = trans.z;
    PSMTXConcat(pThis->mUnk148, yaw, pThis->mUnk178);

    nw4r::math::MTX34 inv;
    PSMTXInverse(pThis->mpBoxer->mpRoot->mUnk64, inv);
    nw4r::math::VEC3 axisX;
    GetColumn(inv, 0, &axisX);
    nw4r::math::VEC3 axisY;
    GetColumn(inv, 1, &axisY);
    nw4r::math::VEC3 axisZ;
    GetColumn(inv, 2, &axisZ);

    f32 zero = 0.0f;
    nw4r::math::VEC3 top(zero, 1.0f, zero);
    nw4r::math::VEC3 face(zero, zero, 1.0f);
    f32 scale = pThis->mUnk468.z * pArm->mUnk4C;
    top.x = axisX.x * scale + zero;
    top.y = axisX.y * scale + 1.0f;
    top.z = axisX.z * scale + zero;
    scale = pThis->mUnk468.x * pArm->mUnk44;
    top.x += axisZ.x * scale;
    top.y += axisZ.y * scale;
    top.z += axisZ.z * scale;
    scale = pThis->mUnk468.y * pArm->mUnk48;
    face.x = axisX.x * scale + zero;
    face.y = axisX.y * scale + zero;
    face.z = axisX.z * scale + 1.0f;
    PSVECNormalize(top, top);
    PSVECNormalize(face, face);

    nw4r::math::MTX34 spine;
    SetMtxAxis(&spine, &top, 1);
    SetMtxAxis(&spine, &face, 2);
    RPUtlDohMath::MTX34Normalize(&spine, &spine, RPUtlDohMath::AxisOrder_YZ);

    rate = pThis->mUnk478 * GetFrameStep();
    nw4r::math::VEC3 offset(pThis->mUnk1D8._03, pThis->mUnk1D8._13,
                            pThis->mUnk1D8._23);
    Quaternion from2;
    C_QUATMtx(&from2, pThis->mUnk1D8);
    Quaternion to2;
    C_QUATMtx(&to2, spine);
    Quaternion out2;
    C_QUATSlerp(&from2, &to2, &out2, rate);
    PSMTXQuat(pThis->mUnk1D8, &out2);
    pThis->mUnk1D8._03 = offset.x;
    pThis->mUnk1D8._13 = offset.y;
    pThis->mUnk1D8._23 = offset.z;
    PSMTXCopy(pThis->mUnk1D8, pThis->mUnk1A8);

    for (int i = 0; i < 2; i++) {
        nw4r::math::VEC3 pos(0.0f, 0.0f, 0.0f);
        switch (i) {
        case 0:
            pos.x = pThis->mUnk4A0;
            pos.y = pThis->mUnk4A8;
            break;
        case 1:
            pos.x = -pThis->mUnk4A0;
            pos.y = pThis->mUnk4A8;
            break;
        }
        PSMTXMultVec(pThis->mUnk1A8, pos, pos);
        pThis->mpRope->mpPoints[static_cast<u8>(i)].mPos = pos;
    }
}

//! Whether the boxer's cue can be shown, one condition on top of the next
static inline bool IsBoxerCued(const UnkBoxer* pBoxer) {
    bool stalled;
    bool arm;
    bool both;
    bool facing;
    bool playing;
    bool enabled;
    bool open;
    bool result;
    result = false;
    open = false;
    enabled = false;
    playing = false;
    facing = false;
    both = false;
    arm = false;
    stalled = false;
    if (pBoxer->mUnk74 == 1) {
        f32 time = static_cast<u32>(pBoxer->mUnk84);
        if (time * GetFrameStep() > 80.0f) {
            stalled = true;
        }
    }
    if (stalled && (pBoxer->mpArms[0]->mUnk680 & 0x10)) {
        arm = true;
    }
    if (arm && (pBoxer->mpArms[1]->mUnk680 & 0x10)) {
        both = true;
    }
    if (both && pBoxer->mpPartner != NULL) {
        facing = true;
    }
    if (facing && lbl_804BF958->unkB4->mUnk4 == 0) {
        playing = true;
    }
    if (playing && (lbl_804BF958->unkB4->mFlags & 1)) {
        enabled = true;
    }
    if (enabled && lbl_804BF958->unkB4->mUnk39 == 0) {
        open = true;
    }
    if (open && (pBoxer->mLook.mFlags & 1)) {
        result = true;
    }
    return result;
}

//! Seconds the boxer has spent in its state
static inline f32 GetBoxerTime(const UnkBoxer* pBoxer) {
    return pBoxer->mUnk84;
}

/**
 * @brief Answers one question about what a boxer is doing
 */
extern "C" s32 fn_802D98BC(const void* pObj, s32 query) {
    const UnkBoxer* pBoxer = static_cast<const UnkBoxer*>(pObj);

    switch (query) {
    case 0:
        return pBoxer->mUnk74 == 1 || pBoxer->mUnk74 == 6;
    case 1:
        return (pBoxer->mpArms[0]->mUnk4D4 == 2 && pBoxer->mpArms[0]->mUnk3E0 == 6) ||
               (pBoxer->mpArms[1]->mUnk4D4 == 2 && pBoxer->mpArms[1]->mUnk3E0 == 6);
    case 2: {
        const UnkBoxer* pPartner = pBoxer->mpPartner;
        return pPartner != NULL && fn_802D98BC(pPartner, 1);
    }
    case 3:
        return ((pBoxer->mpArms[0]->mUnk680 & 0x20) && pBoxer->mpArms[0]->mUnk3E0 == 6) ||
               ((pBoxer->mpArms[1]->mUnk680 & 0x20) && pBoxer->mpArms[1]->mUnk3E0 == 6);
    case 4: {
        const UnkBoxer* pPartner = pBoxer->mpPartner;
        return pPartner != NULL && fn_802D98BC(pPartner, 3);
    }
    case 5:
        return IsBoxerCued(pBoxer);
    case 6:
        return pBoxer->mUnk3E2;
    case 7:
        return fn_802D98BC(pBoxer, 8) && 0.0f == GetBoxerTime(pBoxer);
    case 8:
        return pBoxer->mUnk74 == 4;
    case 9:
        return pBoxer->mpRoot->mUnk170 == 2;
    case 10:
        return fn_802D98BC(pBoxer, 11) && 0.0f == GetBoxerTime(pBoxer);
    case 11:
        return pBoxer->mUnk74 == 5;
    case 12:
        return pBoxer->mpRoot->mUnk170 == 4 && fn_802E5AAC(pBoxer->mpUnkBC);
    case 13:
        return (pBoxer->mpHead->mUnk44 & 0x4) ||
               (pBoxer->mpTorso->mUnk44 & 0x4);
    case 14:
        return pBoxer->mpArms[0]->mUnk4D4 == 2 ||
               pBoxer->mpArms[1]->mUnk4D4 == 2;
    case 15:
        return pBoxer->mpArms[0]->unk40(2) ||
               pBoxer->mpArms[1]->unk40(2);
    case 16:
        return pBoxer->mpArms[0]->unk40(1) ||
               pBoxer->mpArms[1]->unk40(1);
    case 17:
        return (pBoxer->mpArms[0]->mUnk680 & 0x20) ||
               (pBoxer->mpArms[1]->mUnk680 & 0x20);
    case 18:
        return (pBoxer->mpArms[0]->mUnk680 & 0x2) ||
               (pBoxer->mpArms[1]->mUnk680 & 0x2);
    case 19:
        return fn_802D98BC(pBoxer, 29) &&
               (pBoxer->mpArms[0]->GetUnk4E4() == 0.0f ||
                pBoxer->mpArms[1]->GetUnk4E4() == 0.0f);
    case 20:
        return (pBoxer->mpArms[0]->mUnk680 & 0x80) ||
               (pBoxer->mpArms[1]->mUnk680 & 0x80);
    case 21:
        return (pBoxer->mpArms[0]->mUnk680 & 0x100) ||
               (pBoxer->mpArms[1]->mUnk680 & 0x100);
    case 25:
        return (pBoxer->mpArms[0]->mUnk680 & 0x400) ||
               (pBoxer->mpArms[1]->mUnk680 & 0x400);
    case 22:
        return (pBoxer->mpArms[0]->mUnk680 & 0x200) ||
               (pBoxer->mpArms[1]->mUnk680 & 0x200);
    case 23:
        return (((pBoxer->mpArms[0]->mUnk680 & 0x600) ||
                 (pBoxer->mpArms[0]->mUnk680 & 0x280)) != false ||
                (pBoxer->mpArms[1]->mUnk680 & 0x600)) != false ||
               (pBoxer->mpArms[1]->mUnk680 & 0x280);
    case 24:
        return (pBoxer->mpArms[0]->mUnk680 & 0x800) ||
               (pBoxer->mpArms[1]->mUnk680 & 0x800);
    case 26:
        return (pBoxer->mpArms[0]->mUnk680 & 0x2000) ||
               (pBoxer->mpArms[1]->mUnk680 & 0x2000);
    case 28:
        return pBoxer->mpArms[0]->mUnk4D4 == 1 &&
               pBoxer->mpArms[1]->mUnk4D4 == 1;
    case 29:
        return pBoxer->mpArms[0]->mUnk4D4 == 3 &&
               pBoxer->mpArms[1]->mUnk4D4 == 3;
    case 30:
        return pBoxer->mpArms[0]->mUnk4D4 == 3 ||
               pBoxer->mpArms[1]->mUnk4D4 == 3;
    case 32:
        return (pBoxer->mLook.mFlags & 0x4) && !fn_802D98BC(pBoxer, 2) &&
               lbl_804BF958->unkB4->mUnk4 != 5 &&
               (lbl_804BF958->unkB4->mFlags & 1);
    case 33:
        return (lbl_804BF958->unkB4->mFlags & 1) &&
               (pBoxer->mLook.mFlags & 0x2);
    case 31:
        return !(lbl_804BF958->unkB4->mFlags & 0x10) &&
               (pBoxer->mLook.mFlags & 0x8);
    case 34:
        return pBoxer->mUnk108 < pBoxer->mUnk380;
    case 35:
        return (pBoxer->mpHead->mUnk44 & 0x8) ||
               (pBoxer->mpTorso->mUnk44 & 0x8) ||
               (pBoxer->mpArms[0]->mUnk44 & 0x8) ||
               (pBoxer->mpArms[1]->mUnk44 & 0x8) ||
               (pBoxer->mpLegs[0]->mUnk44 & 0x8) ||
               (pBoxer->mpLegs[1]->mUnk44 & 0x8);
    case 27:
        return (pBoxer->mpArms[0]->mUnk680 & 0x800000) ||
               (pBoxer->mpArms[1]->mUnk680 & 0x800000);
    case 36:
        return (pBoxer->mpHead->mUnk44 & 0x20) ||
               (pBoxer->mpTorso->mUnk44 & 0x20) ||
               (pBoxer->mpArms[0]->mUnk44 & 0x20) ||
               (pBoxer->mpArms[1]->mUnk44 & 0x20);
    case 37:
        return (pBoxer->mpArms[0]->mUnk680 & 0x2000000) ||
               (pBoxer->mpArms[1]->mUnk680 & 0x2000000);
    case 38:
        return 0.5f <= pBoxer->mUnk3CC && pBoxer->mUnk3CC < 2.0f &&
               pBoxer->mUnk74 == 1;
    case 39:
        return fn_802D98BC(pBoxer, 1) && pBoxer->mUnk74 == 1;
    }
    return 0;
}
