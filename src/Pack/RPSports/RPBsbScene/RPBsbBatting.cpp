#include <types.h>
#include <nw4r/math.h>
#include <revolution/MTX/vec.h>

// Forward declarations
struct UnkBatting;

/**
 * @brief Object referenced by the sub-object at offset 0x54
 */
struct UnkBat54Inner {
    u8 pad_00[0xA8];  // at 0x0
    u8 field_0xA8;    // at 0xa8
    u8 field_0xA9;    // at 0xa9
    u8 pad_AA[0x1];   // at 0xaa
    u8 field_0xAB;    // at 0xab
    u8 pad_AC[0x14];  // at 0xac
    u32 field_0xC0;   // at 0xc0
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

/**
 * @brief Object whose seventeenth virtual function is called
 */
class Vtbl48 {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual f32 vfn16();
};

/**
 * @brief Object whose twenty-third virtual function is called
 */
class UnkBat5C {
public:
    u8 pad_00[0x78]; // at 0x0

    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22(s32, s32);
};

/**
 * @brief Sub-object referenced by this unit at offset 0x24c
 */
struct UnkBattingSub {
    u8 pad_00[0x50];          // at 0x0
    Vtbl48* field_0x50;       // at 0x50
    UnkBat54* mp54;           // at 0x54
    u8 pad_58[0x4];           // at 0x58
    UnkBat5C* field_0x5C;      // at 0x5c
    u8 pad_60[0x10];          // at 0x60
    nw4r::math::VEC3 field_0x70; // at 0x70
    nw4r::math::MTX34 field_0x7C; // at 0x7c
    u8 pad_AC[0x30];          // at 0xac
    nw4r::math::VEC3 field_0xDC; // at 0xdc
    u8 pad_E8[0xD];           // at 0xe8
    u8 field_0xF5;            // at 0xf5
    u8 pad_F6[0x16];          // at 0xf6
    s32 field_0x10C;          // at 0x10c
    u8 pad_110[0x4];          // at 0x110
    s32 field_0x114;          // at 0x114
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
    u8 pad_1C4[0xC];    // at 0x1c4
    f32 field_0x1D0;    // at 0x1d0
    f32 field_0x1D4;    // at 0x1d4
    f32 field_0x1D8;    // at 0x1d8
    u8 pad_1DC[0x48];   // at 0x1dc
    f32 field_0x224;    // at 0x224
    u8 pad_228[0xC];    // at 0x228
    struct Unk234* field_0x234; // at 0x234
    u8 pad_238[0x188];  // at 0x238
    f32 field_0x3C0;    // at 0x3c0
    f32 field_0x3C4;    // at 0x3c4
    f32 field_0x3C8;    // at 0x3c8
    nw4r::math::VEC3 field_0x3CC; // at 0x3cc
    f32 field_0x3D8;    // at 0x3d8
    f32 field_0x3DC;    // at 0x3dc
    u8 field_0x3E0;     // at 0x3e0
    u8 field_0x3E1;     // at 0x3e1
    u8 pad_3E2[0x6];    // at 0x3e2
    f32 field_0x3E8;    // at 0x3e8
    s32 field_0x3EC;    // at 0x3ec
    u32 field_0x3F0;    // at 0x3f0
    u32 field_0x3F4;    // at 0x3f4
    u8 pad_3F8[0x5];    // at 0x3f8
    u8 field_0x3FD;     // at 0x3fd
    u8 field_0x3FE;     // at 0x3fe
    u8 pad_3FF[0x9];    // at 0x3ff
    u8 field_0x408;     // at 0x408
    u8 pad_409[0x3];    // at 0x409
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
    u8 pad_15C[0x10];             // at 0x15c
    nw4r::math::VEC3 field_0x16C; // at 0x16c
    u8 pad_178[0x14];             // at 0x178
    nw4r::math::MTX34 field_0x18C; // at 0x18c
    u8 pad_1BC[0x30];             // at 0x1bc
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
extern const f32 lbl_804C3DA8;
extern const f32 lbl_804C3DAC;
extern f32 lbl_804C3DB0;
extern f32 lbl_804C3DB4;
extern f32 lbl_804BE700;
extern f32 lbl_804BE704;
extern f32 lbl_804BE794;
extern f32 lbl_804BE6F4;
extern f32 lbl_804BE6FC;
extern f32 lbl_804BE74C;
extern const f32 lbl_804BE750;
extern f32 lbl_804C3DD0;
extern f32 lbl_804C3DD4;
extern f32 lbl_804BE738;
extern f32 lbl_804BE73C;
extern f32 lbl_804BE740;
extern f32 lbl_804BE744;
extern const f32 lbl_804BE748;
extern f32 lbl_804BE754;
extern const f32 lbl_804C3DCC;
extern f32 lbl_804BE680;
extern f32 lbl_804BE68C;
extern f32 lbl_804BE694;
extern f32 lbl_804BE698;
extern f32 lbl_804BE69C;
extern f32 lbl_804BE6A0;
extern f32 lbl_804BE6A4;
extern f32 lbl_804BE6A8;
extern f32 lbl_804BE6AC;
extern f32 lbl_804BE6B0;
extern f32 lbl_804BE758;
extern f32 lbl_804BE75C;
extern f32 lbl_804BE760;
extern f32 lbl_804BE764;
extern f32 lbl_804BE768;
extern f32 lbl_804BE76C;
extern const f32 lbl_804BE770;
extern f32 lbl_804BE774;
extern f32 lbl_804BE778;
extern f32 lbl_804BE77C;
extern f32 lbl_804C3DC4;
extern f32 lbl_804C3DC8;
extern Vec3 lbl_804A8854;
extern Vec3 lbl_804A886C;
extern Vec3 lbl_804A87DC;
extern nw4r::math::VEC3 lbl_804A87F4;
extern Vec3 lbl_804A88B4;

// Declarations of functions defined in other units
extern "C" void fn_80260334(UnkBattingSub* pSub, void* pUnk);
extern "C" void fn_80260ED8(UnkBattingSub* pSub, Vec3* pVec, s32 unk, f32 f);
extern "C" void fn_802622BC(UnkBattingSub* pSub);
extern "C" f32 fn_802622A0(UnkBattingSub* pSub);
extern "C" void fn_802622E4(UnkBattingSub* pSub);
extern "C" void fn_80262320(UnkBattingSub* pSub);
extern "C" s32 fn_8026278C(UnkBattingSub* pSub);
extern "C" void fn_80253400(UnkBat54* p54);
extern "C" void fn_802531C8(UnkBat54* p54, s32 unk);
extern "C" s32 fn_80261A90(UnkBattingSub* pSub, f32 f);
extern "C" void fn_80260314(UnkBattingSub* pSub);
extern "C" void fn_80262344(UnkBattingSub* pSub, const void* pData, f32 f);
extern "C" void fn_80261658(UnkBattingSub* pSub);
extern "C" void fn_80253060(nw4r::math::VEC3* pOut, UnkBat54Inner* pInner);
extern "C" void fn_80261CF0(UnkBattingSub* pSub);
extern "C" bool fn_802621B4(UnkBattingSub* pSub, s32 idx);
extern "C" void fn_80258820(UnkBattingSub* pSub);
extern "C" void fn_8026038C(UnkBattingSub* pSub, s32 unk);
extern "C" void fn_80285A94(UnkBatting* pObj, f32 f);
extern "C" void fn_80285870(Vec3* pOut, UnkBatting* pObj);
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
extern "C" void fn_801BEC2C(nw4r::math::VEC3* pOut, const void* pMtx,
                           s32 idx);
extern "C" void fn_801BF308(nw4r::math::VEC3* pOut,
                           const nw4r::math::VEC3* pA,
                           const nw4r::math::VEC3* pB);
extern "C" int fn_80265074(void* pObj, s32* pOut);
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
 * @brief Updates the batting swing and the bat matrix
 *
 * @param pObj Object
 */
// TODO(fork): 99.74% registers: the case 1 subtraction still takes its operands in the wrong
// float registers (retail keeps the difference in f1, ours in f2); declaration order of
// d/t/f4 is fixed, the last swap survives every reshape tried.
extern "C" void fn_80286E6C(UnkBatting* pObj) {
    UnkBattingSub* pSub = pObj->pSub;
    f32 f31 = pSub->field_0x118;

    switch (pObj->field_0x250) {
    case 0:
        if (pSub->field_0x408 && pSub->field_0x114 != 3) {
            pSub->field_0x3F0 = 0x28;
            fn_80260ED8(pSub, &lbl_804A88B4, 0, lbl_804BE684);
            fn_801C48F4(pObj, &pObj->field_0x18C);
        } else {
            if (fn_8026278C(pSub)) {
                pSub->field_0x3DC = (lbl_804BE68C * f31) *
                                        (lbl_804BE684 - pSub->field_0x3DC) +
                                    pSub->field_0x3DC;
            } else {
                pSub->field_0x3DC = (lbl_804BE68C * f31) *
                                        (lbl_804BE680 - pSub->field_0x3DC) +
                                    pSub->field_0x3DC;
            }
            if (pObj->field_0x254 > lbl_804BE774) {
                pSub->field_0x3F0 = pSub->field_0x3F4;
                fn_80260ED8(pSub, &lbl_804A886C, 0, lbl_804BE684);
                pObj->field_0x250++;
            }
        }
        break;
    case 1: {
        f32 d = lbl_804BE684 - pSub->field_0x3DC;
        f32 t = lbl_804BE68C * f31;
        f32 f4 = lbl_804BE778 * f31;
        pSub->field_0x3DC = t * d + pSub->field_0x3DC;
        pSub->field_0x3C0 *= f4;
        pSub->field_0x3C4 *= f4;
        pSub->field_0x3C8 *= f4;

        nw4r::math::VEC3 pos;
        fn_80258978(&pos, pSub);

        nw4r::math::VEC3 diff;
        fn_801BF1CC(&diff, &pSub->field_0xDC, &pos);

        bool shortSwing = diff.LenSq() <= lbl_804C3DA4;
        if (!shortSwing) {
            PSVECNormalize(diff, diff);
            fn_80262364(pSub, &diff.x, lbl_804BE77C);
        }
        break;
    }
    }

    pObj->field_0x254 += f31;
    pSub->field_0x164 *= lbl_804BE6B0;
    pSub->field_0x16C *= lbl_804BE6B0;
}

/**
 * @brief Handles the batting state machine and the bat animation
 *
 * @param pObj Object
 */
extern "C" void fn_80287094(UnkBatting* pObj) {
    UnkBattingSub* pSub = pObj->pSub;
    UnkBat54* p54 = pSub->mp54;
    UnkBat54Inner* pInner = p54->mpInner;
    f32 f31 = pSub->field_0x118;

    switch (pObj->field_0x250) {
    case 0: {
        f32 f = pSub->field_0x3E8 + lbl_804BE6A4 * f31;
        pSub->field_0x3E8 = f;
        if (f > lbl_804C3DA8) {
            f = lbl_804C3DA8;
        } else if (f < lbl_804C3DAC) {
            f = lbl_804C3DAC;
        }
        pSub->field_0x3E8 = f;

        if (pObj->field_0x254 >= lbl_804C3DA8 && !pInner->field_0xA8) {
            Vec3 vec;
            pSub->field_0x3E0 = 0;
            fn_80285870(&vec, pObj);
            fn_80260ED8(pSub, &vec, 0, lbl_804BE680);
            fn_80253400(p54);
            fn_802531C8(p54, 0);
            if (fn_80261A90(pSub, lbl_804C3DC4)) {
                pSub->field_0x3E1 = 1;
                ((void (*)(UnkBattingSub*))fn_80260334)(pSub);
                fn_80260314(pSub);
                p54->field_0xE = 1;
                pObj->field_0x250 = 2;
                pObj->field_0x254 = lbl_804C3DAC;
            } else {
                s32 v = pSub->field_0x10C;
                pInner->field_0xA8 = 1;
                pInner->field_0xC0 = v;
                pObj->field_0x250++;
                pObj->field_0x254 = lbl_804C3DAC;
            }
        }
        break;
    }
    case 1:
        if (pObj->field_0x254 >= lbl_804BE768) {
            ((void (*)(UnkBattingSub*))fn_80260334)(pSub);
        }
        if (pObj->field_0x254 >= lbl_804BE76C) {
            fn_80262344(pSub, &lbl_804A87DC, lbl_804BE694);
            pSub->field_0x1D8 = lbl_804C3DAC;
            pSub->field_0x1D4 = lbl_804C3DAC;
            pSub->field_0x1D0 = lbl_804C3DAC;
            fn_801C48F4(pObj, &pObj->field_0x16C);
        }
        break;
    case 2:
        pSub->field_0x3E1 = 1;
        if (pObj->field_0x254 >= lbl_804BE770) {
            fn_802531C8(p54, 1);
            pInner->field_0xA9 = 0;
            fn_80261658(pSub);
            pObj->field_0x254 = lbl_804C3DAC;
            pObj->field_0x250++;
        }
        break;
    case 3:
        if (pObj->field_0x254 >= lbl_804BE698) {
            fn_80262344(pSub, &lbl_804A87DC, lbl_804BE694);
            fn_801C48F4(pObj, &pObj->field_0x6C);
        }
        break;
    }

    pObj->field_0x254 += f31;
    pSub->field_0x164 *= lbl_804BE69C;
    pSub->field_0x16C *= lbl_804BE69C;
}

/**
 * @brief Handles the batting state machine and the bat matrix
 *
 * @param pObj Object
 */
extern "C" void fn_80287380(UnkBatting* pObj) {
    UnkBattingSub* pSub = pObj->pSub;
    UnkBat54* p54 = pSub->mp54;
    f32 f31 = pSub->field_0x118;
    UnkBat54Inner* pInner = p54->mpInner;

    nw4r::math::VEC3 vec;
    fn_80253060(&vec, pInner);
    f32 f3 = PSVECMag(vec) * lbl_804BE6A0;
    if (f3 > lbl_804BE6AC) {
        f3 = lbl_804BE6AC;
    } else if (f3 < lbl_804BE6A8) {
        f3 = lbl_804BE6A8;
    }

    switch (pObj->field_0x250) {
    case 0: {
        f32 f = pSub->field_0x3E8 + f3 * f31;
        pSub->field_0x3E8 = f;
        if (f > lbl_804C3DA8) {
            f = lbl_804C3DA8;
        } else if (f < lbl_804C3DAC) {
            f = lbl_804C3DAC;
        }
        pSub->field_0x3E8 = f;

        if ((f32)(f64)f >= lbl_804C3DA8 && !pInner->field_0xA8) {
            pSub->field_0x3E0 = 0;
            fn_80253400(p54);
            fn_802531C8(p54, 0);
            if (fn_80261A90(pSub, lbl_804C3DA8)) {
                pSub->field_0x3E1 = 1;
                pSub->field_0x16C = lbl_804C3DAC;
                pSub->field_0x168 = lbl_804C3DAC;
                pSub->field_0x164 = lbl_804C3DAC;
                ((void (*)(UnkBattingSub*))fn_80260334)(pSub);
                fn_80260314(pSub);
                p54->field_0xE = 1;
                pObj->field_0x250 = 3;
                pObj->field_0x254 = lbl_804C3DAC;
            } else {
                s32 v = pSub->field_0x10C;
                pInner->field_0xA8 = 1;
                pInner->field_0xC0 = v;

                nw4r::math::VEC3 vec2;
                fn_80253060(&vec2, pInner);
                f32 x = vec2.x;
                f32 y = vec2.y;
                f32 z = vec2.z;
                f32 f4 = lbl_804BE760;
                pSub->field_0x3CC.x = x;
                pSub->field_0x3CC.y = y;
                pSub->field_0x3CC.x = x * f4;
                pSub->field_0x3CC.y = y * f4;
                pSub->field_0x3CC.z = z * f4;
                if (pSub->field_0x3CC.y < lbl_804C3DAC) {
                    pSub->field_0x3CC.y = lbl_804C3DAC;
                }

                nw4r::math::VEC3 vec3;
                fn_801BF32C(&vec3, &pSub->field_0x3CC, f31);
                pSub->field_0x3C0 = vec3.x;
                pSub->field_0x3C4 = vec3.y;
                pSub->field_0x3C8 = vec3.z;
                pObj->field_0x250++;
                pObj->field_0x254 = lbl_804C3DAC;
            }
        }
        break;
    }
    case 1: {
        pSub->field_0x3DC += (lbl_804BE68C * f31) *
                             (lbl_804BE680 - pSub->field_0x3DC);
        f32 f4 = lbl_804BE760;
        pSub->field_0x3CC.x *= f4;
        pSub->field_0x3CC.y *= f4;
        pSub->field_0x3CC.z *= f4;

        nw4r::math::VEC3 v;
        fn_801BF32C(&v, &pSub->field_0x3CC, f31);
        pSub->field_0x3C0 += v.x;
        pSub->field_0x3C4 += v.y;
        pSub->field_0x3C8 += v.z;

        if (pObj->field_0x254 >= lbl_804BE758) {
            pObj->field_0x254 = lbl_804C3DAC;
            pObj->field_0x250++;
        }
        break;
    }
    case 2: {
        nw4r::math::VEC3 v;
        fn_8025C0AC(&v, &pSub->field_0x70, &lbl_804A87F4, lbl_804C3DC8);
        pSub->field_0x70.x = v.x;
        pSub->field_0x70.y = v.y;
        pSub->field_0x70.z = v.z;

        if (fn_8026278C(pSub)) {
            pSub->field_0x3DC += (lbl_804BE68C * f31) *
                                 (lbl_804BE684 - pSub->field_0x3DC);
        } else {
            pSub->field_0x3DC += (lbl_804BE68C * f31) *
                                 (lbl_804BE680 - pSub->field_0x3DC);
        }

        if (pObj->field_0x254 >= lbl_804BE75C) {
            ((void (*)(UnkBattingSub*))fn_80260334)(pSub);
            fn_801C48F4(pObj, &pObj->field_0x16C);
        }
        break;
    }
    case 3:
        pSub->field_0x3E1 = 1;
        if (fn_8026278C(pSub)) {
            pSub->field_0x3DC += (lbl_804BE68C * f31) *
                                 (lbl_804BE684 - pSub->field_0x3DC);
        }
        if (pObj->field_0x254 >= lbl_804BE764) {
            fn_802531C8(p54, 1);
            pInner->field_0xA9 = 0;
            fn_80261658(pSub);
            pObj->field_0x254 = lbl_804C3DAC;
            pObj->field_0x250++;
        }
        break;
    case 4:
        if (fn_8026278C(pSub)) {
            pSub->field_0x3DC += (lbl_804BE68C * f31) *
                                 (lbl_804BE684 - pSub->field_0x3DC);
        }
        if (pObj->field_0x254 >= lbl_804BE698) {
            fn_801C48F4(pObj, &pObj->field_0x6C);
        }
        break;
    }

    pObj->field_0x254 += f31;
    pSub->field_0x164 *= lbl_804BE6B0;
    pSub->field_0x16C *= lbl_804BE6B0;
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
 * @brief Resets the sub-object and forwards to the animation code
 *
 * @param pObj Object
 */
extern "C" void fn_80287334(UnkBatting* pObj) {
    pObj->field_0x250 = 0;
    UnkBattingSub* pSub = pObj->pSub;
    pObj->field_0x254 = lbl_804C3DAC;
    pSub->field_0x3E8 = lbl_804C3DAC;
    fn_80262320(pSub);
    pSub->field_0x3D8 = lbl_804BE688;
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

/**
 * @brief Resets the sub-object and forwards to the animation code
 *
 * @param pObj Object
 */
extern "C" void fn_802877FC(UnkBatting* pObj) {
    pObj->field_0x250 = 0;
    UnkBattingSub* pSub = pObj->pSub;
    pObj->field_0x254 = lbl_804C3DAC;
    pSub->field_0x3E8 = lbl_804C3DAC;
    fn_80262320(pSub);
    pSub->field_0x3D8 = lbl_804BE688;
}

/**
 * @brief Advances the swing charge and applies the swing once it is charged
 *
 * @param pObj Object
 */
extern "C" void fn_80287848(UnkBatting* pObj) {
    f32 charged = lbl_804BE750;
    UnkBattingSub* pSub = pObj->pSub;
    f32 f31 = pSub->field_0x118;
    f32 f = pObj->field_0x254;
    f += f31;
    pObj->field_0x254 = f;

    if (f > charged) {
        fn_802631C8(pSub, lbl_804C3DCC, lbl_804C3DA8);
        fn_80260ED8(pSub, &lbl_804A8854, 0, lbl_804BE684);
        fn_802859B8(pObj, &pSub->field_0x1B8, true);
    } else if (f > lbl_804BE74C) {
        f32 charge = pSub->field_0x224 - lbl_804BE754 * f31;
        pSub->field_0x224 = charge;
        if (charge < lbl_804C3DAC) {
            pSub->field_0x224 = lbl_804C3DAC;
        }
    }

    fn_80285A94(pObj, f31);
}

/**
 * @brief Updates the bat charge from the sub-object animation
 *
 * @param pObj Object
 */
extern "C" void fn_80287930(UnkBatting* pObj) {
    UnkBattingSub* pSub = pObj->pSub;
    f32 f31 = lbl_804C3DD0 - lbl_804C3DD4 * pSub->field_0x50->vfn16();
    f32 f30 = pSub->field_0x118;
    fn_80261CF0(pSub);

    switch (pObj->field_0x250) {
    case 0:
        if (pSub->field_0x3FD) {
            Vec3 vec;
            fn_80285870(&vec, pObj);
            fn_80260ED8(pSub, &vec, 0, lbl_804BE680);
            pObj->field_0x250++;
        }
        break;
    case 1:
        break;
    }

    pObj->field_0x254 += f30;
    pSub->field_0x164 *= lbl_804BE69C;
    pSub->field_0x16C *= lbl_804BE69C;

    s32 local8;
    s32 hit = fn_80265074(pSub->field_0x234, &local8);
    if (fn_802621B4(pSub, 1)) {
        fn_801C48F4(pObj, &pObj->field_0x12C._20);
    } else if (hit != 0 && pSub->field_0x114 != local8) {
        fn_80262344(pSub, &lbl_804A87DC, lbl_804BE694);
        pSub->field_0x16C = lbl_804C3DAC;
        pSub->field_0x168 = lbl_804C3DAC;
        pSub->field_0x164 = lbl_804C3DAC;
        pSub->field_0x1D8 = lbl_804C3DAC;
        pSub->field_0x1D4 = lbl_804C3DAC;
        pSub->field_0x1D0 = lbl_804C3DAC;
        fn_802631C8(pSub, lbl_804C3DCC, lbl_804C3DA8);
        fn_80260ED8(pSub, &lbl_804A8854, 0, lbl_804BE684);
        fn_802859B8(pObj, &pSub->field_0x1B8, true);
    } else if (pObj->field_0x254 > f31) {
        fn_80262344(pSub, &lbl_804A87DC, lbl_804BE694);
        fn_801C48F4(pObj, &pObj->field_0x6C);
    }
}

/**
 * @brief Rebuilds the bat matrix from the sub-object direction
 *
 * @param pObj Object
 */
extern "C" void fn_80287B1C(UnkBatting* pObj) {
    UnkBattingSub* pSub = pObj->pSub;
    pObj->field_0x254 = lbl_804C3DAC;
    pObj->field_0x250 = 0;
    fn_80262320(pSub);

    nw4r::math::VEC3 v50;
    fn_801BEC2C(&v50, &pSub->field_0x7C, 0);
    if (lbl_804C3DAC != v50.x || lbl_804C3DAC != v50.y ||
        lbl_804C3DAC != v50.z) {
        PSVECNormalize(v50, v50);
    }

    f32 scale = pSub->field_0x3EC == 1 ? lbl_804C3DA8 : lbl_804C3DA0;
    v50.x *= scale;
    v50.y *= scale;
    v50.z *= scale;

    nw4r::math::VEC3 v44;
    v44.x = v50.x;
    v44.z = v50.z;
    v44.y = lbl_804BE738;
    if (lbl_804C3DAC != v44.x || lbl_804C3DAC != v44.y ||
        lbl_804C3DAC != v44.z) {
        PSVECNormalize(v44, v44);
    }

    fn_80262344(pSub, &v44, lbl_804BE694);

    nw4r::math::VEC3 v38;
    nw4r::math::VEC3 v2c;
    fn_801BF32C(&v2c, &v50, lbl_804BE73C);
    pSub->field_0x164 = v2c.x;
    pSub->field_0x168 = v2c.y;
    pSub->field_0x16C = v2c.z;

    fn_801BEC2C(&v38, &pSub->field_0x7C, 2);

    nw4r::math::VEC3 v20;
    fn_801BF32C(&v20, &v50, lbl_804BE740);

    nw4r::math::VEC3 v14;
    fn_801BF32C(&v14, &v38, lbl_804BE744);

    nw4r::math::VEC3 v8;
    fn_801BF308(&v8, &v20, &v14);

    pSub->field_0x1D0 = v8.x;
    pSub->field_0x1D4 = v8.y;
    pSub->field_0x1D8 = v8.z;
    pSub->field_0x1D4 = lbl_804BE748;

    pSub->field_0x5C->vfn22(0x17, 0);
}

/**
 * @brief Clears the swing state and the bat placement
 *
 * @param pObj Object
 */
extern "C" void fn_80287D90(UnkBatting* pObj) {
    UnkBattingSub* pSub = pObj->pSub;
    pObj->field_0x254 = lbl_804C3DAC;
    pObj->field_0x250 = 0;

    f32 f = fn_802622A0(pSub);
    pSub->field_0x164 = lbl_804C3DAC;
    pSub->field_0x168 = f;
    pSub->field_0x16C = lbl_804C3DAC;

    fn_80262320(pSub);
    pSub->field_0x5C->vfn22(0x16, 0);
}
