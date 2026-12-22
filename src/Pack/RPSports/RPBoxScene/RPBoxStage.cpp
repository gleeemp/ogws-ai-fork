#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPGraphics/RPGrpCaptureTexture.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPUtility/RPUtlDohMath.h>
#include <Pack/RPSports/RPBoxScene/RPBoxBall.h>
#include <Pack/RPSports/RPBoxScene/RPBoxCurve.h>
#include <Pack/RPSports/RPBoxScene/RPBoxPunch.h>
#include <Pack/RPSports/RPBoxScene/RPBoxStage.h>
#include <Pack/RPSports/RPBoxScene/RPBox_802DAA84.h>
#include <Pack/types_pack.h>
#include <egg/gfx.h>
#include <nw4r/ut.h>

// Extern Functions
extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 elemSize, u32 count);
extern "C" void __construct_array(void* pArray, void* pCtor, void* pDtor, u32 elemSize, u32 count);
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, int freeFlag);
extern "C" void fn_802D907C(void* p);
extern "C" void fn_802D930C(void* p);
extern "C" s32 fn_801C0FF4(void* pArg, void* pData, f32 value);
extern "C" void fn_801C01C8(void* pArg, void* pData, f32 value);
extern "C" void fn_802DF174(void* p);
extern "C" void fn_801C2A20(void* p);
extern "C" void fn_802ECAC8(void* p);

// Extern Data
extern const f32 lbl_804C4F20;
extern const f32 lbl_804C4F34;
extern u8 lbl_803C9100[];
extern u8 lbl_803C9168[];

extern const f32 lbl_804C4E10;
extern u8 lbl_803C8DD0[];
extern u8 lbl_803C9058[];
extern u8 lbl_803C9064[];
extern u8 lbl_803C9070[];

