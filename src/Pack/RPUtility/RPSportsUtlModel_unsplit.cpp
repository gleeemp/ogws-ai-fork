#include <Pack/RPUtility/Unk803C1910.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <egg/math/eggVector.h>
#include <nw4r/g3d.h>

//! Smallest scale given to the model
static const f32 MIN_SCALE = 0.001f;

static inline f32 Max(f32 a, const f32& b) {
    return b > a ? b : a;
}

Unk803C1910::Unk803C1910() {
    EGG::Vector3f axes[3];
    axes[0].set(1.0f, 0.0f, 0.0f);
    axes[1].set(0.0f, 1.0f, 0.0f);
    axes[2].set(0.0f, 0.0f, 1.0f);
    mAxisX = axes[0];
    mAxisY = axes[1];
    mAxisZ = axes[2];
    mPos = EGG::Vector3f::zero;
    mVec1C = EGG::Vector3f::zero;
    mVec28 = EGG::Vector3f::zero;
    mScale = 1.0f;
    mpModel = NULL;
}

void Unk803C1910::Update() {
    nw4r::math::MTX34 mtx;
    mtx[0][0] = mAxisX.x;
    mtx[1][0] = mAxisX.y;
    mtx[2][0] = mAxisX.z;
    mtx[0][1] = mAxisY.x;
    mtx[1][1] = mAxisY.y;
    mtx[2][1] = mAxisY.z;
    mtx[0][2] = mAxisZ.x;
    mtx[1][2] = mAxisZ.y;
    mtx[2][2] = mAxisZ.z;
    mtx[0][3] = mPos.x;
    mtx[1][3] = mPos.y;
    mtx[2][3] = mPos.z;

    nw4r::g3d::ScnObj* pObj = mpModel->GetScnObj();
    if (pObj != NULL) {
        pObj->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, &mtx);
    }

    mpModel->SetBaseScale(Max(mScale, MIN_SCALE));

    mpModel->UpdateFrame();
    mpModel->Calc();
    mpModel->Entry();
}
