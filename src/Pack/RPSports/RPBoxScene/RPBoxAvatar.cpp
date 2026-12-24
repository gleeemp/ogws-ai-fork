#include <Pack/RPSports/RPBoxScene/RPBoxCurve.h>

#include <Pack/types_pack.h>

#include <egg/gfxe/eggScreen.h>

#include <Pack/RPGraphics/RPGrpCaptureTexture.h>

#include <Pack/RPGraphics/RPGrpModel.h>

#include <Pack/RPGraphics/RPGrpModelAnm.h>

#include <Pack/RPGraphics/RPGrpTexture.h>

#include <nw4r/math.h>

#include <Pack/RPUtility/RPUtlRandom.h>

#include <Pack/RPGraphics/RPGrpRenderer.h>

#include <egg/gfxe/eggDrawGX.h>

#include <egg/gfxe/eggStateGX.h>

#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>

#include <Pack/RPKernel/RPSysKokeshiIcon.h>

#include <Pack/RPKernel/RPSysKokeshiLocation.h>

#include <Pack/RPKernel/RPSysMiddleDB.h>

#include <Pack/RPKernel/RPSysMiddleDBGenInfo.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

#include <Pack/RPSports/RPBoxScene/RPBoxAvatar.h>

#include <Pack/RPSports/RPBoxScene/RPBoxBall.h>

#include <Pack/RPSports/RPBoxScene/RPBoxScene.h>

#include <Pack/RPGraphics/RPGrpDrawPathDOF.h>

#include <Pack/RPGraphics/RPGrpDrawPathManager.h>

#include <Pack/RPGraphics/RPGrpModelManager.h>

#include <Pack/RPUtility/RPUtlDohMath.h>

extern Unk802F4F40Scene* lbl_804BF958;
extern s32 lbl_804BDC0C;
extern f32 lbl_804BDC30;
extern u8 lbl_804BF615;

extern "C" f32 fn_80304A3C(void* pObj, u32 arg);

extern "C" void* fn_802CA910(const char* pName);
extern u16 lbl_804C52E8[2];
extern u16 lbl_804C52EC[2];
extern u16 lbl_804C52F0[2];
extern u16 lbl_804C52F4[2];

//! Models of the avatar by fight state
static const char* sBoxAvatarModelNames[] = {"box_avatarC", "box_avatarB",
                                             "box_avatarA"};
//! Animations of the avatar
static const char* sBoxAvatarAnmNames[] = {"box_avatarA", "box_avatarB",
                                           "box_avatarC"};

Unk803C9828::Unk803C9828() {}

/**
 * @brief Eases a gauge down toward its target, or jumps up to it
 */
static inline void SmoothGauge(f32& rValue, f32 target, f32 rate) {
    if (rValue >= target) {
        rValue = rValue * (1.0f - rate) + target * rate;
    } else {
        rValue = target;
    }
}

/**
 * @brief Random number of frames below a limit
 */
static inline f32 RandomFrames(f32 limit) {
    f32 frames = limit * RPUtlRandom::getF32();
    return frames;
}

/**
 * @brief Blends the avatar model into an animation
 */
static inline void BlendAnm(Unk803C9828* pObj, u32 frames) {
    if (pObj->mAnm.mTimer >= static_cast<f32>(frames) &&
        pObj->mUnk2C8 != pObj->mAnm.mState) {
        pObj->mpModels[pObj->mUnk2A4]->GetModelAnm()->StartBlend(
            RPGrpModelAnm::Anm_Chr, static_cast<u16>(pObj->mAnm.mState),
            pObj->mUnk2C4, static_cast<f32>(frames));
        pObj->mUnk2C8 = pObj->mAnm.mState;
    }
}

extern "C" void fn_802ECB84(void* pObj, u32 id);
extern "C" void fn_802ECC40(void* pObj, u8 id, f32 volume);
extern "C" f32 fn_802CACB8(Unk802F4F40Scene* pScene);
extern RPBoxBallModelList* lbl_804BF6B8;

/**
 * @brief Creates the Mii database, the capture texture and the face icons
 */
