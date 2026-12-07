#include <types.h>

#include <egg/math.h>

#include <Pack/RPKernel/RPSysKokeshi.h>

// Forward declarations
struct UnkCharacter;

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
    virtual void VF_0x30(Vec* pOut);  // at 0x30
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
    u8 pad_00[0x50];   // at 0x0
    u8* mpVtable;      // at 0x50
    u8 pad_54[0xA1];   // at 0x54
    u8 field_0xF5;     // at 0xf5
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
extern u8 lbl_804BF798;
extern Vec lbl_804A6F9C[3];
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
extern f32 lbl_804C3430;
extern f32 lbl_804C3420;
extern s32 lbl_804BDF10;
extern s32 lbl_804BDF14;
extern f32 lbl_804BDF18;
extern f32 lbl_804C3458;
extern f32 lbl_804C3448;
extern f32 lbl_804C344C;
extern f32 lbl_804C3460;
extern f32 lbl_804C3478;
extern f32 lbl_804C347C;

// Declarations of functions defined in other units
extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 elemSize,
                              u32 count);
extern "C" s32 __ptmf_test(void* pPmf);
extern "C" void fn_801BEA7C(void* pObj);
extern "C" void fn_801BEC2C(Vec* pOut, void* pMtx, int column);
extern "C" void fn_801BEB14(void* pMtx, UnkQuaternion* pQuat);
extern "C" void fn_801BEC64(Vec* pOut, int axis, void* pSrc, f32 f);
extern "C" void fn_801BF088(UnkQuaternion* pOut, Vec* pA, Vec* pB);
extern "C" void fn_801BF1CC(Vec* pOut, Vec* pA, Vec* pB);
extern "C" void fn_801BF308(Vec* pOut, Vec* pA, Vec* pB);
extern "C" void fn_801BF32C(Vec* pOut, Vec* pVec, f32 f);

/**
 * @brief Empty stub
 */
extern "C" void fn_8025A4D0(void) {}

/**
 * @brief Copies a vector out of the object
 *
 * @param pOut Output vector
 * @param pObj Object
 */
extern "C" void fn_8025AE38(Vec* pOut, Unk8025AE38* pObj) {
    pOut->x = pObj->field_0x148;
    pOut->y = pObj->field_0x14C;
    pOut->z = pObj->field_0x150;
}

/**
 * @brief Destroys a static array of objects
 */
extern "C" void fn_8025B194(void) {
    __destroy_arr(lbl_804A6F9C, (void*)fn_801BEA7C, 0xC, 3);
}


/**
 * @brief Copies the global vector, or forwards to the animation code
 *
 * @param pOut Output vector
 * @param pObj Object
 */
