#include <Pack/RPUtility.h>
#include <Pack/RPUtility/RPUtlDohGraphSun.h>

#include <Pack/RPGraphics.h>
#include <Pack/RPSystem.h>

#include <egg/gfxe.h>

// Declarations of data defined in other units
extern "C" s32 lbl_804BDC0C;
extern "C" u8 lbl_804BF615;

/**
 * @brief Interpolates between two values
 *
 * @param t Position between them
 * @param a First value
 * @param b Second value
 */
static inline f32 Lerp(f32 t, f32 a, f32 b) {
    return a * (1.0f - t) + b * t;
}

/**
 * @brief Gets the position of a value in a range, limited to 0..1
 *
 * @param x Value
 * @param min Start of the range
 * @param max End of the range
 */
static inline f32 LinearStep(f32 x, f32 min, f32 max) {
    if (x <= min) {
        return 0.0f;
    }

    if (x >= max) {
        return 1.0f;
    }

    return (x - min) / (max - min);
}

/**
 * @brief Constructor
 *
 * @param nodeNum Number of views
 */
RPUtlDohGraphSun::RPUtlDohGraphSun(s32 nodeNum)
    : mNodeNum(nodeNum), mpNodes(NULL) {
    mScreenRadius = 250.0f;
    mSampleRadius = 50.0f;
    mFlareDistance = -350.0f;
    mSunAngleMin = 0.32f;
    mFlareAngleMin = 0.4f;
    mSunAlpha = 1.0f;
    mFlareScale = 0.125f;
    mFlareScaleFar = 0.43f;
    mFlareScaleZ = 0.7f;
    mFlareScaleHidden = 1.0f;
    mBlendRate = 0.1f;
    mSunModelAlpha = 80;
    mConeScale = 1.0f;

    mpNodes = new Node[nodeNum];

    for (int i = 0; i < nodeNum; i++) {
        mpNodes[i].mpSunModel = NULL;
        mpNodes[i].mpFlareModel = NULL;
        mpNodes[i].mViewNo = -1;
    }
}

/**
 * @brief Creates the sun and lens flare models of every view
 */
void RPUtlDohGraphSun::LoadResource() {
    RPGrpHandle sun = RPGrpModelResManager::GetCurrent()->CreateData(
        RPGrpModelResManager::Type_ResFile,
        RPSysResourceManager::GetFileFromArchive(
            RPSysResourceManager::instance()->GetStaticCommonArchive(),
            "G3D/sun.brres"),
        0);
    RPGrpHandle lensfx = RPGrpModelResManager::GetCurrent()->CreateData(
        RPGrpModelResManager::Type_ResFile,
        RPSysResourceManager::GetFileFromArchive(
            RPSysResourceManager::instance()->GetStaticCommonArchive(),
            "G3D/lensfx.brres"),
        0);

    for (int i = 0; i < mNodeNum; i++) {
        mpNodes[i].mpSunModel =
            RPGrpModel::Construct(sun, "sun_model", mNodeNum, 0, 0);
        mpNodes[i].mpSunModel->CreateBoundingInfo(1);
        mpNodes[i].mpSunModel->GetModelAnm()->CreateBuffer(
            RPGrpModelAnm::Anm_TexSrt, 1);
        mpNodes[i].mpSunModel->GetModelAnm()->RegistFromResFile(
            RPGrpModelAnm::Anm_TexSrt, 0, sun, "sun_model");
        mpNodes[i].mpSunModel->GetModelAnm()->Start(RPGrpModelAnm::Anm_TexSrt,
                                                    0, 0.0f);
        mpNodes[i].mpSunModel->SetCallback(this);
        mpNodes[i].mpFlareModel =
            RPGrpModel::Construct(lensfx, "sun_lensfx", mNodeNum, 0, 0);
        mpNodes[i].mpFlareModel->CreateBoundingInfo(1);
    }
}

/**
 * @brief Resets the state of every view
 */
void RPUtlDohGraphSun::Reset() {
    mSunRadius = 0.0f;

    for (int i = 0; i < mNodeNum; i++) {
        if (mpNodes[i].mViewNo != -1) {
            mpNodes[i].mpSunModel->SetBaseScale(1.0f);
            mpNodes[i].mpSunModel->Calc();

            mSunRadius =
                mpNodes[i].mpSunModel->GetBoundingInfo()->getShapeSphere().r;

            mpNodes[i].mScreenPos.z = 0.0f;
            mpNodes[i].mScreenPos.y = 0.0f;
            mpNodes[i].mScreenPos.x = 0.0f;
            mpNodes[i].mLeft = -1000.0f;
            mpNodes[i].mRight = 1000.0f;
            mpNodes[i].mTop = -1000.0f;
            mpNodes[i].mBottom = 1000.0f;
            mpNodes[i].mVisibleRate = 1.0f;
            mpNodes[i].mCenterVisible = true;
            mpNodes[i].mGlare = 0.0f;
            mpNodes[i].mEnable = true;
        }
    }
}

