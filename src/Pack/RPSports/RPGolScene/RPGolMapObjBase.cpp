#include <Pack/RPGraphics.h>
#include <types.h>

// Declarations of functions defined in other units
extern "C" void UpdateFrame__10RPGrpModelFv(void* pModel);
extern "C" void Calc__10RPGrpModelFv(void* pModel);
extern "C" void Entry__10RPGrpModelFv(void* pModel);

// Declarations of functions defined in this unit
extern "C" void fn_80290658(void* pObj, void* pArg);

/**
 * @brief Final construction step of the map object, entry point
 */
extern "C" void fn_80290654(void* pObj, void* pArg) {
    fn_80290658(pObj, pArg);
}

/**
 * @brief Stores the model pointer
 *
 * @param pObj Map object
 * @param pModel Model
 */
extern "C" void fn_8029064C(void* pObj, void* pModel) {
    *(void**)((u8*)pObj + 0x4) = pModel;
}

/**
 * @brief Updates the model frame
 *
 * @param pObj Map object
 */
extern "C" void fn_80290580(void* pObj) {
    UpdateFrame__10RPGrpModelFv(*(void**)((u8*)pObj + 0x4));
}

/**
 * @brief Calculates and enters the model
 *
 * @param pObj Map object
 */
extern "C" void fn_802902CC(void* pObj) {
    Calc__10RPGrpModelFv(*(void**)((u8*)pObj + 0x4));
    Entry__10RPGrpModelFv(*(void**)((u8*)pObj + 0x4));
}

/**
 * @brief Frees a block and returns it
 *
 * @param pBlock Block to free
 * @param size Size passed by the delete expression
 * @return The block
 */
extern "C" void* fn_8029043C(void* pBlock, int size) {
    if (pBlock != NULL && size > 0) {
        ::operator delete(pBlock);
    }
    return pBlock;
}

/**
 * @brief Frees a block and returns it
 *
 * @param pBlock Block to free
 * @param size Size passed by the delete expression
 * @return The block
 */
extern "C" void* fn_8029047C(void* pBlock, int size) {
    if (pBlock != NULL && size > 0) {
        ::operator delete(pBlock);
    }
    return pBlock;
}

/**
 * @brief Copies the 15 floats of the transform block
 *
 * @param pObj Destination
 * @param pSrc Source
 */
/**
 * @brief View of the objects fn_8028FC5C copies between
 *
 * Only the transform block the function copies is modelled; what each of its
 * 15 floats means is unknown.
 */
// fabricated
struct Unk8028FC5CObj {
    u8 pad_00[0xC];   // at 0x0
    f32 field_0xC;  // at 0xC
    f32 field_0x10;  // at 0x10
    f32 field_0x14;  // at 0x14
    f32 field_0x18;  // at 0x18
    f32 field_0x1C;  // at 0x1C
    f32 field_0x20;  // at 0x20
    f32 field_0x24;  // at 0x24
    f32 field_0x28;  // at 0x28
    f32 field_0x2C;  // at 0x2C
    f32 field_0x30;  // at 0x30
    f32 field_0x34;  // at 0x34
    f32 field_0x38;  // at 0x38
    f32 field_0x3C;  // at 0x3C
    f32 field_0x40;  // at 0x40
    f32 field_0x44;  // at 0x44
};

extern "C" void fn_8028FC5C(Unk8028FC5CObj* __restrict pObj,
                            Unk8028FC5CObj* __restrict pSrc) {
    pObj->field_0xC = pSrc->field_0xC;
    pObj->field_0x10 = pSrc->field_0x10;
    pObj->field_0x14 = pSrc->field_0x14;
    pObj->field_0x18 = pSrc->field_0x18;
    pObj->field_0x1C = pSrc->field_0x1C;
    pObj->field_0x20 = pSrc->field_0x20;
    pObj->field_0x24 = pSrc->field_0x24;
    pObj->field_0x28 = pSrc->field_0x28;
    pObj->field_0x2C = pSrc->field_0x2C;
    pObj->field_0x30 = pSrc->field_0x30;
    pObj->field_0x34 = pSrc->field_0x34;
    pObj->field_0x38 = pSrc->field_0x38;
    pObj->field_0x3C = pSrc->field_0x3C;
    pObj->field_0x40 = pSrc->field_0x40;
    pObj->field_0x44 = pSrc->field_0x44;
}

