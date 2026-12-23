#include <types.h>

#include <egg/math.h>

#include <nw4r/math/math_types.h>

#include <Pack/RPGraphics/RPGrpModel.h>

#include <Pack/RPKernel/RPSysEffectBase.h>

#include <Pack/RPKernel/RPSysKokeshi.h>

#include <Pack/RPSports/RPBsbScene/RPBsbField.h>
#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoardData.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80260314.h>
#include <Pack/RPUtility/RPUtlVec3.h>

// Forward declarations
struct UnkCharacter;
struct Unk8025B1B0;

/**
 * @brief Quaternion used by fn_8025BF00
 */
struct UnkQuaternion {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
    f32 w; // at 0xc
};

/**
 * @brief Three-word structure copied by this unit
 */
struct Unk3Words {
    u32 word_0;  // at 0x0
    u32 word_4;  // at 0x4
    u32 word_8;  // at 0x8
};

/**
 * @brief Object operated on by this unit
 */
struct UnkCharacter {
    u8 pad_00[0x08];   // at 0x0
    u32 field_0x08;    // at 0x8
    u32 field_0x0C;    // at 0xc
    u8 pad_10[0xC];    // at 0x10
    f32 field_0x1C;    // at 0x1c
    f32 field_0x20;    // at 0x20
    f32 field_0x24;    // at 0x24
    Unk3Words field_0x28;  // at 0x28
    EGG::Vector3f field_0x34; // at 0x34
    f32 field_0x40;    // at 0x40
    u8 pad_44[0x104];  // at 0x44
    f32 field_0x148;   // at 0x148
    f32 field_0x14C;   // at 0x14c
    f32 field_0x150;   // at 0x150
    u8 pad_154[0x16C]; // at 0x154
    f32 field_0x2C0;   // at 0x2c0
    u8 field_0x270;    // at 0x270
};

/**
 * @brief Object inspected by fn_8025ABEC
 */
struct Unk8025ABEC {
    u8 pad_00[0xF5];  // at 0x0
    u8 field_0xF5;    // at 0xf5
};

/**
 * @brief Object whose 0x30 and 0x54 vtable slots fn_8025C1D0 reads
 */
class Unk8025C1D0Vt {
public:
    virtual void VF_0x08();  // at 0x8
    virtual void VF_0x0C();  // at 0xC
    virtual void VF_0x10();  // at 0x10
    virtual void VF_0x14();  // at 0x14
    virtual void VF_0x18();  // at 0x18
    virtual void VF_0x1C();  // at 0x1C
    virtual void VF_0x20();  // at 0x20
    virtual void VF_0x24();  // at 0x24
    virtual void VF_0x28();  // at 0x28
    virtual void VF_0x2C();  // at 0x2C
    virtual EGG::Vector3f VF_0x30();  // at 0x30
    virtual void VF_0x34();  // at 0x34
    virtual void VF_0x38();  // at 0x38
    virtual void VF_0x3C();  // at 0x3C
    virtual void VF_0x40();  // at 0x40
    virtual void VF_0x44();  // at 0x44
    virtual void VF_0x48();  // at 0x48
    virtual void VF_0x4C();  // at 0x4C
    virtual void VF_0x50();  // at 0x50
    virtual bool VF_0x54();  // at 0x54
};

/**
 * @brief Object with a vtable pointer read by fn_8025C1D0
 */
struct Unk8025C1D0 {
    u8 pad_00[0x50];             // at 0x0
    Unk8025C1D0Vt* mpVtable;     // at 0x50
    u8 pad_54[0xA1];             // at 0x54
    u8 field_0xF5;               // at 0xf5
};

/**
 * @brief Object holding the vector read by fn_8025AE38
 */
struct Unk8025AE38 {
    u8 pad_00[0x148];  // at 0x0
    f32 field_0x148;   // at 0x148
    f32 field_0x14C;   // at 0x14c
    f32 field_0x150;   // at 0x150
};

// Extern Data
extern Vec lbl_804A6AA4;
extern Vec lbl_804A6EF4;
u8 lbl_804BF798;
s32 lbl_804BDF10 = 40;
s32 lbl_804BDF14 = 10;
extern Unk3Words lbl_803C5520;
extern Unk3Words lbl_803C552C;
extern f32 lbl_804BDF30;
extern f32 lbl_804BDF58;
extern f32 lbl_804BDF34;
extern f32 lbl_804BDF38;
extern f32 lbl_804BDF3C;
extern f32 lbl_804BDF40;
extern f32 lbl_804BDF64;
extern f32 lbl_804BDF68;
extern f32 lbl_804BDF6C;
extern f32 lbl_804BE080;
extern f32 lbl_804BE084;
extern f32 lbl_804BE088;
extern f32 lbl_804BE08C;
extern f32 lbl_804BE090;
extern const f32 lbl_804C3430;
extern const f32 lbl_804C3420;
extern f32 lbl_804BDF18;
extern f32 lbl_804C3458;
extern const f32 lbl_804C3448;
extern const f32 lbl_804C344C;
extern const f32 lbl_804C3460;
extern const f32 lbl_804C3478;
extern const f32 lbl_804C347C;
extern const f32 lbl_804C3474;
extern f32 lbl_804BDF28;
extern f32 lbl_804BDF84;
extern f32 lbl_804BDF88;
extern f32 lbl_804BDF8C;
extern f32 lbl_804BDF90;
extern f32 lbl_804BDF94;
extern f32 lbl_804BDF98;
extern f32 lbl_804BDF9C;
extern f32 lbl_804BDFA0;
extern f32 lbl_804BDFA4;
extern f32 lbl_804BDFA8;
extern f32 lbl_804BDFAC;
extern f32 lbl_804BDFB0;
extern f32 lbl_804BE094;
extern f32 lbl_804BE098;
extern f32 lbl_804BE09C;
extern f32 lbl_804BE0A0;
extern f32 lbl_804BE0A4;
extern f32 lbl_804BE0A8;
extern f32 lbl_804BE0AC;
extern f32 lbl_804BE0B0;
extern f32 lbl_804BE0B4;
extern f32 lbl_804BE0B8;
extern f32 lbl_804BE0BC;
extern f32 lbl_804BF7A0;
extern f32 lbl_804BDF60;
extern u8 lbl_804BDF5C;
extern const f32 lbl_804C3464;
extern f32 lbl_804BDF44;
extern f32 lbl_804BDFBC;
extern f32 lbl_804BDFC0;
extern f32 lbl_804BDFC4;
extern f32 lbl_804BDFC8;
extern f32 lbl_804BE0CC;

// Declarations of functions defined in other units
extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 elemSize,
                              u32 count);
extern "C" s32 __ptmf_test(void* pPmf);
extern "C" void fn_801BEC2C(Vec* pOut, void* pMtx, int column);
extern "C" void fn_801BEB14(void* pMtx, UnkQuaternion* pQuat);
extern "C" void fn_801BEC64(Vec* pOut, int axis, int mode, f32 f);
extern "C" void fn_801BF088(UnkQuaternion* pOut, Vec* pA, Vec* pB);
extern "C" void fn_801BF1CC(Vec* pOut, Vec* pA, Vec* pB);
extern "C" void fn_801BF308(Vec* pOut, Vec* pA, Vec* pB);
extern "C" void fn_801BF32C(Vec* pOut, Vec* pVec, f32 f);
extern "C" void fn_801BF3E8(Vec* pOut, Vec* pA, Vec* pB);
extern "C" s32 fn_801BF424(Vec* pA, Vec* pB, Vec* pC, f32* pOutDist, f32 radius);
extern "C" f64 acos(f64 x);
extern "C" void fn_8025B1B0(Unk8025B1B0* pObj, f32 f1, f32 f2);

/**
 * @brief Copies a vector out of the object
 *
 * @param pOut Output vector
 * @param pObj Object
 */
