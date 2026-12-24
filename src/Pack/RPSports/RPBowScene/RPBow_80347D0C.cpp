#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <revolution/MTX.h>

extern "C" {
extern u8 lbl_804BF9E8;
extern u8 lbl_804BF9E9;
}

/**
 * @brief One keyframe range of the bowling lane path
 */
struct Unk803931A0Point {
    f32 mStart; // at 0x0
    f32 mEnd;   // at 0x4
};

/**
 * @brief Keyframe ranges the bowling lane models walk through
 */
struct Unk803931A0 {
    Unk803931A0Point mPoints[4]; // at 0x0
};

/**
 * @brief Destructor
 */
Unk803CA8E8::~Unk803CA8E8() {}

/**
 * @brief Sets the two models of the object
 *
 * @param pModel1 Real model
 * @param pModel2 Reflection model
 */
extern "C" void fn_803480F0(Unk803CA8E8* pObj, RPGrpModel* pModel1,
                            RPGrpModel* pModel2) {
    pObj->mpModels[0] = pModel1;
    pObj->mpModels[1] = pModel2;
}

/**
 * @brief Resets both models' animations and the keyframe cursor
 */
void Unk803CA8E8::VF_0x0C() {
    int i;

    for (i = 0; i < 2; i++) {
        mpModels[i]->GetModelAnm()->Start(RPGrpModelAnm::Anm_Chr, 0, 0.0f);
        mpModels[i]->GetModelAnm()->SetUpdateRate(RPGrpModelAnm::Anm_Chr,
                                                  0, 0.0f);
    }

    mUnk3C = 0;
    mUnk40 = 0;
    mUnk44 = -175.0f;
    mUnk48 = 0.0f;
    lbl_804BF9E8 = 0;
    lbl_804BF9E9 = 0;
}

/**
 * @brief Places the object at the specified position
 *
 * @param pObj Object
 * @param x X position
 * @param z Z position
 */
extern "C" void fn_80347FDC(Unk803CA8E8* pObj, f32 x, f32 z) {
    nw4r::math::VEC3 pos;
    pos.x = x;
    pos.y = 0.0f;
    pos.z = z;

    PSMTXIdentity(pObj->mMtx);
    PSMTXTransApply(pObj->mMtx, pObj->mMtx, pos.x, pos.y, pos.z);
}

/**
 * @brief Advances the keyframe cursor and submits the lane models
 *
 * @param pObj Scene object
 */
extern "C" void fn_80347D0C(Unk803CA8E8* pObj) {
    Unk803931A0 path = {{
        {0.0f, 0.0f},
        {0.0f, 51.0f},
        {75.0f, 250.0f},
        {250.0f, 505.0f},
    }};

    f32 frame = pObj->mUnk48;
    BOOL reached = FALSE;

    if (frame < path.mPoints[pObj->mUnk3C].mEnd) {
        pObj->mUnk48 += 1.0f;
    } else {
        pObj->mUnk48 = path.mPoints[pObj->mUnk3C].mEnd;
        reached = TRUE;
    }

    if (pObj->mUnk3C != pObj->mUnk40 && reached) {
        pObj->mUnk48 = path.mPoints[pObj->mUnk40].mStart;
        pObj->mUnk3C = pObj->mUnk40;
    }

    if (!lbl_804BF9E8) {
        if (pObj->mUnk48 < 0.1f || pObj->mUnk48 > 504.0f) {
            return;
        }
    }

    for (int i = 0; i < 2; i++) {
        pObj->mpModels[i]->GetModelAnm()->SetFrame(RPGrpModelAnm::Anm_Chr, 0,
                                                  pObj->mUnk48);
    }

    nw4r::math::MTX34 mtx = pObj->mMtx;

    if (pObj->mpModels[0]->GetScnObj() != NULL) {
        pObj->mpModels[0]->GetScnObj()->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL,
                                               &mtx);
    }

    pObj->mpModels[0]->UpdateFrame();
    pObj->mpModels[0]->Calc();

    nw4r::math::MTX34 mirrorMtx = mtx;
    mirrorMtx[1][0] *= -1.0f;
    mirrorMtx[1][1] *= -1.0f;
    mirrorMtx[1][2] *= -1.0f;
    mirrorMtx[1][3] *= -1.0f;

    if (pObj->mpModels[1]->GetScnObj() != NULL) {
        pObj->mpModels[1]->GetScnObj()->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL,
                                               &mirrorMtx);
    }

    pObj->mpModels[1]->UpdateFrame();
    pObj->mpModels[1]->Calc();
    pObj->mpModels[1]->Entry();

    f32 absX = std::fabs(pObj->mMtx[0][3]);
    if (absX < 0.1f && lbl_804BF9E9) {
        return;
    }

    pObj->mpModels[0]->Entry();
}
