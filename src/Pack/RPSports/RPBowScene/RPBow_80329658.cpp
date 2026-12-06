#include <Pack/RPSports/RPSportsCommon.h>

// Declarations of data defined in this unit
extern "C" char lbl_803CA650[];
extern "C" f32 lbl_804C6098;
extern "C" f32 lbl_804C60A0;
extern "C" f32 lbl_804C60C0;
extern "C" f32 lbl_804C60C4;
extern "C" f32 lbl_804C60C8;
extern "C" f32 lbl_804C60CC;
extern "C" f32 lbl_804C60D0;
extern "C" f32 lbl_804C60D4;
extern "C" f32 lbl_804C60D8;

/**
 * @brief Entry of the table of this unit
 */
struct Unk8032A3C0 {
    // total size: 0x1C
    nw4r::math::VEC3 field_0x00; // offset 0x0, size 0xC
    nw4r::math::VEC3 field_0x0C; // offset 0xC, size 0xC
    f32 field_0x18;              // offset 0x18, size 0x4
};

/**
 * @brief Object operated on by this unit
 */
struct Unk80329658 {
    // total size: 0x2AC
    void* pVtbl;                 // offset 0x0, size 0x4
    nw4r::math::VEC3 field_0x04; // offset 0x4, size 0xC
    u8 pad_10[0x1C - 0x10];      // offset 0x10, size 0xC
    nw4r::math::VEC3 field_0x1C; // offset 0x1C, size 0xC
    u8 pad_28[0x6C - 0x28];      // offset 0x28, size 0x44
    f32 field_0x6C;              // offset 0x6C, size 0x4
    u8 pad_70[0x80 - 0x70];      // offset 0x70, size 0x10
    nw4r::math::VEC3 field_0x80; // offset 0x80, size 0xC
    nw4r::math::VEC3 field_0x8C; // offset 0x8C, size 0xC
    nw4r::math::VEC3 field_0x98; // offset 0x98, size 0xC
    u8 pad_A4[0xFC - 0xA4];      // offset 0xA4, size 0x58
    nw4r::math::VEC3 field_0xFC; // offset 0xFC, size 0xC
    u8 pad_108[0x168 - 0x108];   // offset 0x108, size 0x60
    f32 field_0x168;             // offset 0x168, size 0x4
    f32 field_0x16C;             // offset 0x16C, size 0x4
    Unk8032A3C0 field_0x170[8];  // offset 0x170, size 0xE0
    u8 field_0x250;              // offset 0x250, size 0x1
    u8 pad_251[0x254 - 0x251];   // offset 0x251, size 0x3
    u32 field_0x254;             // offset 0x254, size 0x4
    u32 field_0x258;             // offset 0x258, size 0x4
    u32 field_0x25C;             // offset 0x25C, size 0x4
    u32 field_0x260;             // offset 0x260, size 0x4
    u8 pad_264[0x27C - 0x264];   // offset 0x264, size 0x18
    f32 field_0x27C;             // offset 0x27C, size 0x4
    f32 field_0x280;             // offset 0x280, size 0x4
    f32 field_0x284;             // offset 0x284, size 0x4
    f32 field_0x288;             // offset 0x288, size 0x4
    u8 pad_28C[0x294 - 0x28C];   // offset 0x28C, size 0x8
    f32 field_0x294;             // offset 0x294, size 0x4
    void* pInterface_0x298;      // offset 0x298, size 0x4
    u8 pad_29C[0x2A0 - 0x29C];   // offset 0x29C, size 0x4
    u32 field_0x2A0;             // offset 0x2A0, size 0x4
    int field_0x2A4;             // offset 0x2A4, size 0x4
    u8 field_0x2A8;              // offset 0x2A8, size 0x1
};

//! Interface held at offset 0x298: its vtable pointer sits at 0x78
class Unk8032A0A0Base {
public:
    u8 pad[0x78];
};
class Unk8032A0A0Iface : public Unk8032A0A0Base {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16(void* pArg);
};

