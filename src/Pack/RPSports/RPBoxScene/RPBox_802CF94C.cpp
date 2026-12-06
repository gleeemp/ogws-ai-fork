#include <types.h>

#include <Pack/RPUtility.h>
#include <nw4r/math.h>
#include <revolution/MTX.h>

// Declarations of data defined in this unit
extern "C" const s8 lbl_804C4E08;
extern "C" const f32 lbl_804C4E40;
extern "C" const f32 lbl_804C4E5C;
extern "C" const f32 lbl_804C4E60;
extern "C" f32 lbl_804C4E10;
extern "C" f32 lbl_804C4E14;
extern "C" f32 lbl_804C4E18;
extern "C" f32 lbl_804C4E1C;
extern "C" f32 lbl_804C4E20;
extern "C" f32 lbl_804C4E4C;
extern "C" f32 lbl_804C4E50;
extern "C" f32 lbl_804C4E54;
extern "C" f32 lbl_804BDC2C;
extern "C" f32 lbl_804BDC30;

// Declarations of functions defined in other units
extern "C" int fn_802D98BC(void* pObj, int value);
extern "C" void fn_802FD504(void* pObj);
extern "C" void fn_801BA284(void* pObj, void* pIn, f32 a, f32 b, f32 c);
extern "C" void fn_802FCE9C(void* pA, void* pB, f32 a, f32 b, f32 c, f32 d,
                           f32 e, f32 f);
extern "C" void fn_80305BE8(void* pObj, s32 idx, f32 value);
extern "C" s32 fn_80305BCC(void* pObj);
extern "C" u32 fn_802FD2F4(void* pObj);
extern "C" void fn_802FD4C8(void* pObj);
extern "C" void fn_802FD5A8(void* pObj, f32* p1, f32* p2, f32* p3, f32 value);
extern "C" void fn_80306A8C(void* pObj, u32 arg);
extern "C" void fn_80306BD4(void* pObj);
extern "C" void fn_802FE090(void* pObj);
extern "C" void fn_802FD4E4(void* pObj);
extern "C" void fn_802FD5A4(void* pObj);
extern "C" void fn_802D8CE4(void* pObj);
extern "C" void fn_802D8C94(void* pObj, void* pArg, f32 a, f32 b);
extern "C" const f32 lbl_804C4E00[2];
extern "C" const f32 lbl_8038FBC8[3];
extern "C" const f32 lbl_804C4DF0[2];
extern "C" const f32 lbl_804C4E6C;
extern "C" const f32 lbl_804C4DF8[2];

struct Unk804BF958Sub {
    u8 pad_0[0x4A];
    u16 m4A;   // at 0x4A
};

struct Unk804BF958 {
    u8 pad_0[0xB4];
    Unk804BF958Sub* mpB4;   // at 0xB4
};

extern "C" Unk804BF958* lbl_804BF958;

/**
 * @brief Object driven by this unit
 */
struct Unk802CF94C {
    void* mpUnk0;              // at 0x0
    u8 pad_004[0x24 - 0x4];
    s32 mUnk24;                // at 0x24
    s32 mUnk28;                // at 0x28
    u8 pad_02C[0x40 - 0x2C];
    void* mpUnk40;             // at 0x40
    u32 mUnk44;                // at 0x44
    f32 mUnk48;                // at 0x48
    u8 pad_04C[0x5C - 0x4C];
    s32 mUnk5C;                // at 0x5C
    void* mpUnk60;             // at 0x60
    f32 mUnk64;                // at 0x64
    u8 pad_068[0x138 - 0x68];
    u32 mUnk138;               // at 0x138
    u32 mUnk13C;               // at 0x13C
    u8* mpUnk140;              // at 0x140
    void** mpVtbl144;          // at 0x144
    u32 mUnk148;               // at 0x148
    s32 mUnk14C;               // at 0x14C
    void* mpUnk150;            // at 0x150
    void* mpUnk154;            // at 0x154
    f32 mUnk158;               // at 0x158
    f32 mUnk15C;               // at 0x15C
    f32 mUnk160;               // at 0x160
    u8 pad_164[0x21C - 0x164];
    nw4r::math::VEC3 mUnk21C;   // at 0x21C
    u8 pad_228[0x258 - 0x228];
    nw4r::math::VEC3 mUnk258;   // at 0x258
    nw4r::math::VEC3 mUnk264;   // at 0x264
    f32 mUnk270;               // at 0x270
    u8 pad_274[0x280 - 0x274];
    f32 mUnk280;               // at 0x280
    u8 pad_284[0x290 - 0x284];
    f32 mUnk290;               // at 0x290
    u8 pad_294[0x2B0 - 0x294];
    s32 mUnk2B0;               // at 0x2B0
    s32 mUnk2B4;               // at 0x2B4
    s32 mUnk2B8;               // at 0x2B8
    s32 mUnk2BC;               // at 0x2BC
    f32 mUnk2C0;               // at 0x2C0
    f32 mUnk2C4;               // at 0x2C4
    s32 mUnk2C8;               // at 0x2C8
    u8 pad_2CC[0x2D0 - 0x2CC];
    u8 mUnk2D0[0x28];          // at 0x2D0
    f32 mUnk2F8;               // at 0x2F8
    f32 mUnk2FC;               // at 0x2FC
    f32 mUnk300;               // at 0x300
    f32 mUnk304;               // at 0x304
    u8 pad_308[0x390 - 0x308];
    nw4r::math::VEC3 mUnk390;   // at 0x390
    f32 mUnk39C;               // at 0x39C
    f32 mUnk3A0;               // at 0x3A0
    u8 pad_3A4[0x3C4 - 0x3A4];
    f32 mUnk3C4;               // at 0x3C4
    u8 pad_3C8[0x3D0 - 0x3C8];
    f32 mUnk3D0;               // at 0x3D0
    u8 pad_3D4[0x3D8 - 0x3D4];
    f32 mUnk3D8;               // at 0x3D8
    u8 pad_3DC[0x3E0 - 0x3DC];
    s32 mUnk3E0;               // at 0x3E0
    u8 pad_3E4[0x4D4 - 0x3E4];
    s32 mUnk4D4;               // at 0x4D4
    s32 mUnk4D8;               // at 0x4D8
    u8 pad_4DC[0x4E4 - 0x4DC];
    f32 mUnk4E4;               // at 0x4E4
    u8 pad_4E8[0x53C - 0x4E8];
    f32* mpUnk53C;             // at 0x53C
    u8 pad_540[0x680 - 0x540];
    u32 mUnk680;               // at 0x680
};

