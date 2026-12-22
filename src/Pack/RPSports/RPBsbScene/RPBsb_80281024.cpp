#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsbField.h>
#include <Pack/RPSports/RPBsbScene/RPBsbGameResult.h>
#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoard.h>
#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoardData.h>

// Declarations of data defined in other units
extern "C" void* lbl_804BF740;

// Declarations of functions defined in other units
extern "C" void fn_80272908(RPBsbRangeBoard* pObj);
extern "C" void fn_802729E4(RPBsbRangeBoard* pObj);
extern "C" void fn_80271A50(RPBsbRangeBoard* pObj, u32 index);
extern "C" void* fn_801F93FC(void* pLayout);
extern "C" u32 fn_801F93C4(void* pLayout, void* index);
extern "C" void fn_80272A5C(RPBsbRangeBoard* pThis);
extern "C" void fn_8025749C(nw4r::math::VEC3* pOut, void* pIn);
extern "C" void* fn_80268A30(void* pObj);
extern "C" void fn_80268894(void* pObj, nw4r::math::VEC3* pPos);
extern "C" void* fn_8026DB18(void* pObj, void* pArg);
extern "C" void* fn_8026CEA0(void* pObj);
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 elemSize, u32 count);
extern "C" void fn_8025EBE8();
extern "C" void fn_8025EB90();
extern "C" void fn_802591CC(Unk803C591C* pObj, u32 value, s32 shift);
extern "C" void fn_802589B8(Unk803C591C* pObj, void* pArg);
extern "C" void fn_801F9390(void* pLayout, s32 index);
extern "C" s32 fn_801F8470();
extern "C" void fn_80271B7C(RPBsbRangeBoard* pThis);
extern "C" void* fn_80254340(void* pObj);
extern "C" void* fn_802542E8(void* pObj, int freeFlag);
extern "C" RPBsbGameResultLyt* fn_8028AE9C(RPBsbGameResultLyt* pObj);

/**
 * @brief Cleans up the objects of this unit
 *
 * @param pThis Object
 */
extern "C" void fn_802810E0(RPBsbRangeBoard* pThis) {
    fn_802729E4(pThis);

    pThis->mpGame->init();

    RPBsbField* pField = pThis->mpFields;
    for (int i = 0; i < 0x32; i++) {
        pField->VF_10();
        pField++;
    }

    for (int i = 0; i < 4; i++) {
        pThis->mpUnk124[i].unk28();
    }

    pThis->mpUnk11C->unk28();
}

/**
 * @brief Sets up the objects of this unit
 *
 * @param pThis Object
 */
extern "C" void fn_80281024(RPBsbRangeBoard* pThis) {
    fn_80272908(pThis);

    RPBsbField* pField = pThis->mpFields;
    for (int i = 0; i < 0x32; i++) {
        pField->VF_14();
        pField++;
    }

    void* index = fn_801F93FC(lbl_804BF740);
    fn_80271A50(pThis, (u32)index);
    pThis->mpUnk110->mUnk04 = fn_801F93C4(lbl_804BF740, index);

    pThis->mpUnk11C->unk2C();
    pThis->mpGame->reset();
}

/**
 * @brief Constructs the objects of this unit
 *
 * @param pThis Range board object
 * @param pArg Setup argument object
 */
extern "C" void fn_802811A0(RPBsbRangeBoard* pThis, Unk80282BC8Arg* pArg) {
    nw4r::math::VEC3 v;
    void* pMgr = lbl_804BF740;

    fn_80272A5C(pThis);
    fn_8025749C(&v, pArg->mpUnk00);

    RPBsbRangeBoardObj118* pObj118 =
        (RPBsbRangeBoardObj118*)::operator new(0x18C);
    if (pObj118 != NULL) {
        pObj118 = (RPBsbRangeBoardObj118*)fn_80268A30(pObj118);
    }
    pThis->mpUnk118 = pObj118;
    fn_80268894(pObj118, &v);
    pThis->mpUnk118->mpOwner = pThis;

    RPBsbRangeBoardObj130* pObj130 =
        (RPBsbRangeBoardObj130*)::operator new(0x50);
    if (pObj130 != NULL) {
        pObj130 =
            (RPBsbRangeBoardObj130*)fn_8026DB18(pObj130, pThis->mpUnk110);
    }
    pThis->mpUnk12C[0] = pObj130;
    pObj130->mpUnk04 = pArg;

    pObj130 = (RPBsbRangeBoardObj130*)::operator new(0x88);
    if (pObj130 != NULL) {
        pObj130 = (RPBsbRangeBoardObj130*)fn_8026CEA0(pObj130);
    }
    pThis->mpUnk12C[1] = pObj130;
    pObj130->mpUnk04 = pArg;

    pThis->mpUnk124 = (Unk803C591C*)__construct_new_array(
        ::operator new[](0x13D0), (void*)fn_8025EBE8, (void*)fn_8025EB90,
        0x4F0, 4);

    for (s32 i = 0; i < 4; i++) {
        Unk803C591C* e = &pThis->mpUnk124[i];
        e->mUnk34 = 0;
        fn_802591CC(e, i, fn_801F93C4(lbl_804BF740, (void*)i));
        e->mUnk114 = 0;
        e->unk24();
        fn_802589B8(e, pThis->mpUnk12C[0]);
        e->mVecDC.x = v.x;
        e->mVecDC.y = v.y;
        e->mVecDC.z = v.z;
        fn_801F9390(pMgr, i);
        e->mUnkF5 = fn_801F8470();
    }

    fn_80271B7C(pThis);

    pThis->mpFields = (RPBsbField*)__construct_new_array(
        ::operator new[](0x1CF8), (void*)fn_80254340, (void*)fn_802542E8,
        0x94, 0x32);

    f32 value = 1.0f;
    for (s32 j = 0; j < 0x32; j++) {
        RPBsbField* pField = &pThis->mpFields[j];
        pField->VF_0C();
        pField->mUnk18.x = value;
        pField->mUnk18.y = value;
        pField->mUnk18.z = value;
    }

    pThis->mpUnk128 = pThis->mpTargets;

    RPBsbGameResultLyt* pLyt = (RPBsbGameResultLyt*)::operator new(0x3C);
    if (pLyt != NULL) {
        pLyt = fn_8028AE9C(pLyt);
    }
    pThis->mpGame = pLyt;
    pThis->mpGame->create();
}
