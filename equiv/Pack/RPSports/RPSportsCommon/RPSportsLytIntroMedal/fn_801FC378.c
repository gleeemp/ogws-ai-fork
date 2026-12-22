// Behaviour-equivalent tier: restarts the intro medal and kills its effects.
// The unit has no header of its own, so the object layout is declared here at the
// offsets the unit's code uses, and the externals keep the names the retail binary gives them.
#include <types.h>

#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>

// Data left in the retail binary, not yet reproduced from source
extern "C" f32 lbl_804C2104;

/**
 * @brief Intro medal of the intro scene
 * @details Owns its layout and the three effects that play on it.
 */
struct UnkIntroMedal {
    void* mpUnk00;                // at 0x00
    RPSysLayout* mpLayout;        // at 0x04
    RPSysLytAnmObj* mpAnmObj08;   // at 0x08
    RPSysLytAnmObj* mpAnmObj0C;   // at 0x0C
    char unk10[0x14 - 0x10];      // at 0x10
    RPSysLytAnmObj* mpAnmObj14;   // at 0x14
    RPSysLytAnmObj* mpAnmObj18;   // at 0x18
    nw4r::lyt::Pane* mpPanes[13]; // at 0x1C
    RPSysEffect* mpEffects[3];    // at 0x50
    s32 mUnk5C;                   // at 0x5C
    f32 mUnk60;                   // at 0x60
    u8 mUnk64;                    // at 0x64
    u8 mUnk65;                    // at 0x65
};

/**
 * @brief Restarts the intro medal and kills its effects
 *
 * @param pObj Medal
 */
extern "C" void fn_801FC378(UnkIntroMedal* pObj) {
    pObj->mpLayout->unbindAllAnmObj();
    pObj->mUnk5C = 0;
    pObj->mUnk60 = lbl_804C2104;
    pObj->mUnk64 = 0;
    pObj->mUnk65 = 0;
    for (int i = 0; i < 3; i++) {
        pObj->mpEffects[i]->forceKill();
    }
}
