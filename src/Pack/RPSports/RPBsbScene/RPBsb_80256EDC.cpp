#include <Pack/types_pack.h>
#include <revolution/MTX.h>

#include <nw4r/math/math_types.h>

// Extern Data
extern "C" Vec lbl_804A6644;
extern "C" Vec lbl_804A6674[2];
extern "C" Vec lbl_804A668C[7];
extern "C" Vec lbl_804A66E0[7];
extern "C" Vec lbl_804A6734[15];
extern "C" Vec lbl_804A67E8[12];
extern "C" Vec lbl_804A6878[20];

extern "C" f32 lbl_804C3360;
extern "C" f32 lbl_804C336C;
extern "C" f32 lbl_804C3368;
extern "C" f32 lbl_804C3370;
extern "C" f32 lbl_804C3374;
extern "C" f32 lbl_804C3378;
extern "C" f32 lbl_804BDEE4;
extern "C" f32 lbl_804C337C;
extern "C" f32 lbl_804C3380;
extern "C" f32 lbl_804C3384;
extern "C" f32 lbl_804C3388;
extern "C" f32 lbl_804C338C;
extern "C" u8 lbl_8038C980[];
extern "C" u8 lbl_804A6638[];
extern "C" f32 lbl_804A6968[];
extern "C" f32 lbl_804A6974[3];
extern "C" s8 lbl_804BF788;
extern "C" s8 lbl_804BF789;
extern "C" s8 lbl_804BF78A;
extern "C" s8 lbl_804BF78B;
extern "C" void fn_801BEA7C();
extern "C" void fn_801BF308(Vec* pOut, const Vec* pA, const Vec* pB);
extern "C" void __register_global_object(void* pObj, void* pDtor, void* pArg);
extern "C" void fn_80253060(Vec* pOut, void* pArg);
extern "C" void fn_801BF1CC(Vec* pOut, const Vec* pA, const Vec* pB);
extern "C" f64 acos(f64 x);


/**
 * @brief Object with a virtual table, as seen by this unit
 */
struct UnkVirtual {
    virtual void VF_08(); // at 0x8
    virtual void VF_0C(); // at 0xC
    virtual void VF_10(); // at 0x10
    virtual void VF_14(); // at 0x14
    virtual void VF_18(); // at 0x18
    virtual void VF_1C(); // at 0x1C
};

/**
 * @brief Model object, as seen by this unit
 */
class RPGrpModel {
public:
    virtual void VF_08(); // at 0x8
    virtual void VF_0C(); // at 0xC
    virtual void VF_10(); // at 0x10
    virtual void VF_14(); // at 0x14
    virtual void VF_18(); // at 0x18
    virtual void VF_1C(); // at 0x1C
    virtual void VF_20(const char* pName, void* pArg, u32 flags); // at 0x20
    u8 pad_04[0xA0];   // at 0x4
    RPGrpModel* mpA4;  // at 0xA4
    RPGrpModel* mpA8;  // at 0xA8
};

class RPGrpCaptureTexture;

/**
 * @brief Texture object, as seen by this unit
 */
class RPGrpTexture {
public:
    RPGrpTexture(const RPGrpCaptureTexture* pCapture); // at 0x0

    u8 pad_00[0x30]; // at 0x0
};

/**
 * @brief Virtual table of the shadow texture object, as seen by this unit
 */
/**
 * @brief Non-polymorphic base carrying the shadow texture's vtable pointer at 0x14
 */
struct UnkBase14 {
    u8 pad_00[0x14]; // at 0x0
};

/**
 * @brief Shadow texture object, as seen by this unit
 */
class RPGrpShadowTexture : public UnkBase14 {
public:
    virtual void VF_08(); // at 0x8
    virtual void VF_0C(); // at 0xC
    virtual void VF_10(); // at 0x10
    virtual void VF_14(); // at 0x14
    virtual void VF_18(); // at 0x18
    virtual void VF_1C(); // at 0x1C

    u8 pad_18[0x5C];      // at 0x18
    f32 m74;              // at 0x74

    void AddModel(RPGrpModel* pModel, f32 value);
};

/**
 * @brief Shadow texture holder with a virtual table at 0x14
 */
struct UnkShadow {
    u8 pad_00[0x14];  // at 0x0
    UnkVirtual inner; // at 0x14
};

/**
 * @brief Object at this+0x60
 */
struct Unk60 {
    u8 pad_00[0x4];    // at 0x0
    RPGrpModel* mp04;  // at 0x4
};

/**
 * @brief Second object handled by this unit
 */
