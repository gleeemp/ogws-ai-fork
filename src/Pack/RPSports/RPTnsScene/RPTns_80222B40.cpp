#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPTnsSndObject.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelMaterial.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80222B40.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802178E0.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8022C4A4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>
#include <Pack/RPUtility/RPUtlSimpleShadow.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>
#include <nw4r/math.h>
#include <revolution/MTX.h>

struct Unk80222B40;
struct Unk24C80;

extern "C" {
// Extern Functions
void* memcpy(void* pDst, const void* pSrc, u32 size);
void* memset(void* pDst, int value, u32 size);
void fn_801BE340(void* p);
void fn_801BE348(void* p);
void fn_80231B58(void* pSub, void* pArg, void* pDst, Vec* pValue);
void fn_8022A614(void* pObj, void* pArg, void* pArg2, f32 f1, f32 f2);
int fn_801BE1A8(void* pDst, void* pSrc);
double pow(double x, double y);
void fn_80232B38(void* pObj, void* p1, void* p2);
int fn_801BC7C8(void* pSelf, const void* pPos, f32 radius);
int fn_801BC418(void* pSelf, void* pContact);
void fn_80223114(Unk80222B40* pObj, void* pArg, void* pArg2)
    DECOMP_DONT_INLINE;
s32 fn_80223F7C(Unk80222B40* pObj, Vec* pArg, f32 a, f32 b, f32 c) DECOMP_DONT_INLINE;

// Extern Data
extern Unk80244BF768* lbl_804BF768;
extern const u8 lbl_804C2608[3];
extern const u8 lbl_804C260C[3];
extern const f32 lbl_804C2610;
extern const f32 lbl_804C2614;
extern const f32 lbl_804C2618;
extern const f32 lbl_804C264C;
extern const f32 lbl_804C2650;
extern const f32 lbl_804C2654;
extern const f32 lbl_804C2658;
extern const f32 lbl_804C265C;
extern const f32 lbl_804C2660;
extern const f32 lbl_804C2664;
extern const f32 lbl_804C2668;
extern const f32 lbl_804C266C;
extern const f32 lbl_804C2670;
extern const f32 lbl_804C26A0;
extern const f32 lbl_804C26A4;
extern const f32 lbl_804C263C;
extern const f32 lbl_804C2630;
extern const f32 lbl_804C2634;
extern const f32 lbl_804C2638;
extern const f32 lbl_804C269C;
extern Vec lbl_804A4770;
extern const f32 lbl_804C2640;
extern const f32 lbl_804C2644;
extern const f32 lbl_804C2648;
extern const f64 lbl_804C2678;
extern const f32 lbl_804C2680;
extern const f32 lbl_804C2684;
extern const f32 lbl_804C2688;
extern const f32 lbl_804C268C;
extern const f32 lbl_804C2690;
extern const f32 lbl_804C2694;
extern const f32 lbl_804C2698;
extern const f32 lbl_804C26A8;
extern const f32 lbl_804C26AC;
extern const f32 lbl_804C26B0;
extern const f32 lbl_804C26B4;
extern const f32 lbl_804C26B8;
extern char lbl_8038B358[];
void fn_801BD990(f32* pOut, f32* pA, f32* pB);
void fn_801BDDE0(f32* pOut, f32* pA, nw4r::math::MTX34* pB);
void fn_801C7E80(void* pObj, s32 arg0, void* pArg, void* pAction);
extern Vec lbl_804A477C;
extern Vec lbl_804A4788;
extern Vec lbl_804A4794;
extern const f32 lbl_804C26E0;
extern const f32 lbl_804C26C8;
const f32 lbl_8038B3A0[4] = {0.0f, 0.75f, 0.5f, 0.5f};
const f32 lbl_8038B3C0[4] = {0.2f, 0.2f, 0.2f, 0.2f};
extern u32 lbl_804A47AC[9];
void fn_802194E0(void* p);
void* fn_802194F8(void* pObj);
Unk24C80* fn_80224C80(Unk24C80* pObj, u32 count);
extern u32 lbl_803C40D8[];
}

struct Unk804BF768Sub1C {
    char unk00[0xC];
    f32 mUnk0C; // at 0xC
};

struct Unk801BC418Contact {
    Vec mVec;               // at 0x0
    f32 mUnk0C;             // at 0xC
    u16 mUnk10;             // at 0x10
    char unk12[0x24 - 0x12]; // at 0x12
};

/**
 * @brief Object at 0x208 of Unk80222B40, as this unit sees it
 *
 * TODO(fork): placeholder; nothing in the binary names the class. The floats
 * at 0xC and 0x10 are read here as the shadow scale and dot-product term.
 */
class Unk80222B40Obj208 {
public:
    char unk00[0xC]; // at 0x0
    f32 mUnk0C;      // at 0xC
    f32 mUnk10;      // at 0x10
    f32 mUnk14;      // at 0x14
    f32 mUnk18;      // at 0x18
    char unk1C[0x24 - 0x1C];     // at 0x1C
    RPGrpModelRecord* mpRecord; // at 0x24
};

/**
 * @brief Array container as seen by this unit
 */
struct Unk24C80 {
    u16 count;    // offset 0x0, size 0x2
    u8 pad02[2];  // offset 0x2, size 0x2
    void* data;   // offset 0x4, size 0x4
    void* vtable; // offset 0x8, size 0x4
};

/**
 * @brief One 12-byte row of the block at lbl_804A47AC, copied as words
 */
struct Unk36Row {
    u32 words[3];
};

struct Unk80222B40 {
    void* pVtable;         // offset 0x00, size 0x4
    RPGrpModel* p04;       // offset 0x04, size 0x4
    union {
        f32 x;          // offset 0x08, size 0x4
        void* p08;
    };
    f32 y;              // offset 0x0C, size 0x4
    union {
        f32 z;          // offset 0x10, size 0x4
        void* p10;
    };
    Unk36Row rows14[3]; // offset 0x14, size 0x24 (three 12-byte rows)
    f32 v38[3];         // offset 0x38, size 0xC
    f32 ring[30][3];    // offset 0x44, size 0x168
    void* p1AC;         // offset 0x1AC, size 0x4
    s32 f1B0;           // offset 0x1B0, size 0x4
    void* p1B4;         // offset 0x1B4, size 0x4
    f32 v1B8[3];        // offset 0x1B8, size 0xC
    s32 state;          // offset 0x1C4, size 0x4
    u32 flags;          // offset 0x1C8, size 0x4
    s32 counter;        // offset 0x1CC, size 0x4
    s32 p1D0;         // offset 0x1D0, size 0x4
    RPUtlSimpleShadow* p1D4; // offset 0x1D4, size 0x4
    f32 f1D8;           // offset 0x1D8, size 0x4
    void* p1DC;         // offset 0x1DC, size 0x4
    void* p1E0;        // offset 0x1E0, size 0x4
    s32 f1E4;         // offset 0x1E4, size 0x4
    s32 f1E8;         // offset 0x1E8, size 0x4
    s32 f1EC;           // offset 0x1EC, size 0x4
    Unk24C80* p1F0;     // offset 0x1F0, size 0x4
    union {
        u8 bits;        // offset 0x1F4, size 0x1
        //! Bit 7 is the flag fn_80224174, fn_802231CC and fn_80224188 test.
        struct {
            u8 high:1;  // offset 0x1F4
            u8 low:7;   // offset 0x1F4
        } flag1F4;
    };
    u8 pad1F5[3];       // offset 0x1F5, size 0x3
    f32 f1F8;           // offset 0x1F8, size 0x4
    f32 f1FC;           // offset 0x1FC, size 0x4
    f32 f200;           // offset 0x200, size 0x4
    f32 f204;           // offset 0x204, size 0x4
    Unk80222B40Obj208* p208; // offset 0x208, size 0x4
    f32 v20C[3];        // offset 0x20C, size 0xC
    f32 f218;           // offset 0x218, size 0x4
    f32 f21C;           // offset 0x21C, size 0x4
    f32 f220;           // offset 0x220, size 0x4
    f32 f224;           // offset 0x224, size 0x4
    f32 f228;           // offset 0x228, size 0x4
    f32 f22C;           // offset 0x22C, size 0x4
    f32 f230;           // offset 0x230, size 0x4
    f32 f234;           // offset 0x234, size 0x4
    f32 f238;           // offset 0x238, size 0x4
    f32 f23C;           // offset 0x23C, size 0x4
    f32 f240;           // offset 0x240, size 0x4
    f32 f244;           // offset 0x244, size 0x4
    f32 f248;           // offset 0x248, size 0x4
    f32 f24C;           // offset 0x24C, size 0x4
    f32 f250;           // offset 0x250, size 0x4
    f32 f254;           // offset 0x254, size 0x4
    f32 f258;           // offset 0x258, size 0x4
    f32 f25C;           // offset 0x25C, size 0x4
    f32 f260;           // offset 0x260, size 0x4
    f32 f264;           // offset 0x264, size 0x4
    f32 f268;           // offset 0x268, size 0x4
    void* p26C;         // offset 0x26C, size 0x4
    void* p270;         // offset 0x270, size 0x4
};