/**
 * @brief Base part of the object at 0x154
 */
struct Unk802D3758Base {
    u8 pad_0[0x5C];
};

/**
 * @brief Object at 0x154
 */
struct Unk802D3758Sub : Unk802D3758Base {
    virtual void vf00(); // at 0x8
    virtual void vf01(); // at 0xC
    virtual void vf02(); // at 0x10
};

/**
 * @brief Clears a field and notifies the object at 0x154
 */
extern "C" void fn_802D3758(Unk802CF94C* pObj) {
    pObj->mUnk138 = 0;
    ((Unk802D3758Sub*)pObj->mpUnk154)->vf02();
}

/**
 * @brief Base part of the object at 0x140
 */
struct Unk802D0D60Base {
    u8 pad_0[0x74];
    f32 m74;  // at 0x74
    f32 m78;  // at 0x78
    f32 m7C;  // at 0x7C
    f32 m80;  // at 0x80
    f32 m84;  // at 0x84
    f32 m88;  // at 0x88
    u8 pad_8C[0xE4 - 0x8C];
};

/**
 * @brief Object at 0x140
 */
struct Unk802D0D60Sub : Unk802D0D60Base {
    virtual void vf00();              // at 0x8
    virtual void vf01();              // at 0xC
    virtual void vf02(f32 value);     // at 0x10
};

/**
 * @brief Scales six fields and notifies the object at 0x140
 */
extern "C" void fn_802D0D60(Unk802CF94C* pObj, f32 f1, f32 f2) {
    f32 k = lbl_804C4E14;

    ((Unk802D0D60Sub*)pObj->mpUnk140)->m74 *= f1;
    ((Unk802D0D60Sub*)pObj->mpUnk140)->m78 *= f1;
    ((Unk802D0D60Sub*)pObj->mpUnk140)->m7C *= f1;
    ((Unk802D0D60Sub*)pObj->mpUnk140)->m80 *= f2;
    ((Unk802D0D60Sub*)pObj->mpUnk140)->m84 *= f2;
    ((Unk802D0D60Sub*)pObj->mpUnk140)->m88 *= f2;

    ((Unk802D0D60Sub*)pObj->mpUnk140)->vf02(k * (lbl_804BDC2C * lbl_804BDC30));
}

/**
 * @brief Base part of this unit's object (vptr at 0x144)
 */
struct Unk802D3774Base {
    u8 pad_0[0x144];
};

/**
 * @brief This unit's object seen as a polymorphic class
 */
struct Unk802D3774Obj : Unk802D3774Base {
    virtual void vf00();        // at 0x8
    virtual void vf01();        // at 0xC
    virtual void vf02();        // at 0x10
    virtual void vf03();        // at 0x14
    virtual void vf04();        // at 0x18
    virtual void vf05();        // at 0x1C
    virtual void vf06();        // at 0x20
    virtual void vf07();        // at 0x24
    virtual void vf08();        // at 0x28
    virtual void vf09();        // at 0x2C
    virtual void vf10();        // at 0x30
    virtual void vf11();        // at 0x34
    virtual void vf12(int mode); // at 0x38
    virtual void vf13();        // at 0x3C
    virtual int vf14(int value); // at 0x40
};

/**
 * @brief Object at 0x140 used by fn_802D3774
 */
struct Unk802D3774Sub {
    f32 m0;    // at 0x0
    u8 pad_4[0x90 - 0x4];
    f32 m90;   // at 0x90
};

/**
 * @brief Updates a field of the object at 0x140 from a scale factor
 */
extern "C" void fn_802D3774(Unk802CF94C* pObj, f32 scale) {
    bool flag = false;

    if (fn_802D98BC(pObj->mpUnk0, 8) != 0 ||
        ((Unk802D3774Obj*)pObj)->vf14(6) != 0) {
        flag = true;
    }

    f32 value;

    if (flag) {
        value = lbl_804C4E14;
    } else {
        value = *(f32*)((u8*)pObj->mpUnk0 + 0x260);
    }

    Unk802D3774Sub* pSub = (Unk802D3774Sub*)pObj->mpUnk140;
    pSub->m90 += value * (scale * pSub->m0);
}