struct UnkOther {
    u8 pad_00[0x40]; // at 0x0
    RPGrpModel* mp40; // at 0x40
    u8 pad_44[0x60]; // at 0x44
    RPGrpModel* mpA4; // at 0xA4
    RPGrpModel* mpA8; // at 0xA8
    u8 pad_AC[0x1AC]; // at 0xAC
    u8* mp258;      // at 0x258
    u8 pad_25C[0x4C]; // at 0x25C
    u8* mp2A8;      // at 0x2A8
};

extern "C" RPGrpModel* fn_801C143C(RPGrpModel* pModel);
extern "C" RPGrpModel* fn_801C1444(RPGrpModel* pModel);

/**
 * @brief Model interface whose virtual table sits at 0x44
 */
struct UnkModel44 {
    u8 pad_00[0x44]; // at 0x0
    virtual void VF_08(); // at 0x8
    virtual void VF_0C(); // at 0xC
    virtual void VF_10(); // at 0x10
    virtual void VF_14(); // at 0x14
    virtual void VF_18(); // at 0x18
    virtual void VF_1C(); // at 0x1C
    virtual void VF_20(const char* pName, RPGrpTexture* pTexture, u32 arg); // at 0x20
};

/**
 * @brief Wrapper holding a virtual object at 0x14
 */
struct UnkOuterBase {
    u8 pad_00[0x14]; // at 0x0
};

struct UnkOuter : UnkOuterBase {
    virtual void VF_08(); // at 0x8
    virtual void VF_0C(); // at 0xC
    virtual void VF_10(); // at 0x10
    virtual void VF_14(); // at 0x14
    virtual void VF_18(); // at 0x18
    virtual void VF_1C(); // at 0x1C
};

/**
 * @brief Object handled by this unit
 */
struct Unk80256EDC {
    u8 pad_00[0x50]; // at 0x0
    void* mp50[2];   // at 0x50
    u8 pad_58[0x8];  // at 0x58
    void* mp60[2];   // at 0x60
    void* mp68;      // at 0x68
    u32 m6C[2];      // at 0x6C
    u32 m74[2];      // at 0x74
};

/**
 * @brief Calls a virtual function on the object at the given index
 *
 * @param pObj Object
 * @param index Index
 */
extern "C" void fn_80257610(Unk80256EDC* pObj, int index) {
    UnkOuter* pOuter = (UnkOuter*)pObj->mp50[index];

    pOuter->VF_1C();
}

/**
 * @brief Copies the vector at the given index into an output
 *
 * @param pOut Output
 * @param index Index
 */
extern "C" void fn_802573EC(Vec* pOut, int, int index) {
    pOut->x = lbl_804A6878[index].x;
    pOut->y = lbl_804A6878[index].y;
    pOut->z = lbl_804A6878[index].z;
}

/**
 * @brief Copies the vector at the given index into an output
 *
 * @param pOut Output
 * @param index Index
 */
extern "C" void fn_80257418(Vec* pOut, int, int index) {
    pOut->x = lbl_804A67E8[index].x;
    pOut->y = lbl_804A67E8[index].y;
    pOut->z = lbl_804A67E8[index].z;
}

/**
 * @brief Copies the vector at the given index into an output
 *
 * @param pOut Output
 * @param index Index
 */
extern "C" void fn_80257444(Vec* pOut, int, int index) {
    pOut->x = lbl_804A66E0[index].x;
    pOut->y = lbl_804A66E0[index].y;
    pOut->z = lbl_804A66E0[index].z;
}

/**
 * @brief Copies the vector at the given index into an output
 *
 * @param pOut Output
 * @param index Index
 */
extern "C" void fn_80257470(Vec* pOut, int, int index) {
    pOut->x = lbl_804A6734[index].x;
    pOut->y = lbl_804A6734[index].y;
    pOut->z = lbl_804A6734[index].z;
}

/**
 * @brief Copies a global vector into an output
 *
 * @param pOut Output
 */
extern "C" void fn_8025749C(Vec* pOut) {
    pOut->x = lbl_804A6644.x;
    pOut->y = lbl_804A6644.y;
    pOut->z = lbl_804A6644.z;
}

/**
 * @brief Tests whether a weighted sum of a vector is negative
 *
 * @param pVec Vector
 * @return Whether the sum is negative
 */
extern "C" u32 fn_80257164(int, Vec* pVec) {
    return lbl_804C3370 * lbl_804A668C[0].x + (pVec->x + pVec->z) +
               lbl_804C3370 * lbl_804A668C[0].z <
           lbl_804C3360;
}

/**
 * @brief Tests whether a weighted sum of a vector is negative
 *
 * @param pVec Vector
 * @return Whether the sum is negative
 */
