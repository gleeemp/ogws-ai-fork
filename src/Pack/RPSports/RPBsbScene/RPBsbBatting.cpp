#include <types.h>
#include <nw4r/math.h>
#include <revolution/MTX/vec.h>

// Forward declarations
struct UnkBatting;

/**
 * @brief Object referenced by the sub-object at offset 0x54
 */
struct UnkBat54Inner {
    u8 pad_00[0xAB];  // at 0x0
    u8 field_0xAB;    // at 0xab
};

/**
 * @brief Object referenced by the sub-object at offset 0x234
 */
struct Unk234 {
    u8 pad_00[0xC];  // at 0x0
    s32 field_0xC;   // at 0xc
};

/**
 * @brief First member of the sub-object at offset 0x54
 */
struct UnkBat54 {
    u8 pad_00[0x8];            // at 0x0
    UnkBat54Inner* mpInner;    // at 0x8
    u8 pad_0C[0x2];           // at 0xc
    u8 field_0xE;             // at 0xe
};

struct UnkBat5C;

/**
 * @brief Sub-object referenced by this unit at offset 0x24c
 */
struct UnkBattingSub {
    u8 pad_00[0x54];           // at 0x0
    UnkBat54* mp54;           // at 0x54
    u8 pad_58[0x4];           // at 0x58
    struct UnkBat5C* field_0x5C; // at 0x5c
    u8 pad_60[0x1C];          // at 0x60
    nw4r::math::MTX34 field_0x7C; // at 0x7c
    u8 pad_AC[0x30];          // at 0xac
    nw4r::math::VEC3 field_0xDC; // at 0xdc
    u8 pad_E8[0xD];           // at 0xe8
    u8 field_0xF5;            // at 0xf5
    u8 pad_F6[0x16];          // at 0xf6
    s32 field_0x10C;          // at 0x10c
    u8 pad_110[0x8];          // at 0x110
    f32 field_0x118;          // at 0x118
    u8 pad_11C[0x8];          // at 0x11c
    u8 field_0x124;           // at 0x124
    u8 pad_125[0x3F];   // at 0x125
    f32 field_0x164;    // at 0x164
    f32 field_0x168;    // at 0x168
    f32 field_0x16C;    // at 0x16c
    u8 pad_170[0x18];   // at 0x170
    nw4r::math::VEC3 field_0x188; // at 0x188
    u8 pad_194[0x24];   // at 0x194
    nw4r::math::VEC3 field_0x1B8; // at 0x1b8
    u8 pad_1C4[0x60];   // at 0x1c4
    f32 field_0x224;    // at 0x224
    u8 pad_228[0xC];    // at 0x228
    struct Unk234* field_0x234; // at 0x234
    u8 pad_238[0x1A0];  // at 0x238
    f32 field_0x3D8;    // at 0x3d8
    u8 pad_3DC[0xC];    // at 0x3dc
    f32 field_0x3E8;    // at 0x3e8
    s32 field_0x3EC;    // at 0x3ec
    u32 field_0x3F0;    // at 0x3f0
    u8 pad_3F4[0x9];    // at 0x3f4
    u8 field_0x3FD;     // at 0x3fd
    u8 field_0x3FE;     // at 0x3fe
    u8 pad_3FF[0xD];    // at 0x3ff
    s32 field_0x40C;    // at 0x40c
};

/**
 * @brief 3D vector used by this unit
 */
struct Vec3 {
    f32 x;  // at 0x0
    f32 y;  // at 0x4
    f32 z;  // at 0x8
};

/**
 * @brief Object inspected by fn_80285870
 */
/**
 * @brief Object operated on by this unit
 */
struct UnkBatting {
    u8 pad_00[0x6C];              // at 0x0
    nw4r::math::MTX34 field_0x6C; // at 0x6c
    nw4r::math::MTX34 field_0x9C; // at 0x9c
    nw4r::math::MTX34 field_0xCC; // at 0xcc
    u8 pad_FC[0x30];              // at 0xfc
    nw4r::math::MTX34 field_0x12C; // at 0x12c
    u8 pad_15C[0x90];             // at 0x15c
    nw4r::math::MTX34 field_0x1EC; // at 0x1ec
    u8 pad_21C[0x30];         // at 0x21c
    UnkBattingSub* pSub;      // at 0x24c
    u32 field_0x250;      // at 0x250
    f32 field_0x254;      // at 0x254
    u8 field_0x258;       // at 0x258
};