/**
 * @brief Calls a virtual function of this unit's object
 */
extern "C" void fn_802D4CA8(Unk802CF94C* pObj) {
    ((Unk802D3774Obj*)pObj)->vf03();
}

/**
 * @brief Gets a float value
 */
extern "C" f32 fn_802D0C78(Unk802CF94C* pObj) {
    return pObj->mpUnk53C[1];
}

/**
 * @brief Tests whether a state is not 3
 */
extern "C" u32 fn_802D2154(Unk802CF94C* pObj) {
    return pObj->mUnk2B0 != 3;
}

/**
 * @brief Sets bits in two fields
 */
extern "C" void fn_802D244C(Unk802CF94C* pObj, u32 mask) {
    pObj->mUnk138 |= mask;
    pObj->mUnk13C |= mask;
}

/**
 * @brief Frees an object if requested
 */
extern "C" void* fn_802D0384(void* pMem, int freeFlag) {
    if (pMem != NULL && freeFlag > 0) {
        ::operator delete(pMem);
    }

    return pMem;
}

/**
 * @brief Frees an object if requested
 */
extern "C" void* fn_802D03C4(void* pMem, int freeFlag) {
    if (pMem != NULL && freeFlag > 0) {
        ::operator delete(pMem);
    }

    return pMem;
}

/**
 * @brief Object at 0x154 used by fn_802D0C84
 */
struct Unk802D0C84Sub {
    u8 m0;          // at 0x0
    u8 pad1[0x3];   // at 0x1
    u32 m4;         // at 0x4
    u8 pad8[0xC];   // at 0x8
    f32 m14;        // at 0x14
    f32 m18;        // at 0x18
    f32 m1C;        // at 0x1C
    u8 pad20[0x24]; // at 0x20
    f32 m44;        // at 0x44
};

/**
 * @brief Updates the object at 0x154 from the current state
 */
extern "C" void fn_802D0C84(Unk802CF94C* pObj, int kind) {
    switch (kind) {
    case 0: {
        Unk802D0C84Sub* pSub;
        s32 state = *(s32*)((u8*)pObj + 0x4D4);
        f32 scale;
        f32 value = lbl_804C4E14;

        if (state == 8) {
            value = lbl_804C4E4C;
        } else if (state == 1) {
            f32 cube;

            scale = *(f32*)((u8*)pObj->mpUnk0 + 0x10C);
            cube = scale * scale;

            cube = scale * cube;
            cube = scale * cube;
            value = lbl_804C4E1C * (lbl_804C4E20 * cube + value);
        }

        pSub = (Unk802D0C84Sub*)pObj->mpUnk154;
        pSub->m4 = 1;
        pSub->m44 = value;

        if (!(pSub->m0 & 1)) {
            pSub->m1C = value;
            pSub->m18 = value;
            pSub->m14 = value;
        }
        return;
    }
    case 1: {
        Unk802D0C84Sub* pSub;
        f32 value;

        if ((*(u16*)((u8*)pObj->mpUnk0 + 0x1E) & 0x80) == 0) {
            value = lbl_804C4E50;
        } else {
            value = lbl_804C4E1C;
        }

        if (*(s32*)((u8*)pObj + 0x4D4) == 8) {
            value = lbl_804C4E54;
        }

        pSub = (Unk802D0C84Sub*)pObj->mpUnk154;
        pSub->m4 = 1;
        pSub->m44 = value;

        if (!(pSub->m0 & 1)) {
            pSub->m1C = value;
            pSub->m18 = value;
            pSub->m14 = value;
        }
        return;
    }
    }
}

/**
 * @brief Sets one local axis of a matrix from a base vector
 */
static void MTX34SetBaseInline(nw4r::math::MTX34* pMtx, int axis,
                               const nw4r::math::VEC3* pBase) {
    if (pBase != NULL) {
        pMtx->m[0][axis] = pBase->x;
        pMtx->m[1][axis] = pBase->y;
        pMtx->m[2][axis] = pBase->z;
    }
}

/**
 * @brief Builds a rotation matrix from an axis vector and this object's angle
 */
extern "C" void fn_802D1A30(Unk802CF94C* pObj, nw4r::math::MTX34* pOut,
                           const nw4r::math::VEC3* pVec) {
    nw4r::math::VEC3 v0;
    v0.x = 0.0f;
    nw4r::math::SinCosFIdx(&v0.z, &v0.y,
                           lbl_804C4E60 * (lbl_804C4E5C * pVec->x));

    nw4r::math::VEC3 v1;
    f32 scale = (f32)(&lbl_804C4E08)[pObj->mUnk148];
    f32 zero = 0.0f;
    v1.z = zero;
    nw4r::math::SinCosFIdx(
        &v1.y, &v1.x, lbl_804C4E60 * (lbl_804C4E5C * (pVec->z * scale)));

    nw4r::math::VEC3Normalize(&v1, &v1);

    MTX34SetBaseInline(pOut, RPUtlDohMath::AxisType_X, &v1);
    MTX34SetBaseInline(pOut, RPUtlDohMath::AxisType_Y, &v0);
    MTX34SetBaseInline(pOut, RPUtlDohMath::AxisType_Z, &RPUtlDohMath::AXIS_ZP);
    RPUtlDohMath::MTX34Normalize(pOut, pOut, RPUtlDohMath::AxisOrder_YX);

    f32 angle = lbl_804C4E5C * ((f32)(&lbl_804C4E08)[pObj->mUnk148] * pVec->y);
    f32 zero2 = 0.0f;

    pOut->_23 = zero2;
    pOut->_13 = zero2;
    pOut->_03 = zero2;

    nw4r::math::MTX34 rot;
    PSMTXRotRad(rot.mtx, 'z', angle);
    PSMTXConcat(pOut->mtx, rot.mtx, pOut->mtx);
}

