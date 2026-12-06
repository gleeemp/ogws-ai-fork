#include <types.h>

// Forward declarations
struct UnkCharacter;

/**
 * @brief 3D vector used by this unit
 */
struct Vec3 {
    f32 x;  // at 0x0
    f32 y;  // at 0x4
    f32 z;  // at 0x8
};

/**
 * @brief Quaternion used by fn_8025BF00
 */
struct Quaternion {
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
    u8 pad_10[0x18];   // at 0x10
    Unk3Words field_0x28;  // at 0x28
    u8 pad_34[0xC];    // at 0x34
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
extern Vec3 lbl_804A6AA4;
extern Vec3 lbl_804A6EF4;
extern u8 lbl_804BF798;
extern u8 lbl_804A6F9C[];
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
extern f32 lbl_804C3458;
extern f32 lbl_804C3448;
extern f32 lbl_804C344C;
extern f32 lbl_804C3460;
extern f32 lbl_804C3478;
extern f32 lbl_804C347C;

// Declarations of functions defined in other units
extern "C" void* __dl__FPv(void* pMem);
extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 elemSize,
                              u32 count);
extern "C" void fn_801BEA7C(void* pObj);
extern "C" void fn_801BEC2C(Vec3* pOut, void* pMtx, int column);
extern "C" void fn_801BEB14(void* pMtx, Quaternion* pQuat);
extern "C" void fn_801BEC64(Vec3* pOut, int axis, void* pSrc, f32 f);
extern "C" void fn_801BF088(Quaternion* pOut, Vec3* pA, Vec3* pB);
extern "C" void fn_801BF1CC(Vec3* pOut, Vec3* pA, Vec3* pB);
extern "C" void fn_801BF308(Vec3* pOut, Vec3* pA, Vec3* pB);
extern "C" void fn_801BF32C(Vec3* pOut, Vec3* pVec, f32 f);
extern "C" void PSVECNormalize(f32* pSrc, f32* pDst);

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
extern "C" void fn_8025AE38(Vec3* pOut, Unk8025AE38* pObj) {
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
extern "C" void fn_8025ABEC(Vec3* pOut, Unk8025ABEC* pObj) {
    if (pObj->field_0xF5) {
        fn_801BF32C(pOut, &lbl_804A6AA4, lbl_804C3448);
    } else {
        *pOut = lbl_804A6AA4;
    }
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
        __dl__FPv(pMem);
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
    Vec3 field_0x2B8;  // at 0x2b8
    Vec3 field_0x2C4;  // at 0x2c4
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
extern "C" void fn_8025BF00(Unk8025BF00* pThis, Vec3* pVec, f32 f1, f32 f2,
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
        PSVECNormalize((f32*)&pThis->field_0x2C4, (f32*)&pThis->field_0x2C4);
    }

    fn_801BEC64(&pThis->field_0x2C4, 1, p5, f2);
    fn_801BEC64(&pThis->field_0x2C4, 2, p6, f3);

    Vec3 f;
    Vec3 e;
    Quaternion g;
    Vec3 h;
    Vec3 a;
    Vec3 b;
    Vec3 c;
    Vec3 d;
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
extern "C" void fn_8025C13C(Vec3* pOut, void*, Vec3* pVec) {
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
extern "C" void fn_8025C0AC(Vec3* pOut, void* pA, void* pB, f32 f) {
    Vec3 a;
    Vec3 b;
    Vec3 c;
    fn_801BF1CC(&a, (Vec3*)pB, (Vec3*)pA);
    fn_801BF32C(&b, &a, f);
    fn_801BF308(&c, (Vec3*)pA, &b);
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
extern "C" void fn_8025C188(Vec3* pOut, UnkCharacter* pObj, Vec3* pVec) {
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
extern "C" void fn_8025C1D0(Vec3* pOut, Unk8025C1D0* pObj) {
    Vec3 v;
    u8* pVt = pObj->mpVtable;
    ((void (*)(Vec3*, void*))(*(void***)pVt)[0x30 / 4])(&v, pVt);
    if (lbl_804BF798) {
        pOut->y = lbl_804C3448 * v.x;
        pOut->x = v.y;
        pOut->z = v.z;
    } else if (((int (*)(void*))(*(void***)pVt)[0x54 / 4])(pVt)) {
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
extern "C" void fn_8025AE54(Unk8025AE54* pThis, Mtx34* pMtx, Vec3* pOutA,
                            Vec3* pOutB) {
    Vec3 v;
    Vec3 a;
    Vec3 n;
    Vec3 t;
    Vec3 u;
    Vec3 w;

    v.x = pMtx->m[0][3];
    v.y = pMtx->m[1][3];
    v.z = pMtx->m[2][3];

    fn_801BEC2C(&a, pMtx, 1);
    PSVECNormalize((f32*)&a, (f32*)&a);
    fn_801BF32C(&n, &a, lbl_804BDF30);
    fn_801BF308(&t, &v, &n);
    *pOutA = t;

    fn_801BF32C(&u, &a, ((Unk8025AE54Obj*)pThis->mpUnk2A8)->mUnk70);
    fn_801BF308(&w, pOutA, &u);
    *pOutB = w;
}
