#include <Pack/RPSports/RPBsbScene/RPBsb_80265870.h>
#include <Pack/RPSports/RPBsbScene/RPBsbAreaHit.h>
#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoardData.h>
#include <Pack/RPSports/RPBsbScene/RPBsbVsGame.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80274934.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80275104.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80275710.h>
#include <Pack/RPSports/RPBsbScene/RPBsbGame.h>

// Extern Data
extern void* lbl_804BF740;
extern const f32 lbl_804C380C;

// Extern Functions
extern "C" u32 fn_801F93C4(void* pMgr, s32 index);
extern "C" u32 fn_801F93FC(void* pMgr);
extern "C" void fn_80271A50(Unk803C6148* pObj, s32 index);
extern "C" void fn_8025749C(void* pOut, void* pIn);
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
extern "C" f32 fn_80271900(Unk803C6148* pObj);

/**
 * @brief Builds the targets, the widgets and the layouts of this shot actor
 *
 * @param pObj Shot actor
 * @param pArg Argument object
 */
// TODO(fork): the owner stores at 0x12C+4 and 0x130+4 are untyped.
extern "C" void fn_8026FBFC(Unk803C6148* pObj, Unk80282BC8Arg* pArg) {
    struct Vec {
        f32 x, y, z;
    } v8;

    void* pMgr = lbl_804BF740;
    u8* p;

    ((RPBsbGame*)pObj)->RPBsbGame::VF_0x18((RPBsbTimer*)pArg);
    fn_8025749C(&v8, pArg->mpUnk00);

    p = (u8*)new RPBsbUmpire();
    pObj->mpUnk118 = (Unk8026F118*)p;
    fn_80268894(p, &v8);
    pObj->mpUnk118->mpUnkF0 = pObj;

    if ((p = (u8*)::operator new(0x50)) != NULL) {
        p = (u8*)fn_8026DB18(p, pObj->mpUnk110);
    }
    pObj->mpUnk12C = (Unk80282BC8Obj*)p;
    *(void**)(p + 4) = pArg;

    if ((p = (u8*)::operator new(0x88)) != NULL) {
        p = (u8*)fn_8026CEA0(p);
    }
    pObj->mpUnk130 = (Unk8026F130*)p;
    *(void**)(p + 4) = pArg;

    pObj->mpUnk124 = (Unk803C591C*)__construct_new_array(
        ::operator new[](0x13D0), (void*)fn_8025EBE8, (void*)fn_8025EB90, 0x4F0,
        4);

    for (s32 i = 0; i < 4; i++) {
        Unk803C591C* pTarget = &pObj->mpUnk124[i];

        pTarget->mUnk34 = 0;
        fn_802591CC(pTarget, i, fn_801F93C4(lbl_804BF740, i));
        pTarget->mUnk114 = 0;
        pTarget->unk24();
        fn_802589B8(pTarget, pObj->mpUnk12C);
        pTarget->mVecDC.x = v8.x;
        pTarget->mVecDC.y = v8.y;
        pTarget->mVecDC.z = v8.z;
        fn_801F9390(pMgr, i);
        pTarget->mUnkF5 = fn_801F8470();
        pTarget->mUnk286 = 1;
        pTarget->mUnk284 = 0;
    }

    fn_80271B7C(pObj);

    if ((p = (u8*)::operator new(0x94)) != NULL) {
        p = (u8*)fn_80254340(p);
    }
    pObj->mpUnk128 = (Unk8026F128*)p;
    ((Unk8026F128*)p)->VF_0xC();

    Unk8026F128* pMotion = pObj->mpUnk128;
    pMotion->mUnk18 = lbl_804C380C;
    pMotion->mUnk1C = lbl_804C380C;
    pMotion->mUnk20 = lbl_804C380C;

    Unk8027B9C0Obj* pSpeed = new Unk8027B9C0Obj();
    pObj->mpUnk210 = pSpeed;
    pSpeed->create();

    p = (u8*)new Unk803C66A8(
        pObj->mpUnk128, *(const RPUtlVec3*)&v8, fn_80271900(pObj));
    pObj->mpUnk204 = (Unk80282BC8Widget*)p;
    ((Unk80282BC8Widget*)p)->unk0C();
    pObj->mpUnk204->mpUnk14 = pObj->mpUnk210;

    p = (u8*)new Unk803C66F8();
    pObj->mpUnk208 = (Unk80282BC8Widget*)p;
    ((Unk80282BC8Widget*)p)->unk0C();
    pObj->mpUnk208->mpUnk14 = pObj->mpUnk210;

    Unk8027BE84Obj* pHit = new Unk8027BE84Obj();
    pObj->mpUnk214 = pHit;
    pHit->create();

    p = (u8*)new RPBsbState();
    pObj->mpUnk20C = (Unk80282BC8Widget*)p;
    ((Unk80282BC8Widget*)p)->unk0C();
    pObj->mpUnk20C->mpUnk14 = pObj->mpUnk214;
}
/**
 * @brief Starts the four targets and the widgets of this actor
 *
 * @param pObj Shot actor
 */
extern "C" void fn_8026FB18(Unk803C6148* pObj) {
    ((RPBsbGame*)pObj)->RPBsbGame::VF_0x1C();
    pObj->mpUnk128->VF_0x10();

    for (s32 i = 0; i < 4; i++) {
        pObj->mpUnk124[i].unk28();
    }

    pObj->mpUnk11C->unk28();

    pObj->mpUnk20C->unk10();
    pObj->mpUnk208->unk10();
    pObj->mpUnk210->init();
    pObj->mpUnk214->init();
}

/**
 * @brief Stops the selected target and releases the widgets of this actor
 *
 * @param pObj Shot actor
 */
extern "C" void fn_8026FA2C(Unk803C6148* pObj) {
    ((RPBsbGame*)pObj)->RPBsbGame::VF_0x20();
    pObj->mpUnk128->VF_0x14();

    u32 index = fn_801F93FC(lbl_804BF740);
    fn_80271A50(pObj, index);
    pObj->mpUnk110->mUnk04 = fn_801F93C4(lbl_804BF740, index);

    pObj->mpUnk11C->unk2C();

    pObj->mpUnk20C->unk14();
    pObj->mpUnk208->unk14();
    pObj->mpUnk204->unk14();
    pObj->mpUnk210->reset();
    pObj->mpUnk214->reset();
}
