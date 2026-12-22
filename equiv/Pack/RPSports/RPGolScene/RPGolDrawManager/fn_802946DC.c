// Behaviour-equivalent tier: the golf draw manager's per-frame draw path dispatch,
// written from the disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <egg/gfxe/eggDrawGX.h>

#include <Pack/RPKernel/RPSysTextWriter.h>
#include <Pack/RPSports/RPGolScene/RPGolCameraManager.h>
#include <Pack/RPSports/RPGolScene/RPGolFieldManager.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayerManager.h>
#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>

extern "C" {
extern RPGolFieldManager* lbl_804BF868;
extern RPGolPlayerManager* lbl_804BF8D0;
extern RPGolWindMode* lbl_804BF8C4;
extern RPGolCameraManager* lbl_804BF860;
extern s32 lbl_804BDC0C;
extern u8 lbl_804BF615;

void fn_80290BA4(RPGolFieldManager* pObj);
void fn_8029B2FC(void* pObj);
void fn_802917A0(RPGolFieldManager* pObj);
void fn_802A27E0(RPGolPlayerManager* pObj);
void fn_80291268(RPGolFieldManager* pObj);
void fn_8029126C(RPGolFieldManager* pObj);
s32 fn_8029CB14(void);
s32 fn_8028ED30(RPGolCameraManager* pMgr);
}

/**
 * @brief Tests whether the draw path is ready
 *
 * @return 1 when ready
 */
static s32 isDrawPathReady(void) {
    if (fn_8029CB14() != 0) {
        return 1;
    }
    if (lbl_804BF8C4->m94 == 1 && fn_8028ED30(lbl_804BF860) != 0) {
        return 1;
    }
    return 0;
}

/**
 * @brief Draws the shadow volume for the current path state
 */
extern "C" void fn_802946DC(void) {
    RPSysTextWriter::instance()->SetDrawFlag(0);
    fn_80290BA4(lbl_804BF868);

    switch (lbl_804BF615) {
    case 0:
        if (lbl_804BDC0C == 9) {
            EGG::DrawGX::BeginDrawShadowVolume(1);
            fn_8029B2FC(lbl_804BF890);
        } else if (lbl_804BDC0C == 6) {
            fn_802917A0(lbl_804BF868);
            fn_802A27E0(lbl_804BF8D0);
        }
        break;
    case 4:
        if (isDrawPathReady() == 0 && lbl_804BDC0C == 2) {
            fn_80291268(lbl_804BF868);
        }
        break;
    case 5:
        if (isDrawPathReady() == 0 && lbl_804BDC0C == 2) {
            fn_8029126C(lbl_804BF868);
        }
        break;
    default:
        break;
    }
}