/**
 * @brief Resets the transform of this physics body
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80329E04(u8* pObj) {
    nw4r::math::VEC3 basisX;
    nw4r::math::VEC3 basisY;
    nw4r::math::VEC3 basisZ;

    basisX.x = 1.0f;
    basisX.y = 0.0f;
    basisX.z = 0.0f;
    *(nw4r::math::VEC3*)(pObj + 0x5C) = basisX;

    basisY.x = 0.0f;
    basisY.y = 1.0f;
    basisY.z = 0.0f;
    *(nw4r::math::VEC3*)(pObj + 0x68) = basisY;

    basisZ.x = 0.0f;
    basisZ.y = 0.0f;
    basisZ.z = 1.0f;
    *(nw4r::math::VEC3*)(pObj + 0x74) = basisZ;

    f32 posY = *(f32*)(pObj + 0x100) + *(f32*)(pObj + 0x16C);
    f32 posX = *(f32*)(pObj + 0x04);
    f32 posZ = *(f32*)(pObj + 0x0C);
    *(f32*)(pObj + 0x08) = posY;

    nw4r::math::MTX34 mtx;
    mtx._00 = basisX.x;
    mtx._01 = basisX.y;
    mtx._02 = basisX.z;
    mtx._03 = posX;
    mtx._10 = basisY.x;
    mtx._11 = basisY.y;
    mtx._12 = basisY.z;
    mtx._13 = posY;
    mtx._20 = basisZ.x;
    mtx._21 = basisZ.y;
    mtx._22 = basisZ.z;
    mtx._23 = posZ;
    *(nw4r::math::MTX34*)(pObj + 0x108) = mtx;
}

/**
 * @brief Updates the state flags of this object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80329F18(Unk80329658* pObj) {
    if (pObj->field_0x04.y < lbl_804C60C8 &&
        pObj->field_0x04.z < lbl_804C60CC) {
        pObj->field_0x2A8 = 1;
        return;
    }

    f32 scale = lbl_804C60C0;

    if (pObj->field_0x6C < lbl_804C6098) {
        scale = lbl_804C60A0;
    }

    f32 limit1;
    f32 limit2;

    if (pObj->field_0x250 != 0) {
        limit1 = lbl_804C60D0 * (pObj->field_0x27C * scale);
        limit2 = lbl_804C60D0 * (pObj->field_0x280 * scale);
    } else {
        limit1 = lbl_804C60D4 * pObj->field_0x284;
        limit2 = lbl_804C60D8 * pObj->field_0x288;
    }

    nw4r::math::VEC3 dist;
    nw4r::math::VEC3Sub(&dist, &pObj->field_0x04, &pObj->field_0x1C);

    if (nw4r::math::VEC3Len(&dist) > limit1) {
        pObj->field_0x2A4 = 0;
        pObj->field_0x2A8 = 0;
        return;
    }

    if (nw4r::math::VEC3Len(&pObj->field_0x80) > limit2 ||
        nw4r::math::VEC3Len(&pObj->field_0x8C) > limit2 ||
        nw4r::math::VEC3Len(&pObj->field_0x98) > limit2) {
        pObj->field_0x2A4 = 0;
        pObj->field_0x2A8 = 0;
        return;
    }

    if (++pObj->field_0x2A4 > 0x14 || pObj->field_0x250 != 0) {
        pObj->field_0x2A8 = 1;
    } else {
        pObj->field_0x2A8 = 0;
    }
}

/**
 * @brief Forwards a call of the object held at offset 0x298
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8032A0A0(Unk80329658* pObj) {
    ((Unk8032A0A0Iface*)pObj->pInterface_0x298)->v16(&pObj->field_0x04);
}

/**
 * @brief Reads one entry of the table of this unit
 *
 * @param pObj Unknown object
 * @param index Index of the entry
 * @param pOut1 First vector of the entry
 * @param pOut2 Scalar of the entry
 * @param pOut3 Second vector of the entry
 */
extern "C" void fn_8032A3C0(Unk80329658* pObj, int index,
                            nw4r::math::VEC3* pOut1, f32* pOut2,
                            nw4r::math::VEC3* pOut3) {
    Unk8032A3C0* pEntry = &pObj->field_0x170[index];

    pOut1->x = pEntry->field_0x00.x;
    pOut1->y = pEntry->field_0x00.y;
    pOut1->z = pEntry->field_0x00.z;

    pOut3->x = pEntry->field_0x0C.x;
    pOut3->y = pEntry->field_0x0C.y;
    pOut3->z = pEntry->field_0x0C.z;

    *pOut2 = pEntry->field_0x18;
}

/**
 * @brief Sets the state of this object
 *
 * @param pObj Unknown object
 * @param pVec Vector of the object
 * @param f1 Unknown float
 * @param f2 Unknown float
 * @param f3 Unknown float
 * @param arg1 First argument
 * @param arg2 Second argument
 * @param arg3 Third argument
 * @param arg4 Fourth argument
 */
extern "C" void fn_8032A7E4(Unk80329658* pObj, nw4r::math::VEC3* pVec, f32 f1,
                            f32 f2, f32 f3, u32 arg1, u32 arg2, u32 arg3,
                            u32 arg4) {
    f32 z, y, x;

    x = pVec->x;
    y = pVec->y;
    z = pVec->z;

    pObj->field_0xFC.x = x;
    pObj->field_0xFC.y = y;
    pObj->field_0xFC.z = z;

    pObj->field_0x168 = f1;
    pObj->field_0x16C = f2;
    pObj->field_0x254 = arg3;
    pObj->field_0x258 = arg1;
    pObj->field_0x260 = arg2;
    pObj->field_0x294 = f3;
    pObj->field_0x25C = arg4;
}

/**
 * @brief Resets the interface of this object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8032A9C8(Unk80329658* pObj) {
    pObj->pInterface_0x298 = NULL;
    pObj->pVtbl = lbl_803CA650;
    pObj->field_0x2A0 = 0;
}

/**
 * @brief Unused stub
 */
extern "C" void fn_8032A9E4() {}