/**
 * @brief Empty destructor stub
 */
extern "C" void fn_80290B40(void) {}

// Vtable/data symbols
extern "C" u32 lbl_803C77E8[];
// sdata2 constants of this unit
extern "C" const f32 lbl_804C3ED0 = 0.0f;
extern "C" const f32 lbl_804C3ED4 = 1.0f;
extern "C" f32 lbl_804A8900[];

// Declarations of functions defined in other units
// TODO(fork): mangled ctor/dtor kept: the class these belong to has no
// declaration, so a base-constructor call or `p->~T()` cannot reproduce retail's
// vtable store or its destructor free flag 0.
extern "C" void __ct__15RP_DEBUG_STUB_1Fv(void* pObj);
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int flag);
extern "C" void SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(
    void* pScnObj, int type, const void* pMtx);

/**
 * @brief Dispatches to the model's virtual function with a boolean argument
 *
 * @param pObj Map object
 * @param flag Value to pass as a boolean
 */
extern "C" void fn_8028F9FC(void* pObj, int flag) {
    RPGrpModel* pModel = *(RPGrpModel**)((u8*)pObj + 0x4);
    pModel->SetReverseCulling(flag != 0);
}

/**
 * @brief Base of the model object
 */
struct UnkMapObjBase44 {
    u8 pad_00[0x30]; // at 0x0
    u8** mppNodes;   // at 0x30
    u8 pad_34[0x10]; // at 0x34
};

/**
 * @brief Model object, as seen by this unit
 */
class UnkMapObjModel : public UnkMapObjBase44 {
public:
    virtual void m08(); // at 0x8
    virtual void m0C(); // at 0xC
    virtual void m10(); // at 0x10
    virtual void m14(); // at 0x14
    virtual void m18(); // at 0x18
    virtual void m1C(); // at 0x1C
    virtual void m20(); // at 0x20
    virtual void m24(); // at 0x24
    virtual void m28(); // at 0x28
    virtual void m2C(); // at 0x2C
    virtual void m30(); // at 0x30
    virtual void m34(); // at 0x34
    virtual void m38(); // at 0x38
    virtual void m3C(); // at 0x3C
    virtual void m40(); // at 0x40
    virtual void m44(); // at 0x44
    virtual void m48(); // at 0x48
    virtual void m4C(); // at 0x4C
    virtual void m50(); // at 0x50
    virtual void m54(); // at 0x54
    virtual void m58(); // at 0x58
    virtual u16 m5C(); // at 0x5C
    virtual void m60(); // at 0x60
    virtual s32 m64(); // at 0x64
};

/**
 * @brief Stores a position into one entry of the model's node array
 *
 * @param pObj Map object
 * @param index Entry index
 * @param pPos Position
 */
extern "C" void fn_8028FCF0(void* pObj, void* unused, s32 index, void* pPos) {
    UnkMapObjModel* pModel = *(UnkMapObjModel**)((u8*)pObj + 0x4);
    s32 count = pModel->m64();
    (void)unused;
    u32* pEntry = *(u32**)(*(u8**)((u8*)pModel + 0x30) + ((count & 0xFFFF) << 2));
    u8* pDst = (u8*)pEntry + index * 8;
    *(s16*)(pDst + 0x30) = *(s16*)((u8*)pPos + 0x0);
    *(s16*)(pDst + 0x32) = *(s16*)((u8*)pPos + 0x2);
    *(s16*)(pDst + 0x34) = *(s16*)((u8*)pPos + 0x4);
    *(s16*)(pDst + 0x36) = *(s16*)((u8*)pPos + 0x6);
    *pEntry |= 0x10;
}

/**
 * @brief Sets a byte field and a flag on every node of the object's model
 *
 * @param pObj Map object
 * @param value Value stored in each node
 */
