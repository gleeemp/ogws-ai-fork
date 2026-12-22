// Behaviour-equivalent tier: resets a wipe layout object and detaches the screens it showed.
#include <types.h>

#include <Pack/RPSports/RPSportsCommon/RPSportsLytWipeReplay.h>

#include <Pack/RPGraphics/RPGrpCaptureTexture.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPGraphics/RPGrpModel.h>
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

extern u8 lbl_804C2044;
extern u8 lbl_804C2045;
extern u8 lbl_804C2046;
extern u8 lbl_804C2047;
extern f32 lbl_804C204C;

/**
 * @brief Resets every field of this wipe object and detaches the screens it showed
 *
 * @param pObj Object
 */
extern "C" void fn_801F3C78(WipeObj* pObj) {
    f32 value = lbl_804C204C;
    RPSportsWipeId id;
    s32 i;

    pObj->field_0x10 = -1;
    pObj->field_0x0C = -1;
    pObj->field_0x18 = value;
    pObj->field_0x14 = value;
    pObj->field_0x1C = 0;
    pObj->field_0x08 = 0;
    pObj->field_0x04 = 0;
    pObj->field_0x24 = -1;
    pObj->field_0x26 = -1;
    pObj->field_0x2C16 = 0;
    id.mData[0] = lbl_804C2044;
    id.mData[1] = lbl_804C2045;
    id.mData[2] = lbl_804C2046;
    id.mData[3] = lbl_804C2047;
    pObj->mId = id;
    pObj->field_0x34 = value;
    pObj->field_0x3E = 0;

    for (i = 0; i < 2; i++) {
        if (pObj->mppScreens[i] != NULL) {
            RPGrpRenderer::GetCurrent()
                ->GetView((u8)pObj->mViewIndices[i])
                ->AttachScreen(pObj->mppScreens[i]);
            pObj->mppScreens[i] = NULL;
            pObj->mViewIndices[i] = -1;
        }
    }
}
