// Behaviour-equivalent tier: sets up the Pack title scene's objects and state.
#include <types.h>

#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>
#include <Pack/RPSports/RPSportsCommon.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_8020AF18.h>

// Data defined in this unit
extern "C" u32 lbl_804BF718;

// Functions and constructors defined in other units
extern "C" void fn_801CCB4C(void* pObj);
extern "C" void* __ct__11Unk803C3508Fv(void* pObj);
extern "C" void* fn_8020A110(void* pObj);
extern "C" void* fn_801D2684(void* pObj);

/**
 * @brief Sets up the title screen scene
 *
 * @param pObj Scene
 */
extern "C" void fn_801EBEBC(RPSportsPackTitleScene* pObj) {
    fn_801CCB4C(pObj);
    lbl_804BF718 = (u32)pObj;

    void* p = ::operator new(0xC);
    if (p != NULL) {
        p = __ct__11Unk803C3508Fv(p);
    }
    pObj->mpUnk90 = (Unk803C3508*)p;

    RPUtlGameResourceMgr::create();

    p = ::operator new(0x48);
    if (p != NULL) {
        p = fn_8020A110(p);
    }
    pObj->mpUnk8C = (Unk8020A110*)p;

    pObj->mpUnk94 = new Unk8020B294();

    p = ::operator new(0x8);
    if (p != NULL) {
        p = fn_801D2684(p);
    }
    pObj->mpUnk9C = (Unk801D2684*)p;

    pObj->mState = 0x11;

    RPSysCursorDrawMgr::instance()->startDpdCheck();
    RPSysCursorDrawMgr::instance()->createActiveCursor();

    for (int i = 3; i >= 0; i--) {
        pObj->unk54[i].unk4 = 0;
        pObj->unk54[i].unk8 = 0;
    }

    if (pObj->getCreatorSceneID() == 0) {
        nw4r::ut::Color color = -1;
        pObj->setFadeColor(color);
    } else {
        nw4r::ut::Color color = 0xFF;
        pObj->setFadeColor(color);
    }
}
