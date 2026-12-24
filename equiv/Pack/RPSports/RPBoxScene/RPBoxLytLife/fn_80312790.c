// Equivalent tier: shows the life gauge and refreshes its effects.
//
// Retail sets the effect group and every segment's two effects to opaque
// white, runs the sweep update, and on the first call creates the effects
// and enables drawing for the group and all ten segments.
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSports/RPBoxScene/RPBoxLytLife.h>

extern "C" void fn_80311E10(Unk80311DB8* pObj, f32 farg0, f32 farg1);

extern "C" void fn_80312790(Unk80311DB8* pObj, f32 farg0, f32 farg1) {
    pObj->mp8->setColor((u8)0xFF);

    for (int i = 0; i < 10; i++) {
        Unk80311DB8Sub* pSub = pObj->mpArr[i];
        pSub->m50 = 0xFF;
        for (u8 j = 0; j < 2; j++) {
            pSub->mp70[j]->setColor(0xFF, 0xFF, 0xFF, 0xFF);
        }
    }

    fn_80311E10(pObj, farg0, farg1);

    if (pObj->m34 == 0) {
        pObj->mp8->create();
        pObj->m34 = 1;
        pObj->mp8->setDisableDraw(pObj->m34 == 0);
        for (int i = 0; i < 10; i++) {
            pObj->mpArr[i]->m34 = 1;
        }
    }
}
