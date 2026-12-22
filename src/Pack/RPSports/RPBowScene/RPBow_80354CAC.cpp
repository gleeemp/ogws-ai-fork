#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>

#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMessage.h>

#include <nw4r/lyt.h>

#include <cstdio>

/**
 * @brief Object operated on by this unit
 */
struct Unk80354F58 {
    // total size: 0x24
    u8 pad_00[0x14];  // offset 0x0, size 0x14
    u32 field_0x14;   // offset 0x14, size 0x4
    u8 pad_18[0xC];   // offset 0x18, size 0xC
};

/**
 * @brief Object operated on by this unit
 */
struct Unk80354F64 {
    u8 pad_00[0x4];             // at 0x00
    u8 field_0x4;               // at 0x04
    u8 pad_05[0x3];             // at 0x05
    u32 field_0x8;              // at 0x08
    RPSysLayout* mpLayout;      // at 0x0C
    RPSysEffect* mpEffect;      // at 0x10
    s32 field_0x14;             // at 0x14
    RPSysLytAnmObj* mpAnmObj18; // at 0x18
    RPSysLytAnmObj* mpAnmObj1C; // at 0x1C
    nw4r::lyt::Pane* mpPane;    // at 0x20
};

/**
 * @brief Builds the layout, its animations, the message boxes and the effect
 *
 * @param pObj Object to set up
 * @param pAccessor Layout resource accessor
 * @param pMessage Message the text boxes show
 */
extern "C" void fn_80354F64(Unk80354F64* pObj,
                            RPSysLytResAccessor* pAccessor,
                            RPSysMessage* pMessage) {
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, "bwgText_05.brlyt");
    pObj->mpAnmObj18 =
        pObj->mpLayout->createAnmObj(NULL, pAccessor, "bwgText_05_in_00.brlan");
    pObj->mpAnmObj1C =
        pObj->mpLayout->createAnmObj(NULL, pAccessor, "bwgText_05_out_00.brlan");

    for (int i = 0; i < 5; i++) {
        char name[0x100];

        sprintf(name, "T_perfect_%02d", i);
        pObj->mpLayout->findTextBox(name)->setMessage(pMessage, 0x6784, 0, 0);
    }

    pObj->mpEffect = new RPSysEffect("Bow_perfect_hubuki", pObj->field_0x8, 0);
    pObj->mpPane = pObj->mpLayout->findPane("N_perfect_00");
}

/**
 * @brief Restarts the state machine
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80354F58(Unk80354F58* pObj) {
    pObj->field_0x14 = 0;
}

/**
 * @brief Runs the show/hide state machine of this object
 *
 * @param pObj Object to update
 */
extern "C" void fn_80354CAC(Unk80354F64* pObj) {
    bool spawned = false;

    if (pObj->field_0x14 == 0 && pObj->field_0x4 != 0) {
        pObj->mpLayout->unbindAllAnmObj();
        pObj->mpLayout->bindAnmObj(pObj->mpAnmObj18);
        pObj->mpAnmObj18->restart();
        pObj->field_0x14 = 2;
        spawned = true;
    }

    if (pObj->field_0x14 == 1 && pObj->field_0x4 == 0) {
        pObj->mpLayout->unbindAllAnmObj();
        pObj->mpLayout->bindAnmObj(pObj->mpAnmObj1C);
        pObj->mpAnmObj1C->restart();
        pObj->mpEffect->fade();
        pObj->field_0x14 = 3;
    }

    if (pObj->field_0x14 == 2 && pObj->mpAnmObj18->isFinished()) {
        pObj->field_0x14 = 1;
    }

    if (pObj->field_0x14 == 3 && pObj->mpAnmObj1C->isFinished()) {
        pObj->field_0x14 = 0;
    }

    pObj->mpLayout->calc();

    nw4r::math::MTX34 mtx = pObj->mpPane->GetGlobalMtx();

    if (spawned) {
        RPSysEffect effect("Bow_perfect_kira", pObj->field_0x8, 0);
        effect.create();
        effect.setPos(nw4r::math::VEC3(mtx.m[0][3], mtx.m[1][3], mtx.m[2][3]));
        effect.update();
        pObj->mpEffect->forceKill();
        pObj->mpEffect->create();
    }

    pObj->mpEffect->setPos(
        nw4r::math::VEC3(mtx.m[0][3], mtx.m[1][3], mtx.m[2][3]));
    pObj->mpEffect->update();
}
