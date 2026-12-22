#include <Pack/RPUtility.h>
#include <Pack/RPUtility/RPSportsUtlModelRigid.h>
#include <Pack/RPKernel.h>

#include <egg/math/eggMatrix.h>
#include <egg/math/eggVector.h>

RPSportsUtlModelRigid::RPSportsUtlModelRigid(const Param& rParam) {
    mParam = rParam;
    mSpin = EGG::Vector3f::zero;
    mInertia = 0.4f * mParam.mMass * mParam.mRadius * mParam.mRadius;

    mPos = EGG::Vector3f::zero;
    mVec1C = EGG::Vector3f::zero;
    mAxisX = EGG::Vector3f(1.0f, 0.0f, 0.0f);
    mAxisY = EGG::Vector3f(0.0f, 1.0f, 0.0f);
    mAxisZ = EGG::Vector3f(0.0f, 0.0f, 1.0f);

    mRotation.setBase(0, mAxisX);
    mRotation.setBase(1, mAxisY);
    mRotation.setBase(2, mAxisZ);
    mRotation.setTranslation(EGG::Vector3f::zero);

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            mRotationInv(i, j) = mRotation(j, i);
        }
    }
    mRotationInv.setTranslation(EGG::Vector3f::zero);

    mpUnkFC = new History;
    mpUnk100 = new History;
    mpUnk104 = new History;
}