extern "C" void fn_8025ABEC(Vec* pOut, Unk8025ABEC* pObj) {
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
extern "C" f32 fn_8025BCD4(f32 f) {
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
 * @param f2 Second angle
 * @param f3 Third angle
 * @param p5 First matrix
 * @param p6 Second matrix
 */
extern "C" void fn_8025BF00(Unk8025BF00* pThis, Vec* pVec, f32 f1, f32 f2,
                            f32 f3, void* p5, void* p6) {
    f32 x = pVec->x;
    f32 y = pVec->y;
    f32 z = pVec->z;
    f32 len2 = x * x + y * y + z * z;

    bool cond = len2 > lbl_804C3458;
    if (cond) {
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
    f32 z = pVec->z;
    f32 c = lbl_804C3430;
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

/**
 * @brief Computes a direction vector from the object's state
 *
 * @param pOut Output vector
 * @param pObj Object
 * @param pVec Input vector
 */
extern "C" void fn_8025C188(Vec* pOut, UnkCharacter* pObj, Vec* pVec) {
    pOut->z = pVec->y * lbl_804BDF64;
    pOut->x = -pVec->x * lbl_804BDF64;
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
// TODO(fork): 99.84% registers: the first call still reads the vtable with a
// raw cast and puts its temporary in r5 where retail uses r12.
extern "C" void fn_8025C1D0(Vec* pOut, Unk8025C1D0* pObj) {
    Vec v;
    u8* pVt = pObj->mpVtable;
    // TODO(fork): the table entries pass a Vec as `this` (r3) and the interface object in r4, so these are two
    // manual dispatches: a virtual call on the interface moves it to r3 and loses the match.
    ((void (*)(Vec*, void*))(*(void***)pVt)[0x30 / 4])(&v, pVt);
    if (lbl_804BF798) {
        pOut->y = lbl_804C3448 * v.x;
        pOut->x = v.y;
        pOut->z = v.z;
    } else if (((Unk8025C1D0Vt*)pVt)->VF_0x54()) {
        *pOut = v;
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
                            Vec* pOutB) {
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
extern "C" s8 lbl_804BF7C1;
extern "C" u8 lbl_804A6F90[];

// Extern Functions
extern "C" void __construct_array(void* pArray, void* pCtor, void* pDtor,
                                  u32 elemSize, u32 count);
extern "C" void __register_global_object(void* pObj, void* pDtor, void* pNode);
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

    if (!lbl_804BF7C1) {
        __construct_array(lbl_804A6F9C, (void*)fn_8025A4D0,
                          (void*)fn_801BEA7C, 0xC, 3);
        __register_global_object(NULL, (void*)fn_8025B194, lbl_804A6F90);
        lbl_804BF7C1 = 1;
    }

    for (i = 0; i < 3; i++) {
        fn_801BEC2C(&tmp, &refMtx, i);
        lbl_804A6F9C[i] = tmp;
    }

    basis.m[0][0] = lbl_804A6F9C[1].x;
    basis.m[1][0] = lbl_804A6F9C[1].y;
    basis.m[2][0] = lbl_804A6F9C[1].z;
    basis.m[0][1] = lbl_804A6F9C[2].x;
    basis.m[1][1] = lbl_804A6F9C[2].y;
    basis.m[2][1] = lbl_804A6F9C[2].z;
    basis.m[0][2] = lbl_804A6F9C[0].x;
    basis.m[1][2] = lbl_804A6F9C[0].y;
    basis.m[2][2] = lbl_804A6F9C[0].z;
    basis.m[0][3] = v8.x;
    basis.m[1][3] = v8.y;
    basis.m[2][3] = v8.z;

    fn_802588A0(pThis, &basis, 2);

    fn_801BEFC4(&outMtx, &handMtx, &basis, pThis->mUnk30C);

    mtx = outMtx;
    fn_80258AC4(pThis, &mtx, pMtx);
}

/**
 * @brief Copies the object state and the vector into the object
 *
 * @param pObj Object
 * @param pVec Vector to copy
 */
// TODO(fork): 72.90% registers: retail loads x, y, z (f3, f2, f1) before the
// 0x0C store; here the store is scheduled first and the vector copy uses f0..f2.
extern "C" void fn_80259FFC(UnkCharacter* pObj, Vec* pVec) {
    pObj->field_0x0C = pObj->field_0x08;

    pObj->field_0x34.set(pVec->x, pVec->y, pVec->z);

    u32* pWord = (u32*)&lbl_803C5520;
    pObj->field_0x28.word_0 = *pWord++;
    pObj->field_0x28.word_4 = *pWord++;
    pObj->field_0x28.word_8 = *pWord;

    pObj->field_0x1C = pObj->field_0x20 = pObj->field_0x24 = lbl_804C3420;
}

/**
 * @brief Object holding the value ring of fn_8025A04C
 */
struct Unk8025A04C {
    u8 pad_00[0x14]; // at 0x0
    f32* mpValues;   // at 0x14
    s32 field_0x18;  // at 0x18
};

// TODO(fork): 80.08% registers: the 8x unrolled ring sum allocates each
// (idx + i) lazily where retail precomputes them all into r21..r5 first.
/**
 * @brief Mean of the recorded values over the last window
 *
 * @param pObj Object
 * @return Mean value
 */
extern "C" f32 fn_8025A04C(Unk8025A04C* pObj) {
    s32 count = lbl_804BDF10 - lbl_804BDF14;
    s32 idx = pObj->field_0x18;
    f32 sum = lbl_804C3420;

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
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                      u32 elemSize, u32 count);

/**
 * @brief Resets the recorded vectors and values
 *
 * @param pObj Object
 */
// TODO(fork): 95.93% scheduling: retail stores each vector z, y, x
extern "C" void fn_8025A270(Unk80259C14* pObj) {
    pObj->field_0x08 = 0;
    pObj->field_0x0C = 0;
    pObj->field_0x10 = 0;
    pObj->field_0x28 = __ptmf_null;

    for (s32 i = 0; i < 0x1F4; i++) {
        pObj->mpVecs[i].set(0.0f, 0.0f, 0.0f);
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
extern "C" void* fn_8025A428(Unk80259C14* pObj) {
    pObj->mpVtable = lbl_803C5538;
    pObj->mpVecs = NULL;
    pObj->field_0x08 = 0;
    pObj->field_0x0C = 0;
    pObj->field_0x10 = 0;
    pObj->mpFloats = NULL;
    pObj->field_0x18 = 0;
    pObj->field_0x28 = __ptmf_null;

    pObj->mpVecs = (EGG::Vector3f*)__construct_new_array(
        ::operator new(0x1780), (void*)fn_8025A4D0, (void*)fn_801BEA7C, 0xC,
        0x1F4);
    pObj->mpFloats = (f32*)::operator new(lbl_804BDF10 * 4);

    return pObj;
}

/**
 * @brief Object whose function table fn_8025A4D4 calls through
 */
struct Unk8025A4D4Inner {
    u8 pad_00[0x44]; // at 0x0
    Mtx34* (*mpFunc_0x44)(void* pObj, u16 index); // at 0x44
};

/**
 * @brief Object holding the table called by fn_8025A4D4
 */
struct Unk8025A4D4Arg {
    u8 pad_00[0x44];          // at 0x0
    Unk8025A4D4Inner* mpInner; // at 0x44
};

/**
 * @brief Object operated on by fn_8025A4D4
 */
struct Unk8025A4D4 {
    u8 pad_00[0xF5];     // at 0x0
    u8 field_0xF5;       // at 0xf5
    u8 pad_00F6[0x1DA];  // at 0xf6
    f32 field_0x2D0;     // at 0x2d0
};

extern u16 lbl_804BE0D8;
extern u16 lbl_804BE0DA;
extern u16 lbl_804BE0DC;
extern f32 lbl_804BE014;
extern f32 lbl_804BE0E0;
extern f32 lbl_804BE0E4;
extern "C" void fn_801BEB18(void* pMtx);
extern "C" void fn_801BEB00(void* pMtx, f32 rx, f32 ry, f32 rz);

/**
 * @brief Applies the object's rotation and offset to the matrices of the argument
 *
 * @param pThis Object
 * @param pArg Argument object
 */
// TODO(fork): 95.04% scheduling: the table calls keep the target in r12 in
// retail; here the function-pointer field call uses a temp register
extern "C" void fn_8025A4D4(Unk8025A4D4* pThis, Unk8025A4D4Arg* pArg) {
    Mtx34* pMtx = pArg->mpInner->mpFunc_0x44(pArg, lbl_804BE0D8);

    f32 f = pThis->field_0x2D0;
    if (pThis->field_0xF5) {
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

    vCol.x *= lbl_804BE014;
    vCol.y *= lbl_804BE014;
    vCol.z *= lbl_804BE014;

    Vec pos;
    Vec v;
    fn_801BF308(&v, (Vec*)&vTrans, (Vec*)&vCol);
    pos.x = v.x;
    pos.y = v.y;
    pos.z = v.z;

    pMtx = pArg->mpInner->mpFunc_0x44(pArg, lbl_804BE0DC);
    pMtx->m[0][3] = pos.x;
    pMtx->m[1][3] = pos.y;
    pMtx->m[2][3] = pos.z;

    pMtx = pArg->mpInner->mpFunc_0x44(pArg, lbl_804BE0DA);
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
extern f32 lbl_804C3450;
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
// TODO(fork): 98.02% scheduling: loop body and prologue load order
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
        *pOutF = tmp.y - prev.y;

        f32 planeVal = lbl_804BF7A8;
        if (cur.x + cur.z < factor * planeVal) {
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
