#include <Pack/types_pack.h>

#include <nw4r/math.h>

#include <Pack/RPUtility/RPUtlShadowDrawer.h>
#include <egg/gfxe/eggDrawGX.h>
#include <revolution/GX.h>

// Extern Functions
extern "C" int fn_80288ABC(void* pObj);
extern "C" int fn_80288AC4(void* pObj);
extern "C" int fn_80288ACC(void* pObj);
extern "C" void fn_80288AD4(void* pObj);
extern "C" void fn_80288ADC(void* pObj);
extern "C" void fn_80288B4C(void* pObj);
extern "C" void fn_80288BBC(void* pObj);
extern "C" void fn_80288BC4(void* pObj);
extern "C" void fn_80288BCC(void* pObj);
extern "C" void fn_80288DD8(void* pObj);

// Extern Data
extern const f32 lbl_804C3660;
extern const f32 lbl_804C3680;
extern nw4r::math::VEC3 lbl_804A7134[];
extern nw4r::math::VEC3 lbl_804A714C[];
extern EGG::Matrix34f lbl_804A71B8;
extern GXColor lbl_804BE178;

/**
 * @brief Sub-object updated by this unit
 */
class BsbSubObject {
public:
    virtual void vf08(); // at 0x8
    virtual void vf0C(); // at 0xC
    virtual void vf10(); // at 0x10
    virtual void vf14(); // at 0x14
    virtual void vf18(); // at 0x18
};

/**
 * @brief Object handled by this unit
 */
struct Unk8026256C {
    u8 pad_00[0xF4];              // at 0x0
    u8 fieldF4;                  // at 0xF4
    u8 pad_F5[0x1C4 - 0xF5];      // at 0xF5
    f32 field_0x1C4;             // at 0x1C4
    f32 field_0x1C8;             // at 0x1C8
    f32 field_0x1CC;             // at 0x1CC
    f32 vec_0x1D0[3];            // at 0x1D0
    u8 pad_1DC[0x230 - 0x1DC];    // at 0x1DC
    u8* pObj_0x230;     // at 0x230
    u8 pad_234[0x24];   // at 0x234
    u8* pObj_0x258;     // at 0x258
    f32 vec_0x25C[12];  // at 0x25C
    u8 pad_28C[0x294 - 0x28C]; // at 0x28C
    EGG::Matrix34f mtx_0x294[3]; // at 0x294
    EGG::Matrix34f mtx_0x324[3]; // at 0x324
    f32 vec_0x3B4[3];   // at 0x3B4
    f32 vec_0x3C0[3];   // at 0x3C0
    f32 vec_0x3CC[3];   // at 0x3CC
    u8 pad_3D8[0x3E0 - 0x3D8]; // at 0x3D8
    u8 field_0x3E0;     // at 0x3E0
    u8 pad_3E1[3];      // at 0x3E1
    f32 field_0x3E4;    // at 0x3E4
    f32 field_0x3E8;    // at 0x3E8
};

/**
 * @brief Initializes the object
 *
 * @param pObj Object
 * @param arg Whether to use the alternative placement
 */
extern "C" void fn_8026256C(Unk8026256C* pObj, int arg) {
    pObj->field_0x3E0 = 1;
    pObj->field_0x3E8 = lbl_804C3660;
    pObj->vec_0x3C0[2] = lbl_804C3660;
    pObj->vec_0x3C0[1] = lbl_804C3660;
    pObj->vec_0x3C0[0] = lbl_804C3660;
    pObj->vec_0x3CC[2] = lbl_804C3660;
    pObj->vec_0x3CC[1] = lbl_804C3660;
    pObj->vec_0x3CC[0] = lbl_804C3660;
    pObj->vec_0x1D0[2] = lbl_804C3660;
    pObj->vec_0x1D0[1] = lbl_804C3660;
    pObj->vec_0x1D0[0] = lbl_804C3660;

    for (int i = 0; i < 3; i++) {
        pObj->mtx_0x294[i] = pObj->mtx_0x324[i];
    }
    pObj->field_0x3E4 = lbl_804C3660;

    if (arg != 0) {
        pObj->vec_0x3B4[0] = lbl_804A714C[0].x;
        pObj->vec_0x3B4[1] = lbl_804A714C[0].y;
        pObj->vec_0x3B4[2] = lbl_804A714C[0].z;
    } else {
        pObj->vec_0x3B4[0] = lbl_804A7134[0].x;
        pObj->vec_0x3B4[1] = lbl_804A7134[0].y;
        pObj->vec_0x3B4[2] = lbl_804A7134[0].z;
    }
}

/**
 * @brief Copies the vectors to the target object and updates it
 *
 * @param pObj Object
 */