extern "C" void fn_8025AE38(Vec* pOut, Unk8025AE38* pObj) DECOMP_DONT_INLINE {
    pOut->x = pObj->field_0x148;
    pOut->y = pObj->field_0x14C;
    pOut->z = pObj->field_0x150;
}

/**
 * @brief Copies the global vector, or forwards to the animation code
 *
 * @param pOut Output vector
 * @param pObj Object
 */
extern "C" void fn_8025ABEC(Vec* pOut, Unk8025ABEC* pObj)
    DECOMP_DONT_INLINE {
    if (pObj->field_0xF5) {
        fn_801BF32C(pOut, &lbl_804A6AA4, lbl_804C3448);
    } else {
        *pOut = lbl_804A6AA4;
    }
}

/**
 * @brief Updates the object's vector from the global vector
 *
 * @param pObj Object
 * @param f Value stored at offset 0x40
 */
extern "C" void fn_8025A244(UnkCharacter* pObj, f32 f) {
    pObj->field_0x0C = pObj->field_0x08;
    pObj->field_0x40 = f;
    u32 word1, word0;
    u32* pWord = (u32*)&lbl_803C552C;
    word0 = *pWord++;
    word1 = *pWord++;
    pObj->field_0x28.word_0 = word0;
    pObj->field_0x28.word_4 = word1;
    pObj->field_0x28.word_8 = *pWord;
}

/**
 * @brief Frees the object and returns it
 *
 * @param pMem Memory block
 * @param size Size of the block
 * @return The memory block
 */
extern "C" void* fn_8025A3E8(void* pMem, s32 size) {
    if (pMem != NULL && size > 0) {
        ::operator delete(pMem);
    }
    return pMem;
}

/**
 * @brief Maps a value through the piecewise curve of the globals
 *
 * @param f Input value
 * @return Mapped value
 */
extern "C" f32 fn_8025BCD4(UnkCharacter*, f32 f) DECOMP_DONT_INLINE {
    if (f < lbl_804BDF40) {
        if (f < lbl_804BDF3C) {
            f32 v = f * ((lbl_804BE084 - lbl_804BE080) / lbl_804BDF3C) +
                    lbl_804BE080;

            if (f < lbl_804BDF34) {
                v *= lbl_804BDF38;
            }

            f = v;
        } else {
            f = ((lbl_804BE08C - lbl_804BE084) / lbl_804BE090) *
                    (f - lbl_804BDF3C) +
                lbl_804BE084;
        }

        if (f > lbl_804BE08C) {
            f = lbl_804BE08C;
        }
    } else {
        f32 ratio = (f - lbl_804BDF40) / (lbl_804C344C - lbl_804BDF40);

        f = lbl_804BE08C - ratio * (lbl_804BE08C - lbl_804BE088);
    }

    return f;
}

/**
 * @brief 3x4 matrix used by fn_8025AE54
 */
struct Mtx34 {
    f32 m[3][4]; // at 0x0
};

/**
 * @brief Object operated on by fn_8025BF00
 */
struct Unk8025BF00 {
    u8 pad_00[0x2B8];  // at 0x0
    Vec field_0x2B8;  // at 0x2b8
    Vec field_0x2C4;  // at 0x2c4
    u8 pad_2D0[0x100]; // at 0x2d0
    Mtx34 field_0x3D0; // at 0x3d0
};

/**
 * @brief Builds the orientation of the object from a direction vector
 *
 * @param pThis Object
 * @param pVec Direction vector
 * @param f1 First angle
 * @param f2 Lower limit
 * @param f3 Upper limit
 */
// TODO(fork): 92.96% registers: the length product and the f3 save are
// scheduled a slot apart from retail (fmr f31 before lfs y, retail after
// lfs x) and the FPR names differ; the compare shape now matches.
extern "C" void fn_8025BD6C(Unk8025BF00* pThis, Vec* pVec, f32 f1, f32 f2,
                            f32 f3) {
    f32 x = pVec->x;
    f32 y = pVec->y;
    f32 z = pVec->z;
    f32 len2 = y * y;
    len2 += x * x;
    len2 += z * z;

    bool cond = len2 <= lbl_804C3458;
    if (!cond) {
        pThis->field_0x2C4.y = z;
        pThis->field_0x2C4.z = y;
        pThis->field_0x2C4.x = -x;
        PSVECNormalize(&pThis->field_0x2C4, &pThis->field_0x2C4);
    }

    fn_801BEC64(&pThis->field_0x2C4, 1, -1, f2);
    fn_801BEC64(&pThis->field_0x2C4, 1, 1, f3);

    Vec f;
    Vec e;
    UnkQuaternion g;
    Vec h;
    Vec a;
    Vec b;
    Vec c;
    Vec d;
    fn_801BF1CC(&a, &pThis->field_0x2C4, &pThis->field_0x2B8);
    fn_801BF32C(&b, &a, lbl_804BDF58);
    fn_801BF32C(&c, &b, f1);

    fn_801BF308(&d, &pThis->field_0x2B8, &c);
    pThis->field_0x2B8 = d;

    f.x = lbl_804C3430;
    f.y = lbl_804C344C;
    f.z = lbl_804C3430;
    fn_801BF32C(&e, &pThis->field_0x2B8, lbl_804C3448);

    fn_801BF088(&g, &e, &f);

    fn_801BEC2C(&h, &pThis->field_0x3D0, 3);
    fn_801BEB14(&pThis->field_0x3D0, &g);
    pThis->field_0x3D0.m[0][3] = h.x;
    pThis->field_0x3D0.m[1][3] = h.y;
    pThis->field_0x3D0.m[2][3] = h.z;
}

/**
 * @brief Builds the orientation of the object from a direction vector
 *
 * @param pThis Object
 * @param pVec Direction vector
 * @param f1 First angle
 * @param f2 Second angle
 * @param f3 Third angle
 * @param p5 First matrix
 * @param p6 Second matrix
 */
// TODO(fork): 85.88% registers: the same length-product schedule as
// fn_8025BD6C, plus the r29/r30/r31 saves interleaved differently.
extern "C" void fn_8025BF00(Unk8025BF00* pThis, Vec* pVec, f32 f1, f32 f2,
                            f32 f3, s32 p5, s32 p6) {
    f32 x = pVec->x;
    f32 y = pVec->y;
    f32 z = pVec->z;
    f32 len2 = y * y;
    len2 += x * x;
    len2 += z * z;

    bool cond = len2 <= lbl_804C3458;
    if (!cond) {
        pThis->field_0x2C4.y = z;
        pThis->field_0x2C4.z = y;
        pThis->field_0x2C4.x = -x;
        PSVECNormalize(&pThis->field_0x2C4, &pThis->field_0x2C4);
    }

    fn_801BEC64(&pThis->field_0x2C4, 1, p5, f2);
    fn_801BEC64(&pThis->field_0x2C4, 2, p6, f3);

    Vec f;
    Vec e;
    UnkQuaternion g;
    Vec h;
    Vec a;
    Vec b;
    Vec c;
    Vec d;
    fn_801BF1CC(&a, &pThis->field_0x2C4, &pThis->field_0x2B8);
    fn_801BF32C(&b, &a, lbl_804BDF58);
    fn_801BF32C(&c, &b, f1);

    fn_801BF308(&d, &pThis->field_0x2B8, &c);
    pThis->field_0x2B8 = d;

    f.x = lbl_804C3430;
    f.y = lbl_804C344C;
    f.z = lbl_804C3430;
    fn_801BF32C(&e, &pThis->field_0x2B8, lbl_804C3448);

    fn_801BF088(&g, &e, &f);

    fn_801BEC2C(&h, &pThis->field_0x3D0, 3);
    fn_801BEB14(&pThis->field_0x3D0, &g);
    pThis->field_0x3D0.m[0][3] = h.x;
    pThis->field_0x3D0.m[1][3] = h.y;
    pThis->field_0x3D0.m[2][3] = h.z;
}

/**
 * @brief Computes a clamped direction vector
 *
 * @param pOut Output vector
 * @param pVec Input vector
 */