/**
 * @brief Fades the material colors of the object's model
 */
// TODO(fork): 93.88% registers: every instruction is in place; pMat and the index
// land in different registers than retail
extern "C" void fn_80222B40(Unk80222B40* pObj) {
    if (pObj->state == 4) {
        pObj->f204 -= lbl_804C2610;
        if (pObj->f204 < lbl_804C2614) {
            pObj->f204 = lbl_804C2614;
        }
    }

    s32 i = pObj->p04->GetMaterialNum() - 1;
    do {
        RPGrpModelMaterial* pMat = pObj->p04->mppMaterials[i];

        pMat->mTevColors[0].r =
            (u8)((255 - lbl_804C2608[0]) * pObj->f204 + lbl_804C2608[0]);
        pMat->mTevColors[0].g =
            (u8)((255 - lbl_804C2608[1]) * pObj->f204 + lbl_804C2608[1]);
        pMat->mTevColors[0].b =
            (u8)((255 - lbl_804C2608[2]) * pObj->f204 + lbl_804C2608[2]);
        pMat->mTevColors[0].a = 0;
        pMat->mTevColors[1].r =
            (u8)(lbl_804C260C[0] * (lbl_804C2618 - pObj->f204));
        pMat->mTevColors[1].g =
            (u8)(lbl_804C260C[1] * (lbl_804C2618 - pObj->f204));
        pMat->mTevColors[1].b =
            (u8)(lbl_804C260C[2] * (lbl_804C2618 - pObj->f204));
        pMat->mTevColors[1].a = 0;
        pMat->mSyncFlags |= RPGrpModelMaterial::ESyncFlag_ResMatTev;
    } while (--i >= 0);
}

/**
 * @brief Resets the tracked bounds
 */
extern "C" void fn_80222E48(Unk80222B40* pObj) {
    pObj->f224 = lbl_804C2614;
    pObj->f220 = lbl_804C2614;
    pObj->f21C = lbl_804C2614;
    pObj->f230 = lbl_804C2614;
    pObj->f22C = lbl_804C2614;
    pObj->f228 = lbl_804C2614;
    pObj->f23C = lbl_804C2614;
    pObj->f238 = lbl_804C2614;
    pObj->f234 = lbl_804C2614;
    pObj->f248 = lbl_804C2614;
    pObj->f244 = lbl_804C2614;
    pObj->f240 = lbl_804C2614;
    pObj->f254 = lbl_804C2614;
    pObj->f250 = lbl_804C2614;
    pObj->f24C = lbl_804C2614;
    pObj->f260 = lbl_804C2614;
    pObj->f25C = lbl_804C2614;
    pObj->f258 = lbl_804C2614;
}

extern "C" s32 fn_80223A28(Unk80222B40* pObj, Vec* pVec, Vec* pArg, f32 a,
                           f32 b, f32 c);

// TODO(fork): 98.38% registers: p208 lands in r31 where retail uses r5 and r31 = p208+0x14; the rest matches
/**
 * @brief Tests two objects for overlap and feeds the contact to fn_80223A28
 */
extern "C" s32 fn_80222E98(Unk80222B40* pObj, Unk80222B40* pArg) {
    Vec delta;
    delta.x = pObj->x - pArg->x;
    delta.y = pObj->y - pArg->y;
    delta.z = pObj->z - pArg->z;

    Unk80222B40Obj208* pBounds = pObj->p208;
    f32 half = pBounds->mUnk14;

    if (delta.x >= half) {
        return 0;
    }
    if (delta.x <= -half) {
        return 0;
    }
    if (delta.y >= half) {
        return 0;
    }
    if (delta.y <= -half) {
        return 0;
    }
    if (delta.z >= half) {
        return 0;
    }
    if (delta.z <= -half) {
        return 0;
    }

    f32 lenSq = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    if (lenSq >= pBounds->mUnk18) {
        return 0;
    }

    f32 len = nw4r::math::FSqrt(lenSq);
    f32 depth = lbl_804C2630 * (pBounds->mUnk14 - len);

    Vec normal;
    if (len > lbl_804C2614) {
        f32 inv = lbl_804C2618 / len;
        normal.x = delta.x * inv;
        normal.y = delta.y * inv;
        normal.z = delta.z * inv;
    } else {
        normal = lbl_804A4788;
    }

    Vec vel;
    vel.x = (pObj->v1B8[0] - pArg->v1B8[0]) * lbl_804C2634;
    vel.y = (pObj->v1B8[1] - pArg->v1B8[1]) * lbl_804C2634;
    vel.z = (pObj->v1B8[2] - pArg->v1B8[2]) * lbl_804C2634;

    fn_80223A28(pObj, &vel, &normal, depth, lbl_804C2638, lbl_804C2614);

    normal.x = -normal.x;
    normal.y = -normal.y;
    normal.z = -normal.z;
    vel.x = -vel.x;
    vel.y = -vel.y;
    vel.z = -vel.z;

    fn_80223A28(pArg, &vel, &normal, depth, lbl_804C2638, lbl_804C2614);
    return 1;
}

/**
 * @brief Copies a snapshot into this object
 */
extern "C" void* fn_802232BC(Unk80222B40* pObj, const void* pSrc) {
    if (pSrc == NULL) {
        pSrc = pObj->p26C;
    }

    return memcpy(pObj, pSrc, 0x274);
}

/**
 * @brief Copies this object into a snapshot
 */
extern "C" void* fn_802232D0(Unk80222B40* pObj, void* pDst) {
    if (pDst == NULL) {
        pDst = pObj->p26C;
    }

    return memcpy(pDst, pObj, 0x274);
}

/**
 * @brief Scales the object's direction by an angle and stores it
 */
extern "C" void fn_802232F0(Unk80222B40* pObj, f32 angle) {
    Vec w;
    Vec v;
    f32 scale;

    if (!fn_801BE1A8(&v, (Vec*)pObj->v1B8)) {
        return;
    }

    PSVECCrossProduct(&lbl_804A4788, &v, &v);
    if (!fn_801BE1A8(&w, &v)) {
        return;
    }

    if (lbl_804C2614 == angle) {
        pObj->f218 = lbl_804C2614;
        scale = lbl_804C2614;
    } else if (angle > lbl_804C2614) {
        pObj->f218 = lbl_804C2614;
        scale = lbl_804C2650 * angle + lbl_804C264C;
    } else {
        scale = lbl_804C264C * angle + lbl_804C2654;
        if (pObj->f1EC == 0) {
            pObj->f218 = -angle;
        } else {
            pObj->f218 = angle;
        }
    }

    nw4r::math::VEC3Scale((nw4r::math::VEC3*)pObj->v20C, (const nw4r::math::VEC3*)&w,
                         scale);
}