void Unk803C9828::unk0C() {
    RPSysMiddleDBGenInfo dbInfo;
    dbInfo.SetType(RFLMiddleDBType_HiddenNewer);
    dbInfo.SetSize(84);
    mpMiddleDB = new RPSysMiddleDB(&dbInfo);

    RPSysKokeshiLocation location;
    location.SetDataSource(RFLDataSource_Middle);
    location.SetMiddleDB(mpMiddleDB);

    mIconSize[0] = lbl_804BF958->mpScreen->GetWidth() / 8;
    mIconSize[1] = lbl_804BF958->mpScreen->GetWidth() / 16;

    mpCapTexture =
        new RPGrpCaptureTexture(lbl_804BF958->mpScreen, GX_TF_RGB5A3);
    mpCapTexture->GetCapTexture()->setWrapS(GX_REPEAT);
    mpCapTexture->GetCapTexture()->setWrapT(GX_REPEAT);

    RPSysKokeshiGenInfo info;
    info.SetGenType(RPSysKokeshiManager::GenType_Friend);
    info.SetLocation(location);

    for (int i = 0; i < 2; i++) {
        Unk802F5084Pair* pPair = i == 0 ? mPairs0 : mPairs1;

        info.SetIconWidth(mIconSize[i]);
        info.SetIconHeight(mIconSize[i]);
        info.SetIconMipMap(true);
        info.SetIconBGType(RFLIconBG_Direct);
        GXColor color = {128, 128, 128, 0};
        info.SetIconBGColor(color);

        for (int j = 0; j < lbl_804C52E8[i]; j++) {
            RPSysKokeshiIcon* pIcon = new RPSysKokeshiIcon(&info);
            pPair[j].mpUnk0 = reinterpret_cast<Unk802F5084Item*>(pIcon);

            RPSysKokeshiGenInfo iconInfo = pIcon->GetGenInfo();
            iconInfo.SetGenType(RPSysKokeshiManager::GenType_Direct);
            iconInfo.SetIconWidth(8);
            iconInfo.SetIconHeight(8);
            iconInfo.SetIconMipMap(true);
            iconInfo.SetIconBGType(RFLIconBG_Direct);
            GXColor iconColor = {128, 128, 128, 0};
            iconInfo.SetIconBGColor(iconColor);
            iconInfo.SetIconView(RPSysKokeshiManager::IconView_Back);
            pPair[j].mpUnk4 = reinterpret_cast<Unk802F5084Item*>(
                new RPSysKokeshiIcon(&iconInfo));
        }
    }
}

/**
 * @brief Creates the avatar models and their animations
 */
void Unk803C9828::unk10() {
    RPGrpHandle handle = RPGrpModelResManager::GetCurrent()->CreateData(
        RPGrpModelResManager::Type_ResFile, fn_802CA910("G3D/box_avatar.brres"));

    for (int i = 0; i < 3; i++) {
        RPGrpModel* pModel = RPGrpModel::Construct(handle, sBoxAvatarModelNames[i], 3, 0, 0);
        mpModels[i] = pModel;
        pModel->unk3 = 2;

        RPGrpTexture texture(mpCapTexture);
        mpModels[i]->ReplaceTexture("box_avatar_dummy", texture, true);

        mpModels[i]->GetModelAnm()->CreateBuffer(RPGrpModelAnm::Anm_Chr, 3);
        for (int j = 0; j < 3; j++) {
            mpModels[i]->GetModelAnm()->RegistFromResFile(
                RPGrpModelAnm::Anm_Chr, static_cast<u8>(j), handle,
                sBoxAvatarAnmNames[j]);
        }
    }

    for (int i = 0; i < 2; i++) {
        Unk802F5084Pair* pPair = i == 0 ? mPairs0 : mPairs1;
        for (int j = 0; j < lbl_804C52E8[i]; j++) {
            pPair[j].mpUnk0->v0C(0);
            pPair[j].mpUnk4->v0C(0);
        }
    }
}

/**
 * @brief Selects the avatar model by the fight state and resets its animation
 */
// TODO(fork): 99.44% registers: the boxing scene pointer and the two -1 stores
// of Reset() take other scratch registers; every instruction is retail's
void Unk803C9828::unk14() {
    mUnk2A4 = 0;

    if (lbl_804BF958->mpUnkAC->mUnk0 == 0 || lbl_804BF958->mpUnkAC->mUnk0 == 7) {
        f32 value = fn_80304A3C(lbl_804BF958->mpUnk9C->mpUnk438, 0);
        if (value < 400.0f) {
            mUnk2A4 = 0;
        } else if (value < 900.0f) {
            mUnk2A4 = 1;
        } else {
            mUnk2A4 = 2;
        }
    } else if (lbl_804BF958->mpUnkAC->mUnk0 == 1) {
        mUnk2A4 = 2;
    }

    mAnm.Reset();
    mUnk2C8 = EUnk803C9828Anm_2;
    mUnk2B4 = 0.0f;
    mUnk2B0 = 0.0f;
    mUnk2C0 = 0.0f;
    mUnk2BC = 0.0f;
    mUnk2B8 = 0.0f;
    mUnk2C4 = 0.0f;

    mpModels[mUnk2A4]->GetModelAnm()->Start(
        RPGrpModelAnm::Anm_Chr, 0, 0.0f);
}