extern "C" void fn_80262714(Unk8026256C* pObj) {
    u8* pSub = pObj->pObj_0x258;

    *(f32*)(pSub + 0x8) = pObj->vec_0x25C[0];
    *(f32*)(pSub + 0xC) = pObj->vec_0x25C[1];
    *(f32*)(pSub + 0x10) = pObj->vec_0x25C[2];
    *(f32*)(pSub + 0x14) = pObj->vec_0x25C[3];
    *(f32*)(pSub + 0x18) = pObj->vec_0x25C[4];
    *(f32*)(pSub + 0x1C) = pObj->vec_0x25C[5];
    *(f32*)(pSub + 0x20) = pObj->vec_0x25C[6];
    *(f32*)(pSub + 0x24) = pObj->vec_0x25C[7];
    *(f32*)(pSub + 0x28) = pObj->vec_0x25C[8];
    *(f32*)(pSub + 0x2C) = pObj->vec_0x25C[9];
    *(f32*)(pSub + 0x30) = pObj->vec_0x25C[10];
    *(f32*)(pSub + 0x34) = pObj->vec_0x25C[11];

    ((BsbSubObject*)pObj->pObj_0x258)->vf18();
}

/**
 * @brief Tests whether the height difference is below the threshold
 *
 * @param pObj Object
 */
extern "C" bool fn_8026278C(Unk8026256C* pObj) {
    return *(f32*)((u8*)pObj + 0x278) - *(f32*)((u8*)pObj + 0x98) <
           lbl_804C3680;
}

/**
 * @brief Draws the shadow volume of the object
 *
 * @param pObj Object
 */
extern "C" void fn_802627AC(Unk8026256C* pObj) {
    RPUtlShadowDrawer drawer;

    drawer.unk30 = 2;

    drawer.mLocalMtx = lbl_804A71B8;
    drawer.mLocalMtx._03 = pObj->field_0x1C4;
    drawer.mLocalMtx._13 = pObj->field_0x1C8;
    drawer.mLocalMtx._23 = pObj->field_0x1CC;
    drawer.mLocalMtx._13 = lbl_804C3660;
    drawer.mColor.r = lbl_804BE178.r;
    drawer.mColor.g = lbl_804BE178.g;
    drawer.mColor.b = lbl_804BE178.b;
    drawer.mColor.a = lbl_804BE178.a;

    if (pObj->fieldF4 != 0) {
        EGG::DrawGX::BeginDrawShadowVolume(0);
        EGG::DrawGX::SetVtxState(EGG::DrawGX::VTXTYPE_CYLINDER);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
        GXSetCullMode(GX_CULL_BACK);
        drawer.drawShadow();
        GXSetBlendMode(GX_BM_SUBTRACT, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
        GXSetCullMode(GX_CULL_FRONT);
        drawer.drawShadow();
    }
}

/**
 * @brief Tests whether the sound object is in a playing state
 *
 * @param pObj Object
 */
extern "C" int fn_802628DC(Unk8026256C* pObj) {
    int result = 0;

    if (fn_80288ACC(pObj->pObj_0x230)) {
        result = 1;
    } else if (fn_80288AC4(pObj->pObj_0x230)) {
        result = 1;
    }

    return result;
}

/**
 * @brief Tests whether the sound object is in any active state
 *
 * @param pObj Object
 */
extern "C" int fn_80262930(Unk8026256C* pObj) {
    if (fn_80288ACC(pObj->pObj_0x230) || fn_80288AC4(pObj->pObj_0x230) ||
        fn_80288ABC(pObj->pObj_0x230)) {
        return 1;
    }
    return 0;
}

/**
 * @brief Forwards to the sound object
 *
 * @param pObj Object
 */
extern "C" void fn_80262994(Unk8026256C* pObj) {
    fn_80288DD8(pObj->pObj_0x230);
}

/**
 * @brief Forwards to the sound object
 *
 * @param pObj Object
 */
extern "C" void fn_8026299C(Unk8026256C* pObj) {
    fn_80288AD4(pObj->pObj_0x230);
}

/**
 * @brief Forwards to the sound object
 *
 * @param pObj Object
 */
extern "C" void fn_802629A4(Unk8026256C* pObj) {
    fn_80288ADC(pObj->pObj_0x230);
}

/**
 * @brief Forwards to the sound object
 *
 * @param pObj Object
 */
extern "C" void fn_802629AC(Unk8026256C* pObj) {
    fn_80288B4C(pObj->pObj_0x230);
}

/**
 * @brief Forwards to the sound object
 *
 * @param pObj Object
 */
extern "C" void fn_802629B4(Unk8026256C* pObj) {
    fn_80288BBC(pObj->pObj_0x230);
}

/**
 * @brief Forwards to the sound object
 *
 * @param pObj Object
 */
extern "C" void fn_802629BC(Unk8026256C* pObj) {
    fn_80288BC4(pObj->pObj_0x230);
}

/**
 * @brief Forwards to the sound object
 *
 * @param pObj Object
 */
extern "C" void fn_802629C4(Unk8026256C* pObj) {
    fn_80288BCC(pObj->pObj_0x230);
}

/**
 * @brief Tests whether the state is in the valid range
 *
 * @param pObj Object
 */
extern "C" bool fn_802629CC(Unk8026256C* pObj) {
    s32 state = *(s32*)((u8*)pObj + 0x114);

    if (state >= 1 && state <= 6) {
        return true;
    } else {
        return false;
    }
}