/**
 * @brief Queries a state value by kind
 */
extern "C" int fn_802D216C(Unk802CF94C* pObj, u32 kind) {
    int result;

    switch (kind) {
    case 1: {
        result = 0;
        if (pObj->mUnk4D4 == 2) {
            if (pObj->mUnk4E4 == lbl_804C4E10) {
                result = 1;
            }
        }
        return result;
    }
    case 2:
        return pObj->mUnk2B0 == 1;
    case 3:
        return pObj->mUnk2B0 == 3;
    case 4: {
        result = 0;
        if (fn_802D98BC(pObj->mpUnk0, 0x1F) != 0 && pObj->mUnk4D4 == 1 &&
            pObj->mUnk2B0 == 0 && fn_802D98BC(pObj->mpUnk0, 1) == 0) {
            result = 1;
        }
        return result;
    }
    case 5: {
        result = 0;
        int ok = pObj->mUnk2B0 == 3 || pObj->mUnk2B0 == 0;
        if (ok) {
            if ((pObj->mUnk680 & 0x1000) != 0) {
                result = 1;
            }
        }
        return result;
    }
    case 6:
        return pObj->mUnk2B0 == 9;
    case 7:
        return 0;
    case 9: {
        result = 0;
        if (pObj->mUnk4D4 == 9 && pObj->mUnk4E4 == lbl_804C4E10) {
            result = 1;
        }
        return result;
    }
    case 10:
        return pObj->mUnk2B0 == 14;
    case 8: {
        result = 0;
        int hit = pObj->mUnk2B0 == 12 && pObj->mUnk2B4 == -1;
        if (hit) {
            if ((pObj->mUnk680 & 0x01000000) == 0) {
                result = 1;
            }
        }
        return result;
    }
    }
    if (kind == 0) {
        return (pObj->mUnk44 >> 2) & 1;
    }
    return 0;
}

/**
 * @brief Updates a field from another object's state and notifies this unit's object
 */
extern "C" void fn_802D235C(Unk802CF94C* pObj, Unk802CF94C* pOther) {
    int mode = 2;

    if (pOther->mUnk148 == 0) {
        mode = 1;
    }

    int otherState = ((Unk802D3774Obj*)pOther)->vf14(2);
    if (otherState != 0) {
        if (pObj->mUnk2B0 == 0) {
            void* pData =
                ((void**)((u8*)pObj->mpUnk0 + 0xE8))[!pObj->mUnk148];

            if (((Unk802CF94C*)pData)->mUnk2B0 == 0 &&
                fn_802D98BC(pObj->mpUnk0, 0x22) != 0) {
                pObj->mUnk2B4 = 8;
            } else {
                pObj->mUnk2B4 = 7;
            }
        } else if (pObj->mUnk2B0 == 12) {
            if ((pObj->mUnk680 & 0x01000000) != 0) {
                pObj->mUnk2B4 = 13;
            }
        }
    }

    ((Unk802D3774Obj*)pObj)->vf12(mode);
}

/**
 * @brief Matrix with four columns, used by the basis helpers below
 */
struct Mat4 {
    f32 m[4][4];
};

/**
 * @brief Reads one column of a matrix into a vector
 */
static void MTX44GetBaseInline(Mat4* pMtx, int axis, nw4r::math::VEC3* pOut) {
    if (pOut != NULL) {
        pOut->x = pMtx->m[0][axis];
        pOut->y = pMtx->m[1][axis];
        pOut->z = pMtx->m[2][axis];
    }
}

/**
 * @brief Writes one column of a matrix from a vector
 */
static void MTX44SetBaseInline(Mat4* pMtx, int axis,
                               const nw4r::math::VEC3* pBase) {
    if (pBase != NULL) {
        pMtx->m[0][axis] = pBase->x;
        pMtx->m[1][axis] = pBase->y;
        pMtx->m[2][axis] = pBase->z;
    }
}

/**
 * @brief Interpolates two vectors
 */
static void VEC3LerpInline(nw4r::math::VEC3* pOut, const nw4r::math::VEC3* pA,
                           const nw4r::math::VEC3* pB, f32 t) {
    if (t == lbl_804C4E10) {
        pOut->x = pA->x;
        pOut->y = pA->y;
        pOut->z = pA->z;
    } else if (t == lbl_804C4E14) {
        pOut->x = pB->x;
        pOut->y = pB->y;
        pOut->z = pB->z;
    } else {
        pOut->x = pA->x + t * (pB->x - pA->x);
        pOut->y = pA->y + t * (pB->y - pA->y);
        pOut->z = pA->z + t * (pB->z - pA->z);
    }
}

