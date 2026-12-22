// Behaviour-equivalent tier: the wipe layout's per-frame update.
#include <types.h>

#include <Pack/RPSports/RPSportsCommon/RPSportsLytWipeReplay.h>

#include <Pack/RPGraphics/RPGrpCaptureTexture.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpView.h>

class WipeModel {
public:
    virtual void vf08() = 0;
    virtual void vf0C() = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    virtual void SetVisible(bool visible) = 0;
};

struct WipeObj {
    u8 pad_0x00[0x4];
    s32 field_0x04;
    s32 field_0x08;
    s32 field_0x0C;
    s32 field_0x10;
    f32 field_0x14;
    f32 field_0x18;
    s32 field_0x1C;
    u8 pad_0x20[0x4];
    s16 field_0x24;
    s8 field_0x26;
    u8 pad_0x27[0x5];
    union {
        struct {
            void* field_0x2C;
            f32 field_0x30;
        };
        struct {
            s16 field_0x2C16;
            RPSportsWipeId mId;
            u8 pad_0x32[2];
        };
    };
    f32 field_0x34;
    union {
        void* mpModels[2];
        struct {
            s32 field_0x38;
            s32 field_0x3C;
        };
        struct {
            u8 pad_0x38[0x6];
            u8 field_0x3E;
            u8 field_0x3F;
        };
        struct {
            u8 pad_0x38b[0x4];
            u16 field_0x3C16;
        };
        struct {
            u8 pad_0x38c[0x7];
            s8 mViewIndices[2];
        };
        struct {
            u8 pad_0x38d[0x8];
            u8 field_0x40;
        };
        u8 pad_0x41[3];
    };
    s32 field_0x44;
    WipeModel* field_0x48;
    u8 pad_0x4C[0x8];
    union {
        struct {
            f32 field_0x54;
            s32 field_0x58;
        };
        struct {
            RPGrpScreen* mppScreens[2];
        };
    };
    RPSysEffect* mppEffects[6];
};

// Updates the wipe layout's screen, model and effects.
extern "C" void fn_801F3780(WipeObj* pObj);

/**
 * @brief Advances the wipe layout by one frame
 *
 * @param pObj Object
 * @param arg Frame index
 * @return Whether the wipe reached its last frame
 */
extern "C" s32 fn_801F3A64(WipeObj* pObj, s32 arg) {
    RPGrpModel* pModel = (RPGrpModel*)pObj->mpModels[0];
    RPGrpModelAnm* pAnm = pModel->GetModelAnm();
    s32 frame;
    s32 result;
    s32 i;

    if (pObj->field_0x26 == 0) {
        frame = arg;
    } else {
        frame = pObj->field_0x3C16 - arg;
    }

    if (arg == 0) {
        pAnm->Start(RPGrpModelAnm::Anm_Chr, 0, 0.0f);

        switch (pObj->field_0x26) {
        case 1: {
            for (i = 0; i < 2; i++) {
                RPGrpRenderer::GetCurrent()
                    ->GetView((u8)pObj->mViewIndices[i])
                    ->AttachScreen(pObj->mppScreens[i]);
                pObj->mppScreens[i] = NULL;
                pObj->mViewIndices[i] = -1;
            }

            for (i = 0; i < 6; i++) {
                pObj->mppEffects[i]->forceKill();
            }
            break;
        }
        case 0: {
            RPGrpRenderer::GetCurrent()
                ->GetView(pObj->field_0x3F)
                ->SetFlags(RPGrpView::EFlag_SysCalc);
            RPGrpRenderer::GetCurrent()
                ->GetView(pObj->field_0x40)
                ->SetFlags(RPGrpView::EFlag_SysCalc);
            break;
        }
        }
    }

    if (pObj->field_0x26 == 0 && frame == 0x13) {
        for (i = 5; i >= 0; i--) {
            pObj->mppEffects[i]->create();
        }
    }

    pAnm->SetFrame(RPGrpModelAnm::Anm_Chr, 0, (f32)frame);

    result = 0;
    if (arg >= (s32)pObj->field_0x3C16) {
        result = 1;

        switch (pObj->field_0x26) {
        case 0: {
            pObj->field_0x3E = 1;
            break;
        }
        case 1: {
            break;
        }
        }
    }

    fn_801F3780(pObj);

    return result;
}
