// Behaviour-equivalent tier: advances a position pair, rebuilds the basis from the rotated
// axes and writes the orientation matrix and its transpose. The basis update falls back to
// the original axes when a rotated axis collapses, and derives a perpendicular vector when
// the cross product is degenerate. Not linked to the build.
#include <Pack/RPUtility.h>

#include <egg/geom/eggPlane.h>
#include <egg/math.h>

//! State object whose position pair, basis, orientation matrices and scales are updated
struct Unk801C5F04 {
    u8 pad00[0x10];            // at 0x00
    EGG::Vector3f mVec10;      // at 0x10
    EGG::Vector3f mVec1C;      // at 0x1C
    u8 pad28[0x34 - 0x28];     // at 0x28
    EGG::Vector3f mBasis[3];   // at 0x34
    u8 pad58[0x64 - 0x58];     // at 0x58
    f32 m64;                   // at 0x64
    f32 m68;                   // at 0x68
    f32 m6C;                   // at 0x6C
    u8 pad70[0x74 - 0x70];     // at 0x70
    f32 m74;                   // at 0x74
    f32 m78;                   // at 0x78
    u8 pad7C[0x80 - 0x7C];     // at 0x7C
    EGG::Matrix34f mMtx80;     // at 0x80
    EGG::Matrix34f mMtxB0;     // at 0xB0
    EGG::Vector3f mVecE0;      // at 0xE0
    u8 padEC[0xF0 - 0xEC];     // at 0xEC
    f32 mVecF0[3];             // at 0xF0
};

extern "C" const f32 lbl_804C1B88;

extern "C" void fn_801C3250(nw4r::math::VEC3* pOut, const nw4r::math::MTX34* pMtx,
                            const nw4r::math::VEC3* pVec);