extern "C" void fn_8025C13C(Vec* pOut, void*, Vec* pVec) {
    f32 c = lbl_804C3430;
    f32 z = pVec->z;
    pOut->x = c;
    pOut->y = c;
    pOut->z = c;
    if (z > lbl_804C3460) {
        z = lbl_804C3460;
    } else if (z < lbl_804C3478) {
        z = lbl_804C3478;
    }
    pOut->y = -z * lbl_804BDF6C;
}

/**
 * @brief Builds a vector from two inputs and a scale
 *
 * @param pOut Output vector
 * @param pA First input
 * @param pB Second input
 * @param f Scale
 */
extern "C" void fn_8025C0AC(Vec* pOut, void* pA, void* pB, f32 f) {
    Vec a;
    Vec b;
    Vec c;
    fn_801BF1CC(&a, (Vec*)pB, (Vec*)pA);
    fn_801BF32C(&b, &a, f);
    fn_801BF308(&c, (Vec*)pA, &b);
    pOut->x = c.x;
    pOut->y = c.y;
    pOut->z = c.z;
}

// TODO(fork): 98.33% registers: the y and x locals land in f1/f2 in retail's
// f2/f1, so the first product keeps the y register instead of using f3.
/**
 * @brief Computes a direction vector from the object's state
 *
 * @param pOut Output vector
 * @param pObj Object
 * @param pVec Input vector
 */
extern "C" void fn_8025C188(Vec* pOut, UnkCharacter* pObj, Vec* pVec) {
    f32 x = pVec->x;
    f32 y = pVec->y;
    pOut->z = y * lbl_804BDF64;
    pOut->x = -x * lbl_804BDF64;
    f32 f = pObj->field_0x2C0;
    if (f < lbl_804C347C) {
        f = lbl_804C347C;
    }
    pOut->y = f * lbl_804BDF68;
}

/**
 * @brief Reads a vector from the object and transforms it
 *
 * @param pOut Output vector
 * @param pObj Object
 */
extern "C" void fn_8025C1D0(Vec* pOut, Unk8025C1D0* pObj) {
    Unk8025C1D0Vt* pVt = pObj->mpVtable;
    EGG::Vector3f v = pVt->VF_0x30();
    if (lbl_804BF798) {
        pOut->y = lbl_804C3448 * v.x;
        pOut->x = v.y;
        pOut->z = v.z;
    } else if (pVt->VF_0x54()) {
        pOut->x = v.x;
        pOut->y = v.y;
        pOut->z = v.z;
    } else {
        f32 x = lbl_804A6EF4.x;
        pOut->x = x;
        pOut->y = lbl_804A6EF4.y;
        pOut->z = lbl_804A6EF4.z;
        if (pObj->field_0xF5) {
            pOut->x = x * lbl_804C3448;
        }
    }
}

/**
 * @brief Object operated on by fn_8025AE54
 */
struct Unk8025AE54 {
    u8 pad00[0x2A8]; // at 0x0
    u8* mpUnk2A8;    // at 0x2a8
};

/**
 * @brief Object held by Unk8025AE54
 */
struct Unk8025AE54Obj {
    u8 pad00[0x70]; // at 0x0
    f32 mUnk70;     // at 0x70
    f32 mUnk74;     // at 0x74
};

/**
 * @brief Builds two vectors from a matrix and the object
 *
 * @param pThis Object
 * @param pMtx Matrix
 * @param pOutA First output vector
 * @param pOutB Second output vector
 */
extern "C" void fn_8025AE54(Unk8025AE54* pThis, Mtx34* pMtx, Vec* pOutA,
                            Vec* pOutB) DECOMP_DONT_INLINE {
    Vec v;
    Vec a;
    Vec n;
    Vec t;
    Vec u;
    Vec w;

    v.x = pMtx->m[0][3];
    v.y = pMtx->m[1][3];
    v.z = pMtx->m[2][3];

    fn_801BEC2C(&a, pMtx, 1);
    PSVECNormalize(&a, &a);
    fn_801BF32C(&n, &a, lbl_804BDF30);
    fn_801BF308(&t, &v, &n);
    *pOutA = t;

    fn_801BF32C(&u, &a, ((Unk8025AE54Obj*)pThis->mpUnk2A8)->mUnk70);
    fn_801BF308(&w, pOutA, &u);
    *pOutB = w;
}

/**
 * @brief Copies the object state and the vector into the object
 *
 * @param pObj Object
 * @param pVec Vector to copy
 */
// TODO(fork): 81.90% registers: the 0x28 word copy now matches retail. Left:
// retail loads the vector x, y, z before the 0x0C store and 0.0f after it;
// here 0.0f is loaded first, then the store, then z, y, x.
extern "C" void fn_80259FFC(UnkCharacter* pObj, Vec* pVec) {
    pObj->field_0x0C = pObj->field_0x08;

    pObj->field_0x34.set(pVec->x, pVec->y, pVec->z);

    u32 word0, word1;
    u32* pWord = (u32*)&lbl_803C5520;
    word0 = *pWord++;
    word1 = *pWord++;
    pObj->field_0x28.word_0 = word0;
    pObj->field_0x28.word_4 = word1;
    pObj->field_0x28.word_8 = *pWord;

    pObj->field_0x1C = pObj->field_0x20 = pObj->field_0x24 = 0.0f;
}

/**
 * @brief Object holding the value ring of fn_8025A04C
 */
struct Unk8025A04C {
    u8 pad_00[0x14]; // at 0x0
    f32* mpValues;   // at 0x14
    s32 field_0x18;  // at 0x18
};

// TODO(fork): 83.17% registers: the 8x unrolled ring sum schedules its index
// adds and divides in a different order than retail's.
/**
 * @brief Mean of the recorded values over the last window
 *
 * @param pObj Object
 * @return Mean value
 */
extern "C" f32 fn_8025A04C(Unk8025A04C* pObj) {
    s32 count = lbl_804BDF10 - lbl_804BDF14;
    f32 sum = 0.0f;
    s32 idx = pObj->field_0x18;

    for (s32 i = 0; i < count; i++) {
        sum += pObj->mpValues[(idx + i) % lbl_804BDF10];
    }

    return sum / (f32)count;
}

/**
 * @brief Object operated on by fn_80259EF4
 */
struct Unk80259EF4 {
    u8 pad_00[0x4];     // at 0x0
    Vec* mpVecs;       // at 0x4
    s32 field_0x08;     // at 0x8
    s32 field_0x0C;     // at 0xc
    s32 field_0x10;     // at 0x10
    u8 pad_14[0x14];    // at 0x14
    u8 field_0x28[0xC]; // at 0x28
};

/**
 * @brief Largest distance between the consecutive recorded vectors
 *
 * @param pObj Object
 * @return Largest magnitude, scaled by the unit's factor
 */
extern "C" f32 fn_80259EF4(Unk80259EF4* pObj) {
    s32 base = __ptmf_test(&pObj->field_0x28) != 0 ? pObj->field_0x08 : pObj->field_0x10;
    s32 count = (base + 0x1F4) - pObj->field_0x0C;
    if (pObj->field_0x0C < base) {
        count = base - pObj->field_0x0C;
    }
    count--;
    f32 zero, max = lbl_804C3420;
    zero = max;
    s32 idx = pObj->field_0x0C;

    for (s32 i = 0; i < count; i++) {
        Vec v;
        Vec* pA = &pObj->mpVecs[idx];

        idx++;
        idx %= 0x1F4;

        Vec* pB = &pObj->mpVecs[idx];
        fn_801BF1CC(&v, pB, pA);

        v.z = zero;

        f32 mag = PSVECMag(&v);
        if (mag > max) {
            max = mag;
        }
    }

    max *= lbl_804BDF18;
    return max;
}

struct Unk80259C14;

/**
 * @brief Member function pointer held by Unk80259C14
 */
typedef s32 (Unk80259C14::*Unk80259C14Pmf)(EGG::Vector3f*);