extern "C" u32 fn_802571A0(int, Vec* pVec) {
    return lbl_804C3370 * lbl_804A6674[0].x + (pVec->x + pVec->z) +
               lbl_804C3370 * lbl_804A6674[0].z <
           lbl_804C3360;
}

/**
 * @brief Stores a value in the array at 0x74
 *
 * @param pObj Object
 * @param index Index
 * @param value Value
 */
extern "C" void fn_80257784(Unk80256EDC* pObj, int index, u32 value) {
    pObj->m74[index] = value;
}

/**
 * @brief Stores a value in the array at 0x6C
 *
 * @param pObj Object
 * @param index Index
 * @param value Value
 */
extern "C" void fn_80257794(Unk80256EDC* pObj, int index, u32 value) {
    pObj->m6C[index] = value;
}

/**
 * @brief Selects which of two objects is active
 *
 * @param pObj Object
 * @param mode Mode (0 or 1)
 */
extern "C" void fn_80257738(Unk80256EDC* pObj, int mode) {
    switch (mode) {
    case 0:
        ((u8*)pObj->mp60[0])[8] = 1;
        ((u8*)pObj->mp60[1])[8] = 0;
        break;
    case 1:
        ((u8*)pObj->mp60[0])[8] = 0;
        ((u8*)pObj->mp60[1])[8] = 1;
        break;
    }
}

/**
 * @brief Draws the shadow texture for this object
 *
 * @param pObj Object
 * @param pOther Other object
 */
extern "C" void fn_802574C0(Unk80256EDC* pObj, UnkOther* pOther) {
    RPGrpModel* pModel = pOther->mp40;
    RPGrpShadowTexture* pShadow = (RPGrpShadowTexture*)pObj->mp50[1];

    pShadow->VF_1C();
    pShadow->m74 = lbl_804C338C;
    pShadow->AddModel(pModel->mpA8, lbl_804C336C);
    pShadow->AddModel(pModel->mpA4, lbl_804C336C);
    pShadow->AddModel(fn_801C143C(pModel), lbl_804C336C);
    pShadow->AddModel(*(RPGrpModel**)(pOther->mp258 + 4), lbl_804C336C);
}

/**
 * @brief Draws the shadow texture for this object
 *
 * @param pObj Object
 * @param pOther Other object
 */
extern "C" void fn_80257568(Unk80256EDC* pObj, UnkOther* pOther) {
    RPGrpModel* pModel = pOther->mp40;
    RPGrpShadowTexture* pShadow = (RPGrpShadowTexture*)pObj->mp50[0];

    pShadow->VF_1C();
    pShadow->m74 = lbl_804C338C;
    pShadow->AddModel(pModel->mpA8, lbl_804C336C);
    pShadow->AddModel(pModel->mpA4, lbl_804C336C);
    pShadow->AddModel(fn_801C1444(pModel), lbl_804C336C);
    pShadow->AddModel(*(RPGrpModel**)(pOther->mp2A8 + 4), lbl_804C336C);
}

/**
 * @brief Tests whether a point is outside a lazily initialized region
 *
 * @param pVec Point
 * @return Whether the point is outside
 */
extern "C" bool fn_802571DC(int, Vec* pVec) {
    u8* pBase = lbl_804A6638;
    if (!lbl_804BF78A) {
        *(f32*)(pBase + 0x324) = lbl_804C3384;
        *(f32*)(pBase + 0x328) = lbl_804C3360;
        *(f32*)(pBase + 0x32C) = lbl_804C3384;
        __register_global_object(pBase + 0x324, (void*)fn_801BEA7C,
                                 pBase + 0x318);
        lbl_804BF78A = 1;
    }

    Vec out;
    fn_801BF308(&out, (Vec*)(pBase + 0xC), (Vec*)(pBase + 0x324));
    return pVec->x < out.x || pVec->z < out.z;
}

/**
 * @brief Tests whether a point is below a lazily initialized limit
 *
 * @param pVec Point
 * @return Whether the point is below the limit
 */
extern "C" bool fn_80256FD4(int, Vec* pVec) {
    if (!lbl_804BF78B) {
        lbl_804A6974[0] = lbl_804C337C;
        lbl_804A6974[1] = lbl_804C3360;
        lbl_804A6974[2] = lbl_804C337C;
        __register_global_object(lbl_804A6974, (void*)fn_801BEA7C, lbl_804A6968);
        lbl_804BF78B = 1;
    }

    if (pVec->x < lbl_804A6974[0]) {
        if (pVec->z < lbl_804A6974[2]) {
            return true;
        }
    }

    return false;
}