void Unk803C9828::unk18() {
    if ((lbl_804BF958->mpUnkB4->mUnk44 & 0x4) == 0) {
        return;
    }
    mUnk2A8 = -1;
    mUnk2AA = 0;
}
void Unk803C9828::unk1C() {}

/**
 * @brief Updates the avatar's gauges, animation and sounds for a frame
 */
void Unk803C9828::unk20() {
    mUnk2B0 -= 0.001f;
    mUnk2B8 -= 0.001f;
    mUnk2BC *= 0.9f;

    if (mUnk2B0 < 0.0f) {
        mUnk2B0 = 0.0f;
    }
    if (mUnk2B8 < 0.0f) {
        mUnk2B8 = 0.0f;
    }
    if (mUnk2BC < 0.0f) {
        mUnk2BC = 0.0f;
    }
    if (mUnk2AA != 0) {
        mUnk2AA--;
    }

    Unk802F4F40Local* pLocal = lbl_804BF958->mpUnkB4;
    if (pLocal->mUnk32 != 0 && (pLocal->mUnk44 & 1)) {
        u8 type = pLocal->mUnk3B;

        if (mUnk2AA == 0) {
            if (type == 2) {
                fn_802ECB84(lbl_804BF958->mpSound, 1);
                mUnk2AA = 120;
            } else if (type == 3 || type == 4) {
                fn_802ECB84(lbl_804BF958->mpSound, 0);
                mUnk2AA = 120;
            }
        }

        if (type == 1) {
            mUnk2B0 += 0.04f;
            mUnk2B8 += 0.04f;
            mUnk2BC += 0.32f;
        } else if (type == 2) {
            mUnk2B0 += 0.05f;
            mUnk2B8 += 0.05f;
            mUnk2BC += 0.4f;
        } else if (type == 3) {
            mUnk2B0 += 0.1f;
            mUnk2B8 += 0.1f;
            mUnk2BC += 0.8f;
        } else if (type == 4) {
            mUnk2B0 += 0.2f;
            mUnk2B8 += 0.2f;
            mUnk2BC += 1.6f;
        }
    }

    f32 bonus = 0.0f;
    if (lbl_804BF958->mpUnkB4->mUnk33 != 0) {
        mUnk2B0 = 1.0f;
        mUnk2B8 = 1.0f;
    }
    if (lbl_804BF958->mpUnkB4->mUnk3A != 0) {
        mUnk2B0 += 0.02f;
        mUnk2B8 += 0.02f;
    }

    if (lbl_804BF958->mpUnkB4->mUnk40 >= 600) {
        if (mUnk2A8 == -1) {
            mUnk2A8 = 500.0f + RandomFrames(500.0f);
        }
        if (--mUnk2A8 == 0) {
            fn_802ECB84(lbl_804BF958->mpSound, 2);
            mUnk2A8 = -1;
        }
    } else {
        mUnk2A8 = -1;
    }

    f32 level = mUnk2B0 + bonus + 0.1f * lbl_804BF958->mpUnkAC->mUnkCC +
                0.05f * lbl_804BF958->mpUnkB4->mUnk3C;
    if (level < 0.0f) {
        level = 0.0f;
    } else if (level > 1.0f) {
        level = 1.0f;
    }
    SmoothGauge(mUnk2B4, level, 0.05f);

    level = bonus + (mUnk2B8 + mUnk2BC) +
            0.1f * lbl_804BF958->mpUnkAC->mUnkCC +
            0.05f * lbl_804BF958->mpUnkB4->mUnk3C;
    if (level < 0.0f) {
        level = 0.0f;
    } else if (level > 1.0f) {
        level = 1.0f;
    }
    SmoothGauge(mUnk2C0, level, 0.05f);

    if (lbl_804BF958->mpUnkAC->mUnk4 == 9) {
        mUnk2C0 = 1.0f;
        mUnk2B4 = 1.0f;
    }
    if (lbl_804BF958->mpUnkA0->mUnk4 == 10) {
        mUnk2B4 = 1.0f;
        mUnk2C0 = 1.0f;
    }

    mAnm.Calc(lbl_804BDC30);

    switch (mAnm.mState) {
    case EUnk803C9828Anm_0:
        if (mUnk2C0 >= 0.3f) {
            mAnm.mNextState = EUnk803C9828Anm_1;
        }
        break;
    case EUnk803C9828Anm_1:
        if (mUnk2C0 >= 0.8f) {
            mAnm.mNextState = EUnk803C9828Anm_2;
        } else if (mUnk2C0 < 0.3f) {
            mAnm.mNextState = EUnk803C9828Anm_0;
        }
        break;
    case EUnk803C9828Anm_2:
        if (mUnk2C0 < 0.8f) {
            mAnm.mNextState = EUnk803C9828Anm_1;
        }
        break;
    }

    u32 frames = 8;
    BlendAnm(this, frames);

    mUnk2C4 += fn_802CACB8(lbl_804BF958);
    if (mUnk2C4 >=
        static_cast<f32>(
            mpModels[mUnk2A4]->GetModelAnm()->GetNumFrame(
                RPGrpModelAnm::Anm_Chr, 0))) {
        mUnk2C4 = 0.0f;
    }

    mpModels[mUnk2A4]->GetModelAnm()->SetFrame(
        RPGrpModelAnm::Anm_Chr, 0, mUnk2C4);
    mpModels[mUnk2A4]->GetModelAnm()->SetFrame(
        RPGrpModelAnm::Anm_Chr, 1, mUnk2C4);
    mpModels[mUnk2A4]->GetModelAnm()->SetFrame(
        RPGrpModelAnm::Anm_Chr, 2, mUnk2C4);

    mpModels[mUnk2A4]->UpdateFrame();
    mpModels[mUnk2A4]->Calc();

    lbl_804BF6B8->Append(mpModels[mUnk2A4]);

    fn_802ECC40(lbl_804BF958->mpSound, mUnk2A4, mUnk2B4);
}
void Unk803C9828::unk24() {}

