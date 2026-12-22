// Behaviour-equivalent tier: flags a sun group's model objects with a one-bit attribute.
#include <Pack/types_pack.h>

extern "C" {
extern s32 lbl_804BDC0C; // at 0x804BDC0C, .sdata
extern u8 lbl_804BF615;  // at 0x804BF615, .sbss
extern void fn_801C1A5C(void* pGroup);
}

namespace {

// Grp model, as far as the sun group touches it.
struct RPGrpModel {
    u8 pad04[0x8 - 0x0];
    u16 mFlags; // at 0x8
};

// Shader parameter block the sun model's fragment shader is fed from.
struct RPUtlDohGraphSunShaderParam {
    u8 pad00[0x0C - 0x0];
    u8 mViewIndex; // at 0xC, the view the sun was last set up for
};

// One animated character of a sun group (0x38 bytes).
struct SunChar {
    u8 pad04[0x4 - 0x0];
    RPGrpModel* mpModel;  // at 0x4
    RPGrpModel* mpShadow; // at 0x8
    RPUtlDohGraphSunShaderParam* mpShaderParam; // at 0xC
    u8 pad10[0x34 - 0x10];
    u8 mVisible; // at 0x34
};

// A sun group: a count byte and its animated characters.
struct SunGroup {
    u8 pad00[0x4 - 0x0];
    u8 mNumChars; // at 0x4
    u8 pad05[0x8 - 0x5];
    SunChar* mChars; // at 0x8
};

// Bit 0 of RPGrpModel::mFlags: the model is drawn this frame.
const u16 FLAG_VISIBLE = 0x1;

const s32 STATE_INIT = 0x2;
const s32 STATE_DRAW = 0x4;

} // namespace

/**
 * @brief Updates one sun group's model visibility flags
 *
 * @param pGroup Sun group
 */
extern "C" void fn_801C1D04(SunGroup* pGroup) {
    if (lbl_804BDC0C == STATE_INIT) {
        u8 curViewIndex = lbl_804BF615;
        SunChar* pChar = pGroup->mChars;

        for (int i = 0; i < pGroup->mNumChars; i++, pChar++) {
            bool visible =
                pChar->mpShaderParam->mViewIndex == curViewIndex && pChar->mVisible != 0;

            if (visible) {
                pChar->mpModel->mFlags |= FLAG_VISIBLE;
            } else {
                pChar->mpModel->mFlags &= ~FLAG_VISIBLE;
            }

            if (visible) {
                pChar->mpShadow->mFlags |= FLAG_VISIBLE;
            } else {
                pChar->mpShadow->mFlags &= ~FLAG_VISIBLE;
            }
        }
    } else if (lbl_804BDC0C == STATE_DRAW) {
        fn_801C1A5C(pGroup);
    }
}
