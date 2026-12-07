#include <Pack/types_pack.h>
#include <Pack/RPSports/RPBoxScene/RPBoxBall.h>
#include <nw4r/math/math_types.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPUtility/RPUtlDohMath.h>
#include <Pack/RPUtility/RPUtlRandom.h>
#include <revolution/MTX.h>

// Extern Functions

extern "C" void fn_802F7378(void* p);
extern "C" void fn_802F74B4(void* p);
extern "C" void fn_802F8EC0(void* p);
extern "C" void fn_802F9C98(void* p);
extern "C" void fn_802F5748(void);
extern "C" void fn_802F56A4(f32 value);

// Extern Data
extern f32 lbl_804C5670;

extern "C" void* fn_802F9EC0(void* p, int freeFlag) DECOMP_DONT_INLINE;
extern "C" void fn_802F9F00(void* p) DECOMP_DONT_INLINE;
extern "C" void fn_802F9F0C(void* p) DECOMP_DONT_INLINE;
extern "C" int fn_802FAC40(void* p) DECOMP_DONT_INLINE;
extern "C" void fn_802FC7C0(void* p) DECOMP_DONT_INLINE;
extern "C" void fn_802FC7CC(void* p) DECOMP_DONT_INLINE;
extern "C" void* fn_802FC528(void* p, int freeFlag) DECOMP_DONT_INLINE;
extern "C" void fn_802FE1F8(void) DECOMP_DONT_INLINE;

extern "C" void fn_802F9F18(void* p) {
    fn_802F7378((u8*)p - 4);
}

extern "C" void fn_802F9F20(void* p) {
    fn_802F74B4((u8*)p - 4);
}

extern "C" void fn_802F9F28(void* p, int freeFlag) {
    fn_802F9EC0((u8*)p - 4, freeFlag);
}

extern "C" void fn_802F9F30(void* p) {
    fn_802F8EC0((u8*)p - 0x10);
}

extern "C" void fn_802F9F38(void* p) {
    fn_802F9F00((u8*)p - 0x10);
}

extern "C" void fn_802F9F40(void* p) {
    fn_802F9F0C((u8*)p - 0x10);
}

extern "C" void fn_802F9F48(void* p) {
    fn_802F9C98((u8*)p - 0x10);
}

/**
 * @brief Deletes an object when a non-zero flag is given
 */
#define DECOMP_DELETING_DTOR(name)                                              \
    extern "C" void* name(void* pObj, int freeFlag) {                           \
        if (pObj != NULL && freeFlag > 0) {                                     \
            ::operator delete(pObj);                                                   \
        }                                                                      \
        return pObj;                                                           \
    }

DECOMP_DELETING_DTOR(fn_802F9E00)
DECOMP_DELETING_DTOR(fn_802F9E40)
DECOMP_DELETING_DTOR(fn_802F9E80)
DECOMP_DELETING_DTOR(fn_802F9EC0)

/**
 * @brief Sets the state at 0x3C to 2
 */
extern "C" void fn_802F9F00(void* p) {
    RPBoxBallState3CView* pObj = (RPBoxBallState3CView*)p;
    pObj->mState = 2;
}

/**
 * @brief Sets the state at 0x3C to 1
 */
