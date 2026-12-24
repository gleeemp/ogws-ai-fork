#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8024DFCC.h>

#include <nw4r/math.h>

//! Vector of this unit
struct Vec3F {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

//! Twelve-byte row copied by word
struct UnkRows { // fabricated
    u32 w0; // at 0x0
    u32 w1; // at 0x4
    u32 w2; // at 0x8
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
//! Position of each scene mode, filled in by fn_8024E2E8
Vec3F lbl_804A6418[4];
extern void* lbl_804A47AC[];

extern "C" Vec3F lbl_804A63B8[6];
extern "C" Vec3F lbl_804A6400[2];

/**
 * @brief Initializes the position table of the scene modes
 */
extern "C" void fn_8024E2E8(void) {
    lbl_804A6418[0].x = -25.0f;
    lbl_804A6418[0].y = 0.0f;
    lbl_804A6418[0].z = 125.0f;
    lbl_804A6418[1].x = 25.0f;
    lbl_804A6418[1].y = 0.0f;
    lbl_804A6418[1].z = 125.0f;
    lbl_804A6418[2].x = 25.0f;
    lbl_804A6418[2].y = 0.0f;
    lbl_804A6418[2].z = 25.0f;
    lbl_804A6418[3].x = -25.0f;
    lbl_804A6418[3].y = 0.0f;
    lbl_804A6418[3].z = 25.0f;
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

    pObj->mPos.x = lbl_804A6418[flags].x;
    pObj->mPos.y = lbl_804A6418[flags].y;
    pObj->mPos.z = lbl_804A6418[flags].z;

    nw4r::math::MTX34 mtx;

    nw4r::math::MTX34RotXYZFIdx(&mtx, 0.0f, 0.7111111f * (180.0f + lbl_8038C890[flags]), 0.0f);

    fn_801BDDE0((nw4r::math::MTX33*)&pObj->mMtx20, lbl_804A47AC, &mtx);
}

/**
 * @brief Initializes the orientation and position tables of the scene modes
 */
extern "C" void fn_8024DFCC(void) {
    Vec3F v0, v1, v2, v3, v4, v5;
    v0.x = -0.945519f;
    v0.y = 0.0f;
    v0.z = -0.325568f;
    v1.x = 0.042495f;
    v1.y = 0.991445f;
    v1.z = -0.123415f;
    v2.x = 0.322783f;
    v2.y = -0.130526f;
    v2.z = -0.937429f;
    v3.x = -0.94552f;
    v3.y = 0.0f;
    v3.z = -0.325563f;
    v4.x = -0.050929f;
    v4.y = 0.987688f;
    v4.z = 0.147912f;
    v5.x = 0.321555f;
    v5.y = 0.156434f;
    v5.z = -0.933879f;
    UnkRows* pDst = (UnkRows*)&lbl_804A63B8;
    pDst[0] = *(UnkRows*)&v0;
    pDst[1] = *(UnkRows*)&v1;
    pDst[2] = *(UnkRows*)&v2;
    pDst[3] = *(UnkRows*)&v3;
    pDst[4] = *(UnkRows*)&v4;
    pDst[5] = *(UnkRows*)&v5;

    lbl_804A6400[0].x = 36.25948f;
    lbl_804A6400[0].y = 3.086317f;
    lbl_804A6400[0].z = -13.562006f;
    lbl_804A6400[1].x = 38.321556f;
    lbl_804A6400[1].y = 15.156434f;
    lbl_804A6400[1].z = -18.933878f;
}
