// Behaviour-equivalent tier: fn_80313F60 as clean C, certified by equiv_test.py.
#include <Pack/RPSports/RPBowScene/RPBowScene.h>
#include <Pack/RPSports/RPBowScene/RPBowSceneObjects.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/types_pack.h>

extern "C" {
void fn_80313E68(RPBowScene* pScene);
void fn_80313CCC(RPBowScene* pScene, int mode);
int fn_801F9410(void* pObj);
void* fn_801F9390(void* pLayout, int index);
int fn_801F8494(void* pMgr);

extern f32 lbl_804C5AE0;
extern void* lbl_804BF740;
}

struct Unk80313F60Mode {
    u8 pad_00[0x8]; // at 0x00
    u32 unk08;      // at 0x08
    u32 unk0C;      // at 0x0C
};

extern Unk80313F60Mode* lbl_804BF708;

extern "C" void fn_80313F60(RPBowScene* pScene) {
    fn_80313E68(pScene);
    pScene->unkPtr_0x120 = NULL;
    pScene->unk_0xE8 = lbl_804C5AE0;
    pScene->unk_0x11C = 0;

    if (lbl_804BF740 != NULL) {
        pScene->unk_0x124 = fn_801F9410(lbl_804BF740);

        if (pScene->unk_0x124 < 1) {
            pScene->unk_0x124 = 1;
        }
    }

    for (int i = 0; i < 4; i++) {
        void* pPad = fn_801F9390(lbl_804BF740, i);

        if (pPad != NULL) {
            pScene->unk_0x10C[i] = (fn_801F8494(pPad) == 0) ? 1 : 0;
        }
    }

    if (lbl_804BF708 != NULL) {
        switch (lbl_804BF708->unk08) {
        case 0:
        case 1:
            pScene->unk_0x124 = 1;

            if (lbl_804BF708->unk08 == 0) {
                pScene->unk_0x138 = 1;
            } else {
                pScene->unk_0x138 = 0;
            }

            switch (lbl_804BF708->unk0C) {
            case 0:
                fn_80313CCC(pScene, 3);
                break;
            case 1:
                fn_80313CCC(pScene, 1);
                break;
            case 2:
                fn_80313CCC(pScene, 2);
                break;
            }
            break;
        default:
            fn_80313CCC(pScene, 0);
            break;
        }
    }
}
