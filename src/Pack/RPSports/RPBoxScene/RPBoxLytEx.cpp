#include <Pack/types_pack.h>

#include <nw4r/math.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPUtility/RPUtlDohMath.h>
#include <Pack/RPUtility/RPUtlRandom.h>

// Extern Functions
// TODO(fork): mangled dtor kept: `p->~T()` passes freeFlag -1 where retail passes 0
// (fn_802F42E4 100% -> 84.30%, fn_802CB95C 100% -> 84.96%), and `delete` passes 1.
extern "C" void* __dt__15RP_DEBUG_STUB_1Fv(RP_DEBUG_STUB_1* pObj, int flag);
extern "C" void __register_global_object(void* pObj, void* pDtor, void* pNode);

// Extern Data
extern f32 lbl_804C5990;
extern f32 lbl_804C59B4;
extern f32 lbl_804C59AC;
extern f32 lbl_804C59B0;
extern f32 lbl_804C59B8;
extern f32 lbl_804C5968;
extern f32 lbl_804C5970;
extern f32 lbl_804C5978;
extern f32 lbl_804C5980;
extern f32 lbl_804C5988;
extern double lbl_804C59C0;
extern s8 lbl_804C4E08[];
extern u32 lbl_803C90AC[];
extern u32 lbl_804A9DC0[];
extern f32 lbl_804A9DCC[];

extern "C" void fn_802DE5E4();

/**
 * @brief State of the layout object reset by fn_80310FA8
 */
struct Unk80310FA8 {
    u8 pad00[0xC];              // at 0x00
    void* unk0C;                // at 0x0C
    s32 unk10, unk14, unk18, unk1C; // at 0x10
    f32 unk20, unk24;           // at 0x20
    s32 unk28;                  // at 0x28
    u8 pad2C[0x4];              // at 0x2C
    s32 unk30, unk34, unk38, unk3C; // at 0x30
    f32 unk40, unk44;           // at 0x40
    s32 unk48;                  // at 0x48
    u8 pad4C[0x3C];             // at 0x4C
    u16 unk88;                  // at 0x88
    u8 pad8A[0x2];              // at 0x8A
    f32 unk8C;                  // at 0x8C
};

/**
 * @brief Object of the functions of this unit
 */
struct Unk8030BDB8 {
    u8 pad00[0x4];     // at 0x00
    RPSysLayout* unk04; // at 0x04
};

/**
 * @brief Empty function
 */
extern "C" void fn_8030BAA0() {}

/**
 * @brief Draws the layout of the object
 *
 * @param pObj Object to draw
 */
extern "C" void fn_8030BDB8(Unk8030BDB8* pObj) {
    pObj->unk04->draw();
}

/**
 * @brief Clears the state field of the held object
 *
 * @param pObj Object to update
 */
extern "C" void fn_80310058(Unk8030BDB8* pObj) {
    *(s32*)(*(u32*)((char*)pObj + 0xC) + 4) = 0;
}

/**
 * @brief Sets the state field of the held object
 *
 * @param pObj Object to update
 */
extern "C" void fn_80310068(Unk8030BDB8* pObj) {
    *(s32*)(*(u32*)((char*)pObj + 0xC) + 4) = 3;
}

// Extern Data
namespace BsbZero {
extern "C" const f32 lbl_804C59B4;
}
extern u32 lbl_803CA148[];
extern u32 lbl_803CA160[];
extern u32 lbl_803CA154[];
extern u32 lbl_803C1900[];
extern "C" void* fn_802FFC18(void* pBlock);

//! Object initialized by fn_80311040
struct Unk80311040 {
    void* unk00; void* unk04; void* unk08; void* unk0C;
    s32 unk10, unk14, unk18, unk1C; f32 unk20, unk24; s32 unk28; void* unk2C;
    s32 unk30, unk34, unk38, unk3C; f32 unk40, unk44; s32 unk48; void* unk4C;
    u8 unk50, unk51, unk52, unk53; f32 unk54, unk58; s32 unk5C; void* unk60;
    u8 pad64[0x20]; f32 unk84; u8 pad88[0xC0]; void* unk148;
};

/**
 * @brief Initializes the layout object
 *
 * @param pObj Object to initialize
 * @param pOwner Owner object
 */
extern "C" Unk80311040* fn_80311040(Unk80311040* pObj, void* pOwner) {
    s32 minusOne = -1;
    s32 zeroInt = 0;

    pObj->unk148 = lbl_803CA148;
    pObj->unk00 = pOwner;
    pObj->unk04 = NULL;
    pObj->unk0C = NULL;
    pObj->unk2C = lbl_803CA160;
    pObj->unk14 = minusOne;
    pObj->unk1C = minusOne;
    pObj->unk18 = minusOne;
    pObj->unk10 = minusOne;
    pObj->unk24 = BsbZero::lbl_804C59B4;
    pObj->unk20 = BsbZero::lbl_804C59B4;
    pObj->unk28 = zeroInt;
    pObj->unk4C = lbl_803CA154;
    pObj->unk34 = minusOne;
    pObj->unk3C = minusOne;
    pObj->unk38 = minusOne;
    pObj->unk30 = minusOne;
    pObj->unk44 = BsbZero::lbl_804C59B4;
    pObj->unk40 = BsbZero::lbl_804C59B4;
    pObj->unk48 = zeroInt;
    pObj->unk60 = lbl_803C1900;
    pObj->unk51 = 0xFF;
    pObj->unk53 = 0xFF;
    pObj->unk52 = 0xFF;
    pObj->unk50 = 0xFF;
    pObj->unk58 = BsbZero::lbl_804C59B4;
    pObj->unk54 = BsbZero::lbl_804C59B4;
    pObj->unk5C = zeroInt;
    pObj->unk84 = BsbZero::lbl_804C59B4;

    if (*(s32*)((char*)*(void**)((char*)pOwner + 0x10) + 0x14) == 2) {
        void* pBlock = ::operator new(0xFC);
        if (pBlock != NULL) {
            pBlock = fn_802FFC18(pBlock);
        }
        pObj->unk0C = pBlock;
    }

    pObj->unk04 = (char*)pOwner + 0x24;
    pObj->unk08 = (char*)pOwner + 0x54;
    return pObj;
}

/**
 * @brief Destroys the object and frees it when requested
 *
 * @param pObj Object to destroy
 * @param size Size passed to the deleting destructor
 */