/**
 * @brief Computes the projected screen radius of the sun
 *
 * @param tanFovy Tangent of the vertical field of view
 * @param sizeY Screen height
 * @param sunRadius Radius of the sun
 * @param depth View-space depth
 */
// fabricated: inline helper grouping the radius factors; registers only match with it
static inline f32 SolarRadius(f32 tanFovy, f32 sizeY, f32 sunRadius, f32 depth) {
    f32 cot = 1.0f / tanFovy;
    return 0.5f * sizeY * (sunRadius * cot) / nw4r::math::FAbs(depth);
}

/**
 * @brief Updates the models of every view
 *
 * @param rPosition World position of the sun
 */
void RPUtlDohGraphSun::Calc(const nw4r::math::VEC3& rPosition) {
    mPosition = rPosition;

    for (int i = 0; i < mNodeNum; i++) {
        Node* pNode = &mpNodes[i];

        if (pNode->mViewNo == -1 || !pNode->mEnable) {
            continue;
        }

        RPGrpView* pView = RPGrpRenderer::GetCurrent()->GetView(static_cast<u8>(pNode->mViewNo));
        RPGrpCamera* pCamera = pView->GetEnableCamera();
        RPGrpScreen* pScreen = pView->GetEnableScreen();

        nw4r::math::VEC3 viewPos;
        PSMTXMultVec(pCamera->mViewMtx, mPosition, viewPos);
        pScreen->GetViewToScreen(&pNode->mScreenPos, viewPos);
        pScreen->ConvertToCanvasLU(pNode->mScreenPos.x, pNode->mScreenPos.y,
                                   &pNode->mScreenPos.x, &pNode->mScreenPos.y);

        f32 screenX = pNode->mScreenPos.x;
        pNode->mScreenPos.x = screenX * EGG::Screen::GetWidthRatio();
        f32 screenY = pNode->mScreenPos.y;
        pNode->mScreenPos.y = screenY * EGG::Screen::GetHeightRatio();

        const EGG::Screen::DataEfb& rEfb = pScreen->GetDataEfb();
        pNode->mLeft = rEfb.vp.x;
        pNode->mTop = rEfb.vp.y;
        pNode->mRight = rEfb.vp.x + rEfb.vp.width;
        pNode->mBottom = rEfb.vp.y + rEfb.vp.height;

        nw4r::math::MTX34 sunMtx;
        PSMTXTrans(sunMtx, rPosition.x, rPosition.y, rPosition.z);

        nw4r::math::VEC3 offset(0.0f, 0.0f, mFlareDistance);
        nw4r::math::VEC3 flarePos;
        PSMTXMultVec(pCamera->mWorldMtx, offset, flarePos);

        nw4r::math::MTX34 flareMtx;
        PSMTXTrans(flareMtx, flarePos.x, flarePos.y, flarePos.z);

        nw4r::math::VEC3 dir;
        nw4r::math::VEC3Sub(&dir, &flarePos, &mPosition);
        nw4r::math::VEC3Scale(&dir, &dir, 1.0f / PSVECMag(dir));

        flareMtx._02 = dir.x;
        flareMtx._12 = dir.y;
        flareMtx._22 = dir.z;
        flareMtx._01 = pCamera->mUp.x;
        flareMtx._11 = pCamera->mUp.y;
        flareMtx._21 = pCamera->mUp.z;
        RPUtlDohMath::MTX34Normalize(&flareMtx, &flareMtx,
                                     RPUtlDohMath::AxisOrder_ZY);

        f32 angle = nw4r::math::VEC3Dot(&dir, &pCamera->mForward);

        f32 t = LinearStep(angle, mSunAngleMin, 1.0f);
        f32 alpha = mSunAlpha * (pNode->mVisibleRate * (t * (2.0f - t)));
        if (alpha > 1.0f) {
            alpha = 1.0f;
        }

        pNode->mGlare =
            pNode->mVisibleRate - (!pNode->mCenterVisible ? 0.3f : 0.0f);
        if (pNode->mGlare < 0.0f) {
            pNode->mGlare = 0.0f;
        }

        f32 radius = SolarRadius(pScreen->GetTanFovy(), pScreen->GetSize().y,
                                 mSunRadius, viewPos.z);
        if (radius > 0.0f) {
            f32 scale = mScreenRadius / radius;
            if (scale < 0.01f) {
                scale = 0.01f;
            }
            pNode->mpSunModel->SetBaseScale(scale, scale, scale);
        }

        RPGrpModelMaterial* pMaterial =
            pNode->mpSunModel->GetMaterial("_mat24");
        pMaterial->SetTevColorAlpha(RPGrpModelMaterial::ETevColor_Reg0,
                                    mSunModelAlpha);
        pMaterial->SetSyncFlags(RPGrpModelMaterial::ESyncFlag_ResMatTev);

        if (pNode->mpSunModel->GetScnObj() != NULL) {
            pNode->mpSunModel->GetScnObj()->SetMtx(
                nw4r::g3d::ScnObj::MTX_LOCAL, &sunMtx);
        }
        pNode->mpSunModel->UpdateFrame();
        pNode->mpSunModel->Calc();
        pNode->mpSunModel->Entry();

        u8 flareAlpha = 255.0f * alpha;
        for (u16 j = 0; j < pNode->mpFlareModel->GetMaterialNum(); j++) {
            RPGrpModelMaterial* pMaterial = pNode->mpFlareModel->GetMaterial(j);
            pMaterial->SetTevColorAlpha(RPGrpModelMaterial::ETevColor_Reg0,
                                        flareAlpha);
            pMaterial->SetSyncFlags(RPGrpModelMaterial::ESyncFlag_ResMatTev);
        }

        t = LinearStep(angle, mFlareAngleMin, 1.0f);
        f32 rate = Lerp(t * pNode->mVisibleRate, mFlareScaleFar, 1.0f);
        f32 scaleXY = rate * mFlareScale;
        f32 scaleZ = mFlareScaleZ * (mFlareScale * Lerp(t, mFlareScaleHidden, 1.0f));
        nw4r::math::VEC3 scale(scaleXY, scaleXY, scaleZ);
        pNode->mpFlareModel->SetBaseScale(scale);

        if (pNode->mpFlareModel->GetScnObj() != NULL) {
            pNode->mpFlareModel->GetScnObj()->SetMtx(
                nw4r::g3d::ScnObj::MTX_LOCAL, &flareMtx);
        }
        pNode->mpFlareModel->UpdateFrame();
        pNode->mpFlareModel->Calc();
        pNode->mpFlareModel->Entry();
    }
}