/**
 * @brief Creates a texture and replaces it on a model
 *
 * @param pObj Object
 */
extern "C" void fn_802577A4(Unk80256EDC* pObj) {
    RPGrpTexture tex(*(RPGrpCaptureTexture**)((u8*)pObj + 0x68));
    UnkModel44* pModel = *(UnkModel44**)(*(u8**)((u8*)pObj + 0x60) + 4);

    pModel->VF_20((const char*)(lbl_8038C980 + 0x174), &tex, 1);
}

/**
 * @brief Tests whether a point is outside a lazily initialized region
 *
 * @param pVec Point
 * @return Whether the point is outside
 */
extern "C" bool fn_8025728C(int, Vec* pVec) {
    u8* pBase = lbl_804A6638;
    if (!lbl_804BF789) {
        *(f32*)(pBase + 0x30C) = lbl_804C3388;
        *(f32*)(pBase + 0x310) = lbl_804C3360;
        *(f32*)(pBase + 0x314) = lbl_804C3388;
        __register_global_object(pBase + 0x30C, (void*)fn_801BEA7C, pBase + 0x300);
        lbl_804BF789 = 1;
    }

    Vec out;
    fn_801BF308(&out, (Vec*)(pBase + 0xC), (Vec*)(pBase + 0x30C));
    return pVec->x < out.x || pVec->z < out.z;
}

/**
 * @brief Tests whether a point is outside a lazily initialized region
 *
 * @param pVec Point
 * @return Whether the point is outside
 */
extern "C" bool fn_8025733C(int, Vec* pVec) {
    u8* pBase = lbl_804A6638;
    if (!lbl_804BF788) {
        *(f32*)(pBase + 0x2F4) = lbl_804C3380;
        *(f32*)(pBase + 0x2F8) = lbl_804C3360;
        *(f32*)(pBase + 0x2FC) = lbl_804C3380;
        __register_global_object(pBase + 0x2F4, (void*)fn_801BEA7C, pBase + 0x2E8);
        lbl_804BF788 = 1;
    }

    Vec out;
    fn_801BF308(&out, (Vec*)(pBase + 0xC), (Vec*)(pBase + 0x2F4));
    return pVec->x < out.x || pVec->z < out.z;
}

/**
 * @brief Tests whether the reference direction is within the given angle
 *
 * @param pObj Object
 * @param angle Angle limit
 * @return Whether the direction is within the angle
 */
extern "C" bool fn_80256EDC(int, u8* pObj, f32 angle) {
    Vec dir;
    Vec ref;

    fn_80253060(&dir, *(void**)(pObj + 8));

    ref.x = lbl_804C336C;
    ref.y = lbl_804C3360;
    ref.z = lbl_804C336C;
    PSVECNormalize(&ref, &ref);

    dir.y = lbl_804C3360;
    bool degenerate = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z <= lbl_804C3368;
    if (degenerate) {
        dir.x = lbl_804C3370;
        dir.y = lbl_804C3360;
        dir.z = lbl_804C3370;
    } else {
        PSVECNormalize(&dir, &dir);
    }

    f32 ang = (f32)acos(nw4r::math::VEC3Dot((const nw4r::math::VEC3*)&ref,
                                            (const nw4r::math::VEC3*)&dir));
    if (ang < lbl_804C3374 * (lbl_804C3378 * angle)) {
        return true;
    }
    return false;
}

/**
 * @brief Tests whether a point lies outside a region, then checks its height
 *
 * @param pVec Point
 * @return Whether the point is outside the region
 */
extern "C" bool fn_80257074(int, Vec* pVec) {
    u8* pBase = lbl_804A6638;
    if (!lbl_804BF788) {
        *(f32*)(pBase + 0x2F4) = lbl_804C3380;
        *(f32*)(pBase + 0x2F8) = lbl_804C3360;
        *(f32*)(pBase + 0x2FC) = lbl_804C3380;
        __register_global_object(pBase + 0x2F4, (void*)fn_801BEA7C, pBase + 0x2E8);
        lbl_804BF788 = 1;
    }

    Vec out;
    fn_801BF308(&out, (Vec*)(pBase + 0xC), (Vec*)(pBase + 0x2F4));
    bool outside = pVec->x < out.x || pVec->z < out.z;
    if (!outside) {
        Vec v;
        fn_801BF1CC(&v, pVec, (Vec*)(pBase + 0xC));
        v.y = lbl_804C3360;
        if (PSVECMag(&v) > lbl_804BDEE4) {
            return true;
        }
    }
    return false;
}