void Unk803C9828::fn_802F4758() {
    if ((mFlags & 1) == 0) {
        return;
    }
    if (lbl_804BDC0C != 2) {
        return;
    }
    RPGrpModel* pModel = mpModels[mUnk2A4];
    if (lbl_804BF615 != 1) {
        pModel->mFlags |= 1;
    } else {
        pModel->mFlags &= ~1;
    }
}

//! Builds the matrix of a square of the given side length at (x, y)
static inline void MakeQuadMtx(nw4r::math::MTX34& rMtx, f32 size, f32 x,
                               f32 y) {
    PSMTXScale(rMtx, size, size, 1.0f);
    PSMTXTransApply(rMtx, rMtx, x, y, 0.0f);
}

/**
 * @brief Draws the face icons into the capture texture
 */
void Unk803C9828::fn_802F438C() {
    if (lbl_804BF615 == 0 && lbl_804BDC0C == 3) {
        RPGrpScreen* pScreen = RPGrpRenderer::GetCurrentScreen();

        for (int i = 0; i < 2; i++) {
            Unk802F5084Pair* pPair = i == 0 ? mPairs0 : mPairs1;
            f32 size = mIconSize[i];

            for (int j = 0; j < lbl_804C52F0[i]; j++) {
                f32 maskSize = 8.0f;
                f32 colorSize = 4.0f;
                f32 y = pScreen->GetHeight() / 2.0f - lbl_804C52F4[i] -
                        size * j - size;

                for (int k = 0; k < lbl_804C52EC[i]; k++) {
                    f32 x = size * k + -pScreen->GetWidth() / 2.0f;

                    nw4r::math::MTX34 mtx;
                    MakeQuadMtx(mtx, size, x, y);

                    int index = j * lbl_804C52EC[i] + k;
                    RPGrpTexture icon(reinterpret_cast<RPSysKokeshiIcon*>(
                                          pPair[index].mpUnk0)
                                          ->GetResTIMG());
                    RPGrpTexture mask(reinterpret_cast<RPSysKokeshiIcon*>(
                                          pPair[index].mpUnk4)
                                          ->GetResTIMG());

                    GXLoadTexObj(&icon.GetTexObj(), GX_TEXMAP0);
                    EGG::StateGX::GXSetAlphaUpdate_(true);
                    EGG::DrawGX::BeginDrawScreen(false, true, false);
                    EGG::DrawGX::SetBlendMode(EGG::DrawGX::BLEND_NONE);
                    EGG::DrawGX::DrawDL(EGG::DrawGX::DL_SCREEN_TEXTURE, mtx,
                                        EGG::DrawGX::WHITE);
                    EGG::StateGX::GXSetAlphaUpdate_(false);

                    MakeQuadMtx(mtx, maskSize, x, y);
                    GXColor color = {255, 255, 255, 255};
                    GXLoadTexObj(&mask.GetTexObj(), GX_TEXMAP0);
                    EGG::DrawGX::DrawDL(EGG::DrawGX::DL_SCREEN_TEXTURE, mtx,
                                        color);

                    MakeQuadMtx(mtx, colorSize, x + size - colorSize, y);
                    GXColor favorite = reinterpret_cast<RPSysKokeshiIcon*>(
                                           pPair[index].mpUnk0)
                                           ->GetFavoriteColor();
                    favorite.a = 255;
                    EGG::DrawGX::BeginDrawScreen(false, false, false);
                    EGG::DrawGX::DrawDL(EGG::DrawGX::DL_SCREEN, mtx, favorite);
                }
            }
        }

        mpCapTexture->Capture();
    }
}