extern "C" void fn_8028FA1C(void* pObj, u8 value) {
    UnkMapObjModel* pModel = *(UnkMapObjModel**)((u8*)pObj + 0x4);
    int count = pModel->m5C();
    for (int i = 0; i < count; i++) {
        u8* pEntry = ((UnkMapObjModel*)*(void**)((u8*)pObj + 0x4))->mppNodes[i];
        pEntry[0x4E] = value;
        *(u32*)pEntry |= 8;
    }
}

/**
 * @brief Creates a texture and passes it to the model
 *
 * @param pObj Map object
 * @param pArg Argument
 * @param pRes Texture resource
 */
extern "C" void fn_8028FBFC(void* pObj, void* pArg, void* pRes) {
    RPGrpTexture texture((const EGG::ResTIMG*)pRes);
    RPGrpModel* pModel = *(RPGrpModel**)((u8*)pObj + 0x4);
    pModel->ReplaceTexture((const char*)pArg, texture, true);
}

/**
 * @brief Applies the object's transform to the scene
 *
 * @param pObj Map object
 */
extern "C" void fn_80290304(void* pObj) {
    lbl_804A8900[3] = *(f32*)(*(u8**)((u8*)pObj + 0x4C) + 0x0);
    lbl_804A8900[7] = *(f32*)(*(u8**)((u8*)pObj + 0x4C) + 0x4);
    lbl_804A8900[11] = *(f32*)(*(u8**)((u8*)pObj + 0x4C) + 0x8);
    void* pScn = *(void**)(*(u8**)((u8*)pObj + 0x4) + 0x40);
    void* pScnObj = *(void**)((u8*)pScn + 0x8);
    if (pScnObj != NULL) {
        SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(
            pScnObj, 0, lbl_804A8900);
    }
    void* pModel = *(void**)((u8*)pObj + 0x4);
    *(f32*)((u8*)pModel + 0x20) = *(f32*)((u8*)pObj + 0x3C);
    *(f32*)((u8*)pModel + 0x24) = *(f32*)((u8*)pObj + 0x40);
    *(f32*)((u8*)pModel + 0x28) = *(f32*)((u8*)pObj + 0x44);
}

/**
 * @brief Constructor
 *
 * @param pObj Map object
 */
// TODO(fork): 99.18% registers: retail keeps the vtable pointer in r3 and stores 0x0 before 0x48/0x4C.
extern "C" void* fn_80290A48(void* pObj) {
    __ct__15RP_DEBUG_STUB_1Fv(pObj);
    f32 zero = lbl_804C3ED0;
    f32 one = lbl_804C3ED4;
    *(void**)((u8*)pObj + 0x4C) = (u8*)pObj + 0x30;
    *(void**)((u8*)pObj + 0x48) = (u8*)pObj + 0xC;
    *(u32*)((u8*)pObj + 0x0) = (u32)lbl_803C77E8;
    *(u32*)((u8*)pObj + 0x4) = 0;
    *(u32*)((u8*)pObj + 0x8) = 0;
    *(f32*)((u8*)pObj + 0xC) = one;
    *(f32*)((u8*)pObj + 0x10) = zero;
    *(f32*)((u8*)pObj + 0x14) = zero;
    *(f32*)((u8*)pObj + 0x18) = zero;
    *(f32*)((u8*)pObj + 0x1C) = one;
    *(f32*)((u8*)pObj + 0x20) = zero;
    *(f32*)((u8*)pObj + 0x24) = zero;
    *(f32*)((u8*)pObj + 0x28) = zero;
    *(f32*)((u8*)pObj + 0x2C) = one;
    *(f32*)((u8*)pObj + 0x30) = zero;
    *(f32*)((u8*)pObj + 0x34) = zero;
    *(f32*)((u8*)pObj + 0x38) = zero;
    *(f32*)((u8*)pObj + 0x44) = one;
    *(f32*)((u8*)pObj + 0x40) = one;
    *(f32*)((u8*)pObj + 0x3C) = one;
    return pObj;
}

/**
 * @brief Destructor
 *
 * @param pObj Map object
 * @param flag Whether to free the object
 * @return The object
 */