extern "C" void fn_802F9F0C(void* p) {
    RPBoxBallState3CView* pObj = (RPBoxBallState3CView*)p;
    pObj->mState = 1;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_802FA17C(void) {}

/**
 * @brief Does nothing
 */
extern "C" void fn_802FC524(void) {}

extern "C" void fn_802FC7D8(void* p) {
    fn_802FAC40((u8*)p - 0x10);
}

extern "C" void fn_802FC7E0(void* p) {
    fn_802FC7C0((u8*)p - 0x10);
}

extern "C" void fn_802FC7E8(void* p) {
    fn_802FC7CC((u8*)p - 0x10);
}

extern "C" void fn_802FC7F0(void* p, int freeFlag) {
    fn_802FC528((u8*)p - 0x10, freeFlag);
}

/**
 * @brief Sets the state at 0x228 to 5
 */
extern "C" void fn_802FC7C0(void* p) {
    RPBoxBallState228View* pObj = (RPBoxBallState228View*)p;
    pObj->mState = 5;
}

/**
 * @brief Sets the state at 0x228 to 1
 */
extern "C" void fn_802FC7CC(void* p) {
    RPBoxBallState228View* pObj = (RPBoxBallState228View*)p;
    pObj->mState = 1;
}

extern "C" void* fn_802FAC00(void* p, int freeFlag) {
    if (p != NULL && freeFlag > 0) {
        ::operator delete(p);
    }
    return p;
}

DECOMP_DELETING_DTOR(fn_802FC740)
DECOMP_DELETING_DTOR(fn_802FC780)
DECOMP_DELETING_DTOR(fn_802FD278)
DECOMP_DELETING_DTOR(fn_802FE3E8)
DECOMP_DELETING_DTOR(fn_802FFCA4)
DECOMP_DELETING_DTOR(fn_802FFCE4)
DECOMP_DELETING_DTOR(fn_802FFD5C)
DECOMP_DELETING_DTOR(fn_803000FC)
DECOMP_DELETING_DTOR(fn_8030013C)
DECOMP_DELETING_DTOR(fn_8030017C)

extern "C" void fn_802FD5A4(void) {
    fn_802FE1F8();
}

extern "C" void fn_802FFF8C(void) {
    fn_802F5748();
}

extern "C" void fn_802FFFD0(void) {
    fn_802F56A4(lbl_804C5670);
}

extern "C" void fn_8030000C(void) {
    fn_802F5748();
}

extern "C" void fn_803000B8(void) {
    fn_802F5748();
}

extern f32 lbl_804C557C;
extern f32 lbl_804C5580;
extern f32 lbl_804C5584;
extern f32 lbl_804C5588;
extern f32 lbl_804C558C;
extern f32 lbl_804C5628;
extern u8 lbl_803C9AFC[];

extern "C" void fn_802F573C(void* p);
extern "C" void PSMTXIdentity(Mtx m);

/**
 * @brief Returns a scaled value selected by a flag at 0x10C
 */
extern "C" f32 fn_802FD2B8(void* p) {
    RPBoxBallFlagsView* pObj = (RPBoxBallFlagsView*)p;
    return ((pObj->mFlags & 0x20) ? lbl_804C557C : lbl_804C5580) * lbl_804C5584;
}

/**
 * @brief Returns one of two constants
 */
extern "C" f32 fn_802FD2DC(void*, int flag) {
    return flag ? lbl_804C5588 : lbl_804C558C;
}

/**
 * @brief Tests whether the value at 0x110 is 6
 */
extern "C" u32 fn_802FD2F4(void* p) {
    RPBoxBallFlagsView* pObj = (RPBoxBallFlagsView*)p;
    return (pObj->mMode != 6) ? 0 : 0xFFFF;
}

/**
 * @brief Updates the flags at 0x10C
 */
extern "C" void fn_802FD4C8(void* p) {
    RPBoxBallFlagsView* pObj = (RPBoxBallFlagsView*)p;
    pObj->mFlags |= 0x40;
    pObj->mUnk10E = pObj->mUnk10E << 1;
}

/**
 * @brief Resets the timer when the object is in state 2
 */
extern "C" void fn_802FD4E4(void* p) {
    RPBoxBallFlagsView* pObj = (RPBoxBallFlagsView*)p;
    if (pObj->mState != 2) {
        return;
    }
    f32 value = lbl_804C5580;
    pObj->mUnk10E = 0;
    pObj->mUnkEC = value;
}

/**
 * @brief Initializes the members of this object
 */
extern "C" void fn_802FFD24(void* p) {
    RPBoxBallElem68* pObj = (RPBoxBallElem68*)p;
    f32 value = lbl_804C5628;
    pObj->mpUnkVtbl = lbl_803C9AFC;
    pObj->mUnk4 = -1;
    pObj->mUnkC = -1;
    pObj->mUnk8 = -1;
    pObj->mUnk0 = -1;
    pObj->mUnk14 = value;
    pObj->mUnk10 = value;
    pObj->mUnk18 = 0;
}

/**
 * @brief Constructor
 */
extern "C" void fn_802FFF58(void* p) {
    RPBoxBallUnk3C* pObj = (RPBoxBallUnk3C*)p;
    fn_802F573C(pObj);
    PSMTXIdentity(pObj->mMtx);
}

/**
 * @brief Constructor
 */
extern "C" void fn_802FFFD8(void* p) {
    RPBoxBallUnk3C* pObj = (RPBoxBallUnk3C*)p;
    fn_802F573C(pObj);
    PSMTXIdentity(pObj->mMtx);
}

extern u8 lbl_803C9B08[];
extern u8 lbl_803C9B20[];
extern u8 lbl_803C9B38[];
extern "C" void fn_802F574C(void* p, int arg);
// TODO(fork): R13 kept: no honest form keeps the bytes. `p->~T()` passes freeFlag -1
// where retail passes 0 (measured here: 100% -> 84.30%) and `delete` passes 1.
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* p, int freeFlag);

/**
 * @brief Deleting destructor
 */
extern "C" void* fn_802FC528(void* p, int freeFlag) {
    if (p != NULL) {
        if (p != NULL) {
            __dt__15RP_DEBUG_STUB_1Fv(p, 0);
        }
        if (freeFlag > 0) {
            ::operator delete(p);
        }
    }
    return p;
}

/**
 * @brief Constructor
 */
extern "C" void* fn_802FFF90(void* p) {
    RPBoxBallUnk3C* pObj = (RPBoxBallUnk3C*)p;
    fn_802F574C(pObj, 0);
    pObj->mpUnkVtbl = lbl_803C9B08;
    return pObj;
}

/**
 * @brief Constructor
 */
