// Behaviour-equivalent tier: fn_80237888 as clean C, certified by equiv_test.py.
#include <Pack/RPSports/RPTnsScene.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80235CD0.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80227C3C.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>

extern "C" {
void fn_8021D2D0(void* pArg);
void fn_802209F4(void* pArg, int value);
void fn_80220BB0(void* pArg, int value, void* pArg3);
void fn_80227F3C(void* pArg);
void fn_80231E30(void* pArg1, void* pArg2);
void* fn_802340D4(void* pArg);
void fn_80234128(void* pArg, int value);

extern u8* lbl_804BF768;
extern u8* lbl_804BDDD0;
extern u8 lbl_803C39D8[];
}

extern "C" void fn_80237888(void) {
    Unk80244BF768* pCtx = (Unk80244BF768*)lbl_804BF768;
    Unk80244D94Player** pPlayers = pCtx->mppPlayer;
    Unk802356E4Mgr* pMgr = pCtx->mpMgr;
    Unk80227C3C* pScene = pMgr->mpScene;

    fn_802209F4(pPlayers, 1);
    fn_80227F3C(pScene);
    fn_80231E30(pCtx->mpUnk14, fn_802340D4(pMgr));

    for (int i = 3; i >= 0; i--) {
        fn_80220BB0(pPlayers, i, NULL);
        fn_8021D2D0(pPlayers[i + 1]);
    }

    lbl_804BDDD0 = lbl_803C39D8;
    fn_80234128(((Unk80244BF768*)lbl_804BF768)->mpMgr, 7);
}
