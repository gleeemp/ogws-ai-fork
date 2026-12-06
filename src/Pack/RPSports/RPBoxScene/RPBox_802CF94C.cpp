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
extern "C" void __dl__FPv(void* pMem);
extern "C" void* __nw__FUl(u32 size);
extern "C" int fn_802D98BC(void* pObj, int value);

/**
 * @brief Object driven by this unit
 */
struct Unk802CF94C {
    void* mpUnk0;           // at 0x0
    u8 pad_004[0x40 - 0x4];
    void* mpUnk40;          // at 0x40
    u8 pad_044[0x60 - 0x44];
    void* mpUnk60;          // at 0x60
    f32 mUnk64;             // at 0x64
    u8 pad_068[0x138 - 0x68];
    u32 mUnk138;            // at 0x138
    u32 mUnk13C;            // at 0x13C
    u8* mpUnk140;           // at 0x140
    void** mpVtbl144;       // at 0x144
    u32 mUnk148;            // at 0x148
    u8 pad_14C[0x154 - 0x14C];
    void* mpUnk154;         // at 0x154
    f32 mUnk158;            // at 0x158
    u8 pad_15C[0x2B0 - 0x15C];
    s32 mUnk2B0;            // at 0x2B0
    s32 mUnk2B4;            // at 0x2B4
    u8 pad_2B8[0x3C4 - 0x2B8];
    f32 mUnk3C4;            // at 0x3C4
    u8 pad_3C8[0x3D0 - 0x3C8];
    f32 mUnk3D0;            // at 0x3D0
    u8 pad_3D4[0x3D8 - 0x3D4];
    f32 mUnk3D8;            // at 0x3D8
    u8 pad_3DC[0x53C - 0x3DC];
    f32* mpUnk53C;          // at 0x53C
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
    virtual void vf12();        // at 0x38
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
        __dl__FPv(pMem);
    }

    return pMem;
}

/**
 * @brief Frees an object if requested
 */
extern "C" void* fn_802D03C4(void* pMem, int freeFlag) {
    if (pMem != NULL && freeFlag > 0) {
        __dl__FPv(pMem);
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
