// Behaviour-equivalent tier: the intro medal's state machine, advanced one frame.
// The unit has no header of its own, so the object layouts are declared here at the offsets
// the unit's code uses, and the externals keep the names the retail binary gives them.
#include <types.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytPicture.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>

#include <nw4r/lyt.h>
#include <nw4r/math.h>

// Data left in the retail binary, not yet reproduced from source
extern "C" void* lbl_804BF730;
extern "C" void* lbl_804BF740;
extern "C" u8 lbl_803889A0[];
extern "C" f32 lbl_804C20F0;
extern "C" f32 lbl_804C2100;
extern "C" f32 lbl_804BDD00;

// Functions defined in other units
extern "C" s32 fn_801F93FC(void* pObj);
extern "C" s32 fn_801F9390(void* pObj, s32 arg);
extern "C" void* fn_801F9404(void* pObj);
extern "C" void* fn_801F9410(void* pObj);
extern "C" u8 fn_801F7FE4(void* pObj);
extern "C" const char* fn_801F84C0(void* pObj);
extern "C" u8* fn_801F8534(void* pObj);
extern "C" void fn_801D19DC(void* pObj, s32 arg);
extern "C" s32 fn_801D1948(void* pObj);
extern "C" void fn_801EE3C8(void* pObj);
extern "C" void fn_801EE518(void* pMgr, u32 arg);
extern "C" void fn_801FFC74(void* pObj);
extern "C" void fn_801FF988(void* pObj);
extern "C" void fn_801FF958(void* pObj, s32 index);
extern "C" void fn_801FF9D0(void* pObj, void* pPane, u32 arg2, f32 arg3, f32 arg4);
extern "C" s32 fn_801FF9B0(void* pObj);
extern "C" void fn_801FF94C(void* pObj, s32 arg);

// Functions of this unit, not part of the candidate
extern "C" void fn_801FBBD4(void* pObj);
extern "C" void fn_801FBCA8(void* pObj);
extern "C" void fn_801FBA98(void* pObj);

/**
 * @brief Intro medal of the intro scene
 * @details Builds its layout from the medal archive, binds the medal's panes and owns the
 * three effects that play on it.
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
 * @brief Layout owner of the medal list, the argument of fn_801FBBD4
 * @details Its six animation objects are bound to the panes found in the layout.
 */
struct UnkIntroMedalPanes {
    void* mpUnk00;                  // at 0x00
    RPSysLayout* mpLayout;          // at 0x04
    RPSysLytAnmObj* mpAnmObj08;     // at 0x08
    RPSysLytAnmObj* mpAnmObj0C;     // at 0x0C
    RPSysLytAnmObj* mpAnmObj10;     // at 0x10
    RPSysLytAnmObj* mpAnmObj14;     // at 0x14
    RPSysLytAnmObj* mpAnmObj18;     // at 0x18
    nw4r::lyt::Pane* mpPanes[16];   // at 0x1C
    u8 unk5C[0x64 - 0x5C];          // at 0x5C
    u32 mUnk64;                     // at 0x64
    u32 mUnk68;                     // at 0x68
    f32 mUnk6C;                     // at 0x6C
    f32 mUnk70;                     // at 0x70
    u8 mUnk74;                      // at 0x74
    u8 unk75[0x78 - 0x75];          // at 0x75
};

/**
 * @brief Manager object seen through lbl_804BF730
 */
struct UnkIntroMedalMgr {
    u8 pad_00[0x60];          // offset 0x0
    RPSysMessage* field_60;   // offset 0x60
    u8 pad_64[0x7C - 0x64];   // offset 0x64
    u32 field_7C;             // offset 0x7C
    u8 pad_80[0x98 - 0x80];   // offset 0x80
    void* field_98;           // offset 0x98
};

/**
 * @brief Pane object seen by this unit
 */
struct UnkPane {
    u8 pad_00[0x90];       // offset 0x0
    f32 field_90;          // offset 0x90
    u8 pad_94[0xA0 - 0x94]; // offset 0x94
    f32 field_A0;          // offset 0xA0
    u8 pad_A4[0xB0 - 0xA4]; // offset 0xA4
    f32 field_B0;          // offset 0xB0
    u8 pad_B4[0xB7 - 0xB4]; // offset 0xB4
    u8 field_B7;           // offset 0xB7
};

/**
 * @brief Advances the intro medal state machine
 *
 * @param pObj Object
 */
