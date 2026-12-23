#include <Pack/RPSports/RPBoxScene.h>

#include <Pack/RPSports/RPBoxScene/RPBox_803073D0.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>

#include <nw4r/lyt.h>

// Extern Data
extern const f32 lbl_804C58D8;

/**
 * @brief Resets the score animation and binds it to the score pane
 *
 * @param pPoint Object to update
 */
extern "C" void fn_80308810(Unk803C9FA0* pPoint) {
    pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[15]);
    pPoint->mppAnmObjs[15]->setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);
    pPoint->mppAnmObjs[15]->setRate(lbl_804C58D8);
    pPoint->mppAnmObjs[15]->restart();
    RPSysLayout::bindAnmObjToPane(pPoint->mppAnmObjs[15], pPoint->mppPanes[0],
                                 true);

    s32 frameNum = pPoint->mppAnmObjs[15]->getFrameCtrl().mEndFrame -
                   pPoint->mppAnmObjs[15]->getFrameCtrl().mStartFrame;

    pPoint->unkF4 = 9;
    pPoint->unk18 = frameNum;
    pPoint->unkE8 = frameNum;

    if (pPoint->unkF8) {
        pPoint->unk18 = 0;
        pPoint->mpLayout->unbindAnmObj(pPoint->mppAnmObjs[3]);
        pPoint->mppAnmObjs[3]->setPlayMode(RPSysFrameCtrl::EPlayMode_Reset);
        pPoint->mppAnmObjs[3]->stop();
        RPSysLayout::forceBindAnmObjToPane(pPoint->mppAnmObjs[3],
                                          pPoint->mppPanes[3], true);
    }
}