/**
 * @brief Shows the models in the view that is being drawn
 */
void RPUtlDohGraphSun::DrawDone() {
    if (lbl_804BDC0C == 2) {
        for (int i = 0; i < mNodeNum; i++) {
            s32 viewNo = mpNodes[i].mViewNo;
            bool visible = viewNo == lbl_804BF615 && mpNodes[i].mEnable;

            mpNodes[i].mpSunModel->SetVisible(visible);
            mpNodes[i].mpFlareModel->SetVisible(visible);
        }
    } else if (lbl_804BDC0C == 4) {
        CalcVisibleRate();
    }
}

/**
 * @brief Measures how much of the sun is visible in every view
 */
void RPUtlDohGraphSun::CalcVisibleRate() {
    for (int i = 0; i < mNodeNum; i++) {
        Node* pNode = &mpNodes[i];

        if (pNode->mViewNo == -1 || !pNode->mEnable) {
            continue;
        }

        f32 depth = pNode->mScreenPos.z;
        if (depth <= 0.0f || 1.0f <= depth) {
            pNode->mVisibleRate = 0.0f;
            continue;
        }

        f32 visible = 0.0f;
        pNode->mCenterVisible = false;
        int total = 0;

        for (int ring = 0; ring < 6; ring++) {
            f32 t = ring / 5.0f;
            int count = static_cast<int>(Lerp(t, 1.0f, 32.0f));
            f32 radius = mSampleRadius * t;

            for (int j = 0; j < count; j++) {
                f32 sin, cos;
                nw4r::math::SinCosRad(&sin, &cos,
                                      2.0f * j * 3.1415927f / count);

                f32 x = radius * cos + pNode->mScreenPos.x;
                f32 y = radius * sin + pNode->mScreenPos.y;
                bool inside = false;

                if (pNode->mLeft <= x && x <= pNode->mRight &&
                    pNode->mTop <= y && y <= pNode->mBottom) {
                    inside = true;
                    visible += 1.0f;
                }

                if (count == 1) {
                    pNode->mCenterVisible = inside;
                }
                total++;
            }
        }

        visible /= total;
        pNode->mVisibleRate = Lerp(mBlendRate, pNode->mVisibleRate, visible);
    }
}

/**
 * @brief Scales the light cone of the sun model
 *
 * @param pModel Model whose world matrices were calculated
 */
void RPUtlDohGraphSun::EditWorldMtx(RPGrpModel* pModel) {
    for (int i = 0; i < mNodeNum; i++) {
        Node* pNode = &mpNodes[i];

        if (pNode->mpSunModel == pModel) {
            nw4r::math::MTX34* pMtx =
                pModel->ReferWorldMtx(pModel->GetJointIndex("cone2"));
            f32 scale = mConeScale;

            pMtx->_00 *= scale;
            pMtx->_10 *= scale;
            pMtx->_20 *= scale;
            pMtx->_01 *= scale;
            pMtx->_11 *= scale;
            pMtx->_21 *= scale;
            pMtx->_02 *= scale;
            pMtx->_12 *= scale;
            pMtx->_22 *= scale;
        }
    }
}