extern "C" void* fn_80300010(void* p) {
    RPBoxBallUnk3C* pObj = (RPBoxBallUnk3C*)p;
    fn_802F574C(pObj, 1);
    pObj->mpUnkVtbl = lbl_803C9B20;
    return pObj;
}

/**
 * @brief Constructor
 */
extern "C" void* fn_803000BC(void* p) {
    RPBoxBallUnkB4* pObj = (RPBoxBallUnkB4*)p;
    fn_802F574C(pObj, 0);
    pObj->mpUnkVtbl = lbl_803C9B38;
    return pObj;
}

extern Vec VEC3_ZERO__12RPUtlDohMath;
extern f32 lbl_804C5558;
extern f32 lbl_804C5560;
extern f32 lbl_804C5564;
extern u8 lbl_803C9A70[];

extern "C" void fn_802FA3A4(void* p, void* arg);
extern "C" void fn_802DFF60(void* p, void* arg);

/**
 * @brief Updates every active entry of the array at 0x24
 */
extern "C" void fn_802FB884(void* p, void* arg) {
    RPBoxBallArrayView* pObj = (RPBoxBallArrayView*)p;
    for (int i = 0; i < 0x80; i++) {
        RPBoxBallEntry* pEntry = pObj->mpEntries[i];
        if (pEntry->mState == 2) {
            fn_802FA3A4(pEntry, arg);
        }
    }
}

/**
 * @brief Updates every active entry of the array at 0x24
 */
extern "C" void fn_802FB8EC(void* p, void* arg) {
    RPBoxBallArrayView* pObj = (RPBoxBallArrayView*)p;
    for (int i = 0; i < 0x80; i++) {
        RPBoxBallEntry* pEntry = pObj->mpEntries[i];
        if (pEntry->mState == 2) {
            fn_802DFF60(arg, pEntry->mpUnk20);
        }
    }
}

/**
 * @brief Initializes the matrices of this object
 */
extern "C" void fn_802FCA2C(void* p) {
    RPBoxBallMtxView* pObj = (RPBoxBallMtxView*)p;
    PSMTXIdentity(pObj->mMtx68);
    PSMTXIdentity(pObj->mMtx4);
    PSMTXIdentity(pObj->mMtx34);
    f32 value = lbl_804C5558;
    pObj->mUnk0 = 0;
    pObj->mUnk64 = value;
}

/**
 * @brief Initializes vectors and angles
 */
extern "C" void fn_802FD1A4(void* p) {
    *(f32*)((u8*)p + 0x38) = VEC3_ZERO__12RPUtlDohMath.x;
    *(f32*)((u8*)p + 0x3C) = VEC3_ZERO__12RPUtlDohMath.y;
    *(f32*)((u8*)p + 0x40) = VEC3_ZERO__12RPUtlDohMath.z;
    *(f32*)((u8*)p + 0x20) = VEC3_ZERO__12RPUtlDohMath.x;
    *(f32*)((u8*)p + 0x24) = VEC3_ZERO__12RPUtlDohMath.y;
    *(f32*)((u8*)p + 0x28) = VEC3_ZERO__12RPUtlDohMath.z;
    *(f32*)((u8*)p + 0x58) = lbl_804C5564;
    *(f32*)((u8*)p + 0x44) = VEC3_ZERO__12RPUtlDohMath.x;
    *(f32*)((u8*)p + 0x48) = VEC3_ZERO__12RPUtlDohMath.y;
    *(f32*)((u8*)p + 0x4C) = VEC3_ZERO__12RPUtlDohMath.z;
    *(f32*)((u8*)p + 0x2C) = VEC3_ZERO__12RPUtlDohMath.x;
    *(f32*)((u8*)p + 0x30) = VEC3_ZERO__12RPUtlDohMath.y;
    *(f32*)((u8*)p + 0x34) = VEC3_ZERO__12RPUtlDohMath.z;
    *(f32*)((u8*)p + 0x5C) = lbl_804C5564;
    *(f32*)((u8*)p + 0x54) = lbl_804C5560;
    *(f32*)((u8*)p + 0x50) = lbl_804C5560;
}

/**
 * @brief Initializes this object
 */
extern "C" void fn_802FD228(void* p, u32 a, u32 b) {
    RPBoxBallUnk64* pObj = (RPBoxBallUnk64*)p;
    pObj->mUnk0 = a;
    pObj->mpUnk60 = lbl_803C9A70;
    pObj->mUnk4 = b;
    pObj->mUnk8.x = VEC3_ZERO__12RPUtlDohMath.x;
    pObj->mUnk8.y = VEC3_ZERO__12RPUtlDohMath.y;
    pObj->mUnk8.z = VEC3_ZERO__12RPUtlDohMath.z;
    pObj->mUnk14.x = VEC3_ZERO__12RPUtlDohMath.x;
    pObj->mUnk14.y = VEC3_ZERO__12RPUtlDohMath.y;
    pObj->mUnk14.z = VEC3_ZERO__12RPUtlDohMath.z;
}