/**
 * @brief Interpolates two matrix bases and rebuilds a matrix from them
 */
extern "C" void fn_802D2468(Mat4* pOut, Mat4* pA, Mat4* pB, f32 t1, f32 t2) {
    nw4r::math::VEC3 v0;
    nw4r::math::VEC3 v1;
    nw4r::math::VEC3 v2;
    nw4r::math::VEC3 v3;

    VEC3LerpInline((nw4r::math::VEC3*)pOut, (nw4r::math::VEC3*)pA,
                   (nw4r::math::VEC3*)pB, t1);

    MTX44GetBaseInline(pA, 4, &v0);
    MTX44GetBaseInline(pA, 5, &v1);
    MTX44GetBaseInline(pB, 4, &v2);
    MTX44GetBaseInline(pB, 5, &v3);

    VEC3LerpInline(&v0, &v0, &v2, t2);
    VEC3LerpInline(&v1, &v1, &v3, t2);

    nw4r::math::VEC3Normalize(&v0, &v0);
    nw4r::math::VEC3Normalize(&v1, &v1);

    MTX44SetBaseInline(pOut, 4, &v0);
    MTX44SetBaseInline(pOut, 5, &v1);

    RPUtlDohMath::MTX34Normalize(
        (nw4r::math::MTX34*)((u8*)pOut + 0xC),
        (nw4r::math::MTX34*)((u8*)pOut + 0xC), RPUtlDohMath::AxisOrder_ZY);

    pOut->m[1][2] = pOut->m[0][0];
    pOut->m[2][2] = pOut->m[0][1];
    pOut->m[3][2] = pOut->m[0][2];
}

/**
 * @brief Updates this unit's object state (partial draft: prologue blocks)
 */
extern "C" void fn_802D2718(Unk802CF94C* pObj) {
    nw4r::math::VEC3 v;

    VEC3TransformNormal(&v, (nw4r::math::MTX34*)((u8*)pObj + 0x108),
                        (nw4r::math::VEC3*)((u8*)pObj->mpUnk140 + 0xB4));

    pObj->mUnk680 &= ~0xFC0;
    *(f32*)((u8*)pObj + 0x114) =
        v.x + *(f32*)((u8*)pObj->mpUnk140 + 0x68);
    *(f32*)((u8*)pObj + 0x124) =
        v.y + *(f32*)((u8*)pObj->mpUnk140 + 0x6C);
    *(f32*)((u8*)pObj + 0x134) =
        v.z + *(f32*)((u8*)pObj->mpUnk140 + 0x70);

    fn_802FD504((u8*)pObj + 0x2D0);

    if (*(u16*)((u8*)pObj + 0x3DC) & 0x100) {
        pObj->mUnk680 |= 0x200;
    }

    if (pObj->mUnk680 & 0x20) {
        if (*(s32*)((u8*)pObj + 0x3E4) == 3) {
            pObj->mUnk680 |= 0x400;
        }
        if (*(s32*)((u8*)pObj + 0x3E4) == 4) {
            if (*(u16*)((u8*)pObj + 0x3DC) & 0x80) {
                pObj->mUnk680 |= 0x100;
            } else {
                pObj->mUnk680 |= 0x80;
            }
        }
    }
}

/**
 * @brief Object reached through the pointer at 0x0
 */
struct Unk802CF94COwner {
    u8 pad_0[0x70];
    s32 m70;      // at 0x70
    s32 m74;      // at 0x74
    u8 pad_78[0xD4 - 0x78];
    void* mpD4;   // at 0xD4
    u8 pad_D8[0xDC - 0xD8];
    void* mpDC;   // at 0xDC
    u8 pad_E0[0xE4 - 0xE0];
    void* mpE4;   // at 0xE4
    void* mpE8[2]; // at 0xE8
    u8 pad_F0[0x218 - 0xF0];
    f32 m218;     // at 0x218
    u8 pad_21C[0x220 - 0x21C];
    f32 m220;     // at 0x220
    u8 pad_224[0x228 - 0x224];
    f32 m228;     // at 0x228
    u8 pad_22C[0x238 - 0x22C];
    f32 m238;     // at 0x238
    u8 pad_23C[0x254 - 0x23C];
    f32 m254;     // at 0x254
    f32 m258;     // at 0x258
    f32 m25C;     // at 0x25C
    u8 pad_260[0x310 - 0x260];
    f32 m310;     // at 0x310
    f32 m314;     // at 0x314
    u8 pad_318[0x374 - 0x318];
    u16 m374;     // at 0x374
    u8 pad_376[0x3AC - 0x376];
    u16 m3AC;     // at 0x3AC
};

/**
 * @brief Sub-object at 0x154 with a position and a state
 */
struct Unk802D2BF4Sub {
    u8 pad_0[0x8];
    f32 m8;    // at 0x8
    f32 mC;    // at 0xC
    f32 m10;   // at 0x10
    u8 pad_14[0x20 - 0x14];
    s32 m20;   // at 0x20
    f32 m24;   // at 0x24
    f32 m28;   // at 0x28
    f32 m2C;   // at 0x2C
    f32 m30;   // at 0x30
    f32 m34;   // at 0x34
    f32 m38;   // at 0x38
};

/**
 * @brief Forwards a position and accumulates it into this object's vector
 */