/**
 * @brief Object operated on by fn_80259C14
 */
struct Unk80259C14 {
    u32* mpVtable;             // at 0x0
    EGG::Vector3f* mpVecs;     // at 0x4
    s32 field_0x08;            // at 0x8
    s32 field_0x0C;            // at 0xc
    s32 field_0x10;            // at 0x10
    f32* mpFloats;             // at 0x14
    s32 field_0x18;            // at 0x18
    f32 field_0x1C;            // at 0x1c
    f32 field_0x20;            // at 0x20
    f32 field_0x24;            // at 0x24
    Unk80259C14Pmf field_0x28; // at 0x28
    EGG::Vector3f field_0x34;  // at 0x34
    f32 field_0x40;            // at 0x40
};

extern "C" Unk80259C14Pmf __ptmf_null;

/**
 * @brief Records the controller samples into the object
 *
 * @param pObj Object
 * @param pController Controller to read
 * @param count Number of samples
 */
extern "C" void fn_80259C14(Unk80259C14* pObj, EGG::CoreController* pController,
                           s32 count) {
    if (count == 0) {
        count = 1;
    }

    s32 i = 0;

    if (count > 0) {
        for (; i < count; i++) {
            if (i != 0) {
                *pController->getCoreStatus() =
                    *pController->getCoreStatus(count - 1 - i);
            }

            EGG::Vector3f v;
            v.set(pController->getCoreStatus()->acc.x,
                  pController->getCoreStatus()->acc.y,
                  pController->getCoreStatus()->acc.z);
            bool flag = false;

            if (pObj->field_0x28) {
                if ((pObj->*pObj->field_0x28)(&v)) {
                    pObj->field_0x28 = __ptmf_null;
                    flag = true;
                }
            }

            if (i == 0) {
                pObj->mpVecs[pObj->field_0x08] = v;

                if (flag) {
                    pObj->field_0x10 = pObj->field_0x08;
                }

                pObj->field_0x08 = (pObj->field_0x08 + 1) % 0x1F4;
            }

            pObj->mpFloats[pObj->field_0x18] = v.y;
            pObj->field_0x18++;
            pObj->field_0x18 %= lbl_804BDF10;

            if (pObj->field_0x28) {
                pObj->field_0x1C += v.x;
                pObj->field_0x20 += v.y;
                pObj->field_0x24 += v.z;
            }
        }
    }
}

extern u32 lbl_803C5538[];

/**
 * @brief Resets the recorded vectors and values
 *
 * @param pObj Object
 */
extern "C" void fn_8025A270(Unk80259C14* pObj) {
    pObj->field_0x08 = 0;
    pObj->field_0x0C = 0;
    pObj->field_0x10 = 0;
    pObj->field_0x28 = __ptmf_null;

    for (s32 i = 0; i < 0x1F4; i++) {
        EGG::Vector3f& rVec = pObj->mpVecs[i];
        rVec.z = 0.0f;
        rVec.y = 0.0f;
        rVec.x = 0.0f;
    }

    pObj->field_0x18 = 0;
    for (s32 i = 0; i < lbl_804BDF10; i++) {
        pObj->mpFloats[i] = 0.0f;
    }
}

/**
 * @brief Constructs the object and its two arrays
 *
 * @param pObj Object to construct
 * @return The object
 */
extern "C" Unk80259C14* fn_8025A428(Unk80259C14* pObj) {
    pObj->mpVtable = lbl_803C5538;
    pObj->mpVecs = NULL;
    pObj->field_0x08 = 0;
    pObj->field_0x0C = 0;
    pObj->field_0x10 = 0;
    pObj->mpFloats = NULL;
    pObj->field_0x18 = 0;
    pObj->field_0x28 = __ptmf_null;

    pObj->mpVecs = (EGG::Vector3f*)new RPUtlVec3[500];
    pObj->mpFloats = (f32*)::operator new[](lbl_804BDF10 * 4);

    return pObj;
}

extern u16 lbl_804BE0D8;
extern u16 lbl_804BE0DA;
extern u16 lbl_804BE0DC;
extern f32 lbl_804BE014;
extern f32 lbl_804BE0E0;
extern f32 lbl_804BE0E4;
extern "C" void fn_801BEB18(void* pMtx);
extern "C" void fn_801BEB00(void* pMtx, f32 rx, f32 ry, f32 rz);

/**
 * @brief Applies the object's rotation and offset to the model's matrices
 *
 * @param pThis Object
 * @param pModel Model whose world matrices are updated
 */
// TODO(fork): 96.43% scheduling: retail loads the node index (lhz r4) before
// the virtual-call setup at the first and third ReferWorldMtx calls; ours
// schedules it between the two vtable loads.
extern "C" void fn_8025A4D4(Unk803C591C* pThis, RPGrpModel* pModel) {
    nw4r::math::MTX34* pMtx = pModel->ReferWorldMtx(lbl_804BE0D8);

    f32 f = pThis->mVec2D0.x;
    if (pThis->mUnkF5) {
        f *= lbl_804C3448;
    }

    Mtx34 tmp;
    fn_801BEB18(&tmp);
    fn_801BEB00(&tmp, lbl_804C3430, f * lbl_804BE0E0, f * -lbl_804BE0E4);
    PSMTXConcat((const f32(*)[4])pMtx, (const f32(*)[4])&tmp,
                (f32(*)[4])pMtx);

    EGG::Vector3f vTrans;
    EGG::Vector3f vCol;
    vTrans.set(pMtx->m[0][3], pMtx->m[1][3], pMtx->m[2][3]);
    vCol.set(pMtx->m[0][0], pMtx->m[1][0], pMtx->m[2][0]);

    if (lbl_804C3430 != vCol.x || lbl_804C3430 != vCol.y ||
        lbl_804C3430 != vCol.z) {
        PSVECNormalize((Vec*)&vCol, (Vec*)&vCol);
    }

    f32 scale = lbl_804BE014;
    vCol.x *= scale;
    vCol.y *= scale;
    vCol.z *= scale;

    Vec pos;
    Vec v;
    fn_801BF308(&v, (Vec*)&vTrans, (Vec*)&vCol);
    pos.x = v.x;
    pos.y = v.y;
    pos.z = v.z;

    pMtx = pModel->ReferWorldMtx(lbl_804BE0DC);
    pMtx->m[0][3] = pos.x;
    pMtx->m[1][3] = pos.y;
    pMtx->m[2][3] = pos.z;

    pMtx = pModel->ReferWorldMtx(lbl_804BE0DA);
    pMtx->m[0][3] = pos.x;
    pMtx->m[1][3] = pos.y;
    pMtx->m[2][3] = pos.z;
}

/**
 * @brief Object at 0x2B0 of the object operated on by fn_8025A694
 */
class Unk8025A694Obj {
public:
    virtual void VF_0x08();
    virtual void VF_0x0C();
    virtual void VF_0x10();
    virtual void VF_0x14();
    virtual void VF_0x18(f32 f);

    u32 field_0x04; // at 0x4
    void* mpUnk08;  // at 0x8
};

/**
 * @brief Object operated on by fn_8025A694
 */
struct Unk8025A694Holder {
    u8 pad_00[0x2B0];          // at 0x0
    Unk8025A694Obj* mpObj;     // at 0x2b0
};

extern s32 lbl_804BE0D0;
extern f32 lbl_804BE0D4;
extern f32 lbl_804BF7A8;
extern const f32 lbl_804C3450;
extern "C" void fn_80254AD0(EGG::Vector3f* pVec, void* pSource);
extern "C" int fn_801BF1F0(EGG::Vector3f* pOut, const EGG::Vector3f* pA,
                           const EGG::Vector3f* pNormal,
                           const EGG::Vector3f* pB, const EGG::Vector3f* pC);

/**
 * @brief Finds the first sample meeting the plane condition
 *
 * @param pOut Output vector
 * @param pHolder Object holding the sampled object
 * @param pOutF Output value
 */
