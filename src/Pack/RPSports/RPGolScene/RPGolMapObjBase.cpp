#include <Pack/RPGraphics.h>
#include <Pack/RPSports/RPGolScene/RPGolArrayEntry12.h>
#include <Pack/RPSports/RPGolScene/RPGolMapObjBase.h>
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
extern "C" void fn_8029064C(RPGolMapObjBase* pObj, RPGrpModel* pModel) {
    pObj->mpModel = pModel;
}

/**
 * @brief Updates the model frame
 *
 * @param pObj Map object
 */
extern "C" void fn_80290580(RPGolMapObjBase* pObj) {
    pObj->mpModel->UpdateFrame();
}

/**
 * @brief Calculates and enters the model
 *
 * @param pObj Map object
 */
extern "C" void fn_802902CC(RPGolMapObjBase* pObj) {
    pObj->mpModel->Calc();
    pObj->mpModel->Entry();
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
 * @brief Destructor
 */
RPGolArrayEntry12::~RPGolArrayEntry12() {}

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
extern "C" void fn_8028F9FC(RPGolMapObjBase* pObj, int flag) {
    pObj->mpModel->SetReverseCulling(flag != 0);
}

/**
 * @brief Stores a position into one entry of the model's node array
 *
 * @param pObj Map object
 * @param index Entry index
 * @param pPos Position
 */
extern "C" void fn_8028FCF0(RPGolMapObjBase* pObj, const char* pName, s32 index,
                           const GXColorS10* pPos) {
    RPGrpModel* pModel = pObj->mpModel;
    u16 matIndex = pModel->GetMaterialIndex(pName);
    RPGrpModelMaterial* pMaterial = pModel->mppMaterials[matIndex];
    GXColorS10* pDst = &pMaterial->mTevColors[index];
    s16 r = pPos->r;
    s16 g = pPos->g;
    s16 b = pPos->b;
    s16 a = pPos->a;
    pDst->r = r;
    pDst->g = g;
    pDst->b = b;
    pDst->a = a;
    pMaterial->SetSyncFlags(0x10);
}

/**
 * @brief Stores a position into one entry of the model's node array
 *
 * @param pObj Map object
 * @param index Entry index
 * @param pPos Position
 */
// TODO(fork): 98% scheduling: the unroller places `i += 8` after entry 7 in
// retail, after entry 8 in ours, and the last copy swaps entry/dst registers.
extern "C" void fn_8028FD84(RPGolMapObjBase* pObj, int index, const s16* pPos) {
    int count = pObj->mpModel->GetMaterialNum();
    for (int i = 0; i < count; i++) {
        RPGrpModelMaterial* pMaterial = pObj->mpModel->mppMaterials[i];
        GXColorS10* pDst = &pMaterial->mTevColors[index];
        pDst->r = pPos[0];
        pDst->g = pPos[1];
        pDst->b = pPos[2];
        pDst->a = pPos[3];
        pMaterial->SetSyncFlags(0x10);
    }
}

/**
 * @brief Stores a color into one entry of the model's node array
 *
 * @param pObj Map object
 * @param index Entry index
 * @param pColor Color
 */
// TODO(fork): 98% scheduling: same unroller schedule as fn_8028FD84.
extern "C" void fn_80290028(RPGolMapObjBase* pObj, int index,
                            const GXColor* pColor) {
    int count = pObj->mpModel->GetMaterialNum();
    int i = 0;
    while (i < count) {
        RPGrpModelMaterial* pMaterial = pObj->mpModel->mppMaterials[i];
        GXColor* pDst = &pMaterial->mTevKColors[index];
        pDst->r = pColor->r;
        pDst->g = pColor->g;
        pDst->b = pColor->b;
        pDst->a = pColor->a;
        pMaterial->SetSyncFlags(0x10);
        i++;
    }
}

/**
 * @brief Sets a byte field and a flag on every node of the object's model
 *
 * @param pObj Map object
 * @param value Value stored in each node
 */
extern "C" void fn_8028FA1C(RPGolMapObjBase* pObj, u8 value) {
    int count = pObj->mpModel->GetMaterialNum();
    for (int i = 0; i < count; i++) {
        RPGrpModelMaterial* pMaterial = pObj->mpModel->mppMaterials[i];
        pMaterial->SetZWrite(value);
        pMaterial->SetSyncFlags(8);
    }
}

/**
 * @brief Creates a texture and passes it to the model
 *
 * @param pObj Map object
 * @param pArg Argument
 * @param pRes Texture resource
 */
extern "C" void fn_8028FBFC(RPGolMapObjBase* pObj, const char* pArg,
                            const EGG::ResTIMG* pRes) {
    RPGrpTexture texture(pRes);
    pObj->mpModel->ReplaceTexture(pArg, texture, true);
}

/**
 * @brief Applies the object's transform to the scene
 *
 * @param pObj Map object
 */
extern "C" void fn_80290304(RPGolMapObjBase* pObj) {
    lbl_804A8900[3] = pObj->mpUnk4C->x;
    lbl_804A8900[7] = pObj->mpUnk4C->y;
    lbl_804A8900[11] = pObj->mpUnk4C->z;
    nw4r::g3d::ScnObj* pScnObj = pObj->mpModel->GetScnObj();
    if (pScnObj != NULL) {
        pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL,
                        (const nw4r::math::MTX34*)lbl_804A8900);
    }
    pObj->mpModel->SetBaseScale(pObj->mScale);
}