extern "C" void fn_802D2BF4(Unk802CF94C* pObj) {
    Unk802D2BF4Sub* pSub = (Unk802D2BF4Sub*)pObj->mpUnk154;
    nw4r::math::VEC3 vec;

    if (pSub->m20 == 1) {
        vec.x = pSub->m24 + pSub->m30;
        vec.y = pSub->m28 + pSub->m34;
        vec.z = pSub->m2C + pSub->m38;
        f32 b = lbl_804C4E00[1];
        fn_801BA284(pObj->mpUnk140, &vec, lbl_804C4E00[0], b, lbl_804C4E14);

        if (pObj->mUnk2B0 == 2 && *(s32*)((u8*)pObj + 0x3E0) != 0 &&
            *(s32*)((u8*)pObj + 0x3E0) != 6) {
            nw4r::math::VEC3Add((nw4r::math::VEC3*)((u8*)pObj + 0x21C), &vec,
                                (nw4r::math::VEC3*)((u8*)pObj + 0x21C));
        }
    }
}

/**
 * @brief Sub-object at 0x150 with a position, a size and a blend value
 */
struct Unk802D3640Sub {
    u8 pad_0[0x14];
    nw4r::math::VEC3 mVec14;   // at 0x14
    u8 pad_20[0x50 - 0x20];
    f32 m50;   // at 0x50
    f32 m54;   // at 0x54
};

/**
 * @brief Builds a scaled vector, transforms it and blends the sub-object size
 */
extern "C" void fn_802D3640(Unk802CF94C* pObj) {
    nw4r::math::VEC3 vec(
        lbl_804C4E18 * (f32)(&lbl_804C4E08)[pObj->mUnk148], lbl_8038FBC8[1],
        lbl_804C4E10);

    void* pMtxOwner = *(void**)((u8*)pObj->mpUnk0 + 0xE4);
    PSMTXMultVec((const f32(*)[4])((u8*)pMtxOwner + 0x1A8), (Vec*)&vec,
                 (Vec*)&vec);

    Unk802D3640Sub* pSub = (Unk802D3640Sub*)pObj->mpUnk150;
    pSub->mVec14 = vec;

    void* pOwner = pObj->mpUnk0;
    f32 value;
    if (pObj->mUnk24 == 1) {
        value = *(f32*)((u8*)pOwner + 0x218);
    } else {
        value = pSub->m50;
    }

    f32 blend = *(f32*)((u8*)pOwner + 0x238) * (lbl_804BDC2C * lbl_804BDC30);
    pSub->m54 = pSub->m50 * (lbl_804C4E14 - blend) + value * blend;

    fn_802FCE9C(pSub, pOwner, *(f32*)((u8*)pOwner + 0x254),
                *(f32*)((u8*)pOwner + 0x258), *(f32*)((u8*)pOwner + 0x254),
                *(f32*)((u8*)pOwner + 0x258), lbl_804C4E14,
                *(f32*)((u8*)pOwner + 0x25C));
}

/**
 * @brief Runs the sub-object animation state machine
 */
extern "C" void fn_802D2CB8(Unk802CF94C* pObj) {
    f32 value = pObj->mUnk2C0;

    if (value == 0.0f) {
        switch (pObj->mUnk3E0) {
        case 0: {
            f32 v = pObj->mUnk2F8 * pObj->mUnk3A0;
            fn_80305BE8(((Unk802CF94COwner*)pObj->mpUnk0)->mpD4, 2, v);
            break;
        }
        case 1:
            if (fn_80305BCC(((Unk802CF94COwner*)pObj->mpUnk0)->mpD4) != 0) {
                pObj->mUnk680 |= 0x2000;
                fn_802FD4C8(pObj->mUnk2D0);
            }
            fn_80305BE8(((Unk802CF94COwner*)pObj->mpUnk0)->mpD4, 5,
                        pObj->mUnk2F8 * pObj->mUnk3A0);
            break;
        case 6: {
            f32 v = pObj->mUnk2F8 * pObj->mUnk3A0;
            fn_80305BE8(((Unk802CF94COwner*)pObj->mpUnk0)->mpD4, 3, v);
            pObj->mUnk680 |= 0x10000;
            break;
        }
        case 3:
        case 4: {
            f32 v = pObj->mUnk2F8 * pObj->mUnk3A0;
            fn_80305BE8(((Unk802CF94COwner*)pObj->mpUnk0)->mpD4, 4, v);
            break;
        }
        case 2:
        case 5:
        case 7:
        case 8:
        case 9:
        case 10:
            break;
        }

        if (pObj->mUnk3E0 == 4 || pObj->mUnk3E0 == 3 || pObj->mUnk3E0 == 9 ||
            pObj->mUnk3E0 == 7) {
            fn_80306A8C(((Unk802CF94COwner*)pObj->mpUnk0)->mpDC,
                        pObj->mUnk148 != 0);
        } else {
            fn_80306BD4(((Unk802CF94COwner*)pObj->mpUnk0)->mpDC);
        }
    }

    u16 limit = (u16)fn_802FD2F4(pObj->mUnk2D0);
    if (value >= (f32)limit && pObj->mUnk3E0 != 6) {
        pObj->mUnk680 |= 0xC000;
    }

    fn_802FD5A8(pObj->mUnk2D0, &pObj->mUnk158, &pObj->mUnk15C,
                &pObj->mUnk160, lbl_804C4E40);
}

