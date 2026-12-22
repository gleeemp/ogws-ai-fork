#include <Pack/RPSports/RPBoxScene.h>
#include <Pack/RPSports/RPBoxScene/RPBox_802DAA84.h>

// Extern Functions
extern "C" void fn_802D0C84(void* pObj, int arg);
extern "C" int fn_801C01C8(void* pObj, void* pArg, f32 value);
extern "C" void fn_801C0FF4(void* pArg, void* pData, f32 value);
extern "C" void fn_801C0F28(void* pArg, void* pData, f32 value);

// Extern Data
extern "C" f32 lbl_804C4E10;
extern "C" f32 lbl_804C4E14;
extern "C" f32 lbl_804C4E1C;
extern "C" f32 lbl_804C4EA4;

/**
 * @brief Control block the scene object keeps at 0xD0
 */
struct Unk802DAA84Ctrl {
    s32 mState;                    // at 0x0
    s32 mUnk4;                     // at 0x4
    char unk8[0x20 - 0x8];         // at 0x8
    void* mpUnk20;                 // at 0x20
};

/**
 * @brief Scene object the boxing effects are driven from
 */
struct Unk802DAA84Scene {
    char unk0[0xD0];                       // at 0x0
    Unk802DAA84Ctrl* mpUnkD0;              // at 0xD0
    char unkD4[0xE0 - 0xD4];               // at 0xD4
    Unk802DAA84Obj* mpUnkE0;               // at 0xE0
    Unk802DAA84Obj* mpUnkE4;               // at 0xE4
    Unk802DAA84Obj* mpUnkE8[2];            // at 0xE8, 0xEC
    Unk802DAA84Obj* mpUnkF0[2];            // at 0xF0, 0xF4
    char unkF8[0x3CC - 0xF8];              // at 0xF8
    f32 mUnk3CC;                           // at 0x3CC
};

/**
 * @brief Sets the effect's scale and, unless its bit 0 says the scale was
 *        already applied, the three float slots at 0x14..0x1C
 */
static inline void SetEffectScale(Unk802DAA84Effect* pEffect, f32 scale) {
    pEffect->mUnk4 = 1;
    pEffect->mUnk44 = scale;

    if ((pEffect->mUnk0 & 1) == 0) {
        pEffect->mUnk1C = scale;
        pEffect->mUnk18 = scale;
        pEffect->mUnk14 = scale;
    }
}

/**
 * @brief Resets the scene's effect and its draw objects, then drives the
 *        per-player objects through their two update passes
 *
 * @param pObj Scene object
 */
extern "C" void fn_802DBC2C(Unk802DAA84Scene* pObj) {
    Unk802DAA84Effect* pEffect = pObj->mpUnkE0->mpUnk270;
    f32 scale = pObj->mpUnkE0->mUnk148;

    SetEffectScale(pEffect, scale);

    pEffect = pObj->mpUnkE0->mpUnk270;
    pEffect->mUnk60 = 0;
    pEffect->mpUnk40->mUnk8 = 0;

    fn_802D0C84(pObj->mpUnkE8[1], 1);
    fn_802D0C84(pObj->mpUnkE8[0], 1);

    Unk802DAA84Ctrl* pCtrl = pObj->mpUnkD0;
    if (pCtrl->mState == 4) {
        if (fn_801C01C8(pEffect, pCtrl->mpUnk20, lbl_804C4E10) != 1) {
            pCtrl->mUnk4 = 3;
        }
    }

    if (lbl_804C4E10 == pObj->mUnk3CC) {
        fn_801C01C8(pObj->mpUnkE8[1]->mpUnk154, pObj->mpUnkE8[0]->mpUnk154,
                    lbl_804C4E1C);
    }

    fn_801C0F28(pObj->mpUnkF0[1]->mpUnk17C, pObj->mpUnkF0[0]->mpUnk17C,
                lbl_804C4E1C);

    for (s32 i = 0; i < 2; i++) {
        void* pModel = pObj->mpUnkE8[i]->mpUnk154;

        fn_801C0FF4(pObj->mpUnkE4->mpUnk4F4, pModel, lbl_804C4E10);
        fn_801C01C8(pEffect, pModel, lbl_804C4E10);

        for (s32 j = 0; j < 2; j++) {
            fn_801C0FF4(pObj->mpUnkF0[j]->mpUnk17C, pModel, lbl_804C4E10);
        }
    }

    for (s32 i = 0; i < 2; i++) {
        fn_801C0F28(pObj->mpUnkE4->mpUnk4F4, pObj->mpUnkF0[i]->mpUnk17C,
                    lbl_804C4E10);
        fn_801C0FF4(pObj->mpUnkF0[i]->mpUnk17C, pEffect, lbl_804C4E14);
    }

    scale = lbl_804C4EA4 * pObj->mpUnkE0->mUnk148;
    pEffect = pObj->mpUnkE0->mpUnk270;

    SetEffectScale(pEffect, scale);

    pEffect = pObj->mpUnkE0->mpUnk270;
    pEffect->mUnk60 = 1;
    pEffect->mpUnk40->mUnk8 = 1;

    fn_801C0FF4(pObj->mpUnkE4->mpUnk4F4, pObj->mpUnkE0->mpUnk270, lbl_804C4E10);
}
