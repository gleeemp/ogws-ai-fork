// Behaviour-equivalent tier: the value widget's animation reset, written from
// the disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>

extern "C" void fn_80247170(Unk80244D98* pObj) {
    pObj->mFlags = 4;
    pObj->mpLayout->startDynAnmOut(0);
    pObj->mNumber = -1;
    pObj->mpLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(pObj->mpAnm, pObj->mpPane, true);
    pObj->mpAnm->restart();
    pObj->mNumber = 0;
}
