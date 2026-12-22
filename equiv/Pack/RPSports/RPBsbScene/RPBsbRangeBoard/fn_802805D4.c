#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoard.h>
#include <Pack/RPSports/RPBsbScene/RPBsbGameResult.h>

extern "C" void fn_80271ADC(void* pObj);
extern "C" void fn_801BFD48(void* pObj, s32 a, s32 b);
extern "C" void fn_802717CC(void* pObj, void* pSub);
extern "C" void fn_8027169C(void* pObj, void* pSub);
extern "C" void fn_80253DBC(void* pObj, s32 arg);
extern "C" void fn_8025F390(void* pObj, s32 arg);
extern "C" void fn_80257568(void* pObj, void* pArg);
extern "C" void fn_802574C0(void* pObj, void* pArg);

extern "C" float lbl_804BE5B0;
extern "C" float lbl_804BE5B4;
extern "C" float lbl_804BE5B8;
extern "C" float lbl_804BE5BC;
extern "C" float lbl_804BE5C0;
extern "C" float lbl_804C3D10;

extern "C" void fn_802805D4(u8* pThis) {
    RPBsbRangeBoard* board = (RPBsbRangeBoard*)pThis;

    fn_80271ADC(board);
    board->mpGame->reset();
    fn_801BFD48(board->mpGame, 0x3FFE, 0);
    fn_802717CC(board, board->mpUnk11C);
    fn_8027169C(board, board->mpUnk120);

    RPBsbRangeBoardTarget* pTarget = board->mpTargets;
    for (s32 i = 0; i < 0x32; i++) {
        fn_80253DBC(pTarget, 0);
        pTarget++;
    }

    RPBsbRangeBoardObj120* obj120 = board->mpUnk120;
    fn_8025F390(obj120->mpUnk2A8, 1);
    obj120->mUnk298 = lbl_804C3D10;
    obj120->mUnk29C = lbl_804BE5B4;
    obj120->mUnk28C = lbl_804BE5B8;
    obj120->mUnk290 = lbl_804BE5BC;
    obj120->mUnk294 = lbl_804BE5C0;
    board->mpUnk11C->mUnk48C = lbl_804BE5B0;

    RPBsbRangeBoardObj100Inner* q = board->mpUnk100->mpUnk0;
    fn_80257568(q, board->mpUnk120);
    fn_802574C0(q, board->mpUnk11C);

    f32 zero = lbl_804C3D10;
    board->mUnk1D0 = 0;
    board->mAlt1E0.mUnk1E0 = -1;
    board->mUnk1D4Int = 0;
    board->mUnk1D8 = 0;
    board->mUnk1DC = 0;
    board->mAlt1E0.mUnk1E4 = zero;
}