/**
 * @brief Tests the object's position against the court bounds
 *
 * @return Flags of the position
 */
extern "C" s32 fn_802234B8(Unk80222B40* pObj) {
    s32 flags = 0;

    if (pObj->z < lbl_804C2614) {
        flags |= 1;
    }

    f32 bound = lbl_804C2658;
    if (pObj->x > bound || pObj->x < -bound ||
        pObj->z > lbl_804C265C || pObj->z < lbl_804C2660)
    {
        flags |= 2;
    } else if (pObj->z <= lbl_804C2664 && pObj->z >= lbl_804C2668 &&
               pObj->x <= lbl_804C266C && pObj->x >= lbl_804C2670)
    {
        if (pObj->z >= lbl_804C2614) {
            if (pObj->x < lbl_804C2614) {
                flags |= 4;
            } else {
                flags |= 8;
            }
        } else {
            if (pObj->x >= lbl_804C2614) {
                flags |= 4;
            } else {
                flags |= 8;
            }
        }
    }

    return flags;
}

/**
 * @brief Unused stub
 */
extern "C" void fn_80223598() {}

/**
 * @brief Sets the object's velocity
 */
extern "C" void fn_80223F88(Unk80222B40* pObj, const Vec* pVec, void* pArg) {
    pObj->v1B8[0] = pVec->x;
    pObj->v1B8[1] = pVec->y;
    pObj->v1B8[2] = pVec->z;
    pObj->counter = 0;
    pObj->p1DC = pArg;
    pObj->p1D0 = 0;

    f32 mag = PSVECMag((Vec*)pObj->v1B8);
    f32 scale = mag / lbl_804C26A0;
    pObj->f1D8 = scale;

    if (scale > lbl_804C2618) {
        pObj->f1D8 = lbl_804C2618;
    } else if (scale < lbl_804C2614) {
        pObj->f1D8 = lbl_804C2614;
    }

    if (pObj->state != 4) {
        pObj->state = 3;
    }

    pObj->flags &= ~4;
}

/**
 * @brief Resets the object's trail ring around a new position
 *
 * @param pObj Object
 * @param pVec New position
 * @param f1 Velocity scale
 * @return Whether the ring was reset
 */
// TODO(fork): 99.91% registers (98.00% with the ring indexed instead of walked):
// the ring fill reaches ring[29] from a pointer to it, so the base is 0x1a0 and
// the member offset is 0; retail strength-reduces ring[i] into 0x15c + 0x44.
extern "C" int fn_802240C0(Unk80222B40* pObj, const Vec* pVec, f32 f1) {
    s32 i;

    if (pObj->state == 1) {
        return 0;
    }

    pObj->x = pVec->x;
    pObj->y = pVec->y;
    pObj->z = pVec->z;

    f32* p = &pObj->ring[0x1D][0];
    i = 0x1D;
    do {
        p[0] = pObj->x;
        p[1] = pObj->y;
        p[2] = pObj->z;
        p -= 3;
    } while (--i >= 0);

    pObj->p1AC = &pObj->ring[0][0];
    pObj->v1B8[0] = lbl_804C2614;
    pObj->v1B8[1] = lbl_804C26A4 * f1 + lbl_804C2638;
    pObj->v1B8[2] = lbl_804C2614;
    pObj->counter = 0;
    pObj->state = 1;
    pObj->v20C[0] = lbl_804A4770.x;
    pObj->v20C[1] = lbl_804A4770.y;
    pObj->v20C[2] = lbl_804A4770.z;
    return 1;
}

/**
 * @brief Tests a bit of the object's flags
 */
extern "C" void fn_80224174(Unk80222B40* pObj) {
    if ((pObj->bits >> 7) & 1) {
        fn_801BE340(pObj);
    }
}

extern "C" s32 fn_80216D84(void* pObj);

/**
 * @brief Updates the sound-entry state of the object
 */
// TODO(fork): 99.45% registers: every instruction and its order match; the
// entry-call scratch registers differ because the calls still go through the
// raw vtable field instead of a class with real virtuals
extern "C" void fn_80224188(Unk80222B40* pObj) {
    RPTnsSndSub* pSnd = lbl_804BF768->mpUnk2C;
    u32 state = pSnd->mUnk14;
    u16 frame = *(u16*)((u8*)pSnd + 0x8);
    f32 value = *(f32*)((u8*)pSnd + 0xC);

    switch (state) {
    case 0: {
        if (pObj->f1B0 != 0) {
            u8* pRec = (u8*)pObj->p04->mpRecord;
            *(u16*)(pRec + 0x0) |= 1;
            *(u16*)(pRec + 0x40) = frame;
        }

        pObj->flag1F4.high = pObj->f1B0;

        typedef void (*VFunc0C)(void*, void*, void*);
        Unk24C80* pEntry = pObj->p1F0;
        ((VFunc0C)((void**)pEntry->vtable)[3])(pEntry,
                                             (u8*)pEntry->data + frame,
                                             &pObj->bits);
        break;
    }
    case 2:
        pObj->flag1F4.high = pObj->f1B0;
        break;
    case 1: {
        s32 idx = (s32)value;
        u8* pRec = (u8*)pObj->p04->mpRecord;
        u16 next = idx + 1;

        *(u16*)(pRec + 0x0) |= 2;
        *(f32*)(pRec + 0x4) = value;

        if (next >= pObj->p1F0->count) {
            next = 0;
        }

        typedef void (*VFunc10)(void*, void*, void*, void*, f32);
        Unk24C80* pEntry = pObj->p1F0;
        u8* pData = (u8*)pEntry->data;
        f32 frac = value - (f32)(s32)value;
        ((VFunc10)((void**)pEntry->vtable)[4])(
            pEntry, &pObj->bits, pData + (u16)idx,
            pData + next, frac);
        break;
    }
    }
    fn_801BE348(pObj);

    if ((pObj->bits >> 7) & 1) {
        u8* p = *(u8**)((u8*)pObj->p04 + 0x40) + 0x8;
        p = *(u8**)p;
        pObj->f1F8 = *(f32*)(p + 0x18);
        pObj->f1FC = *(f32*)(p + 0x28);
        pObj->f200 = *(f32*)(p + 0x38);
    } else {
        s32 idx = fn_80216D84(lbl_804BF768->mpMgr->mpUnk1A0);
        Unk80244D94Player* pPlayer = lbl_804BF768->mppPlayer[idx + 1];
        u8* p = *(u8**)((u8*)pPlayer + 0x8);
        pObj->f1F8 = *(f32*)(p + 0x3C);
        pObj->f1FC = *(f32*)(p + 0x40);
        pObj->f200 = *(f32*)(p + 0x44);
    }
}

extern "C" void fn_8022359C(Unk80222B40* pObj, s32 arg);
extern "C" s32 fn_802234B8(Unk80222B40* pObj);
extern "C" void fn_80216C9C(void* pMgr, void* pObj, s32 mode);
extern "C" void fn_8022C5E8(void* pObj, void* pArg);
extern "C" bool fn_8021CB1C(void* pObj);

/**
 * @brief Updates the object's ring position, velocity scale and sound state
 */
/**
 * @brief Vtable view of the object at 0x1B4
 *
 * TODO(fork): fabricated; the class behind the pointer is not identified.
 */
