// Behaviour-equivalent tier: the player-select layout's animation swap - the
// current pane's animations unbound, the second push animation object bound to
// it and rewound to its start frame, then the two system sound effects of the
// current screen state played on the remote speaker.
#include <Pack/RPSports/RPSportsCommon/RPSports_801E7EB4.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>

extern "C" char lbl_80387168[];

extern "C" void fn_801E85CC(Unk801E7EB4Layout* p) {
    p->mpUnk3C[p->mUnk18]->UnbindAllAnimation(true);
    RPSysLayout::forceBindAnmObjToPane(p->mpUnk2C[1][p->mUnk18],
                                      p->mpUnk3C[p->mUnk18], true);
    p->mpUnk2C[1][p->mUnk18]->restart();

    if (p->mUnk1C == 0) {
        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            lbl_80387168 + 0x107, (u32)p->mUnk6C);
        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            lbl_80387168 + 0x125, (u32)p->mUnk6C);
    } else {
        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            lbl_80387168 + 0x143, (u32)p->mUnk6C);
        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            lbl_80387168 + 0x15E, (u32)p->mUnk6C);
    }
}