extern "C" void* fn_80290AE4(void* pObj, int flag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }
        if (flag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

static inline void Transpose34(f32* pDst, const f32* pSrc) {
    for (int j = 0; j < 3; j++) {
        for (int i = 0; i < 4; i++) {
            pDst[j * 4 + i] = pSrc[i * 3 + j];
        }
    }
}

struct Vec3f {
    f32 x, y, z;
};

/**
 * @brief Copies the transform data of another object into this one
 *
 * @param pObj Map object
 * @param pArg Source object data
 */
extern "C" void fn_80290658(void* pObj, void* pArg) {
    u8* p = (u8*)pObj;
    u8* a = (u8*)pArg;

    *(void**)(p + 0x8) = pArg;

    f32* pMtx0 = *(f32**)(p + 0x4C);

    Vec3f v0 = *(Vec3f*)(a + 0x8);
    pMtx0[0] = v0.x;
    pMtx0[1] = v0.y;
    pMtx0[2] = v0.z;

    f32* pMtx1 = *(f32**)(p + 0x48);

    Vec3f v1 = *(Vec3f*)(a + 0x38);
    pMtx1[0] = v1.x;
    pMtx1[1] = v1.y;
    pMtx1[2] = v1.z;

    Vec3f v2 = *(Vec3f*)(a + 0x2C);
    pMtx1[3] = v2.x;
    pMtx1[4] = v2.y;
    pMtx1[5] = v2.z;

    Vec3f v3 = *(Vec3f*)(a + 0x20);
    pMtx1[6] = v3.x;
    pMtx1[7] = v3.y;
    pMtx1[8] = v3.z;

    Vec3f v4 = *(Vec3f*)(a + 0x14);
    *(f32*)(p + 0x3C) = v4.x;
    *(f32*)(p + 0x40) = v4.y;
    *(f32*)(p + 0x44) = v4.z;
}

/**
 * @brief Applies the object's transform to its model and scene object
 *
 * @param pObj Map object
 */
extern "C" void fn_802904BC(void* pObj) {
    u8* p = (u8*)pObj;
    f32 mtx[12];
    f32* pSrc = (f32*)(p + 0xC);

    f32 t0, t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;

    t11 = pSrc[11];
    t10 = pSrc[8];
    t9 = pSrc[5];
    t8 = pSrc[2];
    t7 = pSrc[10];
    t6 = pSrc[7];
    t5 = pSrc[4];
    t4 = pSrc[1];
    t3 = pSrc[9];
    t2 = pSrc[6];
    t1 = pSrc[3];
    t0 = pSrc[0];

    mtx[0] = t0;
    mtx[1] = t1;
    mtx[2] = t2;
    mtx[3] = t3;
    mtx[4] = t4;
    mtx[5] = t5;
    mtx[6] = t6;
    mtx[7] = t7;
    mtx[8] = t8;
    mtx[9] = t9;
    mtx[10] = t10;
    mtx[11] = t11;

    void* pScn = *(void**)(*(u8**)(p + 0x4) + 0x40);
    void* pScnObj = *(void**)((u8*)pScn + 0x8);
    if (pScnObj != NULL) {
        SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(
            pScnObj, 0, mtx);
    }

    void* pModel = *(void**)(p + 0x4);
    *(f32*)((u8*)pModel + 0x20) = *(f32*)(p + 0x3C);
    *(f32*)((u8*)pModel + 0x24) = *(f32*)(p + 0x40);
    *(f32*)((u8*)pModel + 0x28) = *(f32*)(p + 0x44);
}

// Declarations of functions defined in other units
extern "C" void* Construct__10RPGrpModelFUsPCcUcUlUl(u16 model, const char* pName,
                                                      u8 viewNo, u32 typeOption,
                                                      u32 bufferOption);

extern "C" u8 lbl_804C3F77;
extern "C" u8 lbl_804C3F7B;

/**
 * @brief Creates a model for the map object and applies its transform
 *
 * @param pObj Map object
 * @param model Model handle
 * @param pName Model name
 * @param mode Draw group selection mode
 * @param drawScene Draw scene number
 * @param viewNo View number
 * @param arg7 First creation option
 * @param arg8 Second creation option
 * @param unused Unused
 */
extern "C" void fn_802908E8(void* pObj, u16 model, const char* pName, int mode,
                            u8 drawScene, u32 viewNo, u32 arg7, u32 arg8,
                            u32 unused) {
    u8* p = (u8*)pObj;
    (void)unused;

    *(void**)(p + 0x4) = Construct__10RPGrpModelFUsPCcUcUlUl(
        model, pName, viewNo, arg8, arg7);

    int drawGroup;
    switch (mode) {
    case 0:
        drawGroup = 2;
        break;
    case 1:
        drawGroup = 0;
        break;
    case 2:
        drawGroup = 1;
        break;
    default:
        drawGroup = 0;
        break;
    }

    u8* pModelA = *(u8**)(p + 0x4);
    u8 unk3 = lbl_804C3F77;
    *(u8*)(pModelA + 0x2) = drawGroup;
    u8 unk4 = lbl_804C3F7B;
    *(u8*)(*(u8**)(p + 0x4) + 0x1) = drawScene;
    *(u8*)(*(u8**)(p + 0x4) + 0x3) = unk3;
    *(u8*)(*(u8**)(p + 0x4) + 0x4) = unk4;

    f32 mtx[12];
    f32* pSrc = (f32*)(p + 0xC);
    f32 t0, t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;

    t11 = pSrc[11];
    t10 = pSrc[8];
    t9 = pSrc[5];
    t8 = pSrc[2];
    t7 = pSrc[10];
    t6 = pSrc[7];
    t5 = pSrc[4];
    t4 = pSrc[1];
    t3 = pSrc[9];
    t2 = pSrc[6];
    t1 = pSrc[3];
    t0 = pSrc[0];

    mtx[0] = t0;
    mtx[1] = t1;
    mtx[2] = t2;
    mtx[3] = t3;
    mtx[4] = t4;
    mtx[5] = t5;
    mtx[6] = t6;
    mtx[7] = t7;
    mtx[8] = t8;
    mtx[9] = t9;
    mtx[10] = t10;
    mtx[11] = t11;

    void* pScn = *(void**)(*(u8**)(p + 0x4) + 0x40);
    void* pScnObj = *(void**)((u8*)pScn + 0x8);
    if (pScnObj != NULL) {
        SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(
            pScnObj, 0, mtx);
    }

    void* pModel = *(void**)(p + 0x4);
    *(f32*)((u8*)pModel + 0x20) = *(f32*)(p + 0x3C);
    *(f32*)((u8*)pModel + 0x24) = *(f32*)(p + 0x40);
    *(f32*)((u8*)pModel + 0x28) = *(f32*)(p + 0x44);
}

/**
 * @brief Copies transform data, creates a model and applies the transform
 *
 * @param pObj Map object
 * @param pArg1 Source object data
 * @param pArg2 Unused
 * @param model Model handle
 * @param pName Model name
 * @param mode Draw group selection mode
 * @param arg7 Draw scene number
 * @param arg8 View number
 * @param arg9 First creation option
 * @param arg10 Second creation option
 */
extern "C" void fn_80290778(void* pObj, void* pArg1, void* pArg2, u16 model,
                            const char* pName, int mode, u32 arg7, u32 arg8,
                            u32 arg9, u32 arg10) {
    u8* p = (u8*)pObj;
    (void)pArg2;

    fn_80290658(pObj, pArg1);

    *(void**)(p + 0x4) = Construct__10RPGrpModelFUsPCcUcUlUl(
        model, pName, (u8)arg8, arg10, arg9);

    int drawGroup;
    switch (mode) {
    case 0:
        drawGroup = 2;
        break;
    case 1:
        drawGroup = 0;
        break;
    case 2:
        drawGroup = 1;
        break;
    default:
        drawGroup = 0;
        break;
    }

    u8 unk3 = lbl_804C3F77;
    *(u8*)(*(u8**)(p + 0x4) + 0x2) = drawGroup;
    u8 unk4 = lbl_804C3F7B;
    *(u8*)(*(u8**)(p + 0x4) + 0x1) = arg7;
    *(u8*)(*(u8**)(p + 0x4) + 0x3) = unk3;
    *(u8*)(*(u8**)(p + 0x4) + 0x4) = unk4;

    f32 mtx[12];
    f32* pSrc = (f32*)(p + 0xC);
    f32 t0, t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;

    t11 = pSrc[11];
    t10 = pSrc[8];
    t9 = pSrc[5];
    t8 = pSrc[2];
    t7 = pSrc[10];
    t6 = pSrc[7];
    t5 = pSrc[4];
    t4 = pSrc[1];
    t3 = pSrc[9];
    t2 = pSrc[6];
    t1 = pSrc[3];
    t0 = pSrc[0];

    mtx[0] = t0;
    mtx[1] = t1;
    mtx[2] = t2;
    mtx[3] = t3;
    mtx[4] = t4;
    mtx[5] = t5;
    mtx[6] = t6;
    mtx[7] = t7;
    mtx[8] = t8;
    mtx[9] = t9;
    mtx[10] = t10;
    mtx[11] = t11;

    void* pScn = *(void**)(*(u8**)(p + 0x4) + 0x40);
    void* pScnObj = *(void**)((u8*)pScn + 0x8);
    if (pScnObj != NULL) {
        SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(
            pScnObj, 0, mtx);
    }

    void* pModel = *(void**)(p + 0x4);
    *(f32*)((u8*)pModel + 0x20) = *(f32*)(p + 0x3C);
    *(f32*)((u8*)pModel + 0x24) = *(f32*)(p + 0x40);
    *(f32*)((u8*)pModel + 0x28) = *(f32*)(p + 0x44);
}

// Declarations of functions defined in other units
extern "C" void fn_802A39E0(f32* pOut, const f32* pIn);
extern "C" f32 fn_802A38E0(f32* pVec);
extern "C" void fn_80295994(f32* pMtx, const f32* pVec);

/**
 * @brief Builds the object's billboard matrix from its direction vector
 *
 * @param pObj Map object
 */
extern "C" void fn_80290390(void* pObj) {
    u8* p = (u8*)pObj;
    f32 vec[2];
    f32 mtx[12];

    fn_802A39E0(vec, (f32*)(p + 0x18));
    fn_802A38E0(vec);
    fn_80295994(mtx, vec);

    mtx[9] = lbl_804C3ED0;
    mtx[10] = lbl_804C3ED0;
    mtx[11] = lbl_804C3ED0;

    lbl_804A8900[0] = mtx[0];
    lbl_804A8900[1] = mtx[3];
    lbl_804A8900[2] = mtx[6];
    lbl_804A8900[3] = mtx[9];
    lbl_804A8900[4] = mtx[1];
    lbl_804A8900[5] = mtx[4];
    lbl_804A8900[6] = mtx[7];
    lbl_804A8900[7] = mtx[10];
    lbl_804A8900[8] = mtx[2];
    lbl_804A8900[9] = mtx[5];
    lbl_804A8900[10] = mtx[8];
    lbl_804A8900[11] = mtx[11];
}

class AnmRegistIface;

class AnmRegistIface {
public:
    u8 pad[0x68];

    virtual ~AnmRegistIface();
    virtual void VF8();
    virtual void Regist(u32 anm, u16 idx, u16 handle, const char* pName, u32 flags);
};

/**
 * @brief Creates animation buffers for the map object's model
 *
 * @param pObj Map object
 * @param model Model handle
 * @param anm Animation type
 * @param pName Resource name
 * @param flag Whether to leave the update rate alone
 */
extern "C" void fn_80290588(void* pObj, u16 model, u32 anm,
                            const char* pName, u32 flag) {
    u8* p = (u8*)pObj;
    RPGrpModelAnm* pAnm = *(RPGrpModelAnm**)(*(u8**)(p + 0x4) + 0x2C);

    pAnm->CreateBuffer((RPGrpModelAnm::Anm)anm, 1);
    ((AnmRegistIface*)pAnm)->Regist(anm, 0, model, pName, 0);
    pAnm->Start((RPGrpModelAnm::Anm)anm, 0, lbl_804C3ED0);
    if (flag == 0) {
        pAnm->SetUpdateRate((RPGrpModelAnm::Anm)anm, 0, lbl_804C3ED0);
    }
}