extern "C" void* fn_80311154(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Destroys the object and frees it when requested
 *
 * @param pObj Object to destroy
 * @param size Size passed to the deleting destructor
 */
extern "C" void* fn_80311194(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Destroys the object and frees it when requested
 *
 * @param pObj Object to destroy
 * @param size Size passed to the deleting destructor
 */
extern "C" void* fn_803111D4(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Allocates the buffers of the object
 *
 * @param pObj Object to set up
 */
extern "C" void fn_8030BF6C(Unk8030BDB8* pObj) {
    *(void**)((char*)pObj + 0x8) = ::operator new[](0x20);
    *(void**)((char*)pObj + 0xC) = ::operator new[](0x20);
    *(void**)((char*)pObj + 0x10) = ::operator new[](0x8);
}

/**
 * @brief Destroys the object and frees it when requested
 *
 * @param pObj Object to destroy
 * @param size Size passed to the deleting destructor
 */
extern "C" void* fn_8030BFB8(RP_DEBUG_STUB_1* pObj, int size) {
    if (pObj != NULL) {
        // The deleting destructor double checks the pointer it receives
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);
        }

        if (size > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Registers the global object of this unit
 */
/**
 * @brief Blends one 19-byte keyframe record between two others
 *
 * @param pDst Destination record
 * @param pA First record
 * @param pB Second record
 * @param t Blend factor
 */
extern "C" void fn_8030C014(u8* pDst, const u8* pA, const u8* pB, f32 t) {
    f32 s = lbl_804C5990 - t;
    pDst[0] = (u8)(t * pB[0] + s * pA[0]);
    pDst[1] = (u8)(t * pB[1] + s * pA[1]);
    pDst[2] = (u8)(t * pB[2] + s * pA[2]);
    pDst[3] = (u8)(t * pB[3] + s * pA[3]);
    pDst[4] = (u8)(t * pB[4] + s * pA[4]);
    pDst[5] = (u8)(t * pB[5] + s * pA[5]);
    pDst[6] = (u8)(t * pB[6] + s * pA[6]);
    pDst[7] = (u8)(t * pB[7] + s * pA[7]);
    pDst[8] = (u8)(t * pB[8] + s * pA[8]);
    pDst[9] = (u8)(t * pB[9] + s * pA[9]);
    pDst[10] = (u8)(t * pB[10] + s * pA[10]);
    pDst[11] = (u8)(t * pB[11] + s * pA[11]);
    pDst[12] = (u8)(t * pB[12] + s * pA[12]);
    pDst[13] = (u8)(t * pB[13] + s * pA[13]);
    pDst[14] = (u8)(t * pB[14] + s * pA[14]);
    pDst[15] = (u8)(t * pB[15] + s * pA[15]);
    pDst[16] = (u8)(t * pB[16] + s * pA[16]);
    pDst[17] = (u8)(t * pB[17] + s * pA[17]);
    pDst[18] = (u8)(t * pB[18] + s * pA[18]);
}

/**
 * @brief Per-index scale pairs of the box layout
 */
struct Unk8030C4 {
    u8 pad00[0xAC]; // at 0x00
    s32 unkAC;      // at 0xAC
    u8 padB0[0x48]; // at 0xB0
    f32 unkF8[4];   // at 0xF8
    f32 unk108[4];  // at 0x108
};

/**
 * @brief Sets the sine scale of the current index
 *
 * @param pObj Object to update
 * @param angle Angle
 */
extern "C" void fn_8030C460(Unk8030C4* pObj, f32, f32 angle) {
    f32 s = nw4r::math::SinFIdx(lbl_804C59B0 * (lbl_804C59B8 * (lbl_804C59AC * angle)));
    s = nw4r::math::SinFIdx(lbl_804C59B0 * (lbl_804C59AC * s));
    const f32* pConst = &lbl_804C5970;
    s8 v = lbl_804C4E08[pObj->unkAC];
    f32 fv = v;
    f32 a = s * pConst[0];
    f32 b = s * pConst[1];
    f32 one = lbl_804C5990;
    pObj->unk108[pObj->unkAC * 2] = fv * a;
    pObj->unk108[pObj->unkAC * 2 + 1] = b;
    pObj->unkF8[pObj->unkAC * 2 + 1] = one;
}

/**
 * @brief Sets the cosine and sine scale of the current index
 *
 * @param pObj Object to update
 * @param angle Angle
 */
extern "C" void fn_8030C530(Unk8030C4* pObj, f32, f32 angle) {
    f32 a = lbl_804C59B0 * (lbl_804C5980 * (lbl_804C59AC * angle));
    f32 c = nw4r::math::CosFIdx(a);
    const f32* pConst = &lbl_804C5978;
    s8 v = lbl_804C4E08[pObj->unkAC];
    f32 fv = v;
    pObj->unk108[pObj->unkAC * 2] = fv * (pConst[0] * c);
    pObj->unk108[pObj->unkAC * 2 + 1] = pConst[1] * nw4r::math::SinFIdx(a);
}

/**
 * @brief Sets the four scale pairs of the layout
 *
 * @param pObj Object to update
 * @param angle Angle
 */
extern "C" void fn_8030C608(Unk8030C4* pObj, f32, f32 angle) {
    f32 s = nw4r::math::SinFIdx(lbl_804C59B0 * (lbl_804C59B8 * (lbl_804C59AC * angle)));
    s = nw4r::math::SinFIdx(lbl_804C59B0 * (lbl_804C59AC * s));
    const f32* pConst = &lbl_804C5968;
    f32 b = s * pConst[1];
    f32 a = s * pConst[0];
    s8 v0 = lbl_804C4E08[0];
    s8 v1 = lbl_804C4E08[1];
    f32 f0 = v0;
    f32 f1 = v1;
    f32 one = lbl_804C5990;
    pObj->unk108[1] = b;
    pObj->unk108[0] = f0 * a;
    pObj->unkF8[0] = one;
    pObj->unkF8[1] = one;
    pObj->unk108[2] = f1 * a;
    pObj->unk108[3] = b;
    pObj->unkF8[2] = one;
    pObj->unkF8[3] = one;
}

struct Unk8030C6E8 {
    u8 pad00[0xF8];     // at 0x00
    f32 mFieldF8[2][2];  // at 0xF8
    f32 mField108[2][2]; // at 0x108
};

extern f32 lbl_804C59C8;

/**
 * @brief Randomizes the four scale pairs of the layout
 *
 * @param pObj Object to update
 */
extern "C" void fn_8030C6E8(Unk8030C6E8* pObj) {
    for (int i = 0; i < 2; i++) {
        pObj->mField108[i][0] = 0.0f;
        pObj->mField108[i][1] = 0.0f;
        f32 r = RPUtlRandom::getF32() - 0.5f;
        pObj->mFieldF8[i][0] = r > 0.0f ? lbl_804C5990 : lbl_804C59C8;
        r = RPUtlRandom::getF32() - 0.5f;
        pObj->mFieldF8[i][1] = r > 0.0f ? lbl_804C5990 : lbl_804C59C8;
    }
}

struct Unk8030C7DC {
    u8 pad00[0xD4]; // at 0x00
    f32 unkD4;      // at 0xD4
    u8 padD8[0x14]; // at 0xD8
    f32 unkEC;      // at 0xEC
    u8 padF0[0x4];  // at 0xF0
    f32 unkF4;      // at 0xF4
};

extern f32 lbl_804C5984;
extern f32 lbl_804C59CC;
extern f32 lbl_804C59D0;
extern f32 lbl_804C59D4;
extern f32 lbl_804C59A8;

/**
 * @brief Blends one scale value towards the animation of the given index
 *
 * @param pObj Object to update
 * @param index Frame index
 * @param value Value to blend
 */
extern "C" void fn_8030C7DC(Unk8030C7DC* pObj, int index, f32 value) {
    if (nw4r::math::FAbs((f32)index) > lbl_804C5984) {
        index = (int)(lbl_804C5984 *
                      ((f32)index > 0.0f ? lbl_804C5990 : lbl_804C59C8));
    }

    u8* pInner = *(u8**)(*(u8**)pObj + 0x10);
    f32 innerF = *(f32*)(*(u8**)(pInner + 0xC4) + 0xCC);
    f32 scale = lbl_804C5980 * -innerF;

    if (index >= 0) {
        f32 k = lbl_804C59CC * ((f32)index / lbl_804C5984) +
                lbl_804C59A8 * (1.0f - (f32)index / lbl_804C5984);
        if (k > 1.0f) {
            k = 1.0f;
        }

        f32 x = k * (value - scale);
        if (x < -1.0f) {
            x = -1.0f;
        } else if (x > 1.0f) {
            x = 1.0f;
        }

        pObj->unkF4 = x;
        f32 y = scale - x;
        if (y < lbl_804C59D0) {
            y = lbl_804C59D0;
        }
        pObj->unkEC = y;
        pObj->unkF4 = k;
    } else {
        f32 cur = pObj->unkD4;
        f32 d = nw4r::math::FAbs(cur - value);
        f32 t = nw4r::math::FAbs((f32)index) / lbl_804C5984;
        f32 k = 0.5f * t + lbl_804C59D4 * (1.0f - t);
        if (d < lbl_804C5980 * k) {
            pObj->unkD4 = k * -(value > 0.0f ? 1.0f : -1.0f);
        }
        fn_8030C7DC(pObj, -index, pObj->unkD4);
    }
}

struct Unk8030C9A0 {
    u8 pad00[0xD0]; // at 0x00
    f32 unkD0;      // at 0xD0
    u8 padD4[0x14]; // at 0xD4
    f32 unkE8;      // at 0xE8
    u8 padEC[0x4];  // at 0xEC
    f32 unkF0;      // at 0xF0
};

/**
 * @brief Blends one scale value of the box layout towards the given index
 *
 * @param pObj Object to update
 * @param index Frame index
 * @param value Value to blend
 */
extern "C" void fn_8030C9A0(Unk8030C9A0* pObj, int index, f32 value) {
    if (nw4r::math::FAbs((f32)index) > lbl_804C5984) {
        index = (int)(lbl_804C5984 *
                      ((f32)index > 0.0f ? lbl_804C5990 : lbl_804C59C8));
    }

    f32 member =
        *(f32*)(*(u8**)(*(u8**)(*(u8**)pObj + 0x10) + 0xC4) + 0xC4);

    if (index >= 0) {
        f32 av = nw4r::math::FAbs(value);
        f32 k = (lbl_804C59A8 * (1.0f - av) + lbl_804C59CC * av) *
                    (1.0f - (f32)index / lbl_804C5984) +
                lbl_804C59CC * ((f32)index / lbl_804C5984);
        if (k > 1.0f) {
            k = 1.0f;
        }

        f32 x = k * (value - member);
        if (x < -1.0f) {
            x = -1.0f;
        } else if (x > 1.0f) {
            x = 1.0f;
        }

        pObj->unkF0 = x;
        pObj->unkE8 = member + x;
    } else {
        f32 cur = pObj->unkD0;
        f32 d = nw4r::math::FAbs(cur - value);
        f32 t = nw4r::math::FAbs((f32)index) / lbl_804C5984;
        f32 k = 0.5f * t + lbl_804C59D4 * (1.0f - t);
        if (d < lbl_804C5980 * k) {
            f32 v = k * (cur - value > 0.0f ? 1.0f : -1.0f) + value;
            while (v > 1.0f) {
                v -= lbl_804C5980;
            }
            while (v < -1.0f) {
                v += lbl_804C5980;
            }
            pObj->unkD0 = v;
        }
        fn_8030C9A0(pObj, -index, pObj->unkD0);
    }
}

struct Unk8030CB84Entry {
    u8 pad00[0xC]; // at 0x00
    u32 unk0C;     // at 0x0C
    u8 pad10[0x4]; // at 0x10
    f32 unk14;     // at 0x14
};

struct Unk8030CB84 {
    u8* unk00;                 // at 0x00
    Unk8030CB84Entry* unk04;   // at 0x04
    u8 pad08[0xC];             // at 0x08
    s32 unk14;                 // at 0x14
    u8 pad18[0x18];            // at 0x18
    s32 unk30;                 // at 0x30
    s32 unk34;                 // at 0x34
    u8 pad38[0x30];            // at 0x38
    u8 unk68;                  // at 0x68
    u8 pad69[0x2];             // at 0x69
    u8 unk6B;                  // at 0x6B
    u8 pad6C[0x3];             // at 0x6C
    u8 unk6F;                  // at 0x6F
    u8 pad70[0x18];            // at 0x70
    u16 unk88;                 // at 0x88
    u8 pad8A[0xA];             // at 0x8A
    f32 unk94;                 // at 0x94
    u8 unk98;                  // at 0x98
    u8 unk99;                  // at 0x99
    f32 unk9C;                 // at 0x9C
    f32 unkA0;                 // at 0xA0
    f32 unkA4;                 // at 0xA4
    s32 unkA8;                 // at 0xA8
    s32 unkAC;                 // at 0xAC
    u8 padB0[0x20];            // at 0xB0
    f32 unkD0;                 // at 0xD0
    f32 unkD4;                 // at 0xD4
    u8 padD8[0x8];             // at 0xD8
    f32 unkE0;                 // at 0xE0
    f32 unkE4;                 // at 0xE4
};

extern f32 lbl_804C5998;
extern f32 lbl_804C59A0;
extern f32 lbl_804C59DC;
extern f32 lbl_804C59E0;
extern f32 lbl_804C59E4;
extern f32 lbl_804BDC30;

/**
 * @brief Updates the layout scale state
 *
 * @param pObj Object to update
 * @param zero First argument
 * @param arg Second argument
 */
extern "C" void fn_8030CB84(Unk8030CB84* pObj, f32, f32 arg) {
    if (arg == 0.0f) {
        pObj->unkA0 = lbl_804C5998;
        pObj->unkE4 = 0.0f;
        pObj->unkE0 = 0.0f;
        f32 r1 = RPUtlRandom::getF32();
        f32 r2 = RPUtlRandom::getF32();
        f32 s = r2 - 0.5f > 0.0f ? 1.0f : -1.0f;
        pObj->unk9C = s * (lbl_804C59A0 *
                           ((1.0f + lbl_804C59A8 * r1) - lbl_804C5998));
    }

    f32 cos = nw4r::math::CosFIdx(lbl_804C59B0 *
                                  (lbl_804C59AC * pObj->unkA4));
    f32 sin = nw4r::math::SinFIdx(
        lbl_804C59B0 * (lbl_804C59B8 * (lbl_804C59AC * cos)));

    f32* pTable = (f32*)lbl_804A9DCC;
    f32 f0 = nw4r::math::FAbs(sin);
    f32 u = (f0 - pTable[0]) / (pTable[3] - pTable[0]);
    f32 u2 = u * u;
    f32 u22 = u + u;
    f32 d1 = pTable[1] - pTable[4];
    f32 x = u2 - u;
    f32 a = pTable[2] * x + pTable[2];
    f32 b = u22 * x - u2;
    a = pTable[5] * x + a;
    b = b * d1 + pTable[1];
    a = a - u * pTable[2];
    f32 res = b - (f0 * a);

    pObj->unkE0 = res * pObj->unkA0;

    f32 r = RPUtlRandom::getF32();
    f32 v = pObj->unk9C *
                (lbl_804C5968 * ((1.0f + lbl_804C59A8 * r) - lbl_804C5998)) +
            pObj->unkA4;
    while (v > 1.0f) {
        v -= lbl_804C5980;
    }
    while (v < -1.0f) {
        v += lbl_804C5980;
    }
    pObj->unkA4 = v;
    pObj->unk94 = 1.0f;
}

extern "C" void fn_80311214() {
    *(u32*)((char*)lbl_804A9DCC + 0x18) = (u32)lbl_803C90AC;

    lbl_804A9DCC[0] = lbl_804C59B4;
    lbl_804A9DCC[1] = lbl_804C59B4;
    lbl_804A9DCC[2] = lbl_804C59B4;
    lbl_804A9DCC[3] = lbl_804C5990;
    lbl_804A9DCC[4] = lbl_804C5990;
    lbl_804A9DCC[5] = lbl_804C59B4;

    __register_global_object(lbl_804A9DCC, (void*)fn_802DE5E4, lbl_804A9DC0);
}

extern "C" void fn_802FFB2C(void* pBlock);
extern "C" void fn_8030FECC(void* pObj);
extern "C" int fn_802D98BC(void* pObj, int arg);

//! Object reset by fn_80310E40
struct Unk80310E40 {
    void* unk00;            // at 0x00
    u8 pad04[0x78];         // at 0x04
    f32 unk7C;              // at 0x7C
    f32 unk80;              // at 0x80
    u8 pad84[0xC];          // at 0x84
    f32 unk90;              // at 0x90
    f32 unk94;              // at 0x94
    u8 unk98;               // at 0x98
    u8 unk99;               // at 0x99
    u8 pad9A[0x2];          // at 0x9A
    f32 unk9C;              // at 0x9C
    f32 unkA0;              // at 0xA0
    f32 unkA4;              // at 0xA4
    u32 unkA8;              // at 0xA8
    u32 unkAC;              // at 0xAC
    nw4r::math::VEC2 unkB0;  // at 0xB0
    nw4r::math::VEC2 unkB8;  // at 0xB8
    nw4r::math::VEC2 unkC0;  // at 0xC0
    nw4r::math::VEC2 unkC8;  // at 0xC8
    nw4r::math::VEC2 unkD0;  // at 0xD0
    nw4r::math::VEC2 unkD8;  // at 0xD8
    nw4r::math::VEC2 unkE0;  // at 0xE0
    nw4r::math::VEC2 unkE8;  // at 0xE8
    nw4r::math::VEC2 unkF0;  // at 0xF0
    nw4r::math::VEC2 unkF8;  // at 0xF8
    nw4r::math::VEC2 unk100; // at 0x100
    nw4r::math::VEC2 unk108; // at 0x108
    nw4r::math::VEC2 unk110; // at 0x110
    nw4r::math::VEC2 unk118; // at 0x118
    nw4r::math::VEC2 unk120; // at 0x120
    nw4r::math::VEC2 unk128; // at 0x128
    nw4r::math::VEC2 unk130; // at 0x130
    nw4r::math::VEC2 unk138; // at 0x138
    nw4r::math::VEC2 unk140; // at 0x140
};

//! Three-byte entry of the animation table
struct Unk3 {
    u8 unk0; // at 0x0
    u8 unk1; // at 0x1
    u8 unk2; // at 0x2
};

//! Object reset by fn_8030FECC
struct Unk8030FECC {
    u8 pad00[0x64];  // at 0x00
    u8 unk64[0x13];  // at 0x64
    Unk3 unk77;      // at 0x77
    u8 pad7A[0xE];   // at 0x7A
    u16 unk88;       // at 0x88
    u8 pad8A[0x2];   // at 0x8A
    f32 unk8C;       // at 0x8C
};

extern Unk3 lbl_8039200C[];
extern u8 lbl_80391F98[];
extern f32 lbl_804C5A04;
extern f32 lbl_804C5A08;


/**
 * @brief Blends one keyframe record of the layout animation into the object
 *
 * @param pObj Object to update
 */
// TODO(fork): 95.05% registers: the float live ranges now match retail (v f0, t2 f2, t1 f3, t3 f4),
// but the three-byte table copy folds its address into lbzux where retail computes it and uses
// lbzx + add, one instruction more.
extern "C" void fn_8030FECC(void* pObjV) {
    Unk8030FECC* pObj = (Unk8030FECC*)pObjV;
    f32 v = pObj->unk8C;
    f32 t1 = lbl_804C5998;
    f32 t2 = lbl_804C5A04;
    f32 t3 = lbl_804C5A08;
    u16 index = pObj->unk88;
    const Unk3* pEntry = &lbl_8039200C[index];
    pObj->unk77 = *pEntry;

    if (v < t1) {
        f32 t = v <= lbl_804C59B4 ? lbl_804C59B4
              : v >= t1 ? lbl_804C5990
              : (v - lbl_804C59B4) / (t1 - lbl_804C59B4);
        fn_8030C014(pObj->unk64, lbl_80391F98, lbl_80391F98 + 0x13, t);
    } else if (v < t2) {
        f32 t = v <= t1 ? lbl_804C59B4
              : v >= t2 ? lbl_804C5990
              : (v - t1) / (t2 - t1);
        fn_8030C014(pObj->unk64, lbl_80391F98 + 0x13, lbl_80391F98 + 0x26, t);
    } else if (v < t3) {
        f32 t = v <= t2 ? lbl_804C59B4
              : v >= t3 ? lbl_804C5990
              : (v - t2) / (t3 - t2);
        fn_8030C014(pObj->unk64, lbl_80391F98 + 0x26, lbl_80391F98 + 0x39, t);
    } else if (v < lbl_804C5990) {
        f32 t = v <= t3 ? lbl_804C59B4
              : v >= lbl_804C5990 ? lbl_804C5990
              : (v - t3) / (lbl_804C5990 - t3);
        fn_8030C014(pObj->unk64, lbl_80391F98 + 0x39, lbl_80391F98 + 0x4C, t);
    } else {
        fn_8030C014(pObj->unk64, lbl_80391F98 + 0x5F, lbl_80391F98 + 0x5F,
                    lbl_804C59B4);
    }
}

//! Inner object of fn_80310078
struct Unk80310078Inner {
    f32 unk00;     // at 0x00
    u16 unk04;     // at 0x04
    u16 unk06;     // at 0x06
    u8 pad08[0x8]; // at 0x08
    u8* unk10;     // at 0x10
};

//! Animation entry of fn_80310078
struct Unk80310078Entry {
    void* unk00;    // at 0x00
    void* unk04;    // at 0x04
    u8 pad08[0x38]; // at 0x08
    f32 unk40;      // at 0x40
    f32 unk44;      // at 0x44
    u8 pad48[0x3C]; // at 0x48
    u16 unk84;      // at 0x84
    u8 pad86[0x4A]; // at 0x86
};

//! Manager of the animation entries of fn_80310078
struct Unk80310078Mgr {
    Unk80310078Entry entries[2]; // at 0x00
    u8 padD0[0x22];              // at 0xD0
    u16 unkF2;                   // at 0xF2
};

//! Float block written by fn_80310078
struct Unk80310078Floats {
    f32 unk00; // at 0x00
    f32 unk04; // at 0x04
    f32 unk08; // at 0x08
    u32 unk0C; // at 0x0C
    f32 unk18; // at 0x18
    f32 unk1C; // at 0x1C
    f32 unk20; // at 0x20
    u32 unk24; // at 0x24
};

//! Object of fn_80310078
struct Unk80310078 {
    Unk80310078Inner* unk00;  // at 0x00
    Unk80310078Floats* unk04;  // at 0x04
    u8 pad08[0x4];            // at 0x08
    Unk80310078Mgr* unk0C;     // at 0x0C
};

extern s16 lbl_804C5610;
extern s16 lbl_804C5612;
extern s16 lbl_804C5614;
extern "C" void fn_802FF6D8(void* pObj, u16 frame);

/**
 * @brief Updates the frame counters and the animation entries of the layout
 *
 * @param pObj Object to update
 */
extern "C" void fn_80310078(Unk80310078* pObj) {
    for (int i = 0; i < 2; i++) {
        Unk80310078Inner* pInner = pObj->unk00;
        u32 flags =
            *(u32*)(*(u32*)((u8*)pInner->unk10 + i * 4 + 0xE8) + 0x680);
        if (flags & 0x01000000) {
            Unk80310078Entry* pEntry = &pObj->unk0C->entries[i];
            bool b = !(pEntry->unk84 & 2) && (pEntry->unk84 & 0x10);
            if (b) {
                bool ok = pObj->unk0C->entries[0].unk00 != NULL &&
                          pObj->unk0C->entries[0].unk04 != NULL;
                if (ok) {
                    pInner->unk04 += lbl_804C5610;
                }
            }
            pObj->unk0C->entries[i].unk84 |= 0x12;
        } else if (flags & 0x02000000) {
            bool ok = pObj->unk0C->entries[0].unk00 != NULL &&
                      pObj->unk0C->entries[0].unk04 != NULL;
            if (ok) {
                pObj->unk00->unk06 += lbl_804C5614;
            }
            pObj->unk0C->unkF2 |= 1;
        }
    }

    if (fn_802D98BC(pObj->unk00->unk10, 0xD)) {
        bool ok = pObj->unk0C->entries[0].unk00 != NULL &&
                  pObj->unk0C->entries[0].unk04 != NULL;
        if (!ok) {
            pObj->unk00->unk06 += lbl_804C5612;
        }
        pObj->unk0C->unkF2 |= 1;
    }

    Unk80310078Inner* pInner = pObj->unk00;
    f32 span = (f32)(u32)(pInner->unk04 - pInner->unk06);
    pInner->unk00 = span;
    if (pInner->unk00 < lbl_804C59B4) {
        pInner->unk00 = lbl_804C59B4;
    }
    fn_802FF6D8(pObj->unk0C, (u16)pInner->unk00);

    pObj->unk04->unk00 = pObj->unk0C->entries[0].unk40;
    pObj->unk04->unk04 = pObj->unk0C->entries[0].unk44;
    pObj->unk04->unk08 = pObj->unk0C->entries[0].unk44;
    bool b0 = !(pObj->unk0C->entries[0].unk84 & 2) &&
              (pObj->unk0C->entries[0].unk84 & 0x10);
    if (b0) {
        pObj->unk04->unk0C |= 0x10;
    }

    pObj->unk04->unk18 = pObj->unk0C->entries[1].unk40;
    pObj->unk04->unk1C = pObj->unk0C->entries[1].unk44;
    pObj->unk04->unk20 = pObj->unk0C->entries[1].unk44;
    bool b1 = !(pObj->unk0C->entries[1].unk84 & 2) &&
              (pObj->unk0C->entries[1].unk84 & 0x10);
    if (b1) {
        pObj->unk04->unk24 |= 0x10;
    }
}

/**
 * @brief Resets the animation state of the layout object
 *
 * @param pObj Object to reset
 */
// TODO(fork): 93.17% registers: the copies follow retail's store order now, but retail loads the
// zero vector into f4/f3 and re-rounds it into f2/f1 (two frsp instructions we do not emit) and
// keeps the VEC2_ZERO base in r4, so pObj->unk00 is not hoisted into r4 as it is here.
extern "C" void fn_80310E40(void* pObjV) {
    Unk80310E40* pObj = (Unk80310E40*)pObjV;
    pObj->unk98 = 0;
    pObj->unkA4 = 0.0f;
    pObj->unk9C = 0.0f;
    pObj->unkA0 = 0.0f;
    pObj->unk99 = 0;
    pObj->unkC0 = RPUtlDohMath::VEC2_ZERO;
    pObj->unkB8 = pObj->unkC0;
    pObj->unkB0 = pObj->unkC0;
    pObj->unkD8 = pObj->unkC0;
    pObj->unkD0 = pObj->unkC0;
    pObj->unkC8 = pObj->unkC0;
    pObj->unkF0 = pObj->unkC0;
    pObj->unkE0 = RPUtlDohMath::VEC2_ZERO;
    pObj->unkE8 = RPUtlDohMath::VEC2_ZERO;
    pObj->unk128 = RPUtlDohMath::VEC2_ZERO;
    pObj->unk118 = RPUtlDohMath::VEC2_ZERO;
    pObj->unk108 = RPUtlDohMath::VEC2_ZERO;
    pObj->unkF8 = RPUtlDohMath::VEC2_ZERO;
    pObj->unk138 = RPUtlDohMath::VEC2_ZERO;
    pObj->unk130 = RPUtlDohMath::VEC2_ZERO;
    pObj->unk120 = RPUtlDohMath::VEC2_ZERO;
    pObj->unk110 = RPUtlDohMath::VEC2_ZERO;
    pObj->unk100 = RPUtlDohMath::VEC2_ZERO;
    pObj->unk140 = RPUtlDohMath::VEC2_ZERO;
    u16 bits = *(u16*)((char*)*(void**)((char*)pObj->unk00 + 0x10) + 0x1E);
    u32 flag = ((bits >> 6) & 1) ^ 1;
    pObj->unk80 = 0.005f;
    pObj->unk7C = 0.0f;
    pObj->unk90 = 0.0f;
    pObj->unkAC = flag != 0;
    pObj->unkA8 = flag != 0;
    pObj->unk94 = 0.0f;
    fn_8030FECC(pObj);
}

/**
 * @brief Resets the state of the layout object
 *
 * @param pObj Object to reset
 */
extern "C" void fn_80310FA8(Unk80310FA8* pObj) {
    f32 zero = lbl_804C59B4;
    s32 minusOne = -1;
    s32 zeroInt = 0;
    void* pBlock = pObj->unk0C;

    pObj->unk1C = minusOne;
    pObj->unk18 = minusOne;
    pObj->unk24 = zero;
    pObj->unk20 = zero;
    pObj->unk28 = zeroInt;
    pObj->unk14 = zeroInt;
    pObj->unk10 = zeroInt;
    pObj->unk3C = minusOne;
    pObj->unk38 = minusOne;
    pObj->unk44 = zero;
    pObj->unk40 = zero;
    pObj->unk48 = zeroInt;
    pObj->unk34 = zeroInt;
    pObj->unk30 = zeroInt;

    if (pBlock != NULL) {
        fn_802FFB2C(pBlock);
    }

    pObj->unk88 = 0;
    pObj->unk8C = lbl_804C59B4;
    fn_80310E40(pObj);
}

/**
 * @brief Animation object state set by fn_8030A6E8
 */
struct Unk8030A6E8Anm {
    u8 pad00[0x4];   // at 0x00
    u8 playMode;     // at 0x04
    u8 flags;        // at 0x05
    s16 enabled;     // at 0x06
    s16 startFrame;  // at 0x08
    s16 endFrame;    // at 0x0A
    s16 loopFrame;   // at 0x0C
    u8 pad0E[0x2];   // at 0x0E
    f32 updateRate;  // at 0x10
    f32 frame;       // at 0x14
};
/**
 * @brief Object of fn_8030A6E8
 */
struct Unk8030A6E8 {
    u8 pad00[0x4];               // at 0x00
    RPSysLayout* mpLayout;       // at 0x04
    Unk8030A6E8Anm** mppAnmObjs; // at 0x08
    nw4r::lyt::Pane** mppPanes;   // at 0x0C
    u8 pad10[0x8];               // at 0x10
    s32 unk18;                   // at 0x18
};
// sdata2 constants of this unit
extern "C" const f32 lbl_804C5910 = 1.0f;
extern "C" const double lbl_804C5918 = 4503601774854144.0;

/**
 * @brief Restarts and rebinds two animations of the layout
 *
 * @param pObj Object to update
 * @param arg Which pair of animations to bind
 */
extern "C" void fn_8030A6E8(Unk8030A6E8* pObj, int arg) {
    if (arg != 0) {
        for (int i = 0; i < 8; i++) {
            pObj->mppPanes[i]->SetAlpha(0xFF);
        }
        for (int i = 0; i < 7; i++) {
            pObj->mppPanes[i]->SetVisible(true);
        }

        pObj->mpLayout->unbindAnmObj((RPSysLytAnmObj*)pObj->mppAnmObjs[0]);
        pObj->mppAnmObjs[0]->playMode = 0;
        pObj->mppAnmObjs[0]->updateRate = lbl_804C5910;
        {
            Unk8030A6E8Anm* pAnm0 = pObj->mppAnmObjs[0];
            pAnm0->frame = (f32)pAnm0->startFrame;
            pAnm0->flags = 0;
            pAnm0->enabled = 1;
        }
        RPSysLayout::bindAnmObjToPane((RPSysLytAnmObj*)pObj->mppAnmObjs[0],
                                      pObj->mppPanes[0], true);
        Unk8030A6E8Anm** pAnmObjs = pObj->mppAnmObjs;
        pObj->unk18 = pAnmObjs[0]->endFrame - pAnmObjs[0]->startFrame;

        pObj->mpLayout->unbindAnmObj((RPSysLytAnmObj*)pAnmObjs[2]);
        pObj->mppAnmObjs[2]->playMode = 0;
        pObj->mppAnmObjs[2]->updateRate = lbl_804C5910;
        {
            Unk8030A6E8Anm* pAnm2 = pObj->mppAnmObjs[2];
            pAnm2->frame = (f32)pAnm2->startFrame;
            pAnm2->flags = 0;
            pAnm2->enabled = 1;
        }
        RPSysLayout::bindAnmObjToPane((RPSysLytAnmObj*)pObj->mppAnmObjs[2],
                                      pObj->mppPanes[1], true);
        pObj->unk18 = pObj->mppAnmObjs[2]->endFrame -
                      pObj->mppAnmObjs[2]->startFrame;
    } else {
        pObj->mpLayout->unbindAnmObj((RPSysLytAnmObj*)pObj->mppAnmObjs[1]);
        pObj->mppAnmObjs[1]->playMode = 0;
        pObj->mppAnmObjs[1]->updateRate = lbl_804C5910;
        {
            Unk8030A6E8Anm* pAnm1 = pObj->mppAnmObjs[1];
            pAnm1->frame = (f32)pAnm1->startFrame;
            pAnm1->flags = 0;
            pAnm1->enabled = 1;
        }
        RPSysLayout::bindAnmObjToPane((RPSysLytAnmObj*)pObj->mppAnmObjs[1],
                                      pObj->mppPanes[0], true);
        Unk8030A6E8Anm** pAnmObjs = pObj->mppAnmObjs;
        pObj->unk18 = pAnmObjs[1]->endFrame - pAnmObjs[1]->startFrame;

        pObj->mpLayout->unbindAnmObj((RPSysLytAnmObj*)pAnmObjs[7]);
        pObj->mppAnmObjs[7]->playMode = 0;
        pObj->mppAnmObjs[7]->updateRate = lbl_804C5910;
        {
            Unk8030A6E8Anm* pAnm7 = pObj->mppAnmObjs[7];
            pAnm7->frame = (f32)pAnm7->startFrame;
            pAnm7->flags = 0;
            pAnm7->enabled = 1;
        }
        RPSysLayout::bindAnmObjToPane((RPSysLytAnmObj*)pObj->mppAnmObjs[7],
                                      pObj->mppPanes[1], true);
        pObj->unk18 = pObj->mppAnmObjs[7]->endFrame -
                      pObj->mppAnmObjs[7]->startFrame;
    }
}

// Extern Data
extern f32 lbl_804C59DC;

//! Scale node of the box layout
struct Unk8030F8C4Node {
    u8 pad00[0xC4]; // at 0x00
    f32 unkC4;      // at 0xC4
    u8 padC8[0x4];  // at 0xC8
    f32 unkCC;      // at 0xCC
};

//! Sub-object of the animation node
struct Unk8030F8C4Sub {
    u8 pad00[0x3E0]; // at 0x00
    s32 unk3E0;      // at 0x3E0
};

//! Animation node of the box layout
struct Unk8030F8C4Anm {
    u8 pad00[0xC4];            // at 0x00
    Unk8030F8C4Node* unkC4;    // at 0xC4
    u8 padC8[0x44];            // at 0xC8
    f32 unk10C;                // at 0x10C
    u8 pad110[0x2BC];          // at 0x110
    f32 unk3CC;                // at 0x3CC
    u8 pad3D0[0x4];            // at 0x3D0
    s32 unk3D4;                // at 0x3D4
    u8 pad3D8[0x8];            // at 0x3D8
    s32 unk3E0;                // at 0x3E0
};

//! Layout object held by the box layout
struct Unk8030F8C4Layout {
    u8 pad00[0x18];         // at 0x00
    u8 unk18;               // at 0x18
    u8 pad19[0x5B];         // at 0x19
    s32 unk74;              // at 0x74
    u8 pad78[0x8];          // at 0x78
    s32 unk80;              // at 0x80
    f32 unk84;              // at 0x84
    u8 pad88[0x3C];         // at 0x88
    Unk8030F8C4Node* unkC4; // at 0xC4
    u8 padC8[0x34];         // at 0xC8
    Unk8030F8C4Anm* unkFC;  // at 0xFC
};

//! Object holding the layout object
struct Unk8030F8C4Holder {
    u8 pad00[0x10];            // at 0x00
    Unk8030F8C4Layout* mpLayout; // at 0x10
};

//! Object updated by fn_8030F8C4
struct Unk8030F8C4 {
    Unk8030F8C4Holder* mpHolder; // at 0x00
    u8 pad04[0x10];              // at 0x04
    s32 unk14;                  // at 0x14
    u8 pad18[0x39];             // at 0x18
    u8 unk51;                   // at 0x51
    u8 pad52[0x12];             // at 0x52
    u8 unk64;                   // at 0x64
    u8 unk65;                   // at 0x65
    u8 pad66;                   // at 0x66
    u8 unk67;                   // at 0x67
    u8 pad68;                   // at 0x68
    u8 unk69;                   // at 0x69
    u8 pad6A[0x2];              // at 0x6A
    u8 unk6C;                   // at 0x6C
    u8 pad6D;                   // at 0x6D
    u8 unk6E;                   // at 0x6E
    u8 pad6F;                   // at 0x6F
    u8 unk70;                   // at 0x70
    u8 unk71;                   // at 0x71
    u8 pad72;                   // at 0x72
    u8 unk73;                   // at 0x73
    u8 unk74;                   // at 0x74
    u8 pad75[0x2];              // at 0x75
    u8 unk77;                   // at 0x77
    u8 unk78;                   // at 0x78
    u8 unk79;                   // at 0x79
    u8 pad7A[0x2];              // at 0x7A
    f32 unk7C;                  // at 0x7C
    f32 unk80;                  // at 0x80
    u8 pad84[0x10];             // at 0x84
    f32 unk94;                  // at 0x94
    u8 unk98;                   // at 0x98
    u8 unk99;                   // at 0x99
    u8 pad9A[0x2];              // at 0x9A
    f32 unk9C;                  // at 0x9C
    f32 unkA0;                  // at 0xA0
    f32 unkA4;                  // at 0xA4
    u8 padA8[0x18];             // at 0xA8
    f32 unkC0;                  // at 0xC0
    f32 unkC4;                  // at 0xC4
    f32 unkC8;                  // at 0xC8
    u8 padCC[0x4];              // at 0xCC
    f32 unkD0;                  // at 0xD0
    f32 unkD4;                  // at 0xD4
    f32 unkD8;                  // at 0xD8
    f32 unkDC;                  // at 0xDC
    f32 unkE0;                  // at 0xE0
};

//! Manager of the layout objects
struct Unk804BF958B4 {
    u8 pad00[0x29]; // at 0x00
    u8 unk29;       // at 0x29
    u8 pad2A[0x1A]; // at 0x2A
    u32 unk44;      // at 0x44
};

//! Global manager of the layout objects
struct Unk804BF958Mgr {
    u8 pad00[0xB4];       // at 0x00
    Unk804BF958B4* unkB4; // at 0xB4
};
extern Unk804BF958Mgr* lbl_804BF958;

/**
 * @brief Updates the state machine of the box layout
 *
 * @param pObj Object to update
 */
extern "C" void fn_8030F8C4(Unk8030F8C4* pObj) {
    f32 f1 = pObj->mpHolder->mpLayout->unk84;

    switch (pObj->mpHolder->mpLayout->unk74) {
    case 1: {
        u32 flags = lbl_804BF958->unkB4->unk44;
        bool ok = (flags & 1) != 0 && (flags & 0x20) == 0;
        if (ok) {
        if (lbl_804C59B4 == f1 && pObj->mpHolder->mpLayout->unk80 != 2) {
            pObj->unk14 = 0;
        }

        if (lbl_804BF958->unkB4->unk29 &
            (1 << pObj->mpHolder->mpLayout->unk18)) {
            if ((f32)pObj->unk70 / lbl_804C5984 > RPUtlRandom::getF32()) {
                pObj->unk14 = 1;
            }
        }

        if (fn_802D98BC(pObj->mpHolder->mpLayout, 0xD)) {
            if ((f32)pObj->unk74 / lbl_804C5984 > RPUtlRandom::getF32()) {
                f32 t = (f32)pObj->unk71 / lbl_804C5984;
                Unk8030F8C4Node* pNode =
                    pObj->mpHolder->mpLayout->unkFC->unkC4;
                f32 a = -pNode->unkC4;
                f32 b = pObj->mpHolder->mpLayout->unkC4->unkC4;
                f32 u = nw4r::math::FAbs(a);
                f32 d = b - a;
                f32 e = lbl_804C5980 * (1.0f - t) + t;
                f32 thresh = (0.1f * (1.0f - u) + lbl_804C59A8 * u) * e;
                if (nw4r::math::FAbs(d) > thresh) {
                    pObj->unk14 = 1;
                } else {
                    pObj->unk14 = 2;
                }
            }
        } else if (fn_802D98BC(pObj->mpHolder->mpLayout->unkFC, 0x10)) {
            s32 frame = (pObj->unk77 - 0x80) * 3 / 256;
            f32 f31 = (f32)frame;
            f32 s = nw4r::math::SinFIdx(lbl_804C59B0 *
                                       (lbl_804C59AC * (lbl_804C5980 * pObj->unk7C)));

            f32 k = -s;
            if (k <= lbl_804C59B4) {
                k = lbl_804C59B4;
            } else if (k >= lbl_804C5990) {
                k = lbl_804C5990;
            } else {
                k = (k - lbl_804C59B4) / lbl_804C5990;
            }

            if (lbl_804C5980 * k > lbl_804C59B4 && f31 > lbl_804C59B4) {
                pObj->unk80 = lbl_804C5980 * (lbl_804C59DC * f31) + pObj->unk80;
            } else {
                f32 s2 = nw4r::math::SinFIdx(
                    lbl_804C59B0 *
                    (lbl_804C59AC * (lbl_804C5980 * pObj->unk7C)));

                f32 k2 = -s2;
                if (k2 <= lbl_804C59B4) {
                    k2 = lbl_804C59B4;
                } else if (k2 >= lbl_804C5990) {
                    k2 = lbl_804C5990;
                } else {
                    k2 = (k2 - lbl_804C59B4) / lbl_804C5990;
                }

                bool flag =
                    f31 < lbl_804C59B4 && lbl_804C5980 * k2 > lbl_804C59B4;
                if (flag) {
                    pObj->unk80 =
                        pObj->unk80 - lbl_804C5980 * (lbl_804C59DC * f31);
                }
            }
        } else if (pObj->mpHolder->mpLayout->unkFC->unk3CC > lbl_804C5990) {
            Unk8030F8C4Sub* pNode =
                *(Unk8030F8C4Sub**)((u8*)pObj->mpHolder->mpLayout->unkFC +
                                    pObj->mpHolder->mpLayout->unkFC->unk3D4 * 4 +
                                    0xE8);
            if (pNode->unk3E0 == 0) {
                f32 a = (f32)pObj->unk77 / lbl_804C5984;
                f32 b = (f32)pObj->unk67 / lbl_804C5984;
                if (lbl_804C5980 * ((1.0f - a) + b) != lbl_804C59B4) {
                    pObj->unk14 = 1;
                }
            }
        }

        {
            f32 r = RPUtlRandom::getF32();
            if (pObj->mpHolder->mpLayout->unkFC->unk10C <=
                (f32)pObj->unk64 / lbl_804C5984 * r) {
                f32 r2 = RPUtlRandom::getF32();
                if ((f32)pObj->unk69 / lbl_804C5984 > r2) {
                    f32 t = (f32)pObj->unk71 / lbl_804C5984;
                    Unk8030F8C4Node* pNode =
                        pObj->mpHolder->mpLayout->unkFC->unkC4;
                    f32 a = -pNode->unkC4;
                    f32 b = pObj->mpHolder->mpLayout->unkC4->unkC4;
                    f32 u = nw4r::math::FAbs(a);
                    f32 d = b - a;
                    f32 e = lbl_804C5980 * (1.0f - t) + t;
                    f32 thresh = (0.1f * (1.0f - u) + lbl_804C59A8 * u) * e;
                    if (d <= thresh) {
                        pObj->unk14 = 1;
                    }
                }
            }
        }
        } else {
            pObj->unk14 = 3;
        }
        break;
    }
    case 4:
    case 5:
    case 6:
    case 8:
        if (f1 == lbl_804C59B4) {
            pObj->unk14 = 3;
        }
        break;
    case 7:
        if (f1 == lbl_804C59B4) {
            pObj->unk14 = 0;
        }
        break;
    }
}

extern f32 lbl_804BDC30;
extern f32 lbl_804C5994;
extern f32 lbl_804C599C;
extern f32 lbl_804C59A4;
extern f32 lbl_804C59E8;
extern f32 lbl_804C59EC;
extern f32 lbl_804C59F0;

/**
 * @brief Updates the pose state of the box layout
 *
 * @param pObj Object to update
 * @param arg Animation mode
 * @param value Animation value
 */
extern "C" void fn_8030D208(Unk8030F8C4* pObj, int arg, f32 value) {
    u8 sum = pObj->unk65 + pObj->unk71;
    f32 t = (f32)pObj->unk65 / lbl_804C5984;
    f32 f31 = lbl_804C59E8 * (1.0f - t) + lbl_804C59EC * t;

    fn_8030C7DC((Unk8030C7DC*)pObj, sum,
                lbl_804C5980 *
                    -pObj->mpHolder->mpLayout->unkFC->unkC4->unkCC);

    f32 cos = nw4r::math::CosFIdx(lbl_804C59B0 *
                                 (lbl_804C59AC * pObj->unkA4));
    f32 sin = nw4r::math::SinFIdx(
        lbl_804C59B0 * (lbl_804C59B8 * (lbl_804C59AC * cos)));

    f32 res;
    if (sin > lbl_804C59B4) {
        f32* pTable = (f32*)lbl_804A9DCC;
        f32 u = (sin - pTable[0]) / (pTable[3] - pTable[0]);
        f32 u2 = u * u;
        f32 u22 = u + u;
        f32 d1 = pTable[1] - pTable[4];
        f32 x = u2 - u;
        f32 a = pTable[2] * x + pTable[2];
        f32 b = u22 * x - u2;
        a = pTable[5] * x + a;
        b = b * d1 + pTable[1];
        a = a - u * pTable[2];
        res = b - sin * a;
    } else {
        f32 ns = -sin;
        f32* pTable = (f32*)lbl_804A9DCC;
        f32 u = (ns - pTable[0]) / (pTable[3] - pTable[0]);
        f32 u2 = u * u;
        f32 u22 = u + u;
        f32 d1 = pTable[1] - pTable[4];
        f32 x = u2 - u;
        f32 a = pTable[2] * x + pTable[2];
        f32 b = u22 * x - u2;
        a = pTable[5] * x + a;
        b = b * d1 + pTable[1];
        a = a - u * pTable[2];
        res = -(b - ns * a);
    }

    pObj->unkE0 = res * pObj->unkA0;

    f32 v = pObj->unk9C * ((1.0f + lbl_804C59A8 * RPUtlRandom::getF32()) -
                          lbl_804C5998) *
                lbl_804BDC30 +
            pObj->unkA4;
    while (v > lbl_804C5990) {
        v -= lbl_804C5980;
    }
    while (v < lbl_804C59C8) {
        v += lbl_804C5980;
    }
    pObj->unkA4 = v;
    pObj->unk94 = lbl_804C5990;

    switch (arg) {
    case 0:
        if (value == lbl_804C59B4) {
            pObj->unkC8 =
                -pObj->mpHolder->mpLayout->unkFC->unkC4->unkC4;
        }
        if (pObj->mpHolder->mpLayout->unk74 == 2) {
            if ((f32)pObj->unk65 / lbl_804C5984 > RPUtlRandom::getF32()) {
                f32 sign = RPUtlRandom::getF32() - 0.5f > lbl_804C59B4
                               ? lbl_804C5990
                               : lbl_804C59C8;
                pObj->unk51 = 3;
                pObj->unkD8 =
                    lbl_804C59B8 *
                        ((f32)pObj->unk70 / lbl_804C5984 * sign) +
                    pObj->mpHolder->mpLayout->unkFC->unkC4->unkC4;
            } else {
                pObj->unk51 = 1;
            }
        } else {
            if ((f32)pObj->unk79 / lbl_804C5984 > RPUtlRandom::getF32()) {
                pObj->unk51 = 2;
            } else {
                pObj->unk51 = 1;
            }
        }
        break;
    case 1:
        if (value == lbl_804C59B4) {
            pObj->unkD0 =
                pObj->mpHolder->mpLayout->unkFC->unkC4->unkC4;
            pObj->unkD4 =
                lbl_804C5980 *
                -pObj->mpHolder->mpLayout->unkFC->unkC4->unkCC;
        }
        fn_8030C9A0((Unk8030C9A0*)pObj, -sum,
                    -pObj->mpHolder->mpLayout->unkFC->unkC4->unkC4);
        if (value >=
            f31 * ((1.0f + lbl_804C59A8 * RPUtlRandom::getF32()) -
                   lbl_804C5998)) {
            pObj->unk51 = 4;
        }
        break;
    case 2:
        fn_8030C9A0((Unk8030C9A0*)pObj, sum,
                    -pObj->mpHolder->mpLayout->unkFC->unkC4->unkC4);
        if (fn_802D98BC(pObj->mpHolder->mpLayout, 0x1B) == 0) {
            if (value >=
                f31 * ((1.0f + lbl_804C59A8 * RPUtlRandom::getF32()) -
                       lbl_804C5998)) {
                pObj->unk51 = 4;
            }
        }
        break;
    case 3:
        if (value == lbl_804C59B4) {
            f32 t1 = (f32)pObj->unk78 / lbl_804C5984;
            f32 t2 = (f32)pObj->unk65 / lbl_804C5984;
            f32 r = RPUtlRandom::getF32();
            pObj->unkA0 =
                value * (lbl_804C5994 * (value - t1) + value * t1) *
                (lbl_804C5998 * (value - t2) + lbl_804C599C * t2) *
                ((value + lbl_804C59A8 * r) - lbl_804C5998);

            f32 t3 = (f32)pObj->unk71 / lbl_804C5984;
            f32 r2 = RPUtlRandom::getF32();
            f32 r3 = RPUtlRandom::getF32();
            f32 s = r3 - 0.5f > lbl_804C59B4 ? lbl_804C5990 : lbl_804C59C8;
            f32 e = lbl_804C5998 * (value - t3) + lbl_804C599C * t3;
            pObj->unk9C =
                (s > lbl_804C59B4 ? value : lbl_804C59A0) * (value * e) *
                ((1.0f + lbl_804C59A8 * r2) - lbl_804C5998);
        }
        break;
    }

    if (nw4r::math::FAbs(
            pObj->unkC8 - -pObj->mpHolder->mpLayout->unkFC->unkC4->unkC4) <=
        lbl_804C59D4) {
        if ((f32)pObj->unk65 / lbl_804C5984 > RPUtlRandom::getF32()) {
            pObj->unk51 = 4;
        }
    }
}

extern f32 lbl_804C59FC;
extern f32 lbl_804C59E0;
extern f32 lbl_804C59E4;
extern f32 lbl_804C59F4;
extern f32 lbl_804C59F8;
extern "C" void fn_802CB9C4();
extern "C" void fn_802D0DE8();

/**
 * @brief Updates the animation state of the box layout
 *
 * @param pObj Object to update
 * @param arg Animation mode
 * @param value Animation value
 */
extern "C" void fn_8030DD08(Unk8030F8C4* pObj, int arg, f32 value) {
    if (value == lbl_804C59B4) {
        pObj->unk98 = 0;
        pObj->unk99 = -1;
        pObj->unkC0 = pObj->mpHolder->mpLayout->unkFC->unkC4->unkC4;
        pObj->unkC4 =
            lbl_804C5980 * -pObj->mpHolder->mpLayout->unkFC->unkC4->unkCC;
        pObj->unkD0 = pObj->mpHolder->mpLayout->unkFC->unkC4->unkC4;
        pObj->unkD4 =
            lbl_804C5980 * -pObj->mpHolder->mpLayout->unkFC->unkC4->unkCC;
    }

    u8 sum = pObj->unk6E + pObj->unk64;
    f32 t = (f32)pObj->unk64 / lbl_804C5984;
    f32 f30 = t * (lbl_804C5990 - pObj->mpHolder->mpLayout->unkFC->unk10C) +
              lbl_804C5990;

    if (pObj->unk98 != 0) {
        RPUtlRandom::getU32();
    }

    s32 index = (s32)((f32)sum * f30);
    fn_8030C9A0((Unk8030C9A0*)pObj, index,
                -pObj->mpHolder->mpLayout->unkFC->unkC4->unkC4);
    fn_8030C7DC((Unk8030C7DC*)pObj, -index,
                lbl_804C5980 *
                    -pObj->mpHolder->mpLayout->unkFC->unkC4->unkCC);

    switch (arg) {
    case 0:
        if (lbl_804BF958->unkB4->unk29 &
            (1 << pObj->mpHolder->mpLayout->unk18)) {
            if ((f32)pObj->unk67 / lbl_804C5984 > RPUtlRandom::getF32()) {
                if (value < lbl_804C59F0) {
                    pObj->unk51 = 2;
                }
            }
        } else {
            f32 u = (f32)pObj->unk71 / lbl_804C5984;
            f32 a = -pObj->mpHolder->mpLayout->unkFC->unkC4->unkC4;
            f32 b = pObj->mpHolder->mpLayout->unkC4->unkC4;
            f32 e = lbl_804C5980 * (1.0f - u) + u;
            f32 thresh =
                (lbl_804C5998 * (1.0f - nw4r::math::FAbs(a)) +
                 lbl_804C59A8 * nw4r::math::FAbs(a)) *
                e;
            if (nw4r::math::FAbs(b - a) <= thresh) {
                pObj->unk51 = 1;
            } else {
                pObj->unk51 = 2;
            }
        }
        break;
    case 1:
        pObj->unk98 = 0;
        break;
    case 2:
        pObj->unk51 = 3;
        break;
    case 3:
        pObj->unkD8 = lbl_804C5980 * pObj->unkD8;
        while (pObj->unkD8 > lbl_804C5990) {
            pObj->unkD8 -= lbl_804C5980;
        }
        while (pObj->unkD8 < lbl_804C59C8) {
            pObj->unkD8 += lbl_804C5980;
        }
        pObj->unkDC = lbl_804C59D4 * pObj->unkDC + pObj->unkD8;
        while (pObj->unkDC > lbl_804C5990) {
            pObj->unkDC -= lbl_804C5980;
        }
        while (pObj->unkDC < lbl_804C59C8) {
            pObj->unkDC += lbl_804C5980;
        }
        pObj->unk51 = 4;
        break;
    case 4:
        pObj->unk99 = pObj->unk98;
        fn_802CB9C4();
        if (pObj->unk98 == 0) {
            pObj->unk51 = 5;
        }
        break;
    case 5:
        pObj->unk14 = 0;
        break;
    }

    f32 x = (f32)pObj->unk98 / lbl_804C5984;
    if (x > lbl_804C5990) {
        pObj->unk51 = 5;
        return;
    }

    if ((f32)pObj->unk6C / lbl_804C5984 > RPUtlRandom::getF32()) {
        f32 s = nw4r::math::SinFIdx(
            lbl_804C59B0 * (lbl_804C59AC * (lbl_804C5980 * pObj->unk7C)));
        f32 k = -s;
        if (k <= lbl_804C59B4) {
            k = lbl_804C59B4;
        } else if (k >= lbl_804C5990) {
            k = lbl_804C5990;
        } else {
            k = (k - lbl_804C59B4) / lbl_804C5990;
        }
        if (lbl_804C5980 * k != lbl_804C59B4) {
            pObj->unk51 = 0;
            return;
        }
    }

    pObj->unk51 = 5;
}

/**
 * @brief Updates the random pose of the box layout
 *
 * @param pObj Object to update
 * @param arg Animation mode
 * @param value Animation value
 */
extern "C" void fn_8030EA60(Unk8030F8C4* pObj, int arg, f32 value) {
    f32 t = (f32)pObj->unk67 / lbl_804C5984;
    f32 f31 = lbl_804C59E8 * (1.0f - t) + lbl_804C59EC * t;
    bool flag = value >=
                f31 * ((1.0f + lbl_804C59A8 * RPUtlRandom::getF32()) -
                       lbl_804C5998);

    switch (arg) {
    case 0:
        if (value == lbl_804C59B4) {
            f32 t1 = (f32)pObj->unk65 / lbl_804C5984;
            f32 t2 = (f32)pObj->unk78 / lbl_804C5984;
            f32 r = RPUtlRandom::getF32();
            pObj->unkA0 =
                value * (lbl_804C5994 * (value - t1) + value * t1) *
                (lbl_804C5998 * (value - t2) + lbl_804C599C * t2) *
                ((value + lbl_804C59A8 * r) - lbl_804C5998);
        }
        break;
    case 1:
        if (value == lbl_804C59B4) {
            pObj->unk51 = 2;
        }
        break;
    case 2:
        pObj->unk51 = 3;
        break;
    case 3:
        if (flag) {
            pObj->unk51 = 4;
        }
        break;
    case 4:
        pObj->unk51 = 5;
        break;
    }
}