// TODO(fork): placeholder names; nothing in this unit reads the curves by name
static RPBoxCurve sCurve0(0.0f, 0.0f, 3.0f, 1.0f, 1.0f, 0.0f);
static RPBoxCurve sCurve1(0.0f, 0.0f, 3.0f, 1.0f, 1.0f, 0.0f);
static RPBoxCurve sCurve2(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
static RPBoxCurve sCurve3(0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
static RPBoxCurve sCurve4(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.5f);
static RPBoxCurve sCurve5(0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
static RPBoxCurve sCurve6(0.0f, 0.0f, 3.0f, 1.0f, 1.0f, 0.5f);
static RPBoxCurve sCurve7(0.0f, 0.0f, 4.0f, 1.0f, 1.0f, -4.0f);
static RPBoxCurve sCurve8(0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f);
static RPBoxCurve sCurve9(0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f);
static RPBoxCurve sCurve10(0.0f, 0.0f, 4.0f, 1.0f, 1.0f, -4.0f);

/**
 * @brief Object built by fn_802DDF2C
 */
struct Unk802DDF2C {
    void* vtable0;       // at 0x00
    u8 pad04[0xC];       // at 0x04
    void* vtable10;      // at 0x10
    s32 unk14;           // at 0x14
    bool unk18;          // at 0x18
    u8 pad19[0x50 - 0x19];
    s32 unk50;           // at 0x50
    s32 unk54;           // at 0x54
    s32 unk58;           // at 0x58
    s32 unk5C;           // at 0x5C
    f32 unk60;           // at 0x60
    f32 unk64;           // at 0x64
    s32 unk68;           // at 0x68
    void* unk6C;         // at 0x6C
    u8 pad70[0x4];       // at 0x70
    s32 unk74;           // at 0x74
    s32 unk78;           // at 0x78
    s32 unk7C;           // at 0x7C
    s32 unk80;           // at 0x80
    f32 unk84;           // at 0x84
    f32 unk88;           // at 0x88
    s32 unk8C;           // at 0x8C
    void* unk90;         // at 0x90
    s32 unk94;           // at 0x94
    s32 unk98;           // at 0x98
    s32 unk9C;           // at 0x9C
    s32 unkA0;           // at 0xA0
    f32 unkA4;           // at 0xA4
    f32 unkA8;           // at 0xA8
    s32 unkAC;           // at 0xAC
    void* unkB0;         // at 0xB0
    u8 padB4[0x4];       // at 0xB4
    s32 unkB8;           // at 0xB8
    u8 padBC[0x4];       // at 0xBC
    s32 unkC0;           // at 0xC0
    s32 unkC4;           // at 0xC4
    s32 unkC8;           // at 0xC8
    s32 unkCC;           // at 0xCC
    u8 padD0[0x4];       // at 0xD0
    s32 unkD4;           // at 0xD4
    s32 unkD8;           // at 0xD8
    u8 padDC[0x4];       // at 0xDC
    s32 unkE0;           // at 0xE0
    s32 unkE4;           // at 0xE4
};

/**
 * @brief Initializes the object and its sub-objects
 *
 * @param pObj Object to initialize
 * @param arg1 Unknown flag value
 * @return The initialized object
 */
// TODO(fork): 94.29% scheduling: the long run of independent stores is ordered otherwise
extern "C" Unk802DDF2C* fn_802DDF2C(Unk802DDF2C* pObj, s32 arg1) {
    fn_801C2A20(pObj);

    f32 zero = lbl_804C4E10;

    pObj->vtable0 = (void*)lbl_803C8DD0;
    pObj->vtable10 = (void*)(lbl_803C8DD0 + 0x28);
    pObj->unk14 = arg1;
    pObj->unk18 = false;
    pObj->unk6C = (void*)lbl_803C9070;
    pObj->unk54 = -1;
    pObj->unk5C = -1;
    pObj->unk58 = -1;
    pObj->unk50 = -1;
    pObj->unk64 = zero;
    pObj->unk60 = zero;
    pObj->unk68 = 0;
    pObj->unk90 = (void*)lbl_803C9064;
    pObj->unk78 = -1;
    pObj->unk80 = -1;
    pObj->unk7C = -1;
    pObj->unk74 = -1;
    pObj->unk88 = zero;
    pObj->unk84 = zero;
    pObj->unk8C = 0;
    pObj->unkB0 = (void*)lbl_803C9058;
    pObj->unk98 = -1;
    pObj->unkA0 = -1;
    pObj->unk9C = -1;
    pObj->unk94 = -1;
    pObj->unkA8 = zero;
    pObj->unkA4 = zero;
    pObj->unkAC = 0;
    pObj->unkB8 = 0;
    pObj->unkC0 = 0;
    pObj->unkC4 = 0;
    pObj->unkC8 = 0;
    pObj->unkCC = 0;
    pObj->unkD4 = 0;
    pObj->unkD8 = 0;
    pObj->unkE0 = 0;
    pObj->unkE4 = 0;

    if (arg1 == 0) {
        pObj->unk18 = false;
    } else {
        pObj->unk18 = true;
    }

    return pObj;
}

/**
 * @brief Object of the functions of this unit
 */
struct Unk802DD558 {
    u8 pad00[0x18];  // at 0x00
    f32 unk18;       // at 0x18
    f32 unk1C;       // at 0x1C
    union {
        u32 unk20; // at 0x20
        f32 flt20; // at 0x20
    };
    f32 unk24;       // at 0x24
    f32 unk28;       // at 0x28
    f32 unk2C;       // at 0x2C
    f32 unk30;       // at 0x30
    f32 unk34;       // at 0x34
    f32 unk38;       // at 0x38
    u8 pad3C[0x4];   // at 0x3C
    void* unk40;     // at 0x40
    u8 pad44[0x1C];  // at 0x44
    u32 unk60;       // at 0x60
    u8 unk64;        // at 0x64
    u8 pad65[0x23];  // at 0x65
    u32 unk88;       // at 0x88
    void* unk8C;     // at 0x8C
    void* arr90[5];  // at 0x90
    u8 padA4[0x4];   // at 0xA4
    u8 unkA8;        // at 0xA8
};

/**
 * @brief Object built by fn_802E0C58
 */
struct Unk802E0C58 {
    void* vtable;    // at 0x0
    u8 pad04[0x14];  // at 0x4
    u32 unk18;       // at 0x18
    u32 unk1C;       // at 0x1c
    u32 unk20;       // at 0x20
    u32 unk24;       // at 0x24
    u32 unk28;       // at 0x28
    u32 unk2C;       // at 0x2c
    u32 unk30;       // at 0x30
    u32 unk34;       // at 0x34
    u8 pad38[0x70];  // at 0x38
    u8 unkA8;        // at 0xa8
    u32 unkAC;       // at 0xac
    u32 unkB0;       // at 0xb0
    u32 unkB4;       // at 0xb4
    u32 unkB8;       // at 0xb8
    f32 unkBC;       // at 0xbc
    f32 unkC0;       // at 0xc0
    u32 unkC4;       // at 0xc4
    void* unkC8;     // at 0xc8
};

/**
 * @brief Chain of globals read by fn_802E0364
 */
struct Unk802E0364_Src {
    u8 pad00[0x138]; // at 0x00
    f32 unk138;      // at 0x138
};

struct Unk802E0364_Mid {
    u8 pad00[0x414];           // at 0x00
    Unk802E0364_Src* unk414;   // at 0x414
};

struct Unk802E0364_Glb {
    u8 pad00[0x9C];           // at 0x00
    Unk802E0364_Mid* unk9C;   // at 0x9C
    char unkA0[0xDC - 0xA0];  // at 0xA0
    RPGrpScreen* mpScreen;    // at 0xDC
};

// Extern Data
extern Unk802E0364_Glb* lbl_804BF958;

/**
 * @brief Entry allocated by fn_802DF11C
 */
struct Unk802DF11C_Entry {
    u32 unk0;   // at 0x0
    u16 unk4;   // at 0x4
    u8 unk6;    // at 0x6
    u8 pad7[1]; // at 0x7
    u16 unk8;   // at 0x8
    u8 padA[2]; // at 0xA
    u32 unkC;   // at 0xC
};

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE044(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE084(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE0C4(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Empty function
 */
extern "C" void fn_802DE104() {}

/**
 * @brief Empty function
 */
extern "C" void fn_802DE108() {}

/**
 * @brief Empty function
 */
extern "C" void fn_802DE10C() {}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE110(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE150(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Returns null
 */
extern "C" void* fn_802DE190() {
    return NULL;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE198(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Empty function
 */
extern "C" void fn_802DE1D8() {}

/**
 * @brief Returns null
 */
extern "C" void* fn_802DE1DC() {
    return NULL;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE1E4(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE224(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Returns one
 */
extern "C" int fn_802DE264() {
    return 1;
}

/**
 * @brief Returns one
 */
extern "C" int fn_802DE26C() {
    return 1;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE274(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE2B4(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Returns two
 */
extern "C" int fn_802DE2F4() {
    return 2;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DE2FC(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Calls fn_802D907C on the base object
 */
extern "C" void fn_802DE624(void* p) {
    fn_802D907C((u8*)p - 0x10);
}

/**
 * @brief Calls fn_802D930C on the base object
 */
extern "C" void fn_802DE62C(void* p) {
    fn_802D930C((u8*)p - 0x10);
}

extern "C" void* fn_802DDED0(void* pObj, int freeFlag);

/**
 * @brief Calls fn_802DDED0 on the base object
 */
extern "C" void* fn_802DE634(void* p, int freeFlag) {
    void* (*pDtor)(void*, int) = fn_802DDED0;
    return pDtor((u8*)p - 0x10, freeFlag);
}

extern const f32 lbl_804C4F18;
extern const f32 lbl_804C4F1C;

/**
 * @brief Object holding the nine matrix entries fn_802DE63C walks
 */
struct Unk802DE63C {
    u8 pad00[0x8];           // at 0x00
    u8* unk8;               // at 0x08
    u8* unkC;               // at 0x0C
    u8 pad10[0x1BC];         // at 0x10
    nw4r::math::VEC3 unk1CC; // at 0x1CC
};

typedef nw4r::math::MTX34* (*Unk802DE63CVFn)(void* pObj, u16 index);

//! Calls virtual slot 0x44 of the object behind pObj + 0x44
static inline nw4r::math::MTX34* Unk802DE63C_V44(void* pObj, u16 index) {
    void** pVtbl = *(void***)((u8*)pObj + 0x44);
    return ((Unk802DE63CVFn)pVtbl[0x44 / 4])(pObj, index);
}

//! Calls virtual slot 0x40 of the object behind pObj
static inline nw4r::math::MTX34* Unk802DE63C_V40(void* pObj, u16 index) {
    void** pVtbl = *(void***)pObj;
    return ((Unk802DE63CVFn)pVtbl[0x40 / 4])(pObj, index);
}

/**
 * @brief Rebuilds the nine matrices from the object's control points
 */
// TODO(fork): 94.99% registers: the two mulli 0x30 are ordered apart, and the
// model reload takes an extra mr around the virtual calls
extern "C" void fn_802DE63C(Unk802DE63C* pObj, void* pArg) {
    if (pArg == pObj->unk8) {
        f32 scale = lbl_804C4F18;
        nw4r::math::VEC3 axisZ;

        f32 x = pObj->unk1CC.x * scale;
        f32 y = pObj->unk1CC.y * scale;
        f32 z = pObj->unk1CC.z * scale;
        axisZ.x = x;
        axisZ.y = y;
        axisZ.z = z;

        for (u16 i = 0; i < 9; i++) {
            nw4r::math::MTX34* pMtx = Unk802DE63C_V44(pArg, i);

            if (i < 8) {
                nw4r::math::VEC3 diff;
                nw4r::math::VEC3* pDiff = nw4r::math::VEC3Sub(
                    &diff, (nw4r::math::VEC3*)((u8*)pObj + i * 0x30 + 0x10),
                    (nw4r::math::VEC3*)((u8*)pObj + (i + 1) * 0x30 + 0x10));

                pDiff = nw4r::math::VEC3Normalize(pDiff, pDiff);
                if (pDiff != NULL) {
                    pMtx->m[0][0] = pDiff->x;
                    pMtx->m[1][0] = pDiff->y;
                    pMtx->m[2][0] = pDiff->z;
                }
                if (&axisZ != NULL) {
                    pMtx->m[0][2] = axisZ.x;
                    pMtx->m[1][2] = axisZ.y;
                    pMtx->m[2][2] = axisZ.z;
                }
                RPUtlDohMath::MTX34Normalize(pMtx, pMtx, RPUtlDohMath::AxisOrder_XZ);
            }

            f32* pPoint = (f32*)((u8*)pObj + i * 0x30);
            pMtx->m[0][3] = pPoint[4];
            pMtx->m[1][3] = pPoint[5];
            pMtx->m[2][3] = pPoint[6];
        }
        return;
    }

    if (pArg == pObj->unkC) {
        f32 one = lbl_804C4F1C;

        for (u16 i = 0; i < 9; i++) {
            nw4r::math::MTX34* pDst = Unk802DE63C_V44(pArg, i);
            nw4r::math::MTX34* pSrc = Unk802DE63C_V40(pObj->unk8, i);

            if (i != 0 && i < 8) {
                PSMTXCopy(pSrc->m, pDst->m);
                if (&RPUtlDohMath::AXIS_YP != NULL) {
                    pDst->m[0][1] = RPUtlDohMath::AXIS_YP.x;
                    pDst->m[1][1] = RPUtlDohMath::AXIS_YP.y;
                    pDst->m[2][1] = RPUtlDohMath::AXIS_YP.z;
                }
                RPUtlDohMath::MTX34Normalize(pDst, pDst, RPUtlDohMath::AxisOrder_YX);
            } else {
                pDst->m[0][3] = pSrc->m[0][3];
                pDst->m[2][3] = pSrc->m[2][3];
            }
            pDst->m[1][3] = one;
        }
    }
}

/**
 * @brief Destroys and optionally frees the specified object
 *
 * TODO(fork): R13 kept: `RPBoxStage::~RPBoxStage() {}` emits 0x58 bytes
 * against retail's 0x5C (retail guards the base stub's destructor with a
 * second null check no plain destructor body produces), and naming it as the
 * class destructor would move the mangled name onto fn_802DE634, the
 * this-adjusting thunk that calls it and can only name the symbol.
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_802DDED0(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The destructive destructor double checks the pointer it receives
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

extern "C" void* fn_802DF090(void* pObj, int flag);
extern "C" void fn_802DF0D0(Unk802DD558* pObj);
extern "C" void* fn_802CA910(const char* pName);

extern const u8 lbl_8038FF40[];
extern u8 lbl_803C9128[];
extern const char* lbl_804BE8F8[2];
extern const u16 lbl_804C53D0;

/**
 * @brief Object built by fn_802DEFBC and destroyed by fn_802E0D6C
 */
struct Unk802DEFBC_Obj {
    void* vtable;          // at 0x0
    u8 flag;               // at 0x4
    u8 pad5[3];            // at 0x5
    RPGrpModel* models[2]; // at 0x8
    u8 entries[9][0x30];   // at 0x10
    u8 pad1C0[0x1D8 - 0x1C0];
};

// Retail calls it from fn_802E071C instead of inlining it
extern "C" void* fn_802DEFBC(Unk802DEFBC_Obj* pObj, u8 flag)
    DECOMP_DONT_INLINE;

/**
 * @brief Builds the object's entries and models
 */
// TODO(fork): 95.83% registers: retail keeps the index scaled and the base apart, one more saved register
extern "C" void* fn_802DEFBC(Unk802DEFBC_Obj* pObj, u8 flag) {
    pObj->flag = flag;
    pObj->vtable = (void*)lbl_803C9128;
    __construct_array(pObj->entries, (void*)fn_802DF0D0, (void*)fn_802DF090,
                      0x30, 9);

    RPGrpModelResManager* pResMgr = RPGrpModelResManager::GetCurrent();
    RPGrpHandle handle = pResMgr->CreateData(
        RPGrpModelResManager::Type_ResFile,
        fn_802CA910((const char*)lbl_8038FF40 + 0x186), 0);

    u16 frames = lbl_804C53D0;
    for (int i = 0; i < 2; i++) {
        RPGrpModel* pModel =
            RPGrpModel::Construct(handle, lbl_804BE8F8[i], 3, 0, 0);
        pObj->models[i] = pModel;
        pModel->CreateRecord(frames);
    }

    return pObj;
}

extern const f32 lbl_804C4F38;
extern const u8 lbl_8038FF00[];
extern const u8 lbl_8038FF10[];

extern f32 lbl_804BDC2C;
extern f32 lbl_804BDC30;
extern const f32 lbl_804C4F18;
extern const u8 lbl_8038FE88[];
extern const u8 lbl_8038FE94[];

/**
 * @brief Rebuilds the control points and matrix rows of the stage
 *
 * @param p Stage object
 */
// TODO(fork): 68.42% registers: the first loop accumulates in another order,
// and the vecs index is not shared the way retail shares it
extern "C" void fn_802DEB34(RPBoxStagePair* pPair) {
    nw4r::math::VEC3 vecs[9];
    int i;

    for (i = 0; i < 9; i++) {
        vecs[i] = RPUtlDohMath::VEC3_ZERO;
    }

    for (i = 0; i < 8; i++) {
        nw4r::math::VEC3 diff;

        pPair->mEntries[i].mMax.z = 0.0f;
        pPair->mEntries[i].mMax.y = 0.0f;
        pPair->mEntries[i].mMax.x = 0.0f;
        pPair->mEntries[i].mMin.z = 0.0f;
        pPair->mEntries[i].mMin.y = 0.0f;
        pPair->mEntries[i].mMin.x = 0.0f;

        nw4r::math::VEC3Sub(&diff, &pPair->mEntries[i].mPos,
                            &pPair->mEntries[i + 1].mPos);

        if (pPair->unk4 == 0 || pPair->unk4 == 2) {
            diff.x = 0.0f;
        } else {
            diff.z = 0.0f;
        }

        nw4r::math::VEC3 norm;
        norm.x = diff.x * ((f32*)lbl_8038FE88)[0];
        norm.y = diff.y * ((f32*)lbl_8038FE88)[1];
        norm.z = diff.z * ((f32*)lbl_8038FE88)[2];

        nw4r::math::VEC3 scaled;
        nw4r::math::VEC3Scale(&scaled, &norm, lbl_804C4F18);
        nw4r::math::VEC3Add(&vecs[i], &vecs[i], &scaled);
        nw4r::math::VEC3Scale(&scaled, &norm, lbl_804C4F34);
        nw4r::math::VEC3Add(&vecs[i + 1], &vecs[i + 1], &scaled);
    }

    RPBoxStageEntry* pCur = &pPair->mEntries[1];
    nw4r::math::VEC3* pVec = &vecs[1];

    for (i = 0; i < 7; i++) {
        f32 k = lbl_804BDC2C * lbl_804BDC30;

        pCur->mUnk0C.x *= ((f32*)lbl_8038FE94)[0];
        pCur->mUnk0C.y *= ((f32*)lbl_8038FE94)[1];
        pCur->mUnk0C.z *= ((f32*)lbl_8038FE94)[2];

        f32 x = pVec->x * k + pCur->mUnk0C.x;
        f32 y = pVec->y * k + pCur->mUnk0C.y;
        f32 z = pVec->z * k + pCur->mUnk0C.z;
        pCur->mUnk0C.x = x;
        pCur->mUnk0C.y = y;
        pCur->mUnk0C.z = z;

        k = lbl_804BDC2C * lbl_804BDC30;
        pCur->mPos.x += x * k;
        pCur->mPos.y += y * k;
        pCur->mPos.z += z * k;

        pVec++;
        pCur++;
    }
}

/**
 * @brief Entry written by fn_802DEDDC
 */
struct Unk802DEDDC_Entry {
    f32 unk00; // at 0x0
    f32 unk04; // at 0x4
    f32 unk08; // at 0x8
    f32 unk0C; // at 0xC
    f32 unk10; // at 0x10
    f32 unk14; // at 0x14
    f32 unk18; // at 0x18
    f32 unk1C; // at 0x1C
    f32 unk20; // at 0x20
    f32 unk24; // at 0x24
    f32 unk28; // at 0x28
    f32 unk2C; // at 0x2C
};

/**
 * @brief Model seen through fn_802DEDDC
 */
struct Unk802DEDDC_Model {
    u8 pad00[2];   // at 0x00
    u8 unk2;       // at 0x2
    u8 pad3[0x3D]; // at 0x3
    void* unk40;   // at 0x40
    void* unk44;   // at 0x44
};

/**
 * @brief Object updated by fn_802DEDDC
 */
struct Unk802DEDDC_Obj {
    u8 pad0[4];                   // at 0x0
    u8 unk4;                      // at 0x4
    u8 pad5[3];                   // at 0x5
    Unk802DEDDC_Model* models[2]; // at 0x8
    Unk802DEDDC_Entry entries[9]; // at 0x10
    f32 unk1C0;                   // at 0x1C0
    f32 unk1C4;                   // at 0x1C4
    f32 unk1C8;                   // at 0x1C8
    nw4r::math::VEC3 unk1CC;       // at 0x1CC
};

/**
 * @brief Updates the object's matrix and entries from the models
 */
// TODO(fork): 99.75% registers: every instruction and relocation pairs, the
// last 0.25% is not visible in the instruction diff
extern "C" void fn_802DEDDC(Unk802DEDDC_Obj* pObj) {
    Mtx mtx;
    PSMTXRotRad(mtx, 0x79, lbl_804C4F38 * ((f32*)lbl_8038FF00)[pObj->unk4]);

    s32 idx = pObj->unk4;
    nw4r::math::VEC3* pBase = (nw4r::math::VEC3*)lbl_8038FF10;
    PSMTXTransApply(mtx, mtx, pBase[idx].x, pBase[idx].y, pBase[idx].z);

    pObj->unk1C0 = mtx[0][0];
    pObj->unk1C4 = mtx[1][0];
    pObj->unk1C8 = mtx[2][0];
    pObj->unk1CC.x = mtx[0][2];
    pObj->unk1CC.y = mtx[1][2];
    pObj->unk1CC.z = mtx[2][2];
    pObj->unk1CC *= lbl_804C4F18;

    for (int i = 0; i < 2; i++) {
        pObj->models[i]->unk2 = 0;

        nw4r::g3d::ScnObj* pScnObj =
            (nw4r::g3d::ScnObj*) * (void**)((u8*)pObj->models[i]->unk40 + 0x8);

        if (pScnObj != NULL) {
            pScnObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL,
                            (nw4r::math::MTX34*)mtx);
        }

        ((void (*)(void*, void*))((void**)pObj->models[i]->unk44)[6])(
            pObj->models[i], NULL);
        ((RPGrpModel*)pObj->models[i])->Calc();
        ((void (*)(void*, void*))((void**)pObj->models[i]->unk44)[6])(
            pObj->models[i], pObj);
    }

    f32 value = lbl_804C4F20;

    for (int i = 0; i < 9; i++) {
        const nw4r::math::MTX34* pMtx =
            ((const nw4r::math::MTX34* (*)(void*, u8))(
                (void**)((Unk802DEDDC_Model*)pObj->models[0])->unk44)[16])(
                pObj->models[0], (u8)i);

        pObj->entries[i].unk00 = pMtx->m[0][3];
        pObj->entries[i].unk04 = pMtx->m[1][3];
        pObj->entries[i].unk08 = pMtx->m[2][3];
        pObj->entries[i].unk0C = RPUtlDohMath::VEC3_ZERO.x;
        pObj->entries[i].unk10 = RPUtlDohMath::VEC3_ZERO.y;
        pObj->entries[i].unk14 = RPUtlDohMath::VEC3_ZERO.z;
        pObj->entries[i].unk2C = value;
        pObj->entries[i].unk28 = value;
        pObj->entries[i].unk24 = value;
        pObj->entries[i].unk20 = value;
        pObj->entries[i].unk1C = value;
        pObj->entries[i].unk18 = value;
    }
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802DF090(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Clears the floating-point fields of the object
 */
extern "C" void fn_802DF0D0(Unk802DD558* pObj) {
    f32 value = lbl_804C4F20;

    pObj->unk2C = value;
    pObj->unk28 = value;
    pObj->unk24 = value;
    pObj->flt20 = value;
    pObj->unk1C = value;
    pObj->unk18 = value;
}

/**
 * @brief Empty function
 */
extern "C" void fn_802DF0F0() {}

/**
 * @brief Resets the object
 */
extern "C" void fn_802DF0F4(Unk802DD558* pObj) {
    f32 value = lbl_804C4F20;

    pObj->unk20 = 0;
    pObj->unk38 = value;
    pObj->unk34 = value;
    pObj->unk30 = value;
    pObj->unk2C = value;
    pObj->unk28 = value;
    pObj->unk24 = value;
}

/**
 * @brief Allocates and fills the entry held by the object
 */
extern "C" void fn_802DF11C(Unk802DD558* pObj) {
    Unk802DF11C_Entry* pEntry = (Unk802DF11C_Entry*)::operator new(0x10);

    pEntry->unk0 = 1;
    pEntry->unk4 = 0;
    pEntry->unk6 = pObj->unk64;
    pEntry->unk8 = 0;
    pEntry->unkC = pObj->unk60;
    pObj->unk40 = pEntry;
}

extern u8 lbl_804BF615;
extern s32 lbl_804BDC0C;
extern "C" void fn_802DF590(RPBoxStage* pObj);

/**
 * @brief Updates the parts' flags and captures the texture when needed
 */
extern "C" void fn_802DF8D8(RPBoxStage* pObj) {
    if (!(pObj->mFlags & 1)) {
        return;
    }

    switch (lbl_804BF615) {
    case 1:
        if (lbl_804BDC0C == 2 && pObj->mMode == 0) {
            RPBoxStagePair* pPair;

            pObj->mp1C->mFlags &= 0xFFFE;
            pObj->mp20->mFlags &= 0xFFFE;

            pPair = pObj->mpPair[0];
            pPair->mp8->mFlags |= 1;
            pPair->mpC->mFlags |= 1;
            pPair = pObj->mpPair[1];
            pPair->mp8->mFlags |= 1;
            pPair->mpC->mFlags |= 1;
            pPair = pObj->mpPair[2];
            pPair->mp8->mFlags |= 1;
            pPair->mpC->mFlags |= 1;
            pPair = pObj->mpPair[3];
            pPair->mp8->mFlags |= 1;
            pPair->mpC->mFlags |= 1;

            pObj->mp24->mFlags |= 1;
            pObj->mp28->mFlags |= 1;
            pObj->mp2C->mFlags |= 1;
            pObj->mp30->mFlags |= 1;
        }

        if (lbl_804BDC0C == 3) {
            pObj->mpCaptureTexture->Capture();
        }
        break;
    case 2:
    case 3:
    case 4:
        if (lbl_804BDC0C == 2 && pObj->mMode == 0) {
            fn_802DF590(pObj);
        }
        break;
    }
}

/**
 * @brief Tests bit 2 of field 0xA8
 */
extern "C" u32 fn_802DFA40(RPBoxStage* pObj) {
    return (pObj->mUnkA8 >> 2) & 1;
}

/**
 * @brief Empty function
 */
extern "C" void fn_802DFA4C() {}

/**
 * @brief Sets the flags and value of the four pairs' parts
 */
extern "C" RPBoxStage* fn_802DFA50(RPBoxStage* pObj, f32 value) {
    if (pObj->mMode != 0) {
        return pObj;
    }

    RPBoxStagePair* pPair = pObj->mpPair[0];
    RPBoxStageFlags* pFlags = pPair->mp8->mpFlags;
    pFlags->mFlags |= 2;
    pFlags->mValue = value;
    pFlags = pPair->mpC->mpFlags;
    pFlags->mFlags |= 2;
    pFlags->mValue = value;

    pPair = pObj->mpPair[1];
    pFlags = pPair->mp8->mpFlags;
    pFlags->mFlags |= 2;
    pFlags->mValue = value;
    pFlags = pPair->mpC->mpFlags;
    pFlags->mFlags |= 2;
    pFlags->mValue = value;

    pPair = pObj->mpPair[2];
    pFlags = pPair->mp8->mpFlags;
    pFlags->mFlags |= 2;
    pFlags->mValue = value;
    pFlags = pPair->mpC->mpFlags;
    pFlags->mFlags |= 2;
    pFlags->mValue = value;

    pPair = pObj->mpPair[3];
    pFlags = pPair->mp8->mpFlags;
    pFlags->mFlags |= 2;
    pFlags->mValue = value;
    pFlags = pPair->mpC->mpFlags;
    pFlags->mFlags |= 2;
    pFlags->mValue = value;

    return pObj;
}

/**
 * @brief Sets the flags and id of the four pairs' parts
 */
extern "C" RPBoxStage* fn_802DFB30(RPBoxStage* pObj, u16 id) {
    if (pObj->mMode != 0) {
        return pObj;
    }

    RPBoxStagePair* pPair = pObj->mpPair[0];
    RPBoxStageFlags* pFlags = pPair->mp8->mpFlags;
    pFlags->mFlags |= 1;
    pFlags->mId = id;
    pFlags = pPair->mpC->mpFlags;
    pFlags->mFlags |= 1;
    pFlags->mId = id;

    pPair = pObj->mpPair[1];
    pFlags = pPair->mp8->mpFlags;
    pFlags->mFlags |= 1;
    pFlags->mId = id;
    pFlags = pPair->mpC->mpFlags;
    pFlags->mFlags |= 1;
    pFlags->mId = id;

    pPair = pObj->mpPair[2];
    pFlags = pPair->mp8->mpFlags;
    pFlags->mFlags |= 1;
    pFlags->mId = id;
    pFlags = pPair->mpC->mpFlags;
    pFlags->mFlags |= 1;
    pFlags->mId = id;

    pPair = pObj->mpPair[3];
    pFlags = pPair->mp8->mpFlags;
    pFlags->mFlags |= 1;
    pFlags->mId = id;
    pFlags = pPair->mpC->mpFlags;
    pFlags->mFlags |= 1;
    pFlags->mId = id;

    return pObj;
}

extern RPBoxBallModelList* lbl_804BF6B8;

/**
 * @brief Appends the stage's models to the global model list
 */
// TODO(fork): 98.15% registers: the list append and the model reload take other registers
extern "C" void fn_802DFC10(RPBoxStage* pObj) {
    switch (pObj->mMode) {
    case 0: {
        int i;
        u8* pCur = (u8*)pObj;

        for (i = 0; i < 7; i++) {
            if (i <= 2) {
                ((RPGrpModel*)*(void**)(pCur + 0x18))->UpdateFrame();
                ((RPGrpModel*)*(void**)(pCur + 0x18))->Calc();
            }

            RPBoxBallModelList* pList = lbl_804BF6B8;
            pList->mpModels[pList->mNum++] = (RPGrpModel*)*(void**)(pCur + 0x18);

            pCur += 4;
        }

        for (i = 0; i < 4; i++) {
            u8* pEntry = (u8*)*(void**)((u8*)pObj + 0x38);

            for (int j = 0; j < 2; j++) {
                ((RPGrpModel*)*(void**)(pEntry + 0x8))->Calc();

                RPBoxBallModelList* pList = lbl_804BF6B8;
                pList->mpModels[pList->mNum++] = (RPGrpModel*)*(void**)(pEntry + 0x8);

                pEntry += 4;
            }

            pObj = (RPBoxStage*)((u8*)pObj + 4);
        }
        break;
    }
    case 1: {
        u8* pBase = (u8*)pObj + 0x1C;

        ((RPGrpModel*)*(void**)((u8*)pObj + 0x34))->Calc();

        RPBoxBallModelList* pList = lbl_804BF6B8;
        pList->mpModels[pList->mNum++] = (RPGrpModel*)*(void**)(pBase + 0x18);

        fn_802ECAC8(*(void**)((u8*)lbl_804BF958 + 0xA4));
        break;
    }
    }
}

extern f32 lbl_804BDC30;
extern const f32 lbl_804C4F24;
extern const f32 lbl_804C4F28;

/**
 * @brief Applies the cross product and magnitude of the entries' vectors
 */
// TODO(fork): 96.49% registers: the pair pointers are materialized in another order
extern "C" void fn_802DFD4C(RPBoxStage* pObj) {
    switch (pObj->mMode) {
    case 0: {
        f32 scaleA = lbl_804C4F24;
        f32 scaleB = lbl_804C4F28;
        f32 threshold = lbl_804C4F20;

        for (int i = 0; i < 4; i++) {
            u8* p = (u8*)pObj->mpPair[i];
            nw4r::math::VEC3 sum;
            nw4r::math::VEC3 cross;

            PSVECCrossProduct((Vec*)(p + 0x1C0), (Vec*)(p + 0x1CC),
                              (Vec*)&cross);

            nw4r::math::VEC3* pSrc = (nw4r::math::VEC3*)(p + 0x40);
            nw4r::math::VEC3* pDst = pSrc;
            u8* pEntry = p + 0x30;

            for (int j = 1; j < 8; j++) {
                sum.x = *(f32*)(pEntry + 0x28) + *(f32*)(pEntry + 0x34);
                sum.y = *(f32*)(pEntry + 0x2C) + *(f32*)(pEntry + 0x38);
                sum.z = *(f32*)(pEntry + 0x30) + *(f32*)(pEntry + 0x3C);

                if (PSVECMag((Vec*)&sum) > threshold) {
                    nw4r::math::VEC3Add(pDst, pSrc, &sum);

                    f32 f5 = scaleA * lbl_804BDC30;

                    sum.x = cross.x * f5 + sum.x;
                    sum.y = cross.y * f5 + sum.y;
                    sum.z = cross.z * f5 + sum.z;

                    *(f32*)(pEntry + 0x1C) += sum.x * scaleB;
                    *(f32*)(pEntry + 0x20) += sum.y * scaleB;
                    *(f32*)(pEntry + 0x24) += sum.z * scaleB;
                }

                pEntry += 0x30;
                pSrc = (nw4r::math::VEC3*)((u8*)pSrc + 0x30);
                pDst = (nw4r::math::VEC3*)((u8*)pDst + 0x30);
            }
        }
        break;
    }
    }
}

extern "C" void fn_802DFEDC(RPBoxStage* pObj, void* pArg) {
    fn_801C0FF4(pArg, pObj->mpObject, lbl_804C4F34);

    switch (pObj->mMode) {
    case 0:
        break;
    case 1:
        for (int i = 0; i < 5; i++) {
            fn_801C0FF4(pArg, pObj->mpObjects[i], lbl_804C4F34);
        }
        break;
    }
}

/**
 * @brief Sets the value of the object's ground and of its five entries
 */
extern "C" void fn_802DFF60(RPBoxStage* pObj, void* pArg) {
    fn_801C01C8(pArg, pObj->mpObject, lbl_804C4F34);

    switch (pObj->mMode) {
    case 0:
        break;
    case 1:
        for (int i = 0; i < 5; i++) {
            fn_801C01C8(pArg, pObj->mpObjects[i], lbl_804C4F34);
        }
        break;
    }
}

/**
 * @brief Resets the parts and notifies the object at 0x8C
 */
extern "C" void fn_802DEB34(RPBoxStagePair* pPair);

extern "C" void fn_802E02E8(RPBoxStage* pObj) {
    switch (pObj->mMode) {
    case 0:
        for (int i = 0; i < 4; i++) {
            fn_802DEB34(pObj->mpPair[i]);
        }
        break;
    }

    pObj->mpObject->VF_0x10();
}


extern "C" void* fn_802CA8D0(const char* pName);
extern const char* lbl_803C90B8[7];
extern const char* lbl_804BE8D8;

//! Horizontal direction of a ring corner
struct Unk802E071C_Dir {
    f32 x; // at 0x0
    f32 z; // at 0x4
};
extern const Unk802E071C_Dir lbl_8038FEA0[4];

/**
 * @brief Stage models, seen through fn_802E071C
 */
struct Unk802E071C {
    u8 pad00[0x18];               // at 0x0
    RPGrpModel* mpModels[7];      // at 0x18
    RPGrpModel* mpExtraModel;     // at 0x34
    Unk802DEFBC_Obj* mpRopes[4];  // at 0x38
    RPGrpHandle mHandle;          // at 0x48
    RPGrpHandle mExtraHandle;     // at 0x4A
    nw4r::math::VEC3 mCorners[4]; // at 0x4C
};

/**
 * @brief Builds the stage models and the ropes
 *
 * @param pObj Stage
 */
// TODO(fork): 94.58% codegen: retail passes a fifth zero argument to
// RegistFromResFile and loads the 0xE and 2 layer values before Construct
extern "C" void fn_802E071C(Unk802E071C* pObj) {
    RPGrpModelResManager* pResMgr = RPGrpModelResManager::GetCurrent();
    RPGrpHandle handle = pResMgr->CreateData(
        RPGrpModelResManager::Type_ResFile,
        fn_802CA910((const char*)lbl_8038FF40 + 0x186), 0);
    pObj->mHandle = handle;

    for (int i = 0; i < 7; i++) {
        pObj->mpModels[i] =
            RPGrpModel::Construct(handle, lbl_803C90B8[i], 3, 0, 0);

        if (i != 0 && i >= 3) {
            int j = i - 3;

            f32 x = 35.0f * lbl_8038FEA0[j].x;
            f32 z = 35.0f * lbl_8038FEA0[j].z;

            pObj->mCorners[j].x = x;
            pObj->mCorners[j].z = z;
            pObj->mCorners[j].y = 8.5f;
        }

        pObj->mpModels[i]->mDrawGroup = 0;
    }

    pObj->mpModels[1]->unk3 = 0xE;
    pObj->mpModels[1]->unk4 = 0xE;
    pObj->mpModels[1]->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_TexSrt,
                                                   2);
    pObj->mpModels[1]->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_TexPat,
                                                   1);
    pObj->mpModels[1]->GetModelAnm()->RegistFromResFile(
        RPGrpModelAnm::Anm_TexSrt, 0, handle, (const char*)lbl_8038FF40 + 9);
    pObj->mpModels[1]->GetModelAnm()->RegistFromResFile(
        RPGrpModelAnm::Anm_TexSrt, 1, handle,
        (const char*)lbl_8038FF40 + 0x1A2);
    pObj->mpModels[1]->GetModelAnm()->RegistFromResFile(
        RPGrpModelAnm::Anm_TexPat, 0, handle, (const char*)lbl_8038FF40 + 9);

    pObj->mpModels[2]->unk3 = 1;
    pObj->mpModels[2]->unk4 = 1;
    pObj->mpModels[2]->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_TexSrt,
                                                   1);
    pObj->mpModels[2]->GetModelAnm()->RegistFromResFile(
        RPGrpModelAnm::Anm_TexSrt, 0, handle,
        (const char*)lbl_8038FF40 + 0x12);
    pObj->mpModels[2]->GetModelAnm()->Start(RPGrpModelAnm::Anm_TexSrt, 0,
                                            0.0f);

    for (int i = 0; i < 4; i++) {
        Unk802DEFBC_Obj* pRope =
            static_cast<Unk802DEFBC_Obj*>(operator new(sizeof(Unk802DEFBC_Obj)));

        if (pRope != NULL) {
            pRope = static_cast<Unk802DEFBC_Obj*>(fn_802DEFBC(pRope, i));
        }

        pObj->mpRopes[i] = pRope;
    }

    handle = pResMgr->CreateData(
        RPGrpModelResManager::Type_ResFile,
        fn_802CA8D0((const char*)lbl_8038FF40 + 0x1AC), 0);
    pObj->mExtraHandle = handle;

    pObj->mpExtraModel = RPGrpModel::Construct(handle, lbl_804BE8D8, 3, 0, 0);
    pObj->mpExtraModel->unk3 = 0xE;
    pObj->mpExtraModel->unk4 = 2;
}

/**
 * @brief Tests the pair's control points against the hit sphere
 *
 * Projects the hit position and the entries onto the pair's local X and Z
 * axes, finds where the polyline crosses the hit's X plane, and grows the
 * hit's box and the two entries' boxes with the intersection point.
 *
 * @param pPair Stage pair
 * @param pHit Hit sphere
 */
// TODO(fork): 75.34% registers: the two inlined dot products interleave
// differently and the paired-single temps land in other registers
extern "C" void fn_802DE868(RPBoxStagePair* pPair, Unk803C9080* pHit) {
    f32 hitX = nw4r::math::VEC3Dot(&pPair->mAxisX, &pHit->mPos);
    f32 hitZ = nw4r::math::VEC3Dot(&pPair->mAxisZ, &pHit->mPos);
    f32 prevX = 0.0f;
    f32 prevZ = 0.0f;
    RPBoxStageEntry* pEntry = pPair->mEntries;

    for (int i = 0; i < 9; i++) {
        f32 curX = nw4r::math::VEC3Dot(&pPair->mAxisX, &pEntry->mPos);
        f32 curZ = nw4r::math::VEC3Dot(&pPair->mAxisZ, &pEntry->mPos);

        if (i > 0 && prevX == hitX && hitX < curX) {
            f32 t = (prevZ - curZ) / (prevX - curX);
            f32 zAt = t * (hitX - curX) + curZ;
            f32 depth = zAt - (hitZ + pHit->unk44);

            if (depth < 0.0f) {
                nw4r::math::VEC3 point;

                nw4r::math::VEC3Scale(&point, &pPair->mAxisZ, depth);

                pHit->unk20 = 1;

                nw4r::math::VEC3Scale(&point, &point, 0.5f);

                if (point.x < pHit->unk24) {
                    pHit->unk24 = point.x;
                } else if (point.x > pHit->unk30) {
                    pHit->unk30 = point.x;
                }
                if (point.y < pHit->unk28) {
                    pHit->unk28 = point.y;
                } else if (point.y > pHit->unk34) {
                    pHit->unk34 = point.y;
                }
                if (point.z < pHit->unk2C) {
                    pHit->unk2C = point.z;
                } else if (point.z > pHit->unk38) {
                    pHit->unk38 = point.z;
                }

                nw4r::math::VEC3Scale(&point, &point, -0.5f);

                if (point.x < pEntry->mMin.x) {
                    pEntry->mMin.x = point.x;
                } else if (point.x > pEntry->mMax.x) {
                    pEntry->mMax.x = point.x;
                }
                if (point.y < pEntry->mMin.y) {
                    pEntry->mMin.y = point.y;
                } else if (point.y > pEntry->mMax.y) {
                    pEntry->mMax.y = point.y;
                }
                if (point.z < pEntry->mMin.z) {
                    pEntry->mMin.z = point.z;
                } else if (point.z > pEntry->mMax.z) {
                    pEntry->mMax.z = point.z;
                }

                if (point.x < pEntry[-1].mMin.x) {
                    pEntry[-1].mMin.x = point.x;
                } else if (point.x > pEntry[-1].mMax.x) {
                    pEntry[-1].mMax.x = point.x;
                }
                if (point.y < pEntry[-1].mMin.y) {
                    pEntry[-1].mMin.y = point.y;
                } else if (point.y > pEntry[-1].mMax.y) {
                    pEntry[-1].mMax.y = point.y;
                }
                if (point.z < pEntry[-1].mMin.z) {
                    pEntry[-1].mMin.z = point.z;
                } else if (point.z > pEntry[-1].mMax.z) {
                    pEntry[-1].mMax.z = point.z;
                }
            }
        }

        prevX = curX;
        prevZ = curZ;
        pEntry++;
    }
}
extern "C" void fn_80302A48(void* pArg, void* pScene, Vec* pPos);

//! Bounds grown by the stage's hit test (the object at 0x4F4 of a player)
struct Unk802DFFE4_Bounds {
    char unk00[0xF0];      // at 0x0
    nw4r::math::VEC3 mMin; // at 0xF0
    nw4r::math::VEC3 mMax; // at 0xFC
    u8 mValid;             // at 0x108

    void Add(const nw4r::math::VEC3& rPos) {
        f32 x = rPos.x;
        f32 z = rPos.z;
        f32 y = rPos.y;

        mValid = 1;

        if (x < mMin.x) {
            mMin.x = x;
        } else if (x > mMax.x) {
            mMax.x = x;
        }

        if (y < mMin.y) {
            mMin.y = y;
        } else if (y > mMax.y) {
            mMax.y = y;
        }

        if (z < mMin.z) {
            mMin.z = z;
        } else if (z > mMax.z) {
            mMax.z = z;
        }
    }
}; // fabricated

//! The boxing scene, seen through fn_802DFFE4
struct Unk802DFFE4_Scene {
    char unk00[0xC4];           // at 0x0
    void* mpUnkC4;              // at 0xC4
    char unkC8[0xE0 - 0xC8];    // at 0xC8
    Unk802DAA84Obj* mpUnkE0;    // at 0xE0
    Unk802DAA84Obj* mpUnkE4;    // at 0xE4
    Unk802DAA84Obj* mpUnkE8[2]; // at 0xE8
    Unk802DAA84Obj* mpUnkF0[2]; // at 0xF0
};

/**
 * @brief Tests the players against the stage and the ropes
 *
 * @param pStage Stage
 * @param pScene Boxing scene
 */
// TODO(fork): 95.31% registers: retail clears unk40 and unk20 before the other
// floats of the element, and two loop counters swap registers
extern "C" void fn_802DFFE4(RPBoxStage* pStage, Unk802DFFE4_Scene* pScene) {
    fn_801C01C8(pScene->mpUnkE0->mpUnk270, pStage->mpObject, 1.0f);
    fn_801C0FF4(pScene->mpUnkE4->mpUnk4F4, pStage->mpObject, 1.0f);

    for (int i = 0; i < 2; i++) {
        fn_801C01C8(pScene->mpUnkE8[i]->mpUnk154, pStage->mpObject, 1.0f);
    }

    for (int i = 0; i < 2; i++) {
        if (fn_801C0FF4(pScene->mpUnkF0[i]->mpUnk17C, pStage->mpObject,
                        1.0f) != 0) {
            pScene->mpUnkF0[i]->vf12(0x1000);
        }
    }

    if (pStage->mMode != 0) {
        return;
    }

    Unk803C9080 hit;
    hit.unk20 = 0;

    Unk802DAA84Mtx* pMtx = pScene->mpUnkE4->mpUnk140;
    hit.mPos.x = pMtx->mPos.x;
    hit.mPos.y = pMtx->mPos.y;
    hit.mPos.z = pMtx->mPos.z;
    hit.SetRadius(3.0f);

    switch (pStage->mMode) {
    case 0:
        for (int i = 0; i < 4; i++) {
            fn_802DE868(pStage->mpPair[i], &hit);
        }
        break;
    }

    pMtx = pScene->mpUnkE0->mpUnk140;
    hit.mPos.x = pMtx->mPos.x;
    hit.mPos.y = pMtx->mPos.y;
    hit.mPos.z = pMtx->mPos.z;
    hit.SetRadius(2.0f);

    switch (pStage->mMode) {
    case 0:
        for (int i = 0; i < 4; i++) {
            fn_802DE868(pStage->mpPair[i], &hit);
        }
        break;
    }

    if (hit.unk20 == 1) {
        nw4r::math::VEC3 point;
        point.x = hit.unk24 + hit.unk30;
        point.y = hit.unk28 + hit.unk34;
        point.z = hit.unk2C + hit.unk38;

        static_cast<Unk802DFFE4_Bounds*>(pScene->mpUnkE4->mpUnk4F4)
            ->Add(point);
        fn_80302A48(pScene->mpUnkC4, pScene, reinterpret_cast<Vec*>(&point));
    }
}

/**
 * @brief Collision element of the stage (vtable lbl_803C9148)
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt.
 */
class RPBoxStageHit : public Unk803C9080 {
public:
    RPBoxStageHit(void* pOwner, u8 kind) : mpOwner(pOwner), mKind(kind) {}

    virtual ~RPBoxStageHit() {} // at 0x8
    virtual void unk0C();       // at 0xC
    virtual void unk10();       // at 0x10
    virtual void unk1C();       // at 0x1C

    void* mpOwner; // at 0x60
    u8 mKind;      // at 0x64
};

/**
 * @brief Object initialized by fn_802E0A04
 */
struct Unk802E0A04 {
    u8 pad00[0x10];            // at 0x0
    f32 unk10;                 // at 0x10
    f32 unk14;                 // at 0x14
    u8 pad18[0x74];            // at 0x18
    RPBoxStageHit* unk8C;      // at 0x8C
    RPBoxStageHit* arr90[5];   // at 0x90
    RPGrpCaptureTexture* unkA4; // at 0xA4
};

/**
 * @brief Builds the object's sub-objects and capture texture
 *
 * @param pObj Object to initialize
 */
extern "C" void fn_802E0A04(Unk802E0A04* pObj) {
    pObj->unk8C = new RPBoxStageHit(pObj, 0);
    pObj->unk8C->unk0C();

    for (int i = 0; i < 5; i++) {
        pObj->arr90[i] = new RPBoxStageHit(pObj, 1);
        pObj->arr90[i]->unk0C();
    }

    pObj->unk10 = 0.01f;
    pObj->unk14 = 0.001f;

    pObj->unkA4 =
        new RPGrpCaptureTexture(lbl_804BF958->mpScreen, GX_TF_RGB565, 0);

    pObj->unkA4->GetCapTexture()->setWrapS(GX_REPEAT);
    pObj->unkA4->GetCapTexture()->setWrapT(GX_REPEAT);
    pObj->unkA4->SetEfbFlags(6);
    pObj->unkA4->GetCapTexture()->setClearColor(nw4r::ut::Color(0));
}

/**
 * @brief Initializes the object and its fields
 *
 * @param pObj Object to initialize
 * @return The initialized object
 */
extern "C" void* fn_802E0C58(Unk802E0C58* pObj) {
    fn_801C2A20(pObj);

    pObj->vtable = (void*)lbl_803C9100;
    pObj->unkA8 = 0;
    pObj->unkC8 = (void*)lbl_803C9168;
    pObj->unkB0 = 0xFFFFFFFF;
    pObj->unkB8 = 0xFFFFFFFF;
    pObj->unkB4 = 0xFFFFFFFF;
    pObj->unkAC = 0xFFFFFFFF;
    pObj->unkC0 = 0.0f;
    pObj->unkBC = 0.0f;
    pObj->unkC4 = 0;
    pObj->unk18 = 0;
    pObj->unk1C = 0;
    pObj->unk20 = 0;
    pObj->unk24 = 0;
    pObj->unk28 = 0;
    pObj->unk2C = 0;
    pObj->unk30 = 0;
    pObj->unk34 = 0;

    return pObj;
}

/**
 * @brief Sets the object's position to the value held by the global manager
 */
extern "C" void fn_802E0364(Unk802E0C58Obj* pObj) {
    RPBoxStageObject* pObject = pObj->mpObject;
    f32 value = lbl_804BF958->unk9C->unk414->unk138;
    nw4r::math::VEC3 vec;

    vec.x = 0.0f;
    vec.z = 0.0f;
    vec.y = value;

    pObject->mPos = vec;
}

/**
 * @brief Resets the object when it is not running
 */
extern "C" void fn_802E03A0(RPBoxStage* pObj) {
    switch (pObj->mMode) {
    case 0:
        fn_802DF174(pObj);
        break;
    }
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802E0CEC(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Deleting destructor stub
 */
extern "C" void* fn_802E0D2C(void* pObj, int flag) {
    if (pObj != NULL && flag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}


/**
 * @brief Destroys and optionally frees the specified object
 *
 * TODO(fork): R13 kept: the destructive destructor is written out by hand
 * because `Unk802E0C58Obj::~Unk802E0C58Obj() {}` emits 0x58 bytes against
 * retail's 0x5C - retail guards the base stub's destructor with a second null
 * check that no plain destructor body produces - and spelling it as the class
 * destructor would also move the mangled name onto the thunk that calls it
 * (fn_802DE634 for the sibling dtor fn_802DDED0).
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_802E0BFC(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        // The destructive destructor double checks the pointer it receives
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv((RP_DEBUG_STUB_1*)pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destroys the array held by the object and optionally frees it
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_802E0D6C(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        __destroy_arr((u8*)pObj + 0x10, (void*)fn_802DF090, 0x30, 9);

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}