// Extern Data
extern nw4r::math::_VEC3 lbl_804A880C;
extern nw4r::math::_VEC3 lbl_804A8824;
extern Vec3 lbl_804A883C;
extern Vec3 lbl_804A8884;
extern Vec3 lbl_804A889C;
extern f32 lbl_804BE684;
extern f32 lbl_804BE688;
extern f32 lbl_804BE6FC;
extern f32 lbl_804C3DA0;
extern f32 lbl_804C3DA4;
extern f32 lbl_804C3DA8;
extern f32 lbl_804C3DAC;
extern f32 lbl_804C3DB0;
extern f32 lbl_804C3DB4;
extern f32 lbl_804BE700;
extern f32 lbl_804BE704;
extern f32 lbl_804BE794;
extern f32 lbl_804BE6F4;
extern f32 lbl_804BE6FC;
extern f32 lbl_804BE74C;
extern f32 lbl_804BE750;
extern f32 lbl_804BE754;
extern f32 lbl_804C3DCC;
extern Vec3 lbl_804A8854;
extern Vec3 lbl_804A886C;

// Declarations of functions defined in other units
extern "C" void fn_80260334(UnkBattingSub* pSub, void* pUnk);
extern "C" void fn_80260ED8(UnkBattingSub* pSub, Vec3* pVec, s32 unk, f32 f);
extern "C" void fn_802622BC(UnkBattingSub* pSub);
extern "C" f32 fn_802622A0(UnkBattingSub* pSub);
extern "C" void fn_802622E4(UnkBattingSub* pSub);
extern "C" void fn_80262320(UnkBattingSub* pSub);
extern "C" void fn_80261CF0(UnkBattingSub* pSub);
extern "C" bool fn_802621B4(UnkBattingSub* pSub, s32 idx);
extern "C" void fn_80258820(UnkBattingSub* pSub);
extern "C" void fn_8026038C(UnkBattingSub* pSub, s32 unk);
extern "C" void fn_80285A94(UnkBatting* pObj, f32 f);
extern "C" void fn_802631C8(UnkBattingSub* pSub, f32 f1, f32 f2);
extern "C" void fn_80262364(void* pObj, const f32* pSrc, f32 value);
extern "C" void fn_80258978(void* pOut, void* pObj);
extern "C" void fn_802602F8(void* pOut, void* pObj, s32 idx);
extern "C" void fn_8025C0AC(nw4r::math::VEC3* pOut, nw4r::math::VEC3* pA,
                           nw4r::math::VEC3* pB, f32 t);
extern "C" void fn_801BF32C(nw4r::math::VEC3* pOut,
                           const nw4r::math::VEC3* pIn, f32 scale);
extern "C" void fn_801C48F4(void* pObj, void* pUnk);
extern "C" void fn_801BEC50(nw4r::math::VEC3* pOut, const Mtx pMtx,
                           const nw4r::math::VEC3* pVec);
extern "C" void fn_801BF1CC(nw4r::math::VEC3* pOut,
                           const nw4r::math::VEC3* pA,
                           const nw4r::math::VEC3* pB);

/**
 * @brief Empty stub
 */
extern "C" void fn_8028634C(void) {}

/**
 * @brief Transforms the bat direction into the output vector
 *
 * @param pOut Output vector
 * @param pObj Object
 */
extern "C" void fn_802858F0(Vec3* pOut, UnkBatting* pObj) {
    UnkBattingSub* pSub = pObj->pSub;
    nw4r::math::VEC3 vec;
    if (pSub->mp54->mpInner->field_0xAB) {
        vec.x = lbl_804A880C.x;
        vec.y = lbl_804A880C.y;
        vec.z = lbl_804A880C.z;
    } else {
        vec.x = lbl_804A8824.x;
        vec.y = lbl_804A8824.y;
        vec.z = lbl_804A8824.z;
    }

    if (pSub->field_0xF5) {
        vec.x *= lbl_804C3DA0;
    }

    nw4r::math::VEC3 out;
    fn_801BEC50(&out, pSub->field_0x7C, &vec);

    pOut->x = out.x;
    pOut->y = out.y;
    pOut->z = out.z;
}

/**
 * @brief Updates the bat swing state
 *
 * @param pObj Object
 */