extern "C" void fn_8025A694(EGG::Vector3f* pOut,
                            Unk8025A694Holder* pHolder, f32* pOutF) {
    EGG::Vector3f cur;
    EGG::Vector3f prev;
    EGG::Vector3f hit;
    EGG::Vector3f planePoint;
    EGG::Vector3f normal;
    EGG::Vector3f tmp;

    void* pUnk8 = pHolder->mpObj->mpUnk08;
    Unk8025A694Obj* pObj = pHolder->mpObj;
    fn_80254AD0(&prev, pUnk8);
    f32 factor = lbl_804C3450;
    s32 i = 0;
    pOut->set(0.0f, 0.0f, 0.0f);

    while (i < lbl_804BE0D0) {
        pObj->VF_0x18(lbl_804BE0D4);

        fn_80254AD0(&tmp, pUnk8);
        cur = tmp;
        *pOutF = cur.y - prev.y;

        if (cur.x + cur.z < factor * lbl_804BF7A8) {
            f32 planeVal = lbl_804BF7A8;
            planePoint.set(planeVal, lbl_804C3430, planeVal);
            normal.set(lbl_804C344C, lbl_804C3430, lbl_804C344C);

            if (fn_801BF1F0(&hit, &planePoint, &normal, &cur, &prev) != 0) {
                *pOut = hit;
            } else {
                *pOut = cur;
            }
            break;
        }

        prev = cur;
        i++;
    }
}

/**
 * @brief Object holding a scalar read by fn_8025B680
 */
struct Unk8025B680Obj48 {
    u8 pad00[0x10]; // at 0x0
    f32 field_0x10; // at 0x10
};

/**
 * @brief Object whose virtual call fn_8025B680 reads
 */
class Unk8025B680Obj50 {
public:
    virtual void VF_0x08();
    virtual void VF_0x0C();
    virtual void VF_0x10();
    virtual void VF_0x14();
    virtual void VF_0x18();
    virtual void VF_0x1C();
    virtual void VF_0x20();
    virtual void VF_0x24();
    virtual void VF_0x28();
    virtual void VF_0x2C();
    virtual void VF_0x30();
    virtual void VF_0x34();
    virtual f32 VF_0x38();
};

/**
 * @brief Object operated on by fn_8025B680
 */
struct Unk8025B680 {
    u8 pad_00[0x48];            // at 0x0
    Unk8025B680Obj48* mp48;     // at 0x48
    u8 pad_4C[0x4];             // at 0x4C
    Unk8025B680Obj50* mp50;     // at 0x50
    u8 pad_54[0x285 - 0x54];    // at 0x54
    u8 field_0x285;             // at 0x285
    u8 field_0x286;             // at 0x286
    u8 pad_287[0x2A8 - 0x287];  // at 0x287
    Unk8025AE54Obj* mp2A8;      // at 0x2A8
    u8 pad_2AC[0x310 - 0x2AC];  // at 0x2AC
    Mtx34 mtx310;               // at 0x310
    Mtx34 mtx340;               // at 0x340
};

// TODO(fork): 96.37% registers: the field scalar and the f2 parameter swap
// callee-saved FPRs f30/f31, which shifts the scaling schedule around them;
// the logic, stack layout and call set match.
/**
 * @brief Computes a contact direction and angle for the character
 *
 * @param pObj Object
 * @param pVecA Point tested against the first segment
 * @param f1 Length scale
 * @param pVecB Reference direction
 * @param f2 Radius offset
 * @param pOut1 Output direction
 * @param pOut2 Output point
 * @param pOutAngle Output angle
 * @param pOutFlag Output flag
 * @return Whether the contact was accepted
 */
extern "C" s32 fn_8025B680(Unk8025B680* pObj, Vec* pVecA, Vec* pVecB,
                           Vec* pOut1, Vec* pOut2, f32* pOutAngle,
                           u8* pOutFlag, f32 f1, f32 f2) {
    f32 f31 = pObj->mp48->field_0x10;
    Vec v12c;
    Vec v120;
    Vec v114;
    Vec v108;
    Vec vfc;
    Vec vf0;
    Vec ve4;
    Vec vd8;
    Vec vcc;
    Vec vc0;
    Vec vb4;
    Vec va8;
    Vec v9c;
    Vec v90;
    Vec v84;
    Vec v78;
    Vec v6c;
    Vec v60;
    Vec v54;
    Vec v48;
    Vec v3c;
    Vec v30;
    Vec v24;
    Vec v18;
    Vec vc;
    f32 f8;

    fn_8025AE54((Unk8025AE54*)pObj, &pObj->mtx310, &v12c, &v120);

    f8 = lbl_804C3430;
    if (fn_801BF424(&v12c, &v120, pVecA, &f8,
                    f2 + lbl_804BE09C) != 0) {
        fn_801BF1CC(&v114, pVecA, &v12c);
        fn_801BF1CC(&v108, &v120, &v12c);

        f32 f28 = nw4r::math::VEC3Dot((const nw4r::math::VEC3*)&v114,
                                      (const nw4r::math::VEC3*)&v108) /
                  pObj->mp2A8->mUnk74;
        if (f28 > lbl_804C344C) {
            f28 = lbl_804C344C;
        } else if (f28 < lbl_804C3430) {
            f28 = lbl_804C3430;
        }

        fn_801BF32C(&v6c, &v108, f28);
        fn_801BF308(&vfc, &v12c, &v6c);
        fn_801BF1CC(&vf0, pVecA, &vfc);
        PSVECNormalize(&vf0, &vf0);

        f32 threshold =
            f2 + (f28 * (lbl_804BE09C - lbl_804BE0A0) + lbl_804BE0A0);
        if (f8 < threshold) {
            if (nw4r::math::VEC3Dot((const nw4r::math::VEC3*)&vf0,
                                    (const nw4r::math::VEC3*)pVecB) <
                lbl_804C3430) {
                fn_8025AE54((Unk8025AE54*)pObj, &pObj->mtx340, &ve4, &vd8);
                fn_801BF1CC(&vcc, &v12c, &ve4);
                fn_801BF1CC(&vc0, &v120, &vd8);
                fn_801BF1CC(&vb4, &vfc, &v12c);

                f32 f30 = pObj->mp2A8->mUnk70;
                f30 = PSVECMag(&vb4) / f30;
                f28 = fn_8025BCD4((UnkCharacter*)pObj, f30);

                fn_801BF1CC(&v60, &vc0, &vcc);
                fn_801BF32C(&v54, &v60, f28);
                fn_801BF308(&v48, &vcc, &v54);
                va8 = v48;

                if (PSVECMag(&va8) > lbl_804C3474) {
                    if (lbl_804C3430 != va8.x || lbl_804C3430 != va8.y ||
                        lbl_804C3430 != va8.z) {
                        PSVECNormalize(&va8, &va8);
                    }
                    va8.x *= lbl_804C3474;
                    va8.y *= lbl_804C3474;
                    va8.z *= lbl_804C3474;
                }

                if (f31 < lbl_804BDF94) {
                    va8.x *= lbl_804BDF9C;
                    va8.y *= lbl_804BDF9C;
                    va8.z *= lbl_804BDF9C;
                } else if (f31 < lbl_804BDF90) {
                    va8.x *= lbl_804BDF98;
                    va8.y *= lbl_804BDF98;
                    va8.z *= lbl_804BDF98;
                }

                f32 f4 = pObj->mp50->VF_0x38() *
                             (lbl_804BE098 - lbl_804BE094) +
                         lbl_804BE094;
                f32 f6 = pVecA->y;
                va8.x *= f4;
                va8.y *= f4;
                va8.z *= f4;
                if (f6 > lbl_804BDFA0) {
                    f4 = lbl_804BDFAC;
                } else if (f6 > lbl_804BDFA4) {
                    f4 = (f6 - lbl_804BDFA4) /
                             (lbl_804BDFA0 - lbl_804BDFA4) *
                             (lbl_804BDFAC - lbl_804C344C) +
                         lbl_804C344C;
                } else if (f6 > lbl_804BDFA8) {
                    f4 = (f6 - lbl_804BDFA8) /
                             (lbl_804BDFA4 - lbl_804BDFA8) *
                             (lbl_804C344C - lbl_804BDFB0) +
                         lbl_804BDFB0;
                } else {
                    f4 = lbl_804BDFB0;
                }

                f32 f3 = lbl_804BDF28 / lbl_804BDF84;
                va8.x *= f4;
                va8.y *= f4;
                va8.z *= f4;
                va8.x *= f3;
                va8.y *= f3;
                va8.z *= f3;

                fn_801BF3E8(&v3c, &va8, &vf0);
                v9c = v3c;
                if (lbl_804C3430 != f1) {
                    f32 inv = lbl_804C344C / f1;
                    v9c.x *= inv;
                    v9c.y *= inv;
                    v9c.z *= inv;
                }

                fn_801BF3E8(&v30, pVecB, &vf0);
                v90 = v30;

                bool flag = pObj->field_0x286 != 0 && pObj->field_0x285 != 0;
                f32 f5 = flag ? lbl_804BDF8C : lbl_804BDF88;
                v90.x *= lbl_804C3448;
                v90.y *= lbl_804C3448;
                v90.z *= lbl_804C3448;
                fn_801BF32C(&v24, &v90, lbl_804C344C + f5);
                fn_801BF308(&v18, pVecB, &v24);
                v84 = v18;

                *pOut1 = vf0;

                fn_801BF308(&vc, &v9c, &v84);
                *pOut2 = vc;

                v78 = *pVecB;
                PSVECNormalize(&v78, &v78);

                f32 angle = (f32)acos(nw4r::math::VEC3Dot(
                    (const nw4r::math::VEC3*)&vf0,
                    (const nw4r::math::VEC3*)&v78));
                *pOutAngle = angle;

                fn_8025B1B0((Unk8025B1B0*)pObj, f30, angle);

                f32 mag = PSVECMag(&va8);
                if (angle > lbl_804BE0A4 && f30 > lbl_804BE0A8 &&
                    f30 <= lbl_804BE0AC && mag > lbl_804BE0B0) {
                    *pOutFlag = 1;
                } else {
                    *pOutFlag = 0;
                }
                return 1;
            }
        }
    }
    return 0;
}