/**
 * @brief Constructor
 *
 * @param pObj Map object
 */
RPGolMapObjBase::RPGolMapObjBase() {
    mpUnk48 = mMtx;
    mpUnk4C = reinterpret_cast<nw4r::math::VEC3*>(&mMtx[9]);
    mpModel = NULL;
    mpUnk8 = NULL;
    mMtx[0] = 1.0f;
    mMtx[1] = 0.0f;
    mMtx[2] = 0.0f;
    mMtx[3] = 0.0f;
    mMtx[4] = 1.0f;
    mMtx[5] = 0.0f;
    mMtx[6] = 0.0f;
    mMtx[7] = 0.0f;
    mMtx[8] = 1.0f;
    mMtx[9] = 0.0f;
    mMtx[10] = 0.0f;
    mMtx[11] = 0.0f;
    mScale.x = mScale.y = mScale.z = 1.0f;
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
extern "C" void fn_802904BC(RPGolMapObjBase* pObj) {
    f32 mtx[12];
    f32* pSrc = pObj->mMtx;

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

    nw4r::g3d::ScnObj* pScnObj = pObj->mpModel->GetScnObj();
    if (pScnObj != NULL) {
        pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL,
                        (const nw4r::math::MTX34*)mtx);
    }

    pObj->mpModel->SetBaseScale(pObj->mScale);
}

// Declarations of functions defined in other units
extern "C" void* Construct__10RPGrpModelFUsPCcUcUlUl(u16 model, const char* pName,
                                                      u8 viewNo, u32 typeOption,
                                                      u32 bufferOption);

extern "C" const u8 lbl_804C3F77;
extern "C" const u8 lbl_804C3F7B;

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

/**
 * @brief Vtable view of RPGrpModelAnm at its vptr (0x68)
 */
class AnmRegistIface {
public:
    u8 pad[0x68];

    virtual ~AnmRegistIface();
    virtual void VF8();
    virtual void Regist(u32 anm, u16 idx, u16 handle, const char* pName,
                        u32 flags);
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
extern "C" void fn_80290588(RPGolMapObjBase* pObj, u16 model, u32 anm,
                            const char* pName, u32 flag) {
    RPGrpModelAnm* pAnm = pObj->mpModel->GetModelAnm();

    pAnm->CreateBuffer((RPGrpModelAnm::Anm)anm, 1);
    // TODO(fork): R13 kept, retail passes a fifth argument (0) to the 0x10
    // vtable slot, whose RegistFromResFile takes four; no declaration in
    // RPGrpModelAnm takes it, so the vtable view stays.
    ((AnmRegistIface*)pAnm)->Regist(anm, 0, model, pName, 0);
    pAnm->Start((RPGrpModelAnm::Anm)anm, 0, lbl_804C3ED0);
    if (flag == 0) {
        pAnm->SetUpdateRate((RPGrpModelAnm::Anm)anm, 0, lbl_804C3ED0);
    }
}