extern "C" void fn_802863B0(UnkBatting* pObj) {
    UnkBattingSub* pSub = pObj->pSub;

    nw4r::math::VEC3 dir;
    nw4r::math::VEC3 pos;
    fn_80258978(&pos, pSub);

    f32 f31 = pSub->field_0x118;
    switch (pObj->field_0x250) {
    case 0: {
        nw4r::math::VEC3 tmp;
        fn_802602F8(&tmp, pSub, pSub->field_0x40C + 1);

        nw4r::math::VEC3 diff;
        fn_801BF1CC(&diff, &tmp, &pos);

        dir.x = diff.x;
        dir.y = diff.y;
        dir.z = diff.z;

        if (pObj->field_0x254 > lbl_804C3DB4 * lbl_804BE704) {
            pObj->field_0x250++;
        }
        break;
    }
    case 1: {
        nw4r::math::VEC3 diff;
        fn_801BF1CC(&diff, &pSub->field_0xDC, &pos);

        dir.x = diff.x;
        dir.y = diff.y;
        dir.z = diff.z;
        break;
    }
    }

    bool shortSwing = dir.LenSq() <= lbl_804C3DA4;
    if (!shortSwing) {
        PSVECNormalize(dir, dir);
        fn_80262364(pSub, &dir.x, lbl_804BE700);
    }

    pObj->field_0x254 += f31;
    if (pObj->field_0x254 > lbl_804BE704) {
        fn_801C48F4(pObj, &pObj->field_0x1EC);
    }
}

/**
 * @brief Caches the bat direction and updates the swing vector
 *
 * @param pObj Object
 * @param pVec Direction vector
 * @param flag Whether to update the swing
 */
extern "C" void fn_802859B8(UnkBatting* pObj, const nw4r::math::VEC3* pVec,
                           bool flag) {
    UnkBattingSub* pSub = pObj->pSub;
    fn_801C48F4(pObj, &pObj->field_0xCC);

    pSub->field_0x188.x = pVec->x;
    pSub->field_0x188.y = pVec->y;
    pSub->field_0x188.z = pVec->z;

    if (flag) {
        nw4r::math::VEC3 mtx;
        fn_80258978(&mtx, pSub);

        nw4r::math::VEC3 v;
        nw4r::math::VEC3 tmp;
        fn_801BF1CC(&tmp, pVec, &mtx);

        v.x = tmp.x;
        v.y = tmp.y;
        v.z = tmp.z;

        bool shortSwing = v.LenSq() <= lbl_804C3DA4;
        if (!shortSwing) {
            PSVECNormalize(v, v);
            fn_80262364(pSub, &v.x, lbl_804C3DA8);
        }
    }
}

/**
 * @brief Resets the object's fields
 *
 * @param pObj Object
 */
extern "C" void fn_80286E58(UnkBatting* pObj) {
    f32 f = lbl_804C3DAC;
    pObj->field_0x250 = 0;
    pObj->field_0x254 = f;
}

/**
 * @brief Resets the object's fields
 *
 * @param pObj Object
 */
extern "C" void fn_80287080(UnkBatting* pObj) {
    f32 f = lbl_804C3DAC;
    pObj->field_0x250 = 0;
    pObj->field_0x254 = f;
}

/**
 * @brief Resets the object's field and forwards to the animation code
 *
 * @param pObj Object
 */
extern "C" void fn_8028791C(UnkBatting* pObj) {
    UnkBattingSub* pSub = pObj->pSub;
    pObj->field_0x254 = lbl_804C3DAC;
    fn_80260334(pSub, pObj);
}

/**
 * @brief Copies a direction vector chosen by the object's state
 *
 * @param pOut Output vector
 * @param pObj Object
 */
extern "C" void fn_80285870(Vec3* pOut, UnkBatting* pObj) {
    UnkBattingSub* pSub = pObj->pSub;
    if (pSub->field_0xF5) {
        Vec3* pVec = &lbl_804A8884;
        if (pSub->field_0x3EC == 1) {
            pVec = &lbl_804A889C;
        }
        pOut->x = pVec->x;
        pOut->y = pVec->y;
        pOut->z = pVec->z;
    } else {
        Vec3* pVec = &lbl_804A889C;
        if (pSub->field_0x3EC == 1) {
            pVec = &lbl_804A8884;
        }
        pOut->x = pVec->x;
        pOut->y = pVec->y;
        pOut->z = pVec->z;
    }
}

/**
 * @brief Handles the bat state machine and the bat matrix
 *
 * @param pObj Object
 */
extern "C" void fn_80287CC8(UnkBatting* pObj) {
    UnkBattingSub* pSub = pObj->pSub;
    fn_80261CF0(pSub);

    switch (pObj->field_0x250) {
    case 0:
        if (pSub->field_0x3FD) {
            fn_80260ED8(pSub, &lbl_804A886C, 0, lbl_804BE684);
            pObj->field_0x250++;
        }
        break;
    case 1:
        break;
    }

    if (fn_802621B4(pSub, 1)) {
        fn_801C48F4(pObj, &pObj->field_0x12C);
    } else if (lbl_804C3DAC == pSub->field_0x168) {
        fn_801C48F4(pObj, &pObj->field_0x6C);
    }
}