/**
 * @brief View of the shared static block used by fn_8025B2C0
 */
struct Unk8025B2C0Static {
    u8 pad_00[0xC];             // at 0x0
    Vec vec0C;                  // at 0xC
    u8 pad_18[0x3C - 0x18];     // at 0x18
    Vec vec3C;                  // at 0x3c
    u8 pad_48[0x1A4 - 0x48];    // at 0x48
    Vec vec1A4;                 // at 0x1a4
    u8 pad_1B0[0x1BC - 0x1B0];  // at 0x1b0
    Vec vec1BC;                 // at 0x1bc
    u8 pad_1C8[0x5D0 - 0x1C8];  // at 0x1c8
};

Unk8025B2C0Static lbl_804A69A8;
extern const char lbl_8038CB50[];
extern const f32 lbl_804C345C;
extern const f32 lbl_804C3470;

extern "C" void fn_80253060(nw4r::math::VEC3* pOut, void* pSource);
extern "C" f32 fn_80254A5C(void* pSource);
extern "C" void fn_802548BC(void* pSource, nw4r::math::VEC3* pVec);
extern "C" f32 fn_802734E0(void* pObj, s32 arg1, s32 arg2, f32 farg);

/**
 * @brief Object fn_8025B2C0 works on
 */
struct Unk8025B2C0Obj {
    u8 pad_00[0x50];             // at 0x0
    RPSysEffect* mpEffect50;     // at 0x50
    RPBsbField* mpField54;       // at 0x54
    u8 pad_58[0x4];              // at 0x58
    void* mpSound5C;             // at 0x5c
    u8 pad_60[0xA8];             // at 0x60
    s32 field_0x108;             // at 0x108
    u8 pad_10C[0x281 - 0x10C];    // at 0x10c
    u8 field_0x281;              // at 0x281
    u8 pad_282[0x285 - 0x282];    // at 0x282
    u8 field_0x285;              // at 0x285
    u8 field_0x286;              // at 0x286
};

/**
 * @brief Updates the character against its field and drives the contact effect
 *
 * @param pObj Character object
 * @param f1 Length scale
 * @return Whether the contact was accepted
 */
// TODO(fork): 88.94% registers: prologue schedule and the callee-saved
// allocation differ; the logic, call set and stack layout match.
extern "C" s32 fn_8025B2C0(Unk8025B2C0Obj* pObj, f32 f1) {
    EGG::Vector3f vec40;
    EGG::Vector3f vec34;
    nw4r::math::VEC3 vec28;
    nw4r::math::VEC3 vec1C;
    f32 fC;
    u8 flag;

    RPBsbField* pField = pObj->mpField54;
    RPBsbFieldData* pData = pField->mpData;
    fn_80254AD0(&vec40, pData);
    fn_80253060(&vec34, pData);
    flag = 0;
    fC = lbl_804C3430;
    if (fn_8025B680((Unk8025B680*)pObj, (Vec*)&vec40, (Vec*)&vec34,
                    (Vec*)&vec28, (Vec*)&vec1C, &fC, &flag, f1,
                    pField->mUnk14) != 0) {
        RPSysEffect* pEffect = pObj->mpEffect50;
        if (flag != 0 || (pObj->field_0x286 != 0 && pObj->field_0x285 != 0)) {
            nw4r::math::VEC3 pos;
            pos.x = vec40.x;
            pos.y = vec40.y;
            pos.z = vec40.z;
            {
                RPSysEffect effect(lbl_8038CB50 + 0x89, 0, 0);
                effect.create();
                effect.setPos(pos);
                effect.update();
            }
            if (pObj->mpField54 != NULL) {
                f32 f = fn_80254A5C(pObj->mpField54->mpData);
                fn_802734E0(pObj->mpSound5C, 6, pObj->field_0x108, f);
                fn_802734E0(pObj->mpSound5C, 7, pObj->field_0x108, f);
            }
            if (pObj->mpField54 != NULL) {
                f32 f = fn_80254A5C(pObj->mpField54->mpData);
                fn_802734E0(pObj->mpSound5C, 0xA, pObj->field_0x108, f);
                fn_802734E0(pObj->mpSound5C, 0xB, pObj->field_0x108, f);
            }
            pEffect->setColor(0xA);
        } else {
            static RPUtlVec3 sAxis(lbl_804C344C, lbl_804C3430, lbl_804C344C);
            f32 dot = nw4r::math::VEC3Dot(
                &sAxis,
                (const nw4r::math::VEC3*)&vec1C);
            if (dot < lbl_804C3430) {
                if (pObj->mpField54 != NULL) {
                    f32 f = fn_80254A5C(pObj->mpField54->mpData);
                    fn_802734E0(pObj->mpSound5C, 0xE, pObj->field_0x108, f);
                    fn_802734E0(pObj->mpSound5C, 0xF, pObj->field_0x108, f);
                }
            } else {
                if (pObj->mpField54 != NULL) {
                    f32 f = fn_80254A5C(pObj->mpField54->mpData);
                    fn_802734E0(pObj->mpSound5C, 0xC, pObj->field_0x108, f);
                    fn_802734E0(pObj->mpSound5C, 0xD, pObj->field_0x108, f);
                }
            }
            pEffect->setColor(5);
        }

        f32 fAngle = lbl_804C344C + (lbl_804C3470 - fC);
        if (fAngle > lbl_804C345C) {
            fAngle = lbl_804C345C;
        } else if (fAngle < lbl_804C344C) {
            fAngle = lbl_804C344C;
        }

        if (pObj->field_0x286 != 0 && pObj->field_0x285 != 0) {
            pData->mUnk78 = lbl_804A69A8.vec3C.x;
            pData->mUnk7C = lbl_804A69A8.vec3C.y;
            pData->mUnk80 = lbl_804A69A8.vec3C.z;
        } else if (nw4r::math::VEC3LenSq((const nw4r::math::VEC3*)&vec28) >
                   lbl_804C3458) {
            fn_802548BC(pData, &vec28);
        }
        pData->mUnk6C = vec1C.x;
        pData->mUnk70 = vec1C.y;
        pData->mUnk74 = vec1C.z;
        pData->mUnk84 = lbl_804A69A8.vec0C.x;
        pData->mUnk88 = lbl_804A69A8.vec0C.y;
        pData->mUnk8C = lbl_804A69A8.vec0C.z;
        pObj->field_0x281 = 1;
        return 1;
    }
    return 0;
}