/**
 * @brief Object at 0x140 with an offset and a scale
 */
struct Unk802D2E84Sub140 {
    u8 pad_0[0x68];
    f32 m68;   // at 0x68
    f32 m6C;   // at 0x6C
    f32 m70;   // at 0x70
};

/**
 * @brief Runs the main state machine of this object
 */
extern "C" void fn_802D2E84(Unk802CF94C* pObj) {
    Unk802CF94COwner* pOwner = (Unk802CF94COwner*)pObj->mpUnk0;

    fn_802FE090(pObj->mUnk2D0);

    s32 subState = *(s32*)(pObj->mUnk2D0 + 4);
    if (subState == 2 && pObj->mUnk2B0 == 0) {
        pObj->mUnk2B4 = 1;
    } else if (subState == 3 && pObj->mUnk2B0 == 1) {
        pObj->mUnk2B4 = 2;
    }

    if (pObj->mUnk2B0 == 2 || pObj->mUnk2B0 == 3) {
        void* pPeer = pOwner->mpE8[!pObj->mUnk148];
        if (*(s32*)((u8*)pPeer + 0x2B0) == 1 &&
            0.0f == *(f32*)((u8*)pPeer + 0x2C0)) {
            fn_802FD4E4(pObj->mUnk2D0);
        }
    }

    f32 step = lbl_804BDC30;

    s32 next = pObj->mUnk2B4;
    pObj->mUnk2C4 = pObj->mUnk2C0;
    if (next != -1) {
        s32 old = pObj->mUnk2B0;
        if (next != old) {
            pObj->mUnk2B8 = old;
            pObj->mUnk2B0 = next;
        }
        pObj->mUnk2B4 = -1;
    }

    if (pObj->mUnk2B0 != pObj->mUnk2B8) {
        pObj->mUnk2BC = pObj->mUnk2B8;
        pObj->mUnk2C4 = 0.0f;
        pObj->mUnk2C0 = 0.0f;
        pObj->mUnk2C8 = 0;
    } else {
        pObj->mUnk2C0 += step;
    }

    pObj->mUnk2B8 = pObj->mUnk2B0;
    f32 t = pObj->mUnk2C0;

    switch (pObj->mUnk2B0) {
    case 0:
        if (t == 0.0f) {
            pObj->mUnk160 = 0.0f;
            pObj->mUnk15C = 0.0f;
            pObj->mUnk158 = 0.0f;
            pObj->mUnk4D8 = 1;
            pObj->mUnk680 &= ~0x400000;
        }
        break;
    case 1: {
        fn_802FD5A8(pObj->mUnk2D0, &pObj->mUnk158, &pObj->mUnk15C,
                    &pObj->mUnk160, -1.0f);
        if (pObj->mUnk158 >= pObj->mUnk3D0) {
            pObj->mUnk158 = pObj->mUnk3D0;
            pObj->mUnk3E0 = 0;
            *(s32*)(pObj->mUnk2D0 + 8) = 3;
            pObj->mUnk680 |= 2;
        } else {
            void* pPeer =
                pOwner->mpE8[!pObj->mUnk148];
            bool hit;
            if (((Unk802D3774Obj*)pPeer)->vf14(1) != 0) {
                hit = true;
            } else if ((lbl_804BF958->mpB4->m4A & 2) == 0 &&
                       pOwner->m74 == 2) {
                hit = true;
            } else {
                hit = pOwner->m70 == 2;
            }
            if (hit) {
                pObj->mUnk3E0 = 0;
                *(s32*)(pObj->mUnk2D0 + 8) = 3;
                pObj->mUnk680 |= 0x400000;
            }
        }
        break;
    }
    case 2:
        if (t == 0.0f) {
            pObj->mUnk680 &= ~0x4000;
        }
        fn_802D2CB8(pObj);
        if (*(s32*)(pObj->mUnk2D0 + 4) == 4) {
            pObj->mUnk2B4 = 3;
        }
        break;
    case 3:
        if (pObj->mUnk3E0 != 6) {
            pObj->mUnk680 |= 0xC000;
        }
        if (pObj->mUnk2C8 == 0) {
            fn_802FD5A8(pObj->mUnk2D0, &pObj->mUnk158, &pObj->mUnk15C,
                        &pObj->mUnk160, -1.0f);
            if (pObj->mUnk158 <= 0.0f) {
                pObj->mUnk2C8 = 1;
            }
        }
        if (pObj->mUnk2C8 == 1) {
            void* pPeer =
                pOwner->mpE8[!pObj->mUnk148];
            if (pObj->mUnk14C < *(s32*)((u8*)pPeer + 0x14C) ||
                (pObj->mUnk14C > *(s32*)((u8*)pPeer + 0x14C) &&
                 *(s32*)((u8*)pPeer + 0x4D4) == 1)) {
                pObj->mUnk2B4 = 0;
                pObj->mUnk158 = 0.0f;
                fn_802FD5A4(pObj->mUnk2D0);
            }
        }
        break;
    case 4: {
        f32 k = lbl_804BDC2C * lbl_804BDC30;
        if (pObj->mUnk2B0 == 4) {
            pObj->mUnk158 += pOwner->m310 * k;
        } else if (pObj->mUnk2B0 == 6) {
            pObj->mUnk158 -= pOwner->m314 * k;
        }
        if (pObj->mUnk158 < 0.0f) {
            pObj->mUnk158 = 0.0f;
        } else if (pObj->mUnk158 > 1.0f) {
            pObj->mUnk158 = 1.0f;
        }
        f32 v = pObj->mUnk158;
        pObj->mUnk15C = v;
        pObj->mUnk160 = v * v;
        if (v >= 1.0f) {
            pObj->mUnk158 = 1.0f;
            pObj->mUnk2B4 = 5;
        }
        break;
    }
    case 6: {
        f32 k = lbl_804BDC2C * lbl_804BDC30;
        if (pObj->mUnk2B0 == 4) {
            pObj->mUnk158 += pOwner->m310 * k;
        } else if (pObj->mUnk2B0 == 6) {
            pObj->mUnk158 -= pOwner->m314 * k;
        }
        if (pObj->mUnk158 < 0.0f) {
            pObj->mUnk158 = 0.0f;
        } else if (pObj->mUnk158 > 1.0f) {
            pObj->mUnk158 = 1.0f;
        }
        f32 v = pObj->mUnk158;
        pObj->mUnk15C = v;
        pObj->mUnk160 = v * v;
        if (v <= 0.0f) {
            pObj->mUnk158 = 0.0f;
            pObj->mUnk2B4 = 0;
        }
        break;
    }
    case 7:
    case 8:
        if (t == 0.0f) {
            fn_80306BD4(pOwner->mpDC);
            pObj->mUnk680 |= 0x800000;
        } else if (t >= (f32)pOwner->m374) {
            pObj->mUnk2B4 = 0;
        }
        break;
    case 9:
        if (pObj->mUnk5C >= 2) {
            pObj->mUnk5C = 2;
        }
        pObj->mUnk28 = 1;
        pObj->mUnk48 = 1.0f;
        break;
    case 10:
        if (pObj->mUnk5C == 2) {
            pObj->mUnk28 = 0;
            pObj->mUnk5C = 8;
            pObj->mUnk48 = lbl_804C4E6C;
        }
        pObj->mUnk2B4 = 0;
        break;
    case 13:
        if (t == 0.0f) {
            pObj->mUnk4D8 = 9;
        } else if (t >= (f32)pOwner->m3AC) {
            pObj->mUnk2B4 = 14;
        }
        break;
    case 5:
    case 11:
    case 12:
    case 14:
        break;
    }

    nw4r::math::VEC3 saved = pObj->mUnk258;
    fn_802D2468((Mat4*)&pObj->mUnk258, (Mat4*)((u8*)pObj + 0x1E0),
                (Mat4*)&pObj->mUnk21C, pObj->mUnk15C, pObj->mUnk160);
    nw4r::math::VEC3Add(&pObj->mUnk258, &pObj->mUnk390, &pObj->mUnk258);
    pObj->mUnk270 = pObj->mUnk258.x;
    pObj->mUnk280 = pObj->mUnk258.y;
    pObj->mUnk290 = pObj->mUnk258.z;

    if (pObj->mUnk2B0 == 1 || pObj->mUnk2B0 == 3) {
        nw4r::math::VEC3 delta;
        nw4r::math::VEC3Sub(&delta, &pObj->mUnk258, &saved);
        f32 len = PSVECMag((Vec*)&delta);
        if (len > 0.0f) {
            f32 scale = pObj->mUnk2B0 == 3 ? -1.0f : 1.0f;
            scale = scale / len;
            nw4r::math::VEC3Scale(&delta, &delta, scale);
            pObj->mUnk2FC = delta.x;
            pObj->mUnk300 = delta.y;
            pObj->mUnk304 = delta.z;
        }
    }

    fn_802D8CE4(pObj);

    f32 scale = lbl_804BDC30;
    f32 c = lbl_804C4DF8[0] * (lbl_804C4E14 - scale) +
            lbl_804C4DF0[1] * scale;
    f32 d = lbl_804C4DF8[0] * (lbl_804C4E14 - scale) +
            lbl_804C4DF0[0] * scale;
    fn_802D8C94(pObj, &pObj->mUnk264, c, d);
    fn_802D0C84(pObj, 0);

    nw4r::math::VEC3 v0;
    nw4r::math::VEC3 v1;
    MTX44GetBaseInline((Mat4*)((u8*)pObj + 0x108), 0, &v0);
    MTX44GetBaseInline((Mat4*)((u8*)pObj + 0x108), 2, &v1);

    f32 idx = (f32)(&lbl_804C4E08)[pObj->mUnk148];
    f32 s7 = pOwner->m220 * idx;
    f32 s8 = pOwner->m228 * idx;
    Unk802D2E84Sub140* p140 = (Unk802D2E84Sub140*)pObj->mpUnk140;
    Unk802D2BF4Sub* pSub = (Unk802D2BF4Sub*)pObj->mpUnk154;
    pSub->m8 = v1.x * s8 + (v0.x * s7 + p140->m68);
    pSub->mC = v1.y * s8 + (v0.y * s7 + p140->m6C);
    pSub->m10 = v1.z * s8 + (v0.z * s7 + p140->m70);
}