extern "C" void __destroy_arr(void* pArray, void* pDtor, u32 elemSize, u32 count);
extern "C" void* fn_802FFCE4(void* p, int freeFlag);
extern f32 lbl_804C55B0;
extern u8 lbl_803C9AAC[];
extern u8 lbl_803C9AB8[];
extern f32 lbl_804C5674;

/**
 * @brief Array deleting destructor
 */
extern "C" void* fn_802FFD9C(void* p, int freeFlag) {
    if (p != NULL) {
        __destroy_arr((u8*)p + 0x20, (void*)fn_802FFCE4, 0x68, 2);
        if (freeFlag > 0) {
            ::operator delete(p);
        }
    }
    return p;
}

extern f32 lbl_804C5678;
extern f32 lbl_804C567C;
extern f32 lbl_803914C8[];
extern f32 lbl_804BDC30;
extern u8 lbl_804C4E08[];
// The const declaration makes MWCC hoist the first lfs into the prologue; the
// plain `extern f32` above leaves it after the r31 save (96.76%).
namespace BoxBallConst {
extern "C" const f32 lbl_804C5670;
}

/**
 * @brief Steps the angle at 0x4 and rebuilds the object's rotation matrix
 */
// TODO(fork): 99.47% registers: retail keeps cur in f1 and step in f2, this draft the other way round;
// declaring the locals in retail's FPR order fixed target (f4) and diff (f3) but not those two.
extern "C" void fn_802FFE04(void* pObj, void* pArg) {
    f32 cur;
    f32 step;
    f32 diff;
    f32 target = BoxBallConst::lbl_804C5670;

    if (*(s32*)((u8*)pArg + 0x4D4) == 9) {
        target = lbl_804C5674;
    }

    u8* p = (u8*)pObj;
    cur = *(f32*)(p + 4);
    diff = target - cur;
    step = lbl_804BDC30 * lbl_804C5678;

    if (__fabs(diff) <= step) {
        *(f32*)(p + 4) = target;
    } else {
        f32 dir = diff > lbl_804C5670 ? lbl_804C5674 : lbl_804C567C;
        *(f32*)(p + 4) = cur + step * dir;
    }

    s8 tbl = ((s8*)lbl_804C4E08)[*(u32*)((u8*)pArg + 0x148)];
    PSMTXRotRad(*(Mtx*)(p + 0xC), 'y', lbl_803914C8[1] * (f32)tbl);

    f32 angle = *(f32*)(p + 4);

    nw4r::math::QUAT qMtx;
    nw4r::math::QUAT qIdent;
    nw4r::math::QUAT qOut;

    nw4r::math::VEC3 trans(RPUtlDohMath::MTX34_IDENT.m[0][3],
                           RPUtlDohMath::MTX34_IDENT.m[1][3],
                           RPUtlDohMath::MTX34_IDENT.m[2][3]);

    nw4r::math::MTX34ToQUAT(&qIdent, &RPUtlDohMath::MTX34_IDENT);
    nw4r::math::MTX34ToQUAT(&qMtx, (nw4r::math::MTX34*)(p + 0xC));
    nw4r::math::C_QUATSlerp(&qOut, &qIdent, &qMtx, angle);
    nw4r::math::QUATToMTX34((nw4r::math::MTX34*)(p + 0xC), &qOut);

    ((nw4r::math::MTX34*)(p + 0xC))->m[0][3] = trans.x;
    ((nw4r::math::MTX34*)(p + 0xC))->m[1][3] = trans.y;
    ((nw4r::math::MTX34*)(p + 0xC))->m[2][3] = trans.z;
}
/**
 * @brief Initializes this object
 */
extern "C" void fn_80300050(void* p) {
    RPBoxBallUnkB4* pObj = (RPBoxBallUnkB4*)p;
    fn_802F573C(pObj);
    f32 b;
    f32 a;
    a = lbl_804C5670;
    b = lbl_804C5674;
    pObj->mUnk1C = a;
    pObj->mUnk18 = a;
    pObj->mUnkC = a;
    pObj->mUnk20 = a;
    pObj->mUnk14 = b;
    pObj->mUnk10 = -1;
    PSMTXIdentity(pObj->mMtx54);
    PSMTXIdentity(pObj->mMtx24);
    PSMTXIdentity(pObj->mMtx84);
}

/**
 * @brief Initializes this object
 */
extern "C" void fn_802FE3A0(void* p, u32 a) {
    RPBoxBallSubView* pObj = (RPBoxBallSubView*)p;
    f32 value = lbl_804C55B0;
    pObj->mpUnkVtbl140 = lbl_803C9AAC;
    pObj->mUnk0 = a;
    pObj->mpUnkVtbl20 = lbl_803C9AB8;
    pObj->mUnk8 = -1;
    pObj->mUnk10 = -1;
    pObj->mUnkC = -1;
    pObj->mUnk4 = -1;
    pObj->mUnk18 = value;
    pObj->mUnk14 = value;
    pObj->mUnk1C = 0;
}

