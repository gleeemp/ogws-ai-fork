#include <types.h>

#include <Pack/RPKernel.h>
#include <Pack/RPSystem.h>

#include <Pack/RPSports/RPSportsCommon/RPSysLytPlayerSelect.h>

// Functions defined in this unit
extern "C" void fn_801DDEE0(RPSysLytPlayerSelect* pThis, s32 flag);
extern "C" void fn_801DDF9C(RPSysLytPlayerSelect* pThis, s32 idx, s32 a,
                            s32 b);
extern "C" void fn_801DE31C(RPSysLytPlayerSelect* pThis, s32 idx, s32 a);
extern "C" void fn_801DE958(RPSysLytPlayerSelect* pThis, s32 idx, s32 a,
                            s32 b);

extern "C" const char lbl_80385B28[];

extern "C" void fn_801DF520(RPSysLytPlayerSelect* pThis) {
    s32 i;
    nw4r::lyt::Pane* pPane;

    pThis->mpLayout->unbindAllAnmObj();

    pPane = pThis->mpLayout->findPane(lbl_80385B28 + 0x555);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[0], pPane, true);
    RPSysLayout::unbindAnmObjToPane(pThis->mAnmObjs[1], pPane, true);
    RPSysLayout::bindAnmObjToPane(pThis->mAnmObjs[0], pPane, true);
    pThis->mAnmObjs[0]->restart();

    pPane = pThis->mpLayout->findPane(lbl_80385B28 + 0x53B);
    RPSysLayout::bindAnmObjToPane(pThis->mAnmObjs[30], pPane, true);
    pPane = pThis->mpLayout->findPane(lbl_80385B28 + 0x548);
    RPSysLayout::bindAnmObjToPane(pThis->mAnmObjs[30], pPane, true);
    pThis->mAnmObjs[30]->restart();
    pThis->mAnmObjs[30]->stop();

    for (i = 0; i < 15; i++) {
        pThis->mSlots[i] = -1;
        if (i >= 3) {
            fn_801DE31C(pThis, i, 0);
        } else {
            fn_801DDF9C(pThis, i, 0, 0);
        }
    }

    pPane = pThis->mpLayout->findPane(lbl_80385B28 + 0x523);
    RPSysLayout::forceBindAnmObjToPane(pThis->mAnmObjs[26], pPane, false);
    pPane = pThis->mpLayout->findPane(lbl_80385B28 + 0x52F);
    RPSysLayout::forceBindAnmObjToPane(pThis->mAnmObjs[27], pPane, false);

    pThis->mAnmObjs[26]->restart();
    pThis->mAnmObjs[27]->restart();

    pThis->mAnmObjs[26]->setPlayMode(RPSysFrameCtrl::EPlayMode_Loop);
    pThis->mAnmObjs[27]->setPlayMode(RPSysFrameCtrl::EPlayMode_Loop);

    fn_801DE958(pThis, 0, 0, 1);
    fn_801DE958(pThis, 1, 0, 1);
    fn_801DDEE0(pThis, 0);
}