extern "C" void fn_801FBEE4(UnkIntroMedal* pObj) {
    s32 player = fn_801F93FC(lbl_804BF740);

    switch (pObj->mUnk5C) {
    case 0:
        pObj->mUnk64 = 0;
        break;
    case 1: {
        pObj->mpLayout->unbindAllAnmObj();
        pObj->mpLayout->bindAnmObj(pObj->mpAnmObj08);
        pObj->mpAnmObj08->restart();

        void* pPart = (void*)((UnkIntroMedalMgr*)lbl_804BF730)->field_7C;
        s32 index = fn_801F93FC(lbl_804BF740);
        fn_801FFC74(pPart);
        fn_801FF988(pPart);
        fn_801FF958(pPart, index);

        nw4r::lyt::Pane* pPane =
            pObj->mpLayout->findPane((const char*)(lbl_803889A0 + 0x62));
        fn_801FF9D0(pPart, pPane, 1, lbl_804C20F0, lbl_804C20F0);

        s32 color = fn_801F93FC(lbl_804BF740);
        pObj->mpLayout->findPicture((const char*)(lbl_803889A0 + 0x51))
            ->applyPlayerColor(color);

        RPSysMessage* pMessage = ((UnkIntroMedalMgr*)lbl_804BF730)->field_60;
        void* pPlayer = (void*)fn_801F9390(lbl_804BF740, -1);
        const char* pName = fn_801F84C0(pPlayer);
        u8* pIcon = fn_801F8534(pPlayer);
        pObj->mpLayout->findTextBox((const char*)(lbl_803889A0 + 0x36))
            ->setMessage(pMessage, 0x73A0, 0, 2, pIcon, pName);

        fn_801FBCA8(pObj);
        fn_801FBA98(pObj);

        void* pMgr740 = lbl_804BF740;
        if ((s32)fn_801F9404(pMgr740) < (s32)fn_801F9410(pMgr740)) {
            pObj->mpPanes[10]->SetVisible(true);
        } else {
            pObj->mpPanes[10]->SetVisible(false);
        }

        pObj->mUnk5C = 2;
        pObj->mUnk60 = lbl_804C20F0;
    }
        // fall through
    case 2:
        fn_801FBBD4((UnkIntroMedalPanes*)pObj);
        pObj->mpLayout->calc();

        if (pObj->mpAnmObj08->isFinished()) {
            if ((s32)fn_801F7FE4((void*)fn_801F9390(lbl_804BF740, -1)) == 4) {
                for (int i = 0; i < 3; i++) {
                    pObj->mpEffects[i]->create();
                }
            }
            fn_801D19DC(((UnkIntroMedalMgr*)lbl_804BF730)->field_98, player);
            pObj->mUnk5C = 3;
        }

        pObj->mUnk64 = 1;
        break;
    case 3: {
        fn_801FF988((void*)((UnkIntroMedalMgr*)lbl_804BF730)->field_7C);
        fn_801FBBD4((UnkIntroMedalPanes*)pObj);
        pObj->mpLayout->calc();

        if (fn_801D1948(((UnkIntroMedalMgr*)lbl_804BF730)->field_98) == 0) {
            fn_801FF94C((void*)((UnkIntroMedalMgr*)lbl_804BF730)->field_7C, 0);
            fn_801EE518(lbl_804BF730, 0);
        } else {
            fn_801FF94C((void*)((UnkIntroMedalMgr*)lbl_804BF730)->field_7C, 1);
            fn_801EE518(lbl_804BF730, 1);
            fn_801FF958((void*)((UnkIntroMedalMgr*)lbl_804BF730)->field_7C, player);
            if (fn_801FF9B0((void*)((UnkIntroMedalMgr*)lbl_804BF730)->field_7C) != 0) {
                pObj->mpLayout->unbindAllAnmObj();
                pObj->mpLayout->bindAnmObj(pObj->mpAnmObj0C);
                pObj->mpAnmObj0C->restart();
                for (int i = 0; i < 3; i++) {
                    pObj->mpEffects[i]->forceKill();
                }
                pObj->mUnk5C = 4;
            }
        }

        pObj->mUnk64 = 1;
        break;
    }
    case 4:
        pObj->mpLayout->calc();
        if (pObj->mpAnmObj0C->isFinished()) {
            pObj->mUnk5C = 5;
        }
        pObj->mUnk64 = 1;
        break;
    case 5:
        pObj->mUnk64 = 0;
        break;
    }

    if (pObj->mUnk65 == 0) {
        if (pObj->mUnk60 > lbl_804BDD00) {
            fn_801EE3C8(lbl_804BF730);
            pObj->mUnk65 = 1;
        }
        if (pObj->mUnk60 >= lbl_804C20F0) {
            pObj->mUnk60 += lbl_804C2100;
        }
    }

    if (pObj->mpPanes[5] != NULL) {
        UnkPane* pPane5 = (UnkPane*)pObj->mpPanes[5];
        nw4r::math::VEC3 pos(pPane5->field_90, pPane5->field_A0, pPane5->field_B0);
        for (int i = 0; i < 3; i++) {
            pObj->mpEffects[i]->setPos(pos);
            pObj->mpEffects[i]->update();
        }
    }
}