/**
 * @brief Object holding the table called by fn_8025AF38
 */
class Unk8025AF38VObj {
public:
    u8 pad_00[0x44]; // at 0x0

    virtual void VF_0x08();
    virtual void VF_0x0C();
    virtual void VF_0x10();
    virtual void VF_0x14();
    virtual void VF_0x18();
    virtual void VF_0x1C();
    virtual void VF_0x20();
    virtual void VF_0x24();
    virtual void VF_0x28();
    virtual void VF_0x2C();
    virtual void VF_0x30();
    virtual void VF_0x34();
    virtual void VF_0x38();
    virtual void VF_0x3C(u16 value, void* pUnk); // at 0x3C
};

/**
 * @brief Second level object reached through the field at 0x40
 */
struct Unk8025AF38Inner {
    u8 pad_00[0xA8];          // at 0x0
    Unk8025AF38VObj* mpUnkA8; // at 0xA8
};

/**
 * @brief Object operated on by fn_8025AF38
 */
struct Unk8025AF38 {
    u8 pad_00[0x40];       // at 0x0
    Unk8025AF38Inner* mpInner; // at 0x40
    u8 pad_44[0xBC];       // at 0x44
    u32 mUnk100;           // at 0x100
    u8 pad_104[0x208];     // at 0x104
    f32 mUnk30C;           // at 0x30C
};

// Extern Data

// Extern Functions
extern "C" void __construct_array(void* pArray, void* pCtor, void* pDtor,
                                  u32 elemSize, u32 count);
extern "C" void fn_802588A0(void* pObj, void* pMtx, int value);
extern "C" void fn_80258AC4(void* pObj, EGG::Matrix34f* pMtxIn,
                           nw4r::math::MTX34* pOut);
extern "C" void fn_801BEFC4(nw4r::math::MTX34* pOut,
                           const nw4r::math::MTX34* pA,
                           const nw4r::math::MTX34* pB, f32 t);

/**
 * @brief Updates the body matrix from the joint matrices of the avatar
 *
 * @param pThis Object
 * @param pMtx Output matrix
 */
extern "C" void fn_8025AF38(Unk8025AF38* pThis, nw4r::math::MTX34* pMtx) {
    EGG::Matrix34f jointMtx;
    EGG::Matrix34f refMtx;
    EGG::Matrix34f handMtx;
    EGG::Matrix34f basis;
    EGG::Matrix34f mtx;
    EGG::Matrix34f outMtx;
    Vec v8;
    Vec tmp;
    s32 i;

    ((RPSysKokeshi*)pThis->mpInner)->GetHeadJointMtx(&jointMtx);

    fn_801BEC2C(&v8, &jointMtx, 3);

    pThis->mpInner->mpUnkA8->VF_0x3C((u16)pThis->mUnk100, &handMtx);

    fn_802588A0(pThis, &handMtx, 2);

    handMtx.m[0][3] = v8.x;
    handMtx.m[1][3] = v8.y;
    handMtx.m[2][3] = v8.z;

    pThis->mpInner->mpUnkA8->VF_0x3C(0, &refMtx);

    static RPUtlVec3 sAxes[3];

    for (i = 0; i < 3; i++) {
        fn_801BEC2C(&tmp, &refMtx, i);
        *(Vec*)&sAxes[i] = tmp;
    }

    basis.m[0][0] = sAxes[1].x;
    basis.m[1][0] = sAxes[1].y;
    basis.m[2][0] = sAxes[1].z;
    basis.m[0][1] = sAxes[2].x;
    basis.m[1][1] = sAxes[2].y;
    basis.m[2][1] = sAxes[2].z;
    basis.m[0][2] = sAxes[0].x;
    basis.m[1][2] = sAxes[0].y;
    basis.m[2][2] = sAxes[0].z;
    basis.m[0][3] = v8.x;
    basis.m[1][3] = v8.y;
    basis.m[2][3] = v8.z;

    fn_802588A0(pThis, &basis, 2);

    fn_801BEFC4(&outMtx, &handMtx, &basis, pThis->mUnk30C);

    mtx = outMtx;
    fn_80258AC4(pThis, &mtx, pMtx);
}

// TODO(fork): 93.91% registers: the shared static block accesses still go
// through a materialized symbol address and the FSqrt/clamp temporaries land in
// swapped FPRs; the structure, call set and store order match.
/**
 * @brief Updates the ball-tracking direction and offset vectors
 *
 * @param pObj Target object
 * @param pVec Reference position
 */
extern "C" void fn_8025A80C(Unk803C591C* pObj, Vec* pVec) {
    Vec vec80;
    Vec dir;
    Vec axis2;
    Vec sub;
    Vec v50;
    Vec vec44;
    Vec scaled;
    Vec v2c;
    Vec v20;
    Vec scaled2;
    Vec axisOut;

    f32 posY = pVec->y;
    Vec* pSrc = &lbl_804A69A8.vec1A4;
    if (pObj->mUnkF5) {
        pSrc = &lbl_804A69A8.vec1BC;
    }
    dir.x = pSrc->x;
    dir.y = pSrc->y;
    dir.z = pSrc->z;

    f32 offset = 0.0f;
    bool over = false;
    if (posY > lbl_804BDFBC) {
        offset = posY - lbl_804BDFBC;
        over = true;
        if (offset > lbl_804BDFC0) {
            offset = lbl_804BDFC0;
        }
        dir.y += offset;
    }

    static RPUtlVec3 sAxis(-1.0f, 0.0f, 1.0f);

    Vec* pAxis;
    if (pObj->mUnkF5) {
        fn_801BF32C(&scaled, (Vec*)&sAxis, -1.0f);
        pAxis = &scaled;
    } else {
        pAxis = (Vec*)&sAxis;
    }
    axis2.x = pAxis->x;
    axis2.y = pAxis->y;
    axis2.z = pAxis->z;

    fn_801BF1CC(&sub, pVec, &dir);
    f32 y = sub.y;
    sub.y = 0.0f;
    f32 mag = PSVECMag(&sub);
    f32 y2 = y * y;
    f32 c = lbl_804BDF30 + 8.2f * lbl_804BDF44;
    f32 radicand = c * c - y2;
    f32 root = nw4r::math::FSqrt(radicand);
    f32 value = mag - root;
    f32 low = -lbl_804BDFC4;
    if (value > 0.0f) {
        value = 0.0f;
    } else if (value < low) {
        value = low;
    }
    fn_801BF32C(&v2c, &axis2, value);
    vec80.x = v2c.x;
    vec80.z = v2c.z;
    vec80.y = offset;

    if (!over) {
        fn_801BF1CC(&v20, pVec, &dir);
        fn_801BF1CC(&v50, &v20, &vec80);
        f32 lenSq = v50.x * v50.x + v50.y * v50.y + v50.z * v50.z;
        bool small = lenSq <= 1.1920928955078125e-07f;
        if (small) {
            Vec* pAxis2;
            if (pObj->mUnkF5) {
                fn_801BF32C(&scaled2, (Vec*)&sAxis, -1.0f);
                pAxis2 = &scaled2;
            } else {
                pAxis2 = (Vec*)&sAxis;
            }
            v50.x = pAxis2->x;
            v50.y = pAxis2->y;
            v50.z = pAxis2->z;
        } else {
            PSVECNormalize(&v50, &v50);
        }

        fn_801BEC64(&v50, 1, -1, lbl_804BDFC8);

        vec44.x = -1.0f;
        vec44.y = 0.0f;
        vec44.z = 1.0f;
        if (pObj->mUnkF5) {
            vec44.x *= -1.0f;
            vec44.y *= -1.0f;
            vec44.z *= -1.0f;
        }

        if (nw4r::math::VEC3Dot((const nw4r::math::VEC3*)&v50,
                                (const nw4r::math::VEC3*)&vec44) < 0.0f) {
            v50.x *= -1.0f;
            v50.z *= -1.0f;
        }

        fn_8025ABEC(&axisOut, (Unk8025ABEC*)pObj);
        pObj->mUnk49C = axisOut.x;
        pObj->mUnk4A0 = axisOut.y;
        pObj->mUnk4A4 = axisOut.z;
        pObj->mUnk4A8 = v50.x;
        pObj->mUnk4AC = v50.y;
        pObj->mUnk4B0 = v50.z;
        f32 color = lbl_804BE0CC;
        pObj->mUnk4B4 = 0.0f;
        pObj->mUnk4B8 = color;
    }

    f32 color = lbl_804BE0CC;
    pObj->mUnk478 = lbl_804A69A8.vec0C.x;
    pObj->mUnk47C = lbl_804A69A8.vec0C.y;
    pObj->mUnk480 = lbl_804A69A8.vec0C.z;
    pObj->mUnk484 = vec80.x;
    pObj->mUnk488 = vec80.y;
    pObj->mUnk48C = vec80.z;
    pObj->mUnk490 = 0.0f;
    pObj->mUnk494 = color;
}

