#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80260314.h>
#include <Pack/types_pack.h>

// Declarations of functions defined in other units
extern "C" void fn_801BEB18(void* pMtx);
extern "C" u8* fn_801C141C(RPSysKokeshi* pObj, u8 arg);
extern "C" u8* fn_801C1444(RPSysKokeshi* pObj);
extern "C" u8* fn_801C143C(RPSysKokeshi* pObj);

// Declarations of data defined in other units
extern f32 lbl_804C3418;
extern f32 lbl_804C3408;

/**
 * @brief Resets the object's state
 *
 * @param pObj Object
 */
extern "C" void fn_80259688(Unk80260314Obj* pObj) {
    f32 zero = lbl_804C3418;
    pObj->mUnk70.z = zero;
    pObj->mUnk70.y = zero;
    pObj->mUnk70.x = zero;
    pObj->mUnkE8.z = zero;
    pObj->mUnkE8.y = zero;
    pObj->mUnkE8.x = zero;

    fn_801BEB18(&pObj->mMtx7C);
    fn_801BEB18(&pObj->mMtxAC);

    // Constants are reloaded after the calls: keeping one live across them
    // would spill it through a paired-single store the retail function never uses.
    zero = lbl_804C3418;
    f32 one = lbl_804C3408;
    pObj->mUnk11C = 0;
    pObj->mUnk118 = one;
    pObj->mUnk120 = zero;
    pObj->mUnk124 = 0;
    pObj->mUnk128 = zero;
    pObj->mUnk144 = one;
    pObj->mUnk150 = zero;
    pObj->mUnk14C = zero;
    pObj->mUnk148 = zero;

    fn_801C141C(pObj->mpKokeshi, pObj->mUnkF5);

    // Both body and nigaoe models get the 0xC pair at offsets 3 and 4
    RPGrpModel* pBody = pObj->mpKokeshi->GetBodyModel();
    *((u8*)pBody + 3) = 0xC;
    *((u8*)pBody + 4) = 0xC;

    RPGrpModel* pNigaoe = pObj->mpKokeshi->GetNigaoeModel();
    *((u8*)pNigaoe + 3) = 0xC;
    *((u8*)pNigaoe + 4) = 0xC;

    fn_801C1444(pObj->mpKokeshi)[3] = 0xC;
    fn_801C1444(pObj->mpKokeshi)[4] = 0xC;
    fn_801C143C(pObj->mpKokeshi)[3] = 0xC;
    fn_801C143C(pObj->mpKokeshi)[4] = 0xC;
}