extern "C" void fn_801C5F04(Unk801C5F04* pSelf) {
    EGG::Vector3f axis;
    EGG::Vector3f newBasis2;
    EGG::Vector3f newBasis1;
    EGG::Vector3f newBasis0;

    f32 lenSq = pSelf->mVec1C.y * pSelf->mVec1C.y;
    lenSq = pSelf->mVec1C.x * pSelf->mVec1C.x + lenSq;
    lenSq = pSelf->mVec1C.z * pSelf->mVec1C.z + lenSq;

    pSelf->mVecF0[0] = pSelf->mVec10.x;
    pSelf->mVecF0[1] = pSelf->mVec10.y;
    pSelf->mVecF0[2] = pSelf->mVec10.z;

    f32 len1C = EGG::Math<f32>::sqrt(lenSq);

    if (len1C > pSelf->m74) {
        // keep the current vectors
    } else {
        f32 lenE0Sq = pSelf->mVecE0.y * pSelf->mVecE0.y;
        lenE0Sq = pSelf->mVecE0.x * pSelf->mVecE0.x + lenE0Sq;
        lenE0Sq = pSelf->mVecE0.z * pSelf->mVecE0.z + lenE0Sq;
        f32 lenE0 = EGG::Math<f32>::sqrt(lenE0Sq);
        f32 limit = pSelf->m74 / pSelf->m64;

        if (!(lenE0 > limit)) {
            pSelf->mVec1C = EGG::Vector3f::zero;
            pSelf->mVecE0 = EGG::Vector3f::zero;
        }
    }

    EGG::Vector3f vecA = pSelf->mVec1C * pSelf->m78;
    pSelf->mVec1C.x -= vecA.x;
    pSelf->mVec1C.y -= vecA.y;
    pSelf->mVec1C.z -= vecA.z;

    EGG::Vector3f vecB = pSelf->mVecE0 * pSelf->m78;
    pSelf->mVecE0.x -= vecB.x;
    pSelf->mVecE0.y -= vecB.y;
    pSelf->mVecE0.z -= vecB.z;
    pSelf->mVec1C.y -= pSelf->m68;
    pSelf->mVec10.x += pSelf->mVec1C.x;
    pSelf->mVec10.y += pSelf->mVec1C.y;
    pSelf->mVec10.z += pSelf->mVec1C.z;

    EGG::Matrix34f mtx;
    mtx(0, 0) = pSelf->mBasis[2].x;
    mtx(1, 0) = pSelf->mBasis[2].y;
    mtx(2, 0) = pSelf->mBasis[2].z;
    mtx(0, 1) = pSelf->mBasis[1].x;
    mtx(1, 1) = pSelf->mBasis[1].y;
    mtx(2, 1) = pSelf->mBasis[1].z;
    mtx(0, 2) = pSelf->mBasis[0].x;
    mtx(1, 2) = pSelf->mBasis[0].y;
    mtx(2, 2) = pSelf->mBasis[0].z;

    fn_801C3250(&axis, &mtx, &pSelf->mVecE0);
    f32 angle = axis.normalise();

    if (angle > lbl_804C1B88) {
        EGG::Matrix34f rot;
        rot.setAxisRotation(axis, angle);

        EGG::Vector3f temp2;
        fn_801C3250(&temp2, &rot, &pSelf->mBasis[2]);
        newBasis2 = temp2;

        EGG::Vector3f temp1;
        fn_801C3250(&temp1, &rot, &pSelf->mBasis[1]);
        newBasis1 = temp1;

        EGG::Vector3f temp0;
        fn_801C3250(&temp0, &rot, &pSelf->mBasis[0]);
        newBasis0 = temp0;

        newBasis0.normalise();
        if (newBasis0.squaredLength() <= lbl_804C1B88) {
            newBasis0 = pSelf->mBasis[0];
        }

        newBasis1.normalise();
        if (newBasis1.squaredLength() <= lbl_804C1B88) {
            newBasis1 = pSelf->mBasis[1];
        }

        EGG::Vector3f cross = newBasis1.cross(newBasis0);
        newBasis2 = cross;
        newBasis2.normalise();
        if (newBasis2.squaredLength() <= lbl_804C1B88) {
            EGG::Vector3f perp;
            perp.x = -newBasis0.z;
            perp.y = 0.0f;
            perp.z = newBasis0.x;
            perp.normalise();
            newBasis1 = newBasis0.cross(perp);
            newBasis2 = newBasis1.cross(newBasis0);
            newBasis2.normalise();
        } else {
            newBasis1 = newBasis0.cross(newBasis2);
        }

        pSelf->mBasis[2] = newBasis2;
        pSelf->mBasis[1] = newBasis1;
        pSelf->mBasis[0] = newBasis0;
    }

    pSelf->mMtx80(0, 0) = pSelf->mBasis[2].x;
    pSelf->mMtx80(1, 0) = pSelf->mBasis[2].y;
    pSelf->mMtx80(2, 0) = pSelf->mBasis[2].z;
    pSelf->mMtx80(0, 1) = pSelf->mBasis[1].x;
    pSelf->mMtx80(1, 1) = pSelf->mBasis[1].y;
    pSelf->mMtx80(2, 1) = pSelf->mBasis[1].z;
    pSelf->mMtx80(0, 2) = pSelf->mBasis[0].x;
    pSelf->mMtx80(1, 2) = pSelf->mBasis[0].y;
    pSelf->mMtx80(2, 2) = pSelf->mBasis[0].z;
    pSelf->mMtx80(0, 3) = EGG::Vector3f::zero.x;
    pSelf->mMtx80(1, 3) = EGG::Vector3f::zero.y;
    pSelf->mMtx80(2, 3) = EGG::Vector3f::zero.z;

    pSelf->mMtxB0(0, 0) = pSelf->mBasis[2].x;
    pSelf->mMtxB0(0, 1) = pSelf->mBasis[2].y;
    pSelf->mMtxB0(0, 2) = pSelf->mBasis[2].z;
    pSelf->mMtxB0(1, 0) = pSelf->mBasis[1].x;
    pSelf->mMtxB0(1, 1) = pSelf->mBasis[1].y;
    pSelf->mMtxB0(1, 2) = pSelf->mBasis[1].z;
    pSelf->mMtxB0(2, 0) = pSelf->mBasis[0].x;
    pSelf->mMtxB0(2, 1) = pSelf->mBasis[0].y;
    pSelf->mMtxB0(2, 2) = pSelf->mBasis[0].z;
    pSelf->mMtxB0(0, 3) = EGG::Vector3f::zero.x;
    pSelf->mMtxB0(1, 3) = EGG::Vector3f::zero.y;
    pSelf->mMtxB0(2, 3) = EGG::Vector3f::zero.z;
}