extern "C" void fn_802FA478(void* p);
extern "C" void __construct_array(void* p, void* ctor, void* dtor, u32 elemSize, u32 count);
extern u8 lbl_803C9AE4[];
extern u8 lbl_803C9AF0[];

/**
 * @brief Constructor
 */
extern "C" void* fn_802FFC18(void* p) {
    f32 value = lbl_804C5628;
    *(u8**)((u8*)p + 0xF8) = lbl_803C9AE4;
    *(u8**)((u8*)p + 0x1C) = lbl_803C9AF0;
    *(u32*)((u8*)p + 0x4) = -1;
    *(u32*)((u8*)p + 0xC) = -1;
    *(u32*)((u8*)p + 0x8) = -1;
    *(u32*)((u8*)p + 0x0) = -1;
    *(f32*)((u8*)p + 0x14) = value;
    *(f32*)((u8*)p + 0x10) = value;
    *(u32*)((u8*)p + 0x18) = 0;
    __construct_array((u8*)p + 0x20, (void*)fn_802FFD24, (void*)fn_802FFCE4, 0x68, 2);
    return p;
}

/**
 * @brief Updates every entry of the array at 0x24
 */
extern "C" void fn_802FBB98(void* p) {
    RPBoxBallArrayView* pObj = (RPBoxBallArrayView*)p;
    for (int i = 0; i < 0x80; i++) {
        fn_802FA478(pObj->mpEntries[i]);
    }
}

static inline bool Check802FAC40(void* pEntry) {
    int state = *(int*)((u8*)pEntry + 0x24);
    if (state == 1 || state == 2 || *(int*)((u8*)pEntry + 0x28) == 1) {
        if (*(int*)((u8*)pEntry + 0x58) == 0) {
            return false;
        }
    }
    return true;
}

/**
 * @brief Tests every pair of entries
 *
 * @return 1 when all entries pass, 0 otherwise
 */
extern "C" int fn_802FAC40(void* p) {
    for (int i = 0; i < 0x40; i++) {
        if (!Check802FAC40(*(void**)((u8*)p + 0x24))) {
            return 0;
        }
        if (!Check802FAC40(*(void**)((u8*)p + 0x28))) {
            return 0;
        }
        p = (u8*)p + 8;
    }
    return 1;
}

extern "C" void fn_802FA180(void* p, void* pEntry);

struct UnkEntry278 {
    s16 unk0;  // at 0x0
    f32 unk4;  // at 0x4
    u8 unk8;   // at 0x8
    u8 unk9;   // at 0x9
    u8 unkA;   // at 0xA
    u8 unkB;   // at 0xB
};

static inline bool IsKeepEntry(void* p) {
    return *(s32*)((u8*)p + 0x24) == 1 || *(s32*)((u8*)p + 0x24) == 2 ||
           *(s32*)((u8*)p + 0x28) == 1;
}


/**
 * @brief Advances the two entry cursors and stores the next entries
 */
// TODO(fork): R4 kept: the typed rewrite (members of a 0x330-byte object) measured
// 98.42% at best; retail's register allocation of the parameter, i and idx is not
// reproduced, so the offset body stays until its classes are known.
extern "C" void fn_802FAD10(u8* pObj) {
    UnkEntry278* pEntry = (UnkEntry278*)(pObj + 0x278);
    for (s32 i = 0; i < 2; i++, pEntry++) {
        if (*(s16*)(pObj + i * 0xC + 0x278) != -1) {
            void* p;
            s32 idx = *(u16*)(pObj + 0x32E);

            while (IsKeepEntry(p = *(void**)(pObj + idx++ * 4 + 0x24))) {
                idx %= 0x80;
            }

            *(u8*)(pObj + i * 0xC + 0x283) = (*(u16*)(pObj + 0x18) % 2) != 0;
            fn_802FA180(*(void**)(pObj + idx * 4 + 0x20), pEntry);
            *(void**)(pObj + *(u8*)(pObj + i * 0xC + 0x282) * 4 + 0x290) =
                *(void**)(pObj + idx * 4 + 0x20);

            *(u16*)(pObj + 0x32E) = idx % 0x80;
            *(u16*)(pObj + 0x18) += 1;
        }
    }
}

extern "C" void fn_802ED3F8(void* p, s32 id, f32 value, s32 arg);
extern "C" void fn_802ED628(void* p, s32 arg);
extern "C" void
SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(
    void* pScnObj, s32 type, const void* pMtx);
extern "C" void Calc__10RPGrpModelFv(void* pModel);

extern u8* lbl_804BF958;
extern u8* lbl_804BF6B8;
extern u8 lbl_80390FE8[];
extern s32 lbl_80391228[];
extern const char* lbl_803C99D0[];
extern f32 lbl_804C54D8;
extern f32 lbl_804C54DC;
extern f32 lbl_804C550C;