class Unk80224364Vt {
public:
    u8 pad_00[0x78]; // at 0x0

    virtual void VF_0x08(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
    virtual void VF_0x10(); // at 0x10
    virtual void VF_0x14(); // at 0x14
    virtual void VF_0x18(); // at 0x18
    virtual void VF_0x1C(); // at 0x1C
    virtual void VF_0x20(); // at 0x20
    virtual void VF_0x24(); // at 0x24
    virtual void VF_0x28(); // at 0x28
    virtual void VF_0x2C(); // at 0x2C
    virtual void VF_0x30(); // at 0x30
    virtual void VF_0x34(); // at 0x34
    virtual void VF_0x38(); // at 0x38
    virtual void VF_0x3C(); // at 0x3C
    virtual void VF_0x40(); // at 0x40
    virtual void VF_0x44(); // at 0x44
    virtual void VF_0x48(const nw4r::math::VEC3& rVec); // at 0x48
};

/**
 * @brief Updates the object's orientation and its effect
 *
 * @param pObj Object
 */
extern "C" void fn_80224364(Unk80222B40* pObj) {
    f32 mag = PSVECMag((Vec*)pObj->v20C);
    if (mag > lbl_804C2614) {
        f32 inv = lbl_804C2618 / mag;
        Vec vec;
        vec.x = pObj->v20C[0] * inv;
        vec.y = pObj->v20C[1] * inv;
        vec.z = pObj->v20C[2] * inv;

        f32 scale = mag * lbl_804C26A8;
        if (scale > lbl_804C26AC) {
            scale = lbl_804C26AC;
        } else if (scale < lbl_804C26B0) {
            scale = lbl_804C26B0;
        }

        f32 axis[3];
        fn_801BD990(axis, (f32*)pObj->rows14, &vec.x);

        nw4r::math::MTX34 rot;
        nw4r::math::MTX34RotAxisFIdx(&rot, (nw4r::math::VEC3*)axis,
                                     lbl_804C26B4 * scale);
        fn_801BDDE0((f32*)pObj->rows14, (f32*)pObj->rows14, &rot);
    }

    ((Unk80224364Vt*)pObj->p1B4)->VF_0x48(*(nw4r::math::VEC3*)&pObj->x);

    pObj->v38[2] = lbl_804C26B8;
    pObj->v38[1] = lbl_804C26B8;
    pObj->v38[0] = lbl_804C26B8;

    fn_80222B40(pObj);

    RPTnsSndSub* pSnd = lbl_804BF768->mpUnk2C;
    if (pSnd->mUnk14 == 1) {
        return;
    }

    u32 flags = pObj->flags;
    if ((flags & 4) == 0) {
        return;
    }
    if (flags & 8) {
        pObj->flags = flags & ~8;

        RPSysEffect effect(lbl_8038B358 + 0x24, 0, 0);
        effect.create();
        effect.setPos(*(nw4r::math::VEC3*)&pObj->x);
        effect.update();

        nw4r::math::MTX34 mtx;
        mtx.m[0][3] = pObj->x;
        mtx.m[1][3] = pObj->y;
        mtx.m[2][3] = pObj->z;
        fn_801C7E80(pSnd, 6, &mtx, NULL);
    } else {
        pObj->flags = flags | 8;
    }
}

extern "C" void fn_80224520(Unk80222B40* pObj) {
    Unk8022C4A4RollCtx* pMgr = (Unk8022C4A4RollCtx*)lbl_804BF768->mpMgr->mpUnk1A0;

    fn_8022359C(pObj, 1);

    Vec* pRing = (Vec*)pObj->p1AC;
    pRing->x = pObj->x;
    pRing->y = pObj->y;
    pRing->z = pObj->z;

    pObj->p1AC = (Vec*)pObj->p1AC + 1;
    if ((u8*)pObj->p1AC > (u8*)pObj + 0x1A0) {
        pObj->p1AC = (Vec*)pObj->ring;
    }

    f32 mag = PSVECMag((Vec*)pObj->v1B8);
    f32 scale = mag / lbl_804C26A0;
    pObj->f1D8 = scale;

    if (scale > lbl_804C2618) {
        pObj->f1D8 = lbl_804C2618;
    } else if (scale < lbl_804C2614) {
        pObj->f1D8 = lbl_804C2614;
    }

    if (pObj->f1E4 & 0xC) {
        if (pObj->state == 1) {
            fn_80216C9C(lbl_804BF768->mpMgr->mpUnk1A0, pObj, 0xA);
            fn_8022C5E8(lbl_804BF768->mpUnk1C, pObj);
        } else {
            if (pObj->counter == 0) {
                s32 flags = fn_802234B8(pObj);

                if (flags & 2) {
                    if (pObj->state == 2) {
                        fn_80216C9C(pMgr, pObj, 3);
                    } else {
                        fn_80216C9C(pMgr, pObj, 0);
                    }
                } else if (pObj->p1DC != NULL &&
                           (((flags & 1) ^ fn_8021CB1C(pObj->p1DC)) ^ 1)) {
                    if (pObj->state == 2) {
                        fn_80216C9C(pMgr, pObj, 3);
                    } else {
                        fn_80216C9C(pMgr, pObj, 1);
                    }
                } else if (pObj->state == 2) {
                    s32 mode = pMgr->mUnkC;
                    if ((mode == 0 && !(flags & 8)) ||
                        (mode == 1 && !(flags & 4))) {
                        fn_80216C9C(pMgr, pObj, 3);
                    } else if (pObj->f1E4 & 2) {
                        fn_80216C9C(pMgr, pObj, 4);
                    }
                } else {
                    fn_80216C9C(pMgr, pObj, 5);
                }
            }

            pObj->counter++;
            if (pObj->counter == 2) {
                fn_80216C9C(pMgr, pObj, 2);
                pObj->flags &= ~4;
            }
        }
    }
}

extern "C" void* fn_801BE444(void* p);
extern "C" u32 lbl_803C40C8[];

/**
 * @brief Constructor of Unk803C40C8 (partial: base, tracked bounds, sound
 * object, work buffers, shadow, effect and sound-entry array)
 */
// TODO(fork): 91.01% big: the inlined sound-object constructor matches in shape;
// the placement-new null test, the inlined array constructor and registers remain
extern "C" Unk803C40C8* fn_80224948(Unk803C40C8* pObj) {
    Unk80222B40* p = (Unk80222B40*)pObj; // fabricated view of the same storage

    new (pObj) Unk803C17E8;
    *(void**)pObj = lbl_803C40C8;

    p->f21C = lbl_804C2614;
    p->f220 = lbl_804C2614;
    p->f224 = lbl_804C2614;
    p->f228 = lbl_804C2614;
    p->f22C = lbl_804C2614;
    p->f230 = lbl_804C2614;
    p->f234 = lbl_804C2614;
    p->f238 = lbl_804C2614;
    p->f23C = lbl_804C2614;
    p->f240 = lbl_804C2614;
    p->f244 = lbl_804C2614;
    p->f248 = lbl_804C2614;
    p->f24C = lbl_804C2614;
    p->f250 = lbl_804C2614;
    p->f254 = lbl_804C2614;
    p->f258 = lbl_804C2614;
    p->f25C = lbl_804C2614;
    p->f260 = lbl_804C2614;
    p->f264 = lbl_804C2614;
    p->f268 = lbl_804C2614;

    p->p1B4 = new Unk803C3D38();

    p->p26C = new u8[0x9D0];
    p->p270 = new u8[0x9D0];

    p->p1D4 = new RPUtlSimpleShadow();

    p->p1E0 = ::operator new(0x4B10);
    if (p->p1E0 != NULL) {
        p->p1E0 = fn_802194F8(p->p1E0);
    }

    p->p1F0 = (Unk24C80*)::operator new(sizeof(Unk24C80));
    if (p->p1F0 != NULL) {
        p->p1F0 = fn_80224C80(p->p1F0, lbl_804BF768->mpUnk2C->mUnk04Half);
        p->p1F0->vtable = lbl_803C40D8;
    }

    return pObj;
}

/**
 * @brief Unused stub
 */
extern "C" void fn_80224774() {}

// TODO(fork): 99.29% registers: the ring pointer and the loop counter take each
// other's registers (r8/r9); every instruction and its order matches.
/**
 * @brief Resets the object's tracked state, rows and ring
 *
 * @param pObj Object
 */
extern "C" void fn_80224778(Unk80222B40* pObj) {
    pObj->v1B8[0] = lbl_804A4770.x;
    pObj->v1B8[1] = lbl_804A4770.y;
    pObj->v1B8[2] = lbl_804A4770.z;
    pObj->state = 0;
    pObj->flags = 0;
    pObj->counter = 0;
    pObj->f1D8 = lbl_804C2614;
    pObj->p1DC = NULL;
    pObj->p1D0 = 0;
    pObj->v20C[0] = lbl_804A4770.x;
    pObj->v20C[1] = lbl_804A4770.y;
    pObj->v20C[2] = lbl_804A4770.z;
    pObj->rows14[0] = *(Unk36Row*)&lbl_804A47AC[0];
    pObj->rows14[1] = *(Unk36Row*)&lbl_804A47AC[3];
    pObj->rows14[2] = *(Unk36Row*)&lbl_804A47AC[6];
    pObj->f1E4 = 0;
    pObj->f1E8 = 0;
    pObj->f218 = lbl_804C2614;
    pObj->f1EC = 0;
    pObj->f1B0 = 0;
    pObj->f204 = lbl_804C2618;

    s32 i = 29;
    do {
        pObj->ring[i][0] = pObj->x;
        pObj->ring[i][1] = pObj->y;
        pObj->ring[i][2] = pObj->z;
    } while (--i >= 0);

    pObj->p1AC = pObj->ring;
    fn_802194E0(pObj->p1E0);
}

extern "C" char* lbl_804BDDD8;
extern "C" char* lbl_804BDDDC;
extern "C" void fn_801BE3CC(void* pObj, s32 id, const char* pName, s32 arg3,
                           s32 arg4, s32 arg5, s32 arg6);
extern "C" void fn_8022D028(Unk80222B40Obj208* pObj, u16 frames,
                           RPGrpModel* pModel);

/**
 * @brief Creates the object's model record and initializes its shadow
 *
 * @param pObj Object
 */
extern "C" void fn_80224874(Unk80222B40* pObj) {
    RPUtlGameResourceMgr* pResMgr = RPUtlGameResourceMgr::instance();
    void* pFile = pResMgr->getFile(lbl_804BDDD8, 0);
    RPGrpHandle handle = RPGrpModelResManager::GetCurrent()->CreateData(
        RPGrpModelResManager::Type_ResFile, pFile, 0);

    fn_801BE3CC(pObj, handle, lbl_8038B358 + 0x39, 2, -1, 0, 0x108);

    if (pObj->p208->mpRecord == NULL) {
        fn_8022D028(pObj->p208, lbl_804BF768->mpUnk2C->mUnk04Half, pObj->p04);
    }

    pObj->p04->mpRecord = pObj->p208->mpRecord;

    EGG::ResTIMG* pTexture = (EGG::ResTIMG*)pResMgr->getFile(lbl_804BDDDC, 0);
    pObj->p1D4->init(pTexture);
}

/**
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_80224BA4(RP_DEBUG_STUB_2* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }

    return pObj;
}

/**
 * @brief Destructor
 */
Unk803C40C8::~Unk803C40C8() {}

/**
 * @brief Destructor
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_80224C40(RP_DEBUG_STUB_2* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }

    return pObj;
}

/**
 * @brief Copies one byte
 */
extern "C" void fn_80224CD0(void* pUnused, u8* pDst, const u8* pSrc) {
    (void)pUnused;
    *pDst = *pSrc;
}

/**
 * @brief Copies one byte
 */
extern "C" void fn_80224CDC(void* pUnused, u8* pDst, const u8* pSrc) {
    (void)pUnused;
    *pDst = *pSrc;
}

/**
 * @brief Clears one byte
 */
extern "C" void fn_80224CE8(void* pUnused, void* pDst) {
    (void)pUnused;
    memset(pDst, 0, 1);
}

// TODO(fork): 97.56% registers: the center and projection blocks rotate the
// three float registers and the label load is reused across the branch
/**
 * @brief Tracks the collision contacts against the velocity of the object
 */
extern "C" void fn_80224E7C(Unk803C4108* pThis, Unk80222B40* pObj, void* pArg2) {
    Vec* pPos = (Vec*)&pObj->x;
    f32 radius = ((Unk804BF768Sub1C*)lbl_804BF768->mpUnk1C)->mUnk0C;

    if (!fn_801BC7C8(pThis->mpUnk0C, pPos, radius)) {
        return;
    }

    Vec maxPos;
    Vec minPos;
    minPos.x = minPos.y = minPos.z = lbl_804C26C8;
    maxPos.x = maxPos.y = maxPos.z = lbl_804C26C8;
    f32 dotRange[2] = {lbl_804C26C8, lbl_804C26C8};
    bool hit = false;
    Unk801BC418Contact contact;

    while (fn_801BC418(pThis->mpUnk0C, &contact)) {
        if (!fn_80223F7C(pObj, &contact.mVec, contact.mUnk0C,
                         lbl_8038B3C0[contact.mUnk10],
                         lbl_8038B3A0[contact.mUnk10])) {
            continue;
        }
        hit = true;

        if (contact.mVec.x < minPos.x) {
            minPos.x = contact.mVec.x;
        } else if (contact.mVec.x > maxPos.x) {
            maxPos.x = contact.mVec.x;
        }
        if (contact.mVec.y < minPos.y) {
            minPos.y = contact.mVec.y;
        } else if (contact.mVec.y > maxPos.y) {
            maxPos.y = contact.mVec.y;
        }
        if (contact.mVec.z < minPos.z) {
            minPos.z = contact.mVec.z;
        } else if (contact.mVec.z > maxPos.z) {
            maxPos.z = contact.mVec.z;
        }

        f32 dot = -pObj->v1B8[0] * contact.mVec.x
                - pObj->v1B8[1] * contact.mVec.y
                - pObj->v1B8[2] * contact.mVec.z;
        if (dot < dotRange[0]) {
            dotRange[0] = dot;
        } else if (dot > dotRange[1]) {
            dotRange[1] = dot;
        }
    }

    if (!hit) {
        return;
    }

    f32 dotSum;
    Vec center = lbl_804A4770;
    center.x += minPos.x + maxPos.x;
    center.y += minPos.y + maxPos.y;
    center.z += minPos.z + maxPos.z;
    dotSum = lbl_804C26C8 + (dotRange[0] + dotRange[1]);

    Vec proj;
    if (pArg2 != NULL) {
        proj.x = pPos->x - center.x * radius;
        proj.y = pPos->y - center.y * radius;
        proj.z = pPos->z - center.z * radius;
        int flag = !(proj.z >= lbl_804C26C8);

        switch (contact.mUnk10) {
        case 1:
            if (dotSum > lbl_804C26E0) {
                fn_80223114(pObj, (void*)0x19, (void*)flag);
            }
            break;
        case 2:
            if (dotSum > lbl_804C26E0) {
                fn_80223114(pObj, (void*)0x1A, (void*)flag);
            }
            break;
        case 3:
            if (dotSum > lbl_804C26E0) {
                fn_80223114(pObj, (void*)0x21, (void*)flag);
            }
            break;
        }
    }

    switch (contact.mUnk10) {
    case 1:
        pObj->f1E4 |= 4;
        pObj->f1E8 |= 4;
        break;
    case 2:
        pObj->f1E4 |= 8;
        pObj->f1E8 |= 8;
        break;
    case 3:
        pObj->f1E4 |= 0x40;
        pObj->f1E8 |= 0x40;
        break;
    }
}

/**
 * @brief Releases the object's resource
 */
extern "C" void fn_802251E4(Unk803C4108* pObj) {
    fn_801BE348(pObj->mpUnk08);
    fn_801BE340(pObj->mpUnk08);
}

/**
 * @brief Unused stub
 */
extern "C" void fn_8022521C() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80225220() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80225224() {}

/**
 * @brief Context at lbl_804BF770, as this function sees it
 *
 * TODO(fork): placeholder; only the mode word at 0x20 is read.
 */
struct Unk80225228Ctx {
    u8 pad_00[0x20]; // at 0x0
    s32 mUnk20;      // at 0x20
};

/**
 * @brief Object operated on by fn_80225228
 *
 * TODO(fork): placeholder; only the words at 0x8, 0xC and 0x10 are used.
 */
struct Unk80225228Obj {
    u8 pad_00[0x8];            // at 0x0
    RPTnsSndModelHolder* mp08; // at 0x8
    void* mp0C;                // at 0xC
    s32 m10;                   // at 0x10
};

extern Unk80225228Ctx* lbl_804BF770;
extern char lbl_8038B3D0[];
extern const f32 lbl_804C26C8;
extern "C" void fn_801BD4CC(void* pObj, void* pData);

/**
 * @brief Creates the object's model animations from the resource file
 *
 * @param pObj Object
 */
extern "C" void fn_80225228(Unk80225228Obj* pObj) {
    switch (lbl_804BF770->mUnk20) {
    case 1:
        pObj->m10 = 1;
        break;
    case 0:
        pObj->m10 = 0;
        break;
    }

    const char* pName;
    const char* pName2;
    const char* pName3;
    const char* pName4;
    const char* pName5;
    if (pObj->m10 == 0) {
        pName = lbl_8038B3D0;
        pName2 = lbl_8038B3D0 + 0x16;
        pName3 = lbl_8038B3D0 + 0x26;
        pName4 = lbl_8038B3D0 + 0x32;
        pName5 = lbl_8038B3D0 + 0x39;
    } else {
        pName = lbl_8038B3D0 + 0x40;
        pName2 = lbl_8038B3D0 + 0x56;
        pName3 = lbl_8038B3D0 + 0x66;
        pName4 = lbl_8038B3D0 + 0x32;
        pName5 = lbl_8038B3D0 + 0x39;
    }

    RPUtlGameResourceMgr* pResMgr = RPUtlGameResourceMgr::instance();
    RPGrpModelResManager* pModelResMgr = RPGrpModelResManager::GetCurrent();

    void* pFile = pResMgr->getFile(pName, 2);
    RPGrpHandle handle =
        pModelResMgr->CreateData(RPGrpModelResManager::Type_ResFile, pFile, 0);

    fn_801BE3CC(pObj->mp08, handle, pName3, 2, -1, 0, 0);

    pObj->mp08->mpModel->unk4 = 7;
    RPGrpModelAnm* pAnm = pObj->mp08->mpModel->GetModelAnm();
    pAnm->CreateBuffer(RPGrpModelAnm::Anm_TexSrt, 2);

    pAnm->RegistFromResFile(RPGrpModelAnm::Anm_TexSrt,
                                                   0, handle, pName4, 0);
    pAnm->Start(RPGrpModelAnm::Anm_TexSrt, 0, lbl_804C26C8);
    pAnm->RegistFromResFile(RPGrpModelAnm::Anm_TexSrt,
                                                   1, handle, pName5, 0);
    pAnm->Start(RPGrpModelAnm::Anm_TexSrt, 1, lbl_804C26C8);

    fn_801BD4CC(pObj->mp0C, pResMgr->getFile(pName2, 2));
}


/**
 * @brief Destructor
 */
Unk803C4668::~Unk803C4668() {}

/**
 * @brief Destructor
 */
Unk803C4108::~Unk803C4108() {}

void Unk803C4668::unk18() {}

void Unk803C4668::unk20() {}

void Unk803C4668::unk28() {}

void Unk803C4668::unk2C() {}

void Unk803C4668::unk30() {}

void Unk803C4668::unk3C() {}

void Unk803C4668::unk40() {}

// TODO(fork): 97.20% registers: float register assignment diverges from the dot/temp
// block on, and the projection block reloads pArg->y/pArg->z where retail keeps them
extern "C" s32 fn_80223A28(Unk80222B40* pObj, Vec* pVec, Vec* pArg, f32 a, f32 b, f32 c) {
    Vec scaled;
    scaled.x = pArg->x * a;
    scaled.y = pArg->y * a;
    scaled.z = pArg->z * a;

    if (scaled.x < pObj->f21C) {
        pObj->f21C = scaled.x;
    } else if (scaled.x > pObj->f228) {
        pObj->f228 = scaled.x;
    }
    if (scaled.y < pObj->f220) {
        pObj->f220 = scaled.y;
    } else if (scaled.y > pObj->f22C) {
        pObj->f22C = scaled.y;
    }
    if (scaled.z < pObj->f224) {
        pObj->f224 = scaled.z;
    } else if (scaled.z > pObj->f230) {
        pObj->f230 = scaled.z;
    }

    f32 mag = PSVECMag((Vec*)pObj->v20C);
    Vec norm;
    if (mag > lbl_804C2614) {
        f32 inv = lbl_804C2618 / mag;
        norm.x = pObj->v20C[0] * inv;
        norm.y = pObj->v20C[1] * inv;
        norm.z = pObj->v20C[2] * inv;
    } else {
        norm = lbl_804A4770;
    }

    f32 dot = (pArg->x * norm.x) + (pArg->y * norm.y) + (pArg->z * norm.z);
    f32 temp = pObj->p208->mUnk10 - (dot * dot);
    f32 magSqrt = mag * ((temp <= lbl_804C2614) ? lbl_804C2614 : (temp * nw4r::math::FrSqrt(temp)));

    Vec cross = lbl_804A4770;
    PSVECCrossProduct(pArg, &norm, &cross);
    f32 crossMag = PSVECMag(&cross);
    if (lbl_804C2614 == crossMag) {
        cross = lbl_804A4770;
    } else {
        f32 scale = magSqrt / crossMag;
        cross.x *= scale;
        cross.y *= scale;
        cross.z *= scale;
    }

    Vec sum;
    sum.x = pVec->x + cross.x;
    sum.y = pVec->y + cross.y;
    sum.z = pVec->z + cross.z;

    f32 negDot = (-pArg->x * sum.x) - (pArg->y * sum.y) - (pArg->z * sum.z);
    if (negDot <= lbl_804C2614) {
        return 0;
    }

    Vec proj;
    proj.x = sum.x + (pArg->x * negDot);
    proj.y = sum.y + (pArg->y * negDot);
    proj.z = sum.z + (pArg->z * negDot);

    if (pObj->flags & 1) {
        b = b * ((lbl_804C269C * nw4r::math::FAbs(mag)) + lbl_804C2618);
    }

    f32 projMag = PSVECMag(&proj);
    f32 limit = negDot * b;
    if (projMag > limit) {
        f32 scale = limit / projMag;
        proj.x *= scale;
        proj.y *= scale;
        proj.z *= scale;
    }

    Vec cross2;
    PSVECCrossProduct(&lbl_804A4788, pVec, &cross2);
    if (fn_801BE1A8(&cross2, &cross2) != 0) {
        f32 amt = lbl_804C263C * pObj->f218;
        pObj->f218 = pObj->f218 * lbl_804C2630;
        proj.x += cross2.x * amt;
        proj.y += cross2.y * amt;
        proj.z += cross2.z * amt;
    }

    f32 t = negDot * (lbl_804C2618 + c);
    scaled.x = (pArg->x * t) - proj.x;
    scaled.y = (pArg->y * t) - proj.y;
    scaled.z = (pArg->z * t) - proj.z;

    if (scaled.x < pObj->f234) {
        pObj->f234 = scaled.x;
    } else if (scaled.x > pObj->f240) {
        pObj->f240 = scaled.x;
    }
    if (scaled.y < pObj->f238) {
        pObj->f238 = scaled.y;
    } else if (scaled.y > pObj->f244) {
        pObj->f244 = scaled.y;
    }
    if (scaled.z < pObj->f23C) {
        pObj->f23C = scaled.z;
    } else if (scaled.z > pObj->f248) {
        pObj->f248 = scaled.z;
    }

    Vec neg;
    neg.x = -proj.x;
    neg.y = -proj.y;
    neg.z = -proj.z;
    f32 negMag = PSVECMag(&neg);

    Vec cross3;
    PSVECCrossProduct(&neg, pArg, &cross3);
    f32 crossMag2 = PSVECMag(&cross3);
    if (lbl_804C2614 == crossMag2) {
        return 1;
    }
    f32 scale2 = negMag / crossMag2;
    cross3.x *= scale2;
    cross3.y *= scale2;
    cross3.z *= scale2;

    if (cross3.x < pObj->f24C) {
        pObj->f24C = cross3.x;
    } else if (cross3.x > pObj->f258) {
        pObj->f258 = cross3.x;
    }
    if (cross3.y < pObj->f250) {
        pObj->f250 = cross3.y;
    } else if (cross3.y > pObj->f25C) {
        pObj->f25C = cross3.y;
    }
    if (cross3.z < pObj->f254) {
        pObj->f254 = cross3.z;
    } else if (cross3.z > pObj->f260) {
        pObj->f260 = cross3.z;
    }
    return 1;
}

/**
 * @brief Forwards a scaled vector update to fn_80223A28
 */
extern "C" s32 fn_80223F7C(Unk80222B40* pObj, Vec* pArg, f32 a, f32 b, f32 c)
    DECOMP_DONT_INLINE {
    return fn_80223A28(pObj, (Vec*)pObj->v1B8, pArg, a, b, c);
}

extern "C" u32 lbl_803C40F0[];

/**
 * @brief Constructor
 */
extern "C" Unk24C80* fn_80224C80(Unk24C80* pObj, u32 count) {
    pObj->vtable = lbl_803C40F0;
    pObj->count = count;
    pObj->data = NULL;
    void* pData = ::operator new[](count);
    pObj->data = pData;
    return pObj;
}

extern "C" void fn_80232A34(void* p);
extern "C" void* fn_801BE444(void* p);
extern "C" void* fn_801BD510(void* p);
extern "C" u32 lbl_803C4108[];

/**
 * @brief Constructor
 */
extern "C" Unk803C4108* fn_802253F4(Unk803C4108* pObj) {
    fn_80232A34(pObj);
    *(void**)pObj = lbl_803C4108;

    void* p = ::operator new(0x44);
    if (p != NULL) {
        p = fn_801BE444(p);
    }
    pObj->mpUnk08 = (Unk803C17E8*)p;

    void* q = ::operator new(0x180);
    if (q != NULL) {
        q = fn_801BD510(q);
    }
    pObj->mpUnk0C = q;

    return pObj;
}


/**
 * @brief Tests whether a position is inside the play field
 */
extern "C" int fn_80224CF8(Unk80222B40* pObj, const Vec* pVec) {
    if (pObj->p10 != NULL) {
        return 0;
    }

    if (pVec->z >= 220.0f) {
        return 0;
    }
    if (pVec->z <= -220.0f) {
        return 0;
    }
    if (pVec->y <= lbl_804C26C8) {
        return 0;
    }
    if (pVec->y >= 9.0f) {
        return 0;
    }
    if (pVec->x >= 119.0f) {
        return 0;
    }
    if (pVec->x <= -119.0f) {
        return 0;
    }
    if (pVec->x >= -95.0f) {
        if (pVec->x <= 95.0f) {
            return 0;
        }
    }
    return 1;
}

extern "C" void fn_80217EC4(Unk803C38F8* pObj, Vec* pVec, f32 f1, f32 f2,
                            f32 f3, s32 idx);
const f32 lbl_8038B3B0[4] = {0.0f, 0.3f, 0.1f, 0.1f};

/**
 * @brief Tests the object against the collision element and,
 * for each contact, widens the tracked bounds
 *
 * @param pThis Collision owner
 * @param pObj Object whose trail bounds are updated
 * @param pPos Position to test
 * @param idx Which vector pair to update
 * @param radius Contact radius
 */
extern "C" void fn_80224DD8(Unk803C4108* pThis, Unk803C38F8* pObj,
                            const Vec* pPos, s32 idx, f32 radius) {
    Unk801BC418Contact contact;

    if (!fn_801BC7C8(pThis->mpUnk0C, pPos, radius)) {
        return;
    }

    while (fn_801BC418(pThis->mpUnk0C, &contact)) {
        fn_80217EC4(pObj, &contact.mVec, contact.mUnk0C, lbl_804C26E0,
                    lbl_8038B3B0[contact.mUnk10], idx);
    }
}

/**
 * @brief Plays the transition sound for the current state
 *
 * @param pObj Object
 * @param pArg Argument of the sound command
 * @param pArg2 Argument of the sound command
 */
extern "C" void fn_80223114(Unk80222B40* pObj, void* pArg, void* pArg2)
    DECOMP_DONT_INLINE {
    Unk80244BF768* pCtx = lbl_804BF768;

    if (pCtx->mpUnk2C->mUnk14 == 1) {
        return;
    }

    Unk803C4658* pView = pCtx->mpUnk14;

    if (pView->mUnk20 != 0) {
        Vec v;

        fn_80231B58(pView, pArg2, &pObj->x, &v);
        fn_8022A614(pObj->p1B4, pArg, pArg2, pObj->f1D8, v.x);
    } else {
        Vec v;

        fn_80231B58(pView, NULL, &pObj->x, &v);
        fn_8022A614(pObj->p1B4, pArg, pArg2, pObj->f1D8, v.x);
    }
}

/**
 * @brief Draws the object's simple shadow
 *
 * @param pObj Object
 */
extern "C" void fn_802231CC(Unk80222B40* pObj) {
    if ((pObj->bits >> 7) & 1) {
        const nw4r::math::MTX34* pTransform = pObj->p04->GetWorldMtx(0);

        nw4r::math::VEC3 pos;
        f32 z = pTransform->_23;
        pos.x = pTransform->_03;
        pos.y = lbl_804C263C;
        pos.z = z;

        nw4r::math::MTX33 mtx;
        mtx._00 = lbl_804A4794.x;
        mtx._01 = lbl_804A4794.y;
        mtx._02 = lbl_804A4794.z;
        mtx._10 = lbl_804A477C.x;
        mtx._11 = lbl_804A477C.y;
        mtx._12 = lbl_804A477C.z;
        mtx._20 = lbl_804A4788.x;
        mtx._21 = lbl_804A4788.y;
        mtx._22 = lbl_804A4788.z;

        f32 scale = lbl_804C2648 * pObj->p208->mUnk0C * lbl_804C2644;
        pObj->p1D4->draw(pos, mtx, lbl_804C2640, scale);
    }
}

/**
 * @brief Folds this frame's velocity into the tracked position and bounds
 *
 * @param pObj Object
 */
extern "C" void fn_80222D6C(Unk80222B40* pObj) {
    pObj->x += pObj->f21C + pObj->f228;
    pObj->y += pObj->f220 + pObj->f22C;
    pObj->z += pObj->f224 + pObj->f230;
    pObj->v1B8[0] += pObj->f234 + pObj->f240;
    pObj->v1B8[1] += pObj->f238 + pObj->f244;
    pObj->v1B8[2] += pObj->f23C + pObj->f248;
    pObj->v20C[0] += pObj->f24C + pObj->f258;
    pObj->v20C[1] += pObj->f250 + pObj->f25C;
    pObj->v20C[2] += pObj->f254 + pObj->f260;
}

/**
 * @brief Manager object reached through lbl_804BF768
 */
struct Unk8022Mgr {
    u8 pad00[4];    // offset 0x0
    f32 field04;    // offset 0x4
    u8 pad08[0x20]; // offset 0x8
    void* field28;  // offset 0x28
};

/**
 * @brief Advances the object's velocity and position one frame
 *
 * @param pObj Object
 */
extern "C" void fn_8022359C(Unk80222B40* pObj, s32 arg) {
    pObj->p1D0++;
    f32 rate = ((Unk8022Mgr*)lbl_804BF768)->field04;

    f32 decay = (f32)pow(lbl_804C2678, rate);
    pObj->v1B8[0] *= decay;
    pObj->v1B8[1] *= decay;
    pObj->v1B8[2] *= decay;
    pObj->v20C[0] *= lbl_804C2680;
    pObj->v20C[1] *= lbl_804C2680;
    pObj->v20C[2] *= lbl_804C2680;
    pObj->v1B8[1] += lbl_804C2684 * rate;

    f32 mag = PSVECMag((Vec*)pObj->v20C);
    if (mag > lbl_804C2614) {
        Vec norm;
        f32 inv = lbl_804C2618 / mag;
        norm.x = pObj->v20C[0] * inv;
        norm.y = pObj->v20C[1] * inv;
        norm.z = pObj->v20C[2] * inv;

        Vec cross;
        Vec velNorm;
        if (fn_801BE1A8(&velNorm, (Vec*)pObj->v1B8) != 0) {
            PSVECCrossProduct(&velNorm, &norm, &cross);
            if (fn_801BE1A8(&cross, &cross) != 0) {
                f32 velMag = PSVECMag((Vec*)pObj->v1B8);
                f32 angle = lbl_804C2688 * (mag * (rate * velMag)) / lbl_804C268C;

                if (pObj->v1B8[2] * pObj->z < lbl_804C2614) {
                    f32 t = nw4r::math::FAbs(pObj->z) / lbl_804C2690;
                    if (t > lbl_804C2618) {
                        t = lbl_804C2618;
                    }
                    f32 m = lbl_804C2618 - t;
                    angle *= m * m;
                }

                f32 yaw;
                if (cross.y >= lbl_804C2614) {
                    yaw = lbl_804C2614;
                } else {
                    yaw = lbl_804C2694;
                }
                f32 cosPart = angle * -nw4r::math::CosFIdx(lbl_804C2698 * yaw);
                f32 sinPart = angle * nw4r::math::SinFIdx(lbl_804C2698 * yaw);

                pObj->v1B8[0] += cross.x * cosPart + velNorm.x * sinPart;
                pObj->v1B8[1] += cross.y * cosPart + velNorm.y * sinPart;
                pObj->v1B8[2] += cross.z * cosPart + velNorm.z * sinPart;

                Vec cross2;
                PSVECCrossProduct(&lbl_804A4788, &velNorm, &cross2);
                if (fn_801BE1A8(&cross2, &cross2) != 0) {
                    f32 amt = pObj->f218 * (rate * -PSVECMag((Vec*)pObj->v1B8)) / lbl_804C268C;
                    pObj->v1B8[0] += cross2.x * amt;
                    pObj->v1B8[1] += cross2.y * amt;
                    pObj->v1B8[2] += cross2.z * amt;
                }
            }
        }
    }

    pObj->x += pObj->v1B8[0] * rate;
    pObj->y += pObj->v1B8[1] * rate;
    pObj->z += pObj->v1B8[2] * rate;
    pObj->f1E4 = 0;
    pObj->f224 = lbl_804C2614;
    pObj->f220 = lbl_804C2614;
    pObj->f21C = lbl_804C2614;
    pObj->f230 = lbl_804C2614;
    pObj->f22C = lbl_804C2614;
    pObj->f228 = lbl_804C2614;
    pObj->f23C = lbl_804C2614;
    pObj->f238 = lbl_804C2614;
    pObj->f234 = lbl_804C2614;
    pObj->f248 = lbl_804C2614;
    pObj->f244 = lbl_804C2614;
    pObj->f240 = lbl_804C2614;
    pObj->f254 = lbl_804C2614;
    pObj->f250 = lbl_804C2614;
    pObj->f24C = lbl_804C2614;
    pObj->f260 = lbl_804C2614;
    pObj->f25C = lbl_804C2614;
    pObj->f258 = lbl_804C2614;
    fn_80232B38(((Unk8022Mgr*)lbl_804BF768)->field28, pObj, (void*)arg);
    fn_80222D6C(pObj);

    if ((pObj->f1E4 & 0x11) != 0) {
        *(Vec*)pObj->v20C = lbl_804A4770;
    }
    if (pObj->f1E4 == 0) {
        pObj->flags |= 1;
    } else {
        pObj->flags &= 0xFFFFFFFE;
    }
}

/**
 * @brief Saves a snapshot, steps the object and restores it
 *
 * @param pObj Object
 * @param count Number of steps
 * @param pPos Output position
 * @param pVec Output velocity
 */
extern "C" void fn_802233D8(Unk80222B40* pObj, s32 count, Vec* pPos, Vec* pVec) {
    void* p = pObj->p270;
    if (p == NULL) {
        p = pObj->p26C;
    }
    memcpy(p, pObj, 0x274);

    while (--count >= 0) {
        fn_8022359C(pObj, 0);
    }

    if (pPos != NULL) {
        pPos->x = pObj->x;
        pPos->y = pObj->y;
        pPos->z = pObj->z;
    }

    if (pVec != NULL) {
        pVec->x = pObj->v1B8[0];
        pVec->y = pObj->v1B8[1];
        pVec->z = pObj->v1B8[2];
    }

    void* q = pObj->p270;
    if (q == NULL) {
        q = pObj->p26C;
    }
    memcpy(pObj, q, 0x274);
}

/**
 * @brief Sets the object's velocity and starts its fall
 *
 * @param pObj Object
 * @param pVec Velocity
 * @param pArg Argument of the fall
 */
extern "C" void fn_80224030(Unk80222B40* pObj, const Vec* pVec, void* pArg) {
    pObj->v1B8[0] = pVec->x;
    pObj->v1B8[1] = pVec->y;
    pObj->v1B8[2] = pVec->z;
    pObj->counter = 0;
    pObj->p1DC = pArg;
    pObj->p1D0 = 0;

    f32 scale = PSVECMag((Vec*)pObj->v1B8) / lbl_804C26A0;
    pObj->f1D8 = scale;

    if (scale > lbl_804C2618) {
        pObj->f1D8 = lbl_804C2618;
    } else if (scale < lbl_804C2614) {
        pObj->f1D8 = lbl_804C2614;
    }

    pObj->state = 2;
}