Vec lbl_804A6AA4;

/**
 * @brief Object operated on by fn_8025B1B0
 */
struct Unk8025B1B0 {
    u8 pad_00[0x54];         // at 0x0
    u8* mpSub;              // at 0x54
    u8 pad_58[0x270 - 0x58]; // at 0x58
    f32 field_270;          // at 0x270
    f32 field_274;          // at 0x274
    u8 pad_278[0x283 - 0x278]; // at 0x278
    u8 field_283;           // at 0x283
};

/**
 * @brief First sub-object of Unk8025B1B0
 */
struct Unk8025B1B0Sub {
    u8 pad_00[0x8]; // at 0x0
    void* mpTarget; // at 0x8
};

/**
 * @brief Target object written by fn_8025B1B0
 */
struct Unk8025B1B0Target {
    u8 pad_00[0xB0]; // at 0x0
    f32 field_0xB0;  // at 0xb0
    f32 field_0xB4;  // at 0xb4
};

// TODO(fork): 93.65% registers: the tail's product/store interleave and the
// whole/rest FPRs still differ from retail; the shape and branches match.
/**
 * @brief Scales the two inputs and writes the object's counters
 *
 * @param pObj Object
 * @param f1 First input
 * @param f2 Second input
 */
extern "C" void fn_8025B1B0(Unk8025B1B0* pObj, f32 f1, f32 f2) {
    f32 maxAngle = lbl_804C345C;
    u8* pSub = pObj->mpSub;

    if (f2 > maxAngle) {
        f2 = maxAngle;
    } else if (f2 < lbl_804C3450) {
        f2 = lbl_804C3450;
    }

    f32 scale;
    if (f1 < lbl_804C3460) {
        scale = lbl_804BDF60;
    } else {
        scale = lbl_804BE0B4;
    }

    f32 value = f2 - lbl_804C3450;
    value *= scale;

    if (f1 < lbl_804C3464) {
        value *= f1;
        if (value < lbl_804C3430) {
            value = lbl_804C3430;
        }
    } else if (value < lbl_804C344C) {
        value = lbl_804C344C;
    }

    if (lbl_804BDF5C != 0 && pObj->field_283 != 0) {
        f32 whole = (f32)(s32)value;
        f32 rest = whole - lbl_804C344C;

        if (rest < lbl_804C3430) {
            rest = lbl_804C3430;
        }

        Unk8025B1B0Target* pTarget =
            (Unk8025B1B0Target*)((Unk8025B1B0Sub*)pSub)->mpTarget;
        f32 vB4 = lbl_804BE0BC * lbl_804BF7A0;

        pObj->field_270 = whole;
        pObj->field_274 = lbl_804BE0B8 * lbl_804BF7A0;
        pTarget->field_0xB0 = rest;
        pTarget->field_0xB4 = vB4;
    }
}

extern f32 lbl_804BDF74;
extern f32 lbl_804BDF78;
extern f32 lbl_804BDF7C;
extern f32 lbl_804BDF80;
extern f32 lbl_804BE0C4;
extern "C" void fn_80258978(EGG::Vector3f* pOut, void* pObj);

// TODO(fork): 97.67% scheduling: the field-distance flag starts at 0 before
// the vector loads here while retail sets its 0 on the false branch.
/**
 * @brief Updates the active-character state from the field timer and position
 *
 * @param pObj Object
 */
extern "C" void fn_8025AC2C(Unk803C591C* pObj) {
    EGG::Vector3f fieldPos;
    EGG::Vector3f targetPos;
    EGG::Vector3f diff;
    EGG::Vector3f delta;
    EGG::Vector3f step;
    EGG::Vector3f next;
    EGG::Vector3f origin;
    EGG::Vector3f ref;
    EGG::Vector3f offset;

    if (pObj->mpUnk54 == NULL) {
        return;
    }

    RPBsbFieldData* pData = ((RPBsbField*)pObj->mpUnk54)->mpData;
    fn_80254AD0(&fieldPos, pData);

    if (((RPBsbField*)pObj->mpUnk54)->mUnk0D == 0) {
        return;
    }

    if (pData->mUnkAD != 0) {
        f32 value = pData->mUnkB8;
        if (value > lbl_804BDF78) {
            pObj->mUnk124 = 0;
            return;
        }
        if (value > lbl_804BDF74) {
            fn_8025AE38((Vec*)&targetPos, (Unk8025AE38*)pObj);
            fn_801BF1CC((Vec*)&delta, (Vec*)&fieldPos, (Vec*)&targetPos);
            fn_801BF32C((Vec*)&step, (Vec*)&delta, lbl_804BE0C4);
            fn_801BF308((Vec*)&next, (Vec*)&targetPos, (Vec*)&step);
            targetPos = next;
            pObj->mUnk124 = 1;
            pObj->mVec148.x = targetPos.x;
            pObj->mVec148.y = targetPos.y;
            pObj->mVec148.z = targetPos.z;
            return;
        }
        pObj->mUnk124 = 1;
        return;
    }

    Unk80260314Obj* pChar = (Unk80260314Obj*)pObj->mpUnk2B4;
    if (pChar != NULL && pChar->mUnk484 != 0) {
        pObj->mUnk124 = 0;
    }

    fn_80258978(&origin, pObj);
    fn_801BF1CC((Vec*)&diff, (Vec*)&fieldPos, (Vec*)&origin);
    f32 mag = PSVECMag((Vec*)&diff);

    offset.x = -lbl_804BDF80;
    offset.y = 0.0f;
    offset.z = -lbl_804BDF80;
    fn_801BF308((Vec*)&ref, (Vec*)&pObj->mVecDC, (Vec*)&offset);

    s32 towardField = 0;
    if (fieldPos.x + fieldPos.z + (-1.0f) * ref.x + (-1.0f) * ref.z < 0.0f) {
        towardField = 1;
    }
    if (towardField) {
        pObj->mUnk124 = 1;
        return;
    }

    if (mag < lbl_804BDF7C) {
        pObj->mUnk124 = 1;
        pObj->mVec148.x = fieldPos.x;
        pObj->mVec148.y = fieldPos.y;
        pObj->mVec148.z = fieldPos.z;
    }
}