struct UnkSix {
    s32 unk[6];
};

/**
 * @brief Dummy view of the ball's effect object, whose vtable pointer sits at 0xE4
 */
class IUnkBallEffect { // fabricated
public:
    u8 unk_000[0xE4]; // at 0x0
    virtual void vFn08();             // at 0x8
    virtual void vFn0C();             // at 0xC
    virtual void vFn10();             // at 0x10
    virtual void vFn14();             // at 0x14
    virtual void vFn18(Mtx* pMtx);    // at 0x18
};

//! Appends a model to the global model list
static void AppendModel(u8* pModel) {
    u8* pList = lbl_804BF6B8;
    u16 count = *(u16*)(pList + 4);
    *(u8**)(pList + 8 + count * 4) = pModel;
    *(u16*)(pList + 4) = count + 1;
}

/**
 * @brief Updates the ball's effect and models
 */
// TODO(fork): 98.94% registers: the AppendModel list insert and the SetBaseScale constant differ only in
// GPR colours and where the f32 constant load lands among the insert's loads.
extern "C" void fn_802FA478(void* pArg) {

    u8* p = (u8*)pArg;
    bool keep = *(s32*)(p + 0x24) == 1 || *(s32*)(p + 0x24) == 2 || *(s32*)(p + 0x28) == 1;

    if (keep) {
        s32 state = *(s32*)(p + 0x58);

        if (state == 0) {
            if (*(u16*)(p + 0x50) & 1) {
                f32 f3 = *(f32*)(p + 0x48);
                UnkSix ids = *(UnkSix*)lbl_80391228;
                f32 value = lbl_804C550C * (lbl_804C54DC - f3) + lbl_804C54DC * f3;

                fn_802ED3F8(*(void**)((u8*)lbl_804BF958 + 0xA4),
                            ids.unk[*(s32*)(p + 4)], value, -1);
                fn_802ED628(*(void**)((u8*)lbl_804BF958 + 0xA4), 1);

                RPSysEffect effect(lbl_803C99D0[*(s32*)(p + 4)], 0, 0);
                effect.create();
                effect.setPos(*(nw4r::math::VEC3*)(*(u8**)(p + 0x18) + 0x68));
                effect.update();

                *(s32*)(p + 0x58) = 1;
                if (*(s32*)(*(u8**)(p + 0x8) + 0x224) != 5) {
                    *(u16*)(*(u8**)(p + 0x8) + 0x16) += 1;
                }
            }
        } else if ((*(u16*)(p + 0x50) & 2) && state != 2) {
            (*(RPSysEffect**)(p + 0x1C))->fade();
            *(u8*)(p + 0x53) = 0;
            *(s32*)(p + 0x58) = 2;
        }
    }

    if (*(u16*)(p + 0x50) != 0) {
        *(u8*)(p + 0x54) = 1;
    }

    if (*(u8*)(p + 0x52) != 0) {
        Mtx mtx1;
        Mtx mtx2;
        void* pObj18 = *(void**)(p + 0x18);

        ((IUnkBallEffect*)pObj18)->vFn18(&mtx1);

        void* pScnObj = *(void**)(*(u8**)(p + 0x10) + 0x40);
        pScnObj = *(void**)((u8*)pScnObj + 8);
        if (pScnObj != NULL) {
            SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(
                pScnObj, 0, mtx1);
        }

        PSMTXIdentity(mtx2);
        mtx2[0][3] = mtx1[0][3];
        mtx2[1][3] = lbl_804C54D8;
        mtx2[2][3] = mtx1[2][3];

        Calc__10RPGrpModelFv(*(void**)(p + 0x10));
        f32 one = lbl_804C54DC;
        AppendModel(*(u8**)(p + 0x10));

        RPGrpModel* pModel = *(RPGrpModel**)(p + 0x14);
        f32 scale = ((f32*)lbl_80390FE8)[*(s32*)(p + 4) * 11 + 1];
        pModel->SetBaseScale(scale, one, scale);

        pScnObj = *(void**)(*(u8**)(p + 0x14) + 0x40);
        pScnObj = *(void**)((u8*)pScnObj + 8);
        if (pScnObj != NULL) {
            SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(
                pScnObj, 0, mtx2);
        }

        Calc__10RPGrpModelFv(*(void**)(p + 0x14));
        AppendModel(*(u8**)(p + 0x14));

        if (*(u8*)(p + 0x53) != 0) {
            RPSysEffect* pEffect = *(RPSysEffect**)(p + 0x1C);
            pEffect->create();
            pEffect->setPos(*(nw4r::math::VEC3*)(*(u8**)(p + 0x18) + 0x68));
            pEffect->update();
        }
    }}
extern u8 lbl_804C4E08[];
extern f32 lbl_804BDC30;
extern f32 lbl_804C54D8;
extern f32 lbl_804C5518;
extern f32 lbl_804C551C;
extern f32 lbl_804C5520;
extern f32 lbl_804C5524;
extern f32 lbl_804C5528;
extern f32 lbl_804C552C;
extern f32 lbl_804C5530;
extern f32 lbl_804C5534;
extern f32 lbl_804C5538;

