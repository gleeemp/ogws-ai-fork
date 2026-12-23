#include <Pack/RPSports/RPBsbScene/RPBsbAreaHit.h>
#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoard.h>
#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoardData.h>
#include <Pack/RPSports/RPBsbScene/RPBsbVsGame.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>

// Extern Data
extern void* lbl_804BF740;

// Extern Functions
extern "C" u32 fn_801F93C4(void* pMgr, s32 index);
extern "C" void fn_80271A50(Unk803C6148* pObj, s32 index);
extern "C" void fn_80272A5C(Unk803C6148* pObj, Unk80282BC8Arg* pArg);
extern "C" void fn_8025749C(void* pOut, void* pIn);
extern "C" void* fn_80268A30(void* pObj);
extern "C" void fn_80268894(void* pObj, void* pArg);
extern "C" void* fn_8026DB18(void* pObj, void* pArg);
extern "C" void* fn_8026CEA0(void* pObj);
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                      u32 elemSize, u32 count);
extern "C" void fn_8025EBE8();
extern "C" void fn_8025EB90();
extern "C" void fn_802591CC(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_802589B8(void* pObj, void* pArg);
extern "C" void fn_801F9390(void* pLayout, s32 index);
extern "C" s32 fn_801F8470();
extern "C" void fn_80271B7C(Unk803C6148* pObj);
extern "C" void* fn_80254340(void* pObj);
extern "C" void* fn_8027BE40(void* pObj);
extern "C" void* fn_80275384(void* pObj, void* pArg1, void* pVec, f32 value);
extern "C" f32 fn_80271900(Unk803C6148* pObj);
extern "C" void* fn_802759E4(void* pObj);
extern "C" void* fn_8027C2AC(void* pObj);
extern "C" void* fn_80274B54(void* pObj);

/**
 * @brief Builds the targets, the widgets and the layouts of this shot actor
 *
 * @param pObj Shot actor
 * @param pArg Argument object
 */
extern "C" void fn_8026FBFC(Unk803C6148* pObj, Unk80282BC8Arg* pArg) {
    nw4r::math::VEC3 vec;
    void* pMgr = lbl_804BF740;
    void* p;

    fn_80272A5C(pObj, pArg);
    fn_8025749C(&vec, pArg->mpUnk00);

    if ((p = ::operator new(0x18C)) != NULL) {
        p = fn_80268A30(p);
    }
    pObj->mpUnk118 = (Unk8026F118*)p;
    fn_80268894(p, &vec);
    pObj->mpUnk118->mpUnkF0 = pObj;

    RPBsbRangeBoardObj130* pWidget =
        (RPBsbRangeBoardObj130*)::operator new(0x50);
    if (pWidget != NULL) {
        pWidget =
            (RPBsbRangeBoardObj130*)fn_8026DB18(pWidget, pObj->mpUnk110);
    }
    pObj->mpUnk12C = (Unk80282BC8Obj*)pWidget;
    pWidget->mpUnk04 = pArg;

    pWidget = (RPBsbRangeBoardObj130*)::operator new(0x88);
    if (pWidget != NULL) {
        pWidget = (RPBsbRangeBoardObj130*)fn_8026CEA0(pWidget);
    }
    pObj->mpUnk130 = (Unk8026F130*)pWidget;
    pWidget->mpUnk04 = pArg;

    pObj->mpUnk124 = (Unk803C591C*)__construct_new_array(
        ::operator new[](0x13D0), (void*)fn_8025EBE8, (void*)fn_8025EB90, 0x4F0,
        4);

    for (s32 i = 0; i < 4; i++) {
        Unk803C591C* pTarget = &pObj->mpUnk124[i];

        pTarget->mUnk34 = 0;
        fn_802591CC(pTarget, i, fn_801F93C4(pMgr, i));
        pTarget->mUnk114 = 0;
        pTarget->unk24();
        fn_802589B8(pTarget, pObj->mpUnk12C);
        pTarget->mVecDC = vec;
        fn_801F9390(pMgr, i);
        pTarget->mUnkF5 = fn_801F8470();
        pTarget->mUnk286 = 1;
        pTarget->mUnk284 = 0;
    }

    fn_80271B7C(pObj);

    if ((p = ::operator new(0x94)) != NULL) {
        p = fn_80254340(p);
    }
    pObj->mpUnk128 = (Unk8026F128*)p;
    pObj->mpUnk128->VF_0xC();
    pObj->mpUnk128->mUnk18 = 1.0f;
    pObj->mpUnk128->mUnk1C = 1.0f;
    pObj->mpUnk128->mUnk20 = 1.0f;

    if ((p = ::operator new(0x30)) != NULL) {
        p = fn_8027BE40(p);
    }
    pObj->mpUnk210 = (Unk8027B9C0Obj*)p;
    pObj->mpUnk210->create();

    if ((p = ::operator new(0x38)) != NULL) {
        p = fn_80275384(p, pObj->mpUnk128, &vec, fn_80271900(pObj));
    }
    pObj->mpUnk204 = (Unk80282BC8Widget*)p;
    pObj->mpUnk204->unk0C();
    pObj->mpUnk204->mpUnk14 = pObj->mpUnk210;

    if ((p = ::operator new(0x30)) != NULL) {
        p = fn_802759E4(p);
    }
    pObj->mpUnk208 = (Unk80282BC8Widget*)p;
    pObj->mpUnk208->unk0C();
    pObj->mpUnk208->mpUnk14 = pObj->mpUnk210;

    if ((p = ::operator new(0x30)) != NULL) {
        p = fn_8027C2AC(p);
    }
    pObj->mpUnk214 = (Unk8027BE84Obj*)p;
    pObj->mpUnk214->create();

    if ((p = ::operator new(0x24)) != NULL) {
        p = fn_80274B54(p);
    }
    pObj->mpUnk20C = (Unk80282BC8Widget*)p;
    pObj->mpUnk20C->unk0C();
    pObj->mpUnk20C->mpUnk14 = pObj->mpUnk214;
}
