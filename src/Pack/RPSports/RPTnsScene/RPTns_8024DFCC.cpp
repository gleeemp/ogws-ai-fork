#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8024DFCC.h>

#include <nw4r/math.h>

//! Vector of this unit
struct Vec3F {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

// Extern Functions
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* pObj, int freeFlag);
extern "C" s32 fn_801BDDE0(void* pDst, void* pSrcMtx, nw4r::math::MTX34* pMtx);
extern "C" void fn_80218F34(void* pObj);
extern "C" s32 fn_8021CAD4(void* pObj);
extern "C" s32 fn_8021CAF8(void* pObj);

// Extern Data
extern void* lbl_803C4F80[];
const f32 lbl_8038C890[4] = {-18.0f, 18.0f, 0.0f, 0.0f};
extern Vec3F lbl_804A6418[4];
extern void* lbl_804A47AC[];
extern const f32 lbl_804C3290;
extern const f32 lbl_804C3294;
extern const f32 lbl_804C3298;
extern const f32 lbl_804C329C;
extern const f32 lbl_804C32A0;
extern const f32 lbl_804C32A4;

//! Orientation table of the scene modes
struct Unk804A63B8Entry {
    Vec3F v0; // at 0x0
    Vec3F v1; // at 0xC
    Vec3F v2; // at 0x18
    Vec3F v3; // at 0x24
    Vec3F v4; // at 0x30
    Vec3F v5; // at 0x3C
};

extern "C" Unk804A63B8Entry lbl_804A63B8;
extern "C" Vec3F lbl_804A6400[2];
extern "C" const f32 lbl_804C3230;
extern "C" const f32 lbl_804C3234;
extern "C" const f32 lbl_804C3238;
extern "C" const f32 lbl_804C323C;
extern "C" const f32 lbl_804C3240;
extern "C" const f32 lbl_804C3244;
extern "C" const f32 lbl_804C3248;
extern "C" const f32 lbl_804C324C;
extern "C" const f32 lbl_804C3250;
extern "C" const f32 lbl_804C3254;
extern "C" const f32 lbl_804C3258;
extern "C" const f32 lbl_804C325C;
extern "C" const f32 lbl_804C3260;
extern "C" const f32 lbl_804C3264;
extern "C" const f32 lbl_804C3268;
extern "C" const f32 lbl_804C326C;
extern "C" const f32 lbl_804C3270;
extern "C" const f32 lbl_804C3274;
extern "C" const f32 lbl_804C3278;
extern "C" const f32 lbl_804C327C;
extern "C" const f32 lbl_804C3280;
extern "C" const f32 lbl_804C3284;
extern "C" const f32 lbl_804C3288;

/**
 * @brief Initializes the position table of the scene modes
 */
extern "C" void fn_8024E2E8(void) {
    lbl_804A6418[0].x = lbl_804C329C;
    lbl_804A6418[0].y = lbl_804C3294;
    lbl_804A6418[0].z = lbl_804C32A0;
    lbl_804A6418[1].x = lbl_804C32A4;
    lbl_804A6418[1].y = lbl_804C3294;
    lbl_804A6418[1].z = lbl_804C32A0;
    lbl_804A6418[2].x = lbl_804C32A4;
    lbl_804A6418[2].y = lbl_804C3294;
    lbl_804A6418[2].z = lbl_804C32A4;
    lbl_804A6418[3].x = lbl_804C329C;
    lbl_804A6418[3].y = lbl_804C3294;
    lbl_804A6418[3].z = lbl_804C32A4;
}

/**
 * @brief Destructor of the object of this unit
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_8024E28C(Unk8024DFCC* pObj, int freeFlag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Constructs the object of this unit
 *
 * @param pObj Object to construct
 */
extern "C" void* fn_8024E250(Unk8024DFCC* pObj) {
    fn_80218F34(pObj);
    *(void**)pObj = lbl_803C4F80;
    return pObj;
}

/**
 * @brief Unused virtual stub of this unit
 */
extern "C" void fn_8024E24C(void) {}

/**
 * @brief Unused virtual stub of this unit
 */
extern "C" void fn_8024E248(void) {}

/**
 * @brief Places the object at the position the scene mode selects
 *
 * @param pObj Object to place
 */
extern "C" void fn_8024E180(Unk8024DFCC* pObj) {
    u32 flags = 0;

    if (fn_8021CAD4(pObj->mpSound) != 0) {
        flags |= 2;
    }

    if (fn_8021CAF8(pObj->mpSound) != 0) {
        flags |= 1;
    }

    pObj->mUnk08 = lbl_804A6418[flags].x;
    pObj->mUnk0C = lbl_804A6418[flags].y;
    pObj->mUnk10 = lbl_804A6418[flags].z;

    nw4r::math::MTX34 mtx;

    nw4r::math::MTX34RotXYZFIdx(&mtx, lbl_804C3294, lbl_804C3298 * (lbl_804C3290 + lbl_8038C890[flags]), lbl_804C3294);

    fn_801BDDE0(&pObj->mMtx, lbl_804A47AC, &mtx);
}

/**
 * @brief Initializes the orientation and position tables of the scene modes
 */
// TODO(fork): 99.67% layout/types: every instruction matches except the stack slots of the
// temporary aggregate, which MWCC lays out ascending while retail's first member sits highest
extern "C" void fn_8024DFCC(void) {
    Unk804A63B8Entry entry;
    entry.v0.x = lbl_804C3230;
    entry.v0.y = lbl_804C3234;
    entry.v0.z = lbl_804C3238;
    entry.v1.x = lbl_804C323C;
    entry.v1.y = lbl_804C3240;
    entry.v1.z = lbl_804C3244;
    entry.v2.x = lbl_804C3248;
    entry.v2.y = lbl_804C324C;
    entry.v2.z = lbl_804C3250;
    entry.v3.x = lbl_804C3254;
    entry.v3.y = lbl_804C3234;
    entry.v3.z = lbl_804C3258;
    entry.v4.x = lbl_804C325C;
    entry.v4.y = lbl_804C3260;
    entry.v4.z = lbl_804C3264;
    entry.v5.x = lbl_804C3268;
    entry.v5.y = lbl_804C326C;
    entry.v5.z = lbl_804C3270;
    lbl_804A63B8 = entry;

    lbl_804A6400[0].x = lbl_804C3274;
    lbl_804A6400[0].y = lbl_804C3278;
    lbl_804A6400[0].z = lbl_804C327C;
    lbl_804A6400[1].x = lbl_804C3280;
    lbl_804A6400[1].y = lbl_804C3284;
    lbl_804A6400[1].z = lbl_804C3288;
}