/**
 * @brief Updates the ball's state machine, position and effect parameters
 */
extern "C" void fn_802FA794(void* pArg) {
    u8* p = (u8*)pArg;
    f32 delta = lbl_804BDC30;
    s32 newState = *(s32*)(p + 0x28);
    f32 time = *(f32*)(p + 0x34);

    *(f32*)(p + 0x38) = time;
    if (newState != -1) {
        s32 cur = *(s32*)(p + 0x24);
        if (newState != cur) {
            *(s32*)(p + 0x2C) = cur;
            *(s32*)(p + 0x24) = newState;
        }
        *(s32*)(p + 0x28) = -1;
    }

    if (*(s32*)(p + 0x24) != *(s32*)(p + 0x2C)) {
        *(s32*)(p + 0x30) = *(s32*)(p + 0x2C);
        *(f32*)(p + 0x38) = lbl_804C54D8;
        *(f32*)(p + 0x34) = lbl_804C54D8;
        *(s32*)(p + 0x3C) = 0;
    } else {
        *(f32*)(p + 0x34) = time + delta;
    }

    s32 state = *(s32*)(p + 0x24);
    *(s32*)(p + 0x2C) = state;
    f32 f31 = *(f32*)(p + 0x34);

    switch (state) {
    case 0:
        if (lbl_804C54D8 == f31) {
            (*(RPSysEffect**)(p + 0x1C))->forceKill();
        }
        break;
    case 1: {
        s8 b = ((s8*)lbl_804C4E08)[*(u8*)(p + 0x4E)];
        f32 t = ((f32*)lbl_80390FE8)[*(s32*)(p + 4) * 11 + 1];
        f32 k = lbl_804C5518 * ((f32)(-b) * t);
        u8* pB = *(u8**)(p + 0x8) + *(u8*)(p + 0x4E) * 0xC;
        nw4r::math::VEC3 pos;

        pos.x = *(f32*)(pB + 0x310) * k + *(f32*)(pB + 0x2F8);
        pos.y = *(f32*)(pB + 0x314) * k + *(f32*)(pB + 0x2FC);
        pos.z = *(f32*)(pB + 0x318) * k + *(f32*)(pB + 0x300);
        *(nw4r::math::VEC3*)(*(u8**)(p + 0x18) + 0x68) = pos;

        *(u8*)(p + 0x53) = 0;
        break;
    }
    case 2: {
        if (lbl_804C54D8 != f31) {
            break;
        }

        u8* pModel = *(u8**)(p + 0x18);
        nw4r::math::VEC3 pos;

        pos.x = lbl_804C551C *
                    (lbl_804C5520 + ((f32)*(u8*)(p + 0x4C) - lbl_804C5524)) +
                *(f32*)(lbl_80390FE8 + 0x108);
        pos.y = lbl_804C5528 *
                    (lbl_804C5520 + ((f32)*(u8*)(p + 0x4D) - lbl_804C5520)) +
                *(f32*)(lbl_80390FE8 + 0x10C);
        pos.z = *(f32*)(lbl_80390FE8 + 0x110);
        *(nw4r::math::VEC3*)(pModel + 0x68) = pos;

        PSMTXMultVec(
            *(Mtx*)(*(u8**)(lbl_804BF958 + 0x9C) + 0x418 + 0x11C),
            (Vec*)&pos, (Vec*)&pos);

        *(f32*)(pModel + 0x90) = *(f32*)(lbl_80390FE8 + 0x118);

        f32 t = *(f32*)(p + 0x48);
        f32 k = lbl_804C552C * t + (lbl_804C54DC - t);
        *(f32*)(pModel + 0x94) = *(f32*)(lbl_80390FE8 + 0x11C) * k;

        f32 r = RPUtlRandom::getF32() - lbl_804C5520;
        *(f32*)(pModel + 0x98) = lbl_804C5530 * (*(f32*)(lbl_80390FE8 + 0x120) * r);
        r = RPUtlRandom::getF32() - lbl_804C5520;
        *(f32*)(pModel + 0x9C) = lbl_804C5530 * (*(f32*)(lbl_80390FE8 + 0x124) * r);
        r = RPUtlRandom::getF32() - lbl_804C5520;
        *(f32*)(pModel + 0xA0) = lbl_804C5530 * (*(f32*)(lbl_80390FE8 + 0x128) * r);

        *(s32*)(p + 0x28) = 2;
        *(u8*)(p + 0x53) = 1;
        break;
    }
    }

    if (*(s32*)(p + 0x58) == 0) {
        if (*(f32*)(*(u8**)(p + 0x18) + 0x70) < lbl_804C5534) {
            *(s32*)(p + 0x58) = 3;
            u8* p8 = *(u8**)(p + 0x8);
            if (*(s32*)(p8 + 0x224) != 5 && *(s32*)(p8 + 0x228) != 5) {
                if (*(u16*)(p8 + 0x336) == 0) {
                    fn_802ED628(*(void**)((u8*)lbl_804BF958 + 0xA4), 0);
                }
                *(u16*)(p8 + 0x14) += 1;
                *(u16*)(p8 + 0x336) = 2;
            }
        }
    }

    if (*(s32*)(p + 0x58) != 0 && *(u8*)(p + 0x4F) != 0 && f31 >= lbl_804C5538) {
        *(s32*)(p + 0x28) = 0;
    }
}

/**
 * @brief Adds two vectors into a local vector
 *
 * @param pObj Object holding the first vector at 0x8
 * @param pHolder Object holding a vector pointer at 0x1C
 */
extern "C" void fn_803001BC(void* pObj, void*, void* pHolder) {
    nw4r::math::VEC3 v;
    RPBoxBallVecBView* pH = (RPBoxBallVecBView*)pHolder;
    RPBoxBallVecAView* pA = (RPBoxBallVecAView*)pObj;
    nw4r::math::VEC3* pB = pH->mpVec;

    nw4r::math::VEC3Add(&v, &pA->mVec, pB);
}

struct UnkEntryFD504 {
    f32 unk0;  // at 0x0
    f32 unk4;  // at 0x4
    f32 unk8;  // at 0x8
    u8 padC[8];
    f32 unk14; // at 0x14
    u8 pad18[0x20];
};

class UnkVirtualFD504 {
public:
    virtual void v0();
    virtual int v1(void* pOwner, UnkEntryFD504* pEntry, f32 f1, f32 f2);
};

struct UnkFD504 {
    u8 pad00[0x24];
    u32 unk24;
    u8 pad28[0xE4];
    u16 unk10C;
    u8 pad10E[0x2E];
    UnkVirtualFD504* unk13C;
};

extern UnkEntryFD504 lbl_80391348[];
extern f32 lbl_804C55A8;

extern "C" void fn_802FD504(UnkFD504* pObj, void*) {
    int result = 0;

    pObj->unk10C &= ~0x100;
    if (pObj->unk13C != NULL) {
        UnkEntryFD504* pEntry = &lbl_80391348[pObj->unk24];
        result = pObj->unk13C->v1(pObj, pEntry, lbl_804C55A8 * pEntry->unk4,
                                 pEntry->unk8);
        pObj->unk13C = NULL;
    }
    if (result != 0) {
        pObj->unk10C |= 0x100;
    }
}



DECL_SECTION(".sdata2") extern s8 lbl_804C5578[];
extern f32 lbl_804C55B8;

/**
 * @brief Stores one axis of a vector into one column of a matrix
 */
static inline void SetMtxAxis(nw4r::math::MTX34* pMtx,
                              const nw4r::math::VEC3* pVec, int axis) {
    if (pVec != NULL) {
        pMtx->m[0][axis] = pVec->x;
        pMtx->m[1][axis] = pVec->y;
        pMtx->m[2][axis] = pVec->z;
    }
}

/**
 * @brief Builds and normalizes a rotation matrix from the axis at 0x2C
 */
extern "C" void fn_802FDA94(void* pArg, Mtx pOut) {
    RPBoxBallRotView* p = (RPBoxBallRotView*)pArg;
    nw4r::math::VEC3 v;
    nw4r::math::MTX34 m;
    nw4r::math::MTX34* pMtxOut = (nw4r::math::MTX34*)pOut;

    v.x = p->mUnk80;
    v.y = p->mUnk90;
    v.z = p->mUnkA0;

    PSMTXRotAxisRad(m.mtx, (Vec*)&p->mAxis,
                    lbl_804C55B8 *
                        ((f32)-lbl_804C5578[p->mUnk0] * p->mUnk68));
    nw4r::math::VEC3Scale(&v, &v, (f32)lbl_804C5578[p->mUnk0]);
    nw4r::math::VEC3TransformNormal(&v, &m, &v);

    SetMtxAxis(pMtxOut, &v, 0);
    SetMtxAxis(pMtxOut, &p->mAxis, 2);

    RPUtlDohMath::MTX34Normalize(pMtxOut, pMtxOut, RPUtlDohMath::AxisOrder_ZX);
}

extern f32 lbl_804C5520;
extern "C" void fn_801C01C8(void* pA, void* pB, f32 f);

/**
 * @brief Pairs every object in state 2 with every later one
 */
extern "C" void fn_802FB7E8(RPBoxBallArrayView* p) {
    for (s32 i = 0; i < 0x80; i++) {
        if (p->mpEntries[i]->mState != 2) {
            continue;
        }

        for (s32 j = i + 1; j < 0x80; j++) {
            if (p->mpEntries[j]->mState != 2) {
                continue;
            }

            fn_801C01C8(p->mpEntries[i]->mpUnk20, p->mpEntries[j]->mpUnk20,
                        lbl_804C5520);
        }
    }
}
