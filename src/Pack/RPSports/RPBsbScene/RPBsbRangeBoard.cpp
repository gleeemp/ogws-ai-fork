#include <Pack/RPSports/RPBsbScene/RPBsbEnvironment.h>
#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoard.h>

#include <Pack/RPSports/RPBsbScene/RPBsbField.h>
#include <Pack/RPSports/RPBsbScene/RPBsbGameResult.h>
#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoardData.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80265870.h>
#include <Pack/RPUtility/RPUtlLerp.h>
#include <Pack/RPUtility/RPUtlObject.h>
#include <Pack/RPSports/RPBsbScene/RPBsbGame.h>

#include <nw4r/math.h>

// Extern Functions
extern "C" void fn_801C48F4(void* pObj, void* pSub);
extern "C" void fn_801C4900(void* pObj, void* pSub);
extern "C" void fn_801C4914(void* pObj);
extern "C" void fn_8024E9DC(void* pObj, s32 arg);
extern "C" void fn_8025889C(void* pObj);
extern "C" void fn_8028A9F0(void* pObj);
extern "C" void fn_80254AD0(void* buf, void* pArg);
extern "C" void fn_802640B0(void* pObj, s32 arg);
extern "C" void fn_80271994(void* pObj, void* a, void* b, void* c);
extern "C" s32 fn_801BFD0C(void* pObj);
extern "C" void fn_801BFD48(void* pObj, s32 a, s32 b);

extern "C" void fn_802805D4(u8* pThis);
extern "C" void fn_80271ADC(void* pObj);
extern "C" void fn_802717CC(void* pObj, void* pSub);
extern "C" void fn_8027169C(void* pObj, void* pSub);
extern "C" void fn_8025F390(void* pObj, s32 arg);
extern "C" void fn_802574C0(void* pObj, void* pArg);
float lbl_804BE570 = 70.0f;
float lbl_804BE574 = 50.0f;
float lbl_804BE578 = 120.0f;
float lbl_804BE57C = 80.0f;
float lbl_804BE580 = 60.0f;
float lbl_804BE584 = 20.0f;
float lbl_804BE588 = 60.0f;
float lbl_804BE58C = 80.0f;
float lbl_804BE590 = 80.0f;
float lbl_804BE594 = 60.0f;
u32 lbl_804BE598 = 30;
float lbl_804BE59C = 100.0f;
float lbl_804BE5A0 = 60.0f;
float lbl_804BE5A4 = 120.0f;
float lbl_804BE5A8 = 30.0f;
float lbl_804BE5AC = 120.0f;
float lbl_804BE5B0 = 30.0f;
float lbl_804BE5B4 = 1.5f;
float lbl_804BE5B8 = 20.0f;
float lbl_804BE5BC = 20.0f;
float lbl_804BE5C0 = 10.0f;
float lbl_804BE5C4 = 120.0f;
const u32 lbl_8038D6D8[6] = {99, 100, 101, 102, 103, 104};
extern "C" s32 fn_80256EDC(void* pObj, void* pArg, float f);
extern "C" s32 fn_802571A0(void* pObj, void* pBuf);
extern "C" void fn_80253470(void* pObj);
extern "C" void fn_8028A920(void* pObj, s32 arg);
extern "C" void fn_8028A878(void* pObj);
extern "C" void fn_8028A79C(void* pObj, s32 value);
extern "C" void fn_8025307C(void* pObj);
extern "C" void fn_80206AE8(void* pMsg);
extern "C" void fn_80206A10(void* pMsg, s32 arg, u32 value);
extern "C" void fn_80206A30(void* pMsg, s32 arg);
extern "C" void fn_801F9150(void* pObj, void* pMsg, s32 arg);
extern "C" s32 fn_80273E2C(void* pObj);
extern "C" s32 fn_80271C58(void* pObj);
extern "C" void fn_8026C63C(void* pObj, float f);
extern "C" void fn_8026884C(void* pObj);
extern "C" s32 fn_80264EEC(void* pObj);
extern "C" void fn_8026516C(void* pObj);
extern "C" void fn_802718EC(void* pObj, void* pSub);
extern "C" void fn_80270A64(void* pObj);
extern "C" void fn_80273950(void* pObj, s32 arg);
extern "C" void fn_80270A70(void* pObj, void* a, void* b, void* c);
extern "C" void fn_80265280(void* pObj);
extern "C" void fn_80278AF4(void* pObj, s32 arg);
extern "C" void fn_80253DBC(void* pObj, s32 arg);
extern "C" void fn_802718C8(void* pThis, float f);
extern "C" void fn_80270F58(void* pObj, s32 arg);
extern "C" void fn_80271564(void* pThis, float f);
extern "C" s32 fn_80271EE8(void* pObj);
extern "C" void fn_801BFD20(void* pObj);
extern "C" s32 fn_8024E9C8(void* pObj);
extern "C" void fn_8028A6C4(void* pObj, s32 arg);
extern "C" void fn_8028A730(void* pObj, u32 arg);
extern "C" void fn_8028A9FC(void* pObj);
extern "C" void fn_8028A850(void* pObj);
extern "C" void fn_8028A988(void* pObj, s32 arg);
extern "C" void fn_80280470(RPBsbRangeBoard* pThis, float f);
extern "C" void fn_80268754(void* pObj);
extern "C" void fn_80271170(void* pObj, s32 arg);
extern "C" void fn_80273F24(void* pObj, s32 arg, s32 arg2);
extern "C" s32 fn_80278AA0(void* pObj);
extern "C" int fn_80257074(void* pObj, void* pArg);
extern "C" int fn_80264F58(void* pObj, void* pArg);
extern "C" int fn_80265008(void* pObj);
extern "C" int fn_80265074(void* pObj, void* pArg);
extern "C" void fn_8027DB78(void* pObj);
extern "C" void fn_8024F148(void* pObj);
extern "C" void fn_8024F1FC(void* pObj);
extern "C" void fn_8024F204(void* pObj, s32 arg);
extern "C" void fn_80274CF0(void* pObj);
extern "C" void fn_801F5634(void* pObj, s32 a, s32 b, void* pBuf);
extern "C" void fn_80265108(void* pObj, s32 arg);
extern "C" void fn_8024F460(void* pObj);
extern "C" void fn_80274E54(void* pObj);
extern "C" void fn_80257568(void* pObj, void* pArg);
extern "C" void fn_8025E2A8(void* pObj, s32 arg);

// Extern Data
extern "C" const u8 lbl_804C3CE8;
extern "C" const u8 lbl_804C3CE9;
extern "C" const u8 lbl_804C3CEA;
extern "C" const u8 lbl_804C3CEB;

// Extern Data
extern "C" void* lbl_804BF740;
extern "C" float lbl_804BF830;
const u32 lbl_8038D6B0[10] = {28, 29, 30, 31, 32, 33, 34, 35, 36, 37};

extern "C" void fn_80270F14(void* pObj);
extern "C" void fn_80270EE8(void* pObj);
extern "C" void fn_802710CC(void* pObj, s32 arg);
extern "C" void fn_80271124(void* pObj, s32 arg);
extern "C" void fn_80271008(void* pObj, s32 arg);
extern "C" void fn_8026756C(void* pObj, s32 arg, s32 arg2);
extern "C" void fn_80289B44(void* pObj, void* arg, s32 a, s32 b);
extern "C" void fn_8027DA40(void* pObj, s32 a, s32 b);
extern "C" void fn_80268838(void* pObj);
extern "C" void fn_8024F4C4(void* pObj, s32 a, s32 b);
extern "C" void fn_80257610(u32 arg, s32 a);
extern "C" s32 fn_8024E9A4(void* pObj);
extern RPBsbEnvironment* lbl_804BF840;

class RangeBoardPmfObj {
public:
    void vfn_0x0();
};

struct RangeBoardCall8 {
    u32 unk0;                             // at 0x0
    RangeBoardPmfObj* mpObj;              // at 0x4
    void (RangeBoardPmfObj::*mpFunc)();    // at 0x8
};

struct RangeBoardCall14 {
    u32 unk0;                             // at 0x0
    RangeBoardPmfObj* mpObj;              // at 0x4
    u32 unk8[3];                          // at 0x8
    void (RangeBoardPmfObj::*mpFunc)();    // at 0x14
};

extern "C" void fn_801C4994(void* pObj);
extern "C" u8 lbl_803C6D48[];
extern "C" u8 lbl_803C6DF8[];
extern "C" RPBsbRangeBoardCallback __ptmf_null;

// Extern Functions (defined in other units)
extern "C" void fn_80271A50(RPBsbRangeBoard* pObj, u32 index);
extern "C" void* fn_801F93FC(void* pLayout);
extern "C" u32 fn_801F93C4(void* pLayout, void* index);
extern "C" void fn_8025749C(nw4r::math::VEC3* pOut, void* pIn);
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

/**
 * @brief Constructs the objects of this unit
 *
 * @param pThis Range board object
 * @param pArg Setup argument object
 */
extern "C" void fn_802811A0(RPBsbRangeBoard* pThis, Unk80282BC8Arg* pArg) {
    nw4r::math::VEC3 v;
    void* pMgr = lbl_804BF740;

    ((RPBsbGame*)pThis)->RPBsbGame::VF_0x18((RPBsbTimer*)pArg);
    fn_8025749C(&v, pArg->mpUnk00);

    RPBsbRangeBoardObj118* pObj118 =
        (RPBsbRangeBoardObj118*)new RPBsbUmpire();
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

    pThis->mpGame = new RPBsbGameResultLyt();
    pThis->mpGame->create();
}

/**
 * @brief Cleans up the objects of this unit
 *
 * @param pThis Object
 */
extern "C" void fn_802810E0(RPBsbRangeBoard* pThis) {
    ((RPBsbGame*)pThis)->RPBsbGame::VF_0x1C();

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
    ((RPBsbGame*)pThis)->RPBsbGame::VF_0x20();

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

extern "C" void fn_8027E41C(RPBsbRangeBoard* pThis) {
    RPBsbRangeBoardTarget* pTarget = pThis->mpTargets;
    void* q = pTarget[2].mpVtbl;
    if (fn_8024E9C8(pTarget[4].mpUnk6C) != 0) {
        fn_801C48F4(pThis, (u8*)pThis + 0x16C);
        fn_80253DBC(q, 0);
    }
}

extern "C" void fn_8027E47C(RPBsbRangeBoard* pThis) {
    float value = 0.0f;
    pThis->mUnk1D0 = 0;
    pThis->mUnk1D4 = value;
    fn_8024E9DC(pThis->mpTargets[4].mpUnk6C, 1);
}

extern "C" void fn_8027E49C(RPBsbRangeBoard* pThis) {
    RPBsbRangeBoardObj74* q108;
    RPBsbRangeBoardObj74* q10C;
    void* q2B0;
    RPBsbRangeBoardTarget* p;
    RPBsbRangeBoardObj6CInner* q100;
    void* q104;
    p = pThis->mpTargets;
    q104 = p[1].mpUnk70;
    q108 = p[1].mpUnk74;
    q10C = p[1].mpUnk78;
    q100 = p[1].mpUnk6C->mpUnk0;
    q2B0 = p[4].mpUnk60;
    float v = pThis->mUnk1D4 - pThis->mUnk1DCFloat;
    pThis->mUnk1D4 = v;
    if (v < 0.0f) {
        pThis->mUnk1D4 = 0.0f;
        if (fn_80273E2C(q104) == 0) {
            if (q108->mUnk204 == 6) {
                fn_80265280(q2B0);
            }
            fn_80278AF4(q108, 3);
            fn_80278AF4(q10C, 3);
            fn_80271EE8(p);
            q100->mUnk58 = 0.4f;
            fn_801C48F4(pThis, &pThis->mState4C);
        }
    }
}

extern "C" void fn_8027E560(RPBsbRangeBoard* pThis) {
    RPBsbRangeBoardTarget* pTarget = pThis->mpTargets;
    if (fn_80271EE8(pTarget) == 0 && pTarget[3].mUnk68 == 0) {
        pThis->mUnk1D4 = lbl_804BE590;
    }
    for (s32 i = 0; i < 5; i++) {
        fn_801BFD20(pThis->mpLines[i]);
    }
}

extern "C" void fn_8027E6D8(RPBsbRangeBoard* pThis) {
    pThis->mUnk1D0 = 0;
}

extern "C" void* fn_8027FB1C(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

// TODO(fork): 77.35% layout/types: the thirteen callback states have to be real
// RPUtlSequenceState<RPBsbRangeBoard> members of a class derived from
// RPUtlBaseSequence, the way the matched sibling __ct__15RPBsbBattingObjFv is
// written. Their inlined constructors then also write the base state class's own
// table into the last member, at 0x1AC only (retail drops it for the first
// twelve), and holding that table's address from 0x12C to 0x1AC is what
// renumbers the whole second half: 371 instructions, all of them downstream.
// Measured 2026-12-23: the body below is identical to retail for its
// first 129 instructions and the first difference is exactly that missing table
// load, at +0x204 (instruction 130); retail then keeps r5 busy with it to 0x1AC
// and reads the member-function constants through r6/r7 where this body uses
// r5/r6, so the later differences are that one held register, not separate
// mistakes. Also confirmed today: retail's first call is the base sequence
// constructor at 0x801C4994 (our fn_801C4994) and its store to 0x28 is the
// board's own table, which is what a member constructor emits by itself - this
// free function has to write that store by hand.
// Proven 2026-12-23: a probe class with thirteen such members, compiled
// with this unit's own command line, emits retail's name load at the eighth state
// and the doubled store at the thirteenth, which this body cannot reach (a
// hand-written pair of stores to 0x1AC is dropped as dead). What blocks the
// class: this unit's own code and its neighbours read the same bytes as
// mpUnk110/mpUnk124/mpUnk128, words inside states 7 and 8, so every reader has to
// move to the real members in one change. Tried 2026-12-23: the view arm
// cannot simply be merged with the states, the compiler refuses a union holding a
// nontrivial class member (error 10402), and this body is a free function because
// retail's symbol for it is fn_8027FB5C - a real RPBsbRangeBoard constructor would
// also need that name in RPBsb_802519F4.cpp. So a landing takes this unit,
// RPBsbRangeBoardData.cpp, RPBsb_8026FA2C.cpp and RPBsb_802519F4.cpp at once,
// with the symbol renamed.
extern "C" RPBsbRangeBoard* fn_8027FB5C(RPBsbRangeBoard* pThis) {
    fn_801C4994(pThis);

    // RULE-EXCEPTION: R4, the vtable pointer is the compiler's implicit member
    *(void**)((u8*)pThis + 0x28) = lbl_803C6D48;

    pThis->mStates[0].mpVtbl = lbl_803C6DF8;
    pThis->mStates[0].mpOwner = NULL;
    pThis->mStates[0].mpCallback = __ptmf_null;
    pThis->mStates[0].mpUpdate = __ptmf_null;
    pThis->mStates[1].mpVtbl = lbl_803C6DF8;
    pThis->mStates[1].mpOwner = NULL;
    pThis->mStates[1].mpCallback = __ptmf_null;
    pThis->mStates[1].mpUpdate = __ptmf_null;
    pThis->mStates[2].mpVtbl = lbl_803C6DF8;
    pThis->mStates[2].mpOwner = NULL;
    pThis->mStates[2].mpCallback = __ptmf_null;
    pThis->mStates[2].mpUpdate = __ptmf_null;
    pThis->mStates[3].mpVtbl = lbl_803C6DF8;
    pThis->mStates[3].mpOwner = NULL;
    pThis->mStates[3].mpCallback = __ptmf_null;
    pThis->mStates[3].mpUpdate = __ptmf_null;
    pThis->mStates[4].mpVtbl = lbl_803C6DF8;
    pThis->mStates[4].mpOwner = NULL;
    pThis->mStates[4].mpCallback = __ptmf_null;
    pThis->mStates[4].mpUpdate = __ptmf_null;
    pThis->mStates[5].mpVtbl = lbl_803C6DF8;
    pThis->mStates[5].mpOwner = NULL;
    pThis->mStates[5].mpCallback = __ptmf_null;
    pThis->mStates[5].mpUpdate = __ptmf_null;
    pThis->mStates[6].mpVtbl = lbl_803C6DF8;
    pThis->mStates[6].mpOwner = NULL;
    pThis->mStates[6].mpCallback = __ptmf_null;
    pThis->mStates[6].mpUpdate = __ptmf_null;
    pThis->mStates[7].mpVtbl = lbl_803C6DF8;
    pThis->mStates[7].mpOwner = NULL;
    pThis->mStates[7].mpCallback = __ptmf_null;
    pThis->mStates[7].mpUpdate = __ptmf_null;
    pThis->mStates[8].mpVtbl = lbl_803C6DF8;
    pThis->mStates[8].mpOwner = NULL;
    pThis->mStates[8].mpCallback = __ptmf_null;
    pThis->mStates[8].mpUpdate = __ptmf_null;
    pThis->mStates[9].mpVtbl = lbl_803C6DF8;
    pThis->mStates[9].mpOwner = NULL;
    pThis->mStates[9].mpCallback = __ptmf_null;
    pThis->mStates[9].mpUpdate = __ptmf_null;
    pThis->mStates[10].mpVtbl = lbl_803C6DF8;
    pThis->mStates[10].mpOwner = NULL;
    pThis->mStates[10].mpCallback = __ptmf_null;
    pThis->mStates[10].mpUpdate = __ptmf_null;
    pThis->mStates[11].mpVtbl = lbl_803C6DF8;
    pThis->mStates[11].mpOwner = NULL;
    pThis->mStates[11].mpCallback = __ptmf_null;
    pThis->mStates[11].mpUpdate = __ptmf_null;
    pThis->mStates[12].mpVtbl = lbl_803C6DF8;
    pThis->mStates[12].mpOwner = NULL;
    pThis->mStates[12].mpCallback = __ptmf_null;
    pThis->mStates[12].mpUpdate = __ptmf_null;

    pThis->mpTargets = NULL;
    pThis->mUnk1D0 = 0;
    pThis->mUnk1D4 = 0.0f;
    pThis->mUnk1D8Float = 0.0f;
    pThis->mUnk1DCFloat = 1.0f;
    pThis->mpLines[0] = NULL;
    pThis->mpLines[1] = NULL;
    pThis->mpLines[2] = NULL;
    pThis->mpLines[3] = NULL;
    pThis->mpLines[4] = NULL;

    pThis->mStates[0].set(pThis, &RPBsbRangeBoard::unk20,
                          &RPBsbRangeBoard::unk24);
    pThis->mStates[1].set(pThis, &RPBsbRangeBoard::unk28,
                          &RPBsbRangeBoard::unk2C);
    pThis->mStates[2].set(pThis, &RPBsbRangeBoard::unk30,
                          &RPBsbRangeBoard::unk34);
    pThis->mStates[3].set(pThis, &RPBsbRangeBoard::unk38,
                          &RPBsbRangeBoard::unk3C);
    pThis->mStates[4].set(pThis, &RPBsbRangeBoard::unk40,
                          &RPBsbRangeBoard::unk44);
    pThis->mStates[5].set(pThis, &RPBsbRangeBoard::unk48,
                          &RPBsbRangeBoard::unk4C);
    pThis->mStates[6].set(pThis, &RPBsbRangeBoard::unk50,
                          &RPBsbRangeBoard::unk54);
    pThis->mStates[7].set(pThis, &RPBsbRangeBoard::unk58,
                          &RPBsbRangeBoard::unk5C);
    pThis->mStates[8].set(pThis, &RPBsbRangeBoard::unk60,
                          &RPBsbRangeBoard::unk64);
    pThis->mStates[9].set(pThis, &RPBsbRangeBoard::unk68,
                          &RPBsbRangeBoard::unk6C);
    pThis->mStates[10].set(pThis, &RPBsbRangeBoard::unk70,
                          &RPBsbRangeBoard::unk74);
    pThis->mStates[11].set(pThis, &RPBsbRangeBoard::unk78,
                          &RPBsbRangeBoard::unk7C);
    pThis->mStates[12].set(pThis, &RPBsbRangeBoard::unk80,
                          &RPBsbRangeBoard::unk84);

    return pThis;
}

extern "C" void fn_8027F190(RPBsbRangeBoard* pThis) {
    pThis->mUnk1D4 = 60.0f;
}

extern "C" void fn_8027EDA8(RPBsbRangeBoard* pThis) {
    RPBsbRangeBoardObj118* a;
    RPBsbRangeBoardObj6CInner* b;
    RPBsbRangeBoardObj74* c;
    RPBsbRangeBoardObj74* d;
    void* e;
    RPBsbEnvironment* h;
    u32 flags;

    RPBsbRangeBoardTarget* p = pThis->mpTargets;
    h = lbl_804BF840;
    a = p[1].mpUnk84;
    flags = a->mUnk188;
    c = p[1].mpUnk74;
    d = p[1].mpUnk78;
    b = p[1].mpUnk6C->mpUnk0;
    e = p[1].mpUnk70;

    pThis->mUnk1D0 = 0;
    pThis->mUnk1D4 = 80.0f;
    if (flags & 0x800) {
        b->mUnk58 = 1.0f;
        c->mUnk20D = 1;
        d->mUnk20D = 1;
        fn_80270F14(p);
        fn_802710CC(p, 0);
        fn_80271170(p, 0x33);
        fn_8026756C(a, p[3].mUnk68, 4);
        pThis->mUnk1D4 = 180.0f;
    } else if (flags & 0x1000) {
        b->mUnk58 = 1.0f;
        c->mUnk20D = 1;
        d->mUnk20D = 1;
        fn_80270EE8(p);
        h->setViews(1, 0);
        fn_802710CC(p, 1);
        fn_80271170(p, 0x33);
        fn_8026756C(a, p[3].mUnk68, 5);
        pThis->mUnk1D4 = 180.0f;
    } else if (flags & 0x400) {
        fn_80273F24(e, 9, 0);
        fn_80271008(p, 0x48);
        fn_80271170(p, 0x5A);
        fn_8026756C(a, p[3].mUnk68, 2);
    } else if (flags & 0x80) {
        fn_80273F24(e, 8, 0);
        fn_80271008(p, 0x47);
        fn_80271124(p, 1);
        fn_8026756C(a, p[3].mUnk68, 1);
    } else if (flags & 0x100) {
        fn_80273F24(e, 9, 0);
        fn_80271008(p, 0x48);
        fn_80271124(p, 2);
        fn_8026756C(a, p[3].mUnk68, 2);
    } else if (flags & 0x200) {
        fn_80273F24(e, 0xA, 0);
        fn_80271008(p, 0x49);
        fn_80271124(p, 3);
        fn_8026756C(a, p[3].mUnk68, 3);
    } else if (flags & 0x10) {
        fn_80271EE8(p);
        fn_80273F24(e, 0xF, 0);
        fn_8026756C(a, p[3].mUnk68, 1);
        pThis->mUnk1D4 = 60.0f;
    }
}

extern "C" void fn_8027F014(RPBsbRangeBoard* pThis) {
    void* a;
    u32 flags;
    RPBsbRangeBoardTarget* p;
    s32 t;

    f32 delta;
    f32 timer;
    timer = pThis->mUnk1D4;
    p = pThis->mpTargets;
    delta = pThis->mUnk1DCFloat;
    a = p[1].mpUnk70;
    timer = timer - delta;
    RPBsbRangeBoardObj118* obj = p[1].mpUnk84;
    pThis->mUnk1D4 = timer;
    flags = obj->mUnk188;
    if (flags & 4) {
        fn_80273F24(a, 7, 0);
        fn_80271170(p, 0x53);
        pThis->mUnk1D4 = lbl_804BE578;
        pThis->mUnk1D8Float = 60.0f;
        fn_801C48F4(pThis, &pThis->mState144.mpCallback);
    } else {
        t = flags & 1;
        if (t != 0 || (flags & 2) != 0) {
            if (t != 0) {
                fn_80273F24(a, 0xD, 0);
                fn_80271170(p, 0x51);
                if (flags & 8) {
                    fn_801C48F4(pThis, &pThis->mpUnk10C);
                } else {
                    pThis->mUnk1D4 = lbl_804BE57C;
                    pThis->mUnk1D8Float = 0.0f;
                    fn_801C48F4(pThis, &pThis->mState144.mpCallback);
                }
            } else if (flags & 2) {
                fn_80273F24(a, 0xE, 0);
                fn_80271170(p, 0x52);
                if (flags & 0x10) {
                    fn_801C48F4(pThis, &pThis->mpUnkEC);
                } else {
                    pThis->mUnk1D4 = lbl_804BE57C;
                    pThis->mUnk1D8Float = 0.0f;
                    fn_801C48F4(pThis, &pThis->mState144.mpCallback);
                }
            }
        } else {
            pThis->mUnk1D4 = lbl_804BE57C;
            pThis->mUnk1D8Float = 0.0f;
            fn_801C48F4(pThis, &pThis->mState144.mpCallback);
        }
    }
}

extern "C" void fn_8027F19C(RPBsbRangeBoard* pThis) {
    RPBsbRangeBoardObj4* a;
    RPBsbRangeBoardTarget* q;
    RPBsbRangeBoardObj118* r;
    RPBsbRangeBoard* p = pThis->mpBoard;
    RPBsbRangeBoardObj74* b;
    u32 flags;
    u8 buf[0x10];

    q = p->mpUnk128;
    r = p->mpUnk118;
    a = q->mpUnk4[1];
    fn_80254AD0(buf, a);
    flags = r->mUnk188;
    b = p->mpUnk108;
    RPBsbRangeBoardObj74* c = p->mpUnk10C;
    if (flags & 0x800) {
        fn_801C48F4(pThis, &pThis->mpUnkEC);
    } else if (flags & 0x1000) {
        fn_801C48F4(pThis, &pThis->mpUnkEC);
    } else if (flags & 0x400) {
        fn_801C48F4(pThis, &pThis->mpUnkEC);
    } else if (flags & 0x20) {
        fn_801C48F4(pThis, &pThis->mpUnk10C);
    } else if (flags & 0x80) {
        fn_801C48F4(pThis, &pThis->mpUnkEC);
    } else if (flags & 0x100) {
        fn_801C48F4(pThis, &pThis->mpUnkEC);
    } else if (flags & 0x200) {
        fn_801C48F4(pThis, &pThis->mpUnkEC);
    } else if (flags & 0x4) {
        fn_801C48F4(pThis, &pThis->mStateCC);
    }
    if (flags & 0x200000) {
        b->mUnk20D = 1;
        c->mUnk20D = 1;
    }
    float v1 = pThis->mUnk1D4;
    pThis->mUnk1D4 = v1 + pThis->mUnk1DCFloat;
    if (a->mUnkB8 > 3000.0f) {
        fn_801C48F4(pThis, &pThis->mpUnkEC);
    }
}

extern "C" void fn_8027F2F0(RPBsbRangeBoard* pThis) {
    void* q;
    RPBsbRangeBoardObj74* a;
    RPBsbRangeBoardObj74* b;
    RPBsbRangeBoardTarget* p;
    RPBsbRangeBoardLine* o;

    p = pThis->mpTargets;
    a = p[1].mpUnk74;
    b = p[1].mpUnk78;
    q = p[2].mpVtbl;
    a->mpUnk270 = q;
    fn_80278AF4(a, 6);
    b->mpUnk270 = q;
    fn_80278AF4(b, 6);
    fn_80271EE8(p);
    pThis->mUnk1D4 = 0.0f;

    o = pThis->mpLines[0];
    o->mpUnk30 = q;
    o = pThis->mpLines[0];
    o->mUnk14 = 0;
    o->mUnk1C = 0.0f;
    if (fn_801BFD0C(o) == 0) {
        fn_801BFD48(o, 0x4000, 0);
    }

    o = pThis->mpLines[1];
    o->mpUnk30 = q;
    o = pThis->mpLines[1];
    o->mUnk14 = 0;
    o->mUnk1C = 0.0f;
    if (fn_801BFD0C(o) == 0) {
        fn_801BFD48(o, 0x4000, 0);
    }

    o = pThis->mpLines[2];
    o->mpUnk30 = q;
    o = pThis->mpLines[2];
    o->mUnk14 = 0;
    o->mUnk1C = 0.0f;
    if (fn_801BFD0C(o) == 0) {
        fn_801BFD48(o, 0x4000, 0);
    }

    o = pThis->mpLines[3];
    o->mUnk14 = 0;
    o->mUnk1C = 0.0f;
    if (fn_801BFD0C(o) == 0) {
        fn_801BFD48(o, 0x4000, 0);
    }

    o = pThis->mpLines[4];
    o->mUnk14 = 0;
    o->mUnk1C = 0.0f;
    if (fn_801BFD0C(o) == 0) {
        fn_801BFD48(o, 0x4000, 0);
    }
}

extern "C" void fn_8027F484(RPBsbRangeBoard* pThis) {
    RPBsbRangeBoardObj4* b;
    RPBsbRangeBoardObj128* q;
    RPBsbRangeBoardObj128Inner* a;
    RPBsbRangeBoardTarget* p;
    u8 buf[0x10];

    p = pThis->mpTargets;
    q = (RPBsbRangeBoardObj128*)p[2].mpVtbl;
    a = q->mpUnk8;
    b = p[2].mpUnk4[p[3].mUnk68 ^ 1];
    fn_80254AD0(buf, a);
    fn_802640B0(p[4].mpUnk60, 2);
    u32 flags = p[1].mpUnk84->mUnk188;
    if (a->mUnkAC != 0) {
        fn_801C48F4(pThis, &pThis->mStateAC);
    } else if (flags & 0x10000) {
        fn_801C48F4(pThis, &pThis->mStateCC);
    }
    fn_80271994(p, (void*)p[4].mUnk2C, q, b->mpUnk1C);
}

extern "C" void fn_8027F530(RPBsbRangeBoard* pThis) {
    u32 idx;
    pThis->mUnk1D4 = 0.0f;
    RPBsbRangeBoardTarget* p = pThis->mpTargets;
    if (fn_80271C58(p) != 0) {
        idx = p[3].mUnk68;
        if (p[1].mpUnk6C->mUnk22[idx][0] != 0) {
            fn_80270A64(p[1].mpUnk58);
        } else {
            void* a = p[1].mpUnk58;
            void* b = p[1].mpUnk8C;
            void* c = p[2].mpVtbl;
            void* d = p[2].mpUnk4[idx ^ 1];

            fn_80270A70(a, b, c, d);
        }
    }
}

extern "C" void fn_8024ED94(void* pObj);
extern "C" void fn_8024ED8C(void* pObj);
extern "C" void fn_80260314(void* pObj);

extern "C" void fn_8027F5B8(RPBsbRangeBoard* pThis) {
    void* q;
    RPBsbRangeBoardObj4* a;
    RPBsbRangeBoardObj4* b;
    RPBsbRangeBoardTarget* p = pThis->mpTargets;
    u32 idx = p[3].mUnk68;

    float value = pThis->mUnk1D4 + pThis->mUnk1DCFloat;
    q = p[2].mpVtbl;
    a = p[2].mpUnk4[idx ^ 1];
    b = p[2].mpUnk4[idx];
    pThis->mUnk1D4 = value;
    switch (pThis->mUnk1D0) {
    case 0:
        a->mpUnk14 = q;
        b->mpUnk14 = q;
        if (pThis->mUnk1D4 > lbl_804BE594) {
            if (p[1].mpUnk6C->mUnk22[p[3].mUnk68][0] != 0) {
                fn_8024ED94(p);
            }
        }
        if (a->mUnk3C != 0) {
            fn_802718EC(p, q);
            pThis->mUnk1D0++;
        }
        break;
    case 1:
        if (p[1].mpUnk88->mUnk485 != 0) {
            fn_8024ED8C(p);
            if (a->mUnk3D != 0) {
                fn_80260314(p[1].mpUnk88);
            }
            fn_801C48F4(pThis, &pThis->mState8C);
        }
        break;
    }
}

extern "C" void fn_801BFE4C(void* pObj);
extern "C" u32 lbl_803C6DD0[];

extern "C" void fn_8027F8FC(RPBsbRangeBoard* pThis, RPBsbRangeBoardTarget* pArg) {
    RPBsbRangeBoardLine* p;
    pThis->mpTargets = pArg;
    RPBsbRangeBoardObj6CInner* first = pArg[1].mpUnk6C->mpUnk0;

    p = (RPBsbRangeBoardLine*)::operator new(0x34);
    if (p != NULL) {
        fn_801BFE4C(p);
        p->mpVtbl = (void**)lbl_803C6DD0;
        p->mUnk14 = 0;
        p->mUnk18 = 0;
        p->mUnk1C = 0.0f;
        p->mpUnk24 = 0;
        p->mpUnk28 = 0;
        p->mpUnk2C = 0;
        p->mpUnk30 = 0;
    }
    pThis->mpLines[0] = p;
    p->mpUnk2C = first;
    pThis->mpLines[0]->mpUnk24 = pArg;

    p = (RPBsbRangeBoardLine*)::operator new(0x34);
    if (p != NULL) {
        fn_801BFE4C(p);
        p->mpVtbl = (void**)lbl_803C6DD0;
        p->mUnk14 = 0;
        p->mUnk18 = 1;
        p->mUnk1C = 0.0f;
        p->mpUnk24 = 0;
        p->mpUnk28 = 0;
        p->mpUnk2C = 0;
        p->mpUnk30 = 0;
    }
    pThis->mpLines[1] = p;
    p->mpUnk2C = first;
    pThis->mpLines[1]->mpUnk24 = pArg;

    p = (RPBsbRangeBoardLine*)::operator new(0x34);
    if (p != NULL) {
        fn_801BFE4C(p);
        p->mpVtbl = (void**)lbl_803C6DD0;
        p->mUnk14 = 0;
        p->mUnk18 = 2;
        p->mUnk1C = 0.0f;
        p->mpUnk24 = 0;
        p->mpUnk28 = 0;
        p->mpUnk2C = 0;
        p->mpUnk30 = 0;
    }
    pThis->mpLines[2] = p;
    p->mpUnk2C = first;
    pThis->mpLines[2]->mpUnk24 = pArg;

    p = (RPBsbRangeBoardLine*)::operator new(0x34);
    if (p != NULL) {
        fn_801BFE4C(p);
        p->mpVtbl = (void**)lbl_803C6DD0;
        p->mUnk14 = 0;
        p->mUnk18 = 3;
        p->mUnk1C = 0.0f;
        p->mpUnk24 = 0;
        p->mpUnk28 = 0;
        p->mpUnk2C = 0;
        p->mpUnk30 = 0;
    }
    pThis->mpLines[3] = p;
    p->mpUnk28 = pArg[4].mpUnk60;
    pThis->mpLines[3]->mpUnk24 = pArg;

    p = (RPBsbRangeBoardLine*)::operator new(0x34);
    if (p != NULL) {
        fn_801BFE4C(p);
        p->mpVtbl = (void**)lbl_803C6DD0;
        p->mUnk14 = 0;
        p->mUnk18 = 4;
        p->mUnk1C = 0.0f;
        p->mpUnk24 = 0;
        p->mpUnk28 = 0;
        p->mpUnk2C = 0;
        p->mpUnk30 = 0;
    }
    pThis->mpLines[4] = p;
    p->mpUnk28 = pArg[4].mpUnk60;
    pThis->mpLines[4]->mpUnk24 = pArg;
}

extern "C" void fn_8027F8D8(RPBsbRangeBoard* pThis) {
    fn_8024E9DC(pThis->mpTargets[4].mpUnk6C, 0);
}

extern "C" void fn_8027F8E8(u8* pThis) {
    fn_801C48F4(pThis, pThis + 0x2C);
}

extern "C" void fn_8027F8F0(u8* pThis) {
    fn_801C4900(pThis, pThis + 0x18C);
}

extern "C" void fn_8027F8F8(void* pObj) {
    fn_801C4914(pObj);
}

extern "C" void fn_802808A0(RPBsbRangeBoard* pThis) {
    s32 raw = pThis->mUnk1D4Int;
    float t = (float)raw / lbl_804BF830;
    if (t > 1.0f) {
        t = 1.0f;
    } else if (t < 0.0f) {
        t = 0.0f;
    }
    pThis->mUnkF8 = lbl_804BE5AC + t * (lbl_804BE5A8 - lbl_804BE5AC);
}

extern "C" void fn_801F8750(void* pObj);
extern "C" void fn_80270FE0(void* pObj, s32 arg);
extern "C" void fn_80271010(void* pObj, s32 arg);

extern "C" void fn_8028070C(RPBsbRangeBoard* pThis) {
    pThis->unk8C(pThis->mUnkF0);
    float timer = pThis->mUnkF8 + pThis->mUnkF0;
    pThis->mUnkF8 = timer;
    switch (pThis->mUnkFC) {
    case 0:
        if (timer > lbl_804BE5A0) {
            fn_801F8750(((RPBsbRangeBoardObj730*)lbl_804BF730)->mpUnk70);
            fn_80270FE0(pThis, 5);
            pThis->mpUnk100->mpUnk0->mUnk5C = 0;
            pThis->mUnkF8 = 0.0f;
            pThis->mUnkFC++;
        }
        break;
    case 1:
        if (timer > lbl_804BE5A4) {
            fn_80271010(pThis, 1);
            fn_801C48F4(pThis, &pThis->mStateCC);
        }
        break;
    }
}

extern "C" void fn_802807FC(RPBsbRangeBoard* pThis) {
    pThis->unk8C(pThis->mUnkF0);
    float limit = 0.0f;
    float delta;
    float timer;
    timer = pThis->mUnkF8;
    delta = pThis->mUnkF0;
    float value = timer - delta;
    pThis->mUnkF8 = value;
    if (value < limit) {
        pThis->mUnkF8 = limit;
        if (lbl_804BE598 - (u32)pThis->mUnk1D0 == 0) {
            if (pThis->mUnk1D8 > 0) {
                fn_8028A850(pThis->mpGame);
            }
            pThis->mUnk1D8 = 0;
            fn_801C48F4(pThis, &pThis->mStateAC);
        } else {
            fn_801C48F4(pThis, &pThis->mState164);
        }
    }
}

extern "C" void fn_802807E4(RPBsbRangeBoard* pThis) {
    float value = 0.0f;
    pThis->mUnkFC = 0;
    pThis->mUnkF8 = value;
    fn_8028A9F0(pThis->mpGame);
}

extern "C" void* fn_80280310(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void fn_802803B0(RPBsbRangeBoard* pThis, s32 arg) {
    if (arg < 0) {
        fn_80270F58(pThis, 0x26);
        fn_80273950(pThis->mpUnk134, 0);
    } else {
        s32 idx = arg - 1;
        if (idx < 0) {
            idx = 0;
        } else if (idx > 9) {
            idx = 9;
        }
        fn_80270F58(pThis, lbl_8038D6B0[idx]);
        if (arg == 0xF || arg == 0x14 || (arg >= 0x19 && arg <= 0x1E)) {
            fn_80270F58(pThis, 0x2F);
        }
        fn_80273950(pThis->mpUnk134, (s8)arg);
    }
}

extern "C" void fn_80280350(RangeBoardCall8* pObj) {
    (pObj->mpObj->*pObj->mpFunc)();
}

extern "C" void fn_80280380(RangeBoardCall14* pObj) {
    (pObj->mpObj->*pObj->mpFunc)();
}

extern "C" void fn_8027E8B0(RPBsbRangeBoard* pThis) {
    RPBsbRangeBoardTarget* pTarget = pThis->mpTargets;
    fn_80271EE8(pTarget);
    pThis->mUnk1D4 = lbl_804BE570;
    pThis->mUnk1D0 = 0;
    fn_80270F58(pTarget, 0x37);
}

extern "C" void fn_8027F6E8(RPBsbRangeBoard* pThis) {
    RPBsbRangeBoardTarget* p = pThis->mpTargets;
    u32 idx = p[3].mUnk68;
    RPBsbRangeBoardObj4* a = p[2].mpUnk4[idx ^ 1];
    RPBsbRangeBoardObj4* b = p[2].mpUnk4[idx];
    a->unk20();
    b->unk20();
    float v = 0.0f;
    pThis->mUnk1D0 = 0;
    pThis->mUnk1D4 = v;
}

extern "C" void fn_8027F770(RPBsbRangeBoard* pThis) {
    void* q;
    RPBsbRangeBoardTarget* p = pThis->mpTargets;
    float v = pThis->mUnk1D4 - pThis->mUnk1DCFloat;
    q = p[4].mpUnk60;
    pThis->mUnk1D4 = v;
    if (fn_80264EEC(q) != 0 && pThis->mUnk1D4 < 0.0f) {
        p[1].mpUnk8C->mUnk124 = 0;
        fn_8026516C(q);
        fn_801C48F4(pThis, &pThis->mState6C);
    }
}

extern "C" void fn_80265498(void* pObj);

extern "C" void fn_8027F800(RPBsbRangeBoard* pThis) {
    void* q;
    RPBsbRangeBoardTarget* p = pThis->mpTargets;
    q = p[4].mpUnk60;
    ((RPBsbRangeBoardObj128*)p[2].mpVtbl)->unk14();
    fn_80265498(q);
    fn_8026884C(p[1].mpUnk84);
    pThis->mUnk1D4 = 0.0f;
    if (fn_80271EE8(p) == 0 && p[3].mUnk68 == 0) {
        pThis->mUnk1D4 = lbl_804BE590;
    }
}

extern "C" void fn_8027F890(RPBsbRangeBoard* pThis) {
    if (fn_8024E9C8(pThis->mpTargets[4].mpUnk6C) != 0) {
        fn_801C48F4(pThis, (u8*)pThis + 0x4C);
    }
}

extern "C" void fn_8028090C(RPBsbRangeBoard* pThis) {
    u8 buf[0x10];
    RPBsbFieldData* p8;
    RPBsbField* p28 = (RPBsbField*)pThis->mpUnk128;
    s32 hit;
    RPBsbRangeBoardObj100Inner* p;

    p8 = p28->mpData;

    fn_80254AD0(buf, p8);
    p = pThis->mpUnk100->mpUnk0;
    hit = 0;
    pThis->unk8C(pThis->mUnkF0);
    pThis->mUnkF8 += pThis->mUnkF0;
    if (p8->mUnkAC != 0) {
        p28->mUnk78 = 480.0f;
        if (pThis->mpUnk120->mUnk280 != 0 && fn_80256EDC(p, p28, lbl_804BE5C4) != 0) {
            fn_8028A920(pThis->mpGame, ++pThis->mUnk1D4Int);
            if (pThis->mUnk1D8 == 0) {
                fn_8028A878(pThis->mpGame);
            }
            s32 n = ++pThis->mUnk1D8;
            if (n > 1) {
                fn_8028A79C(pThis->mpGame, n);
            }
            fn_802803B0(pThis, pThis->mUnk1D8);
            if (pThis->mUnk1D8 > 0) {
                if (pThis->mUnk1D8 % 5 == 0) {
                    s32 idx = pThis->mUnk1D8 / 5 - 1;
                    if (idx < 0) {
                        idx = 0;
                    } else if (idx > 5) {
                        idx = 5;
                    }
                    fn_80271170(pThis, lbl_8038D6D8[idx]);
                }
            }
            pThis->mAlt1E0.mUnk1E4 += (f32)pThis->mUnk1D8;
            if (pThis->mUnk1D8 > pThis->mUnk1DC) {
                pThis->mUnk1DC = pThis->mUnk1D8;
            }
        } else {
            fn_802803B0(pThis, -1);
            hit = 1;
        }
        fn_801C48F4(pThis, &pThis->mState1A4);
    } else {
        if (fn_802571A0(p, buf) != 0) {
            fn_80253DBC(p28, 0);
            fn_80253470(p28);
            fn_802803B0(pThis, -1);
            hit = 1;
            fn_801C48F4(pThis, &pThis->mState1A4);
        } else if (pThis->mUnkF8 > lbl_804BE59C) {
            hit = 1;
            fn_801C48F4(pThis, &pThis->mState1A4);
        }
    }
    if (hit != 0) {
        if (pThis->mUnk1D8 > 0) {
            fn_8028A850(pThis->mpGame);
        }
        pThis->mUnk1D8 = 0;
    }
}

extern "C" void fn_80280B6C(RPBsbRangeBoard* pThis) {
    u32 count = pThis->mUnk1D0;
    float value = 0.0f;
    count++;
    pThis->mUnk1D0 = count;
    pThis->mUnkF8 = value;
    fn_8028A988(pThis->mpGame, lbl_804BE598 - count);
}

extern "C" void fn_80280BE8(RPBsbRangeBoard* pThis) {
    RPBsbRangeBoardTarget* p = pThis->mpTargets;
    for (s32 i = 0; i < 0x32; i++) {
        if (p->mUnkD == 0) {
            pThis->mAlt1E0.mUnk1E0 = i;
            pThis->mpUnk128 = p;
            break;
        }
        p++;
    }
    RPBsbRangeBoardTarget* q = pThis->mpUnk128;
    ((RPBsbRangeBoardTargetVt*)q)->unk14();
    RPBsbRangeBoardObj130* r = pThis->mpUnk12C[1];
    r->mpUnk14 = q;
    float f = pThis->mUnk1D4Int;
    fn_8026C63C(r, f / lbl_804BF830);
    fn_8026884C(pThis->mpUnk118);
    fn_802718EC(pThis, q);
}

extern "C" void fn_80280B90(RPBsbRangeBoard* pThis) {
    pThis->unk8C(pThis->mUnkF0);
    if (pThis->mpUnk11C->mUnk485 != 0) {
        fn_801C48F4(pThis, &pThis->mState184);
    }
}

extern "C" void fn_80280CAC(RPBsbRangeBoard* pThis) {
    fn_80271564(pThis, pThis->mUnkF0);
    pThis->mpUnk11C->unk30(pThis->mUnkF0);
    fn_801C48F4(pThis, &pThis->mState164);
}

extern "C" void fn_80280D00(RPBsbRangeBoard* pThis) {
    fn_8028A730(pThis->mpGame, lbl_804BE598);
    fn_8028A6C4(pThis->mpGame, 0);
    fn_8028A9FC(pThis->mpGame);
}

extern "C" void fn_802805D4(u8* pThis) {
    fn_80271ADC(pThis);
    ((RPBsbRangeBoard*)pThis)->mpGame->reset();
    fn_801BFD48(*(void**)(pThis + 0x1C8), 0x3FFE, 0);
    fn_802717CC(pThis, *(void**)(pThis + 0x11C));
    fn_8027169C(pThis, *(void**)(pThis + 0x120));
    u8* p = *(u8**)(pThis + 0x1CC);
    for (s32 i = 0; i < 0x32; i++) {
        fn_80253DBC(p, 0);
        p += 0x94;
    }
    fn_8025F390(*(void**)(*(u8**)(pThis + 0x120) + 0x2A8), 1);
    *(float*)(*(u8**)(pThis + 0x120) + 0x298) = 0.0f;
    *(float*)(*(u8**)(pThis + 0x120) + 0x29C) = lbl_804BE5B4;
    *(float*)(*(u8**)(pThis + 0x120) + 0x28C) = lbl_804BE5B8;
    *(float*)(*(u8**)(pThis + 0x120) + 0x290) = lbl_804BE5BC;
    *(float*)(*(u8**)(pThis + 0x120) + 0x294) = lbl_804BE5C0;
    *(float*)(*(u8**)(pThis + 0x11C) + 0x48C) = lbl_804BE5B0;
    u8* q = *(u8**)(*(u8**)(pThis + 0x100));
    fn_80257568(q, *(void**)(pThis + 0x120));
    fn_802574C0(q, *(void**)(pThis + 0x11C));
    float zero = 0.0f;
    *(s32*)(pThis + 0x1E0) = -1;
    *(u32*)(pThis + 0x1D0) = 0;
    *(u32*)(pThis + 0x1D4) = 0;
    *(u32*)(pThis + 0x1D8) = 0;
    *(u32*)(pThis + 0x1DC) = 0;
    *(float*)(pThis + 0x1E4) = zero;
}

extern "C" void fn_80280D48(u8* pThis) {
    fn_802805D4((u8*)pThis);
    fn_801C48F4(pThis, pThis + 0x2C);
}

extern "C" void fn_80280EE0(RPBsbRangeBoard* pThis) {
    RPBsbRangeBoardTarget* pTarget = pThis->mpTargets;
    for (s32 i = 0; i < 0x32; i++) {
        fn_8025307C(pTarget);
        pTarget++;
    }
}

extern "C" s32 fn_80280DF4(RPBsbRangeBoard* pThis) {
    f32 maxValue = 0.5f * ((1.0f + lbl_804BF830) * lbl_804BF830);
    f32 base = lbl_804BF830;
    f32 value = pThis->mAlt1E0.mUnk1E4;
    s32 raw = pThis->mUnk1D4Int;
    f32 ratio = (f32)raw;
    value = RPUtlClamp(value, 0.0f, maxValue);
    ratio = RPUtlClamp(ratio, 0.0f, base);
    return (s32)(250.0f * (value / maxValue) + 750.0f * (ratio / base));
}

extern "C" void fn_80280D8C(RPBsbRangeBoard* pThis) {
    u8 msg[0x30];
    void* p = lbl_804BF740;
    fn_80206AE8(msg);
    fn_80206A10(msg, 0, (u32)pThis->mUnk1D4Int);
    fn_801F9150(p, msg, -1);
    fn_80206A30(msg, -1);
}

extern "C" void fn_80280EA0(RPBsbRangeBoard* pThis) {
    ((RPBsbGame*)pThis)->RPBsbGame::VF_0x48();
    pThis->mpGame->VF_0x24();
}

extern "C" void fn_80280D80() {}

extern "C" void fn_80280D84(u8* pThis) {
    fn_801C48F4(pThis, pThis + 0x144);
}

extern "C" void fn_80280F2C(RPBsbRangeBoard* pThis) {
    fn_8025889C(pThis->mpUnk11C);
}

extern "C" void fn_80280FC4(RPBsbRangeBoard* pObj, float f) {
    pObj->mUnkF0 = f;
    pObj->unk0C();
    fn_802718C8(pObj, f);
    fn_801C4900(pObj, &pObj->mStateCC);
}

extern "C" void fn_80268750(void* pObj);

extern "C" void fn_80280F34(RPBsbRangeBoard* pThis) {
    ((RPBsbGame*)pThis)->RPBsbGame::VF_0x28();
    pThis->mpUnk11C->unk34();
    pThis->mpUnk120->unk34();
    fn_80268750(pThis->mpUnk118);
    RPBsbRangeBoardTarget* p = pThis->mpTargets;
    for (s32 i = 0; i < 0x32; i++) {
        ((RPBsbRangeBoardTargetVt*)p)->unk1C();
        p++;
    }
}

extern "C" void fn_8027E6E4(RPBsbRangeBoard* pThis) {
    void* b;
    void* c;
    void* d;
    void* g;
    u32 state;
    RPBsbRangeBoardObj74* e;
    void* a;
    RPBsbRangeBoardTarget* p;
    float value;

    value = pThis->mUnk1D4 - pThis->mUnk1DCFloat;
    p = pThis->mpTargets;
    b = p[1].mpUnk70;
    c = p[2].mpVtbl;
    state = (u32)pThis->mUnk1D0;
    d = p[4].mpUnk34;
    e = p[1].mpUnk74;
    g = (void*)p[4].mUnk30;
    a = ((RPBsbRangeBoardObj730*)lbl_804BF730)->mpUnk6C;
    pThis->mUnk1D4 = value;
    switch (state) {
    case 0:
        if (value < 0.0f) {
            fn_80271170(p, 0x4F);
            fn_80273F24(b, 0x14, 0);
            pThis->mUnk1D4 = lbl_804BE574;
            pThis->mUnk1D0++;
        }
        break;
    case 1:
        if (value < 0.0f) {
            u8 buf[4];

            buf[0] = lbl_804C3CE8;
            buf[1] = lbl_804C3CE9;
            buf[2] = lbl_804C3CEA;
            buf[3] = lbl_804C3CEB;
            fn_801F5634(a, 5, 1, buf);
            pThis->mUnk1D0++;
        }
        break;
    case 2:
        fn_80278AF4(e, 0xC);
        fn_80253DBC(c, 0);
        fn_8024F204(p, 0);
        fn_8024F1FC(p);
        fn_8027DB78(d);
        fn_80274CF0(g);
        pThis->mUnk1D0++;
        break;
    case 3:
        if (fn_80278AA0(e) != 0) {
            fn_8024E9DC(p[4].mpUnk6C, 0);
            fn_8024F148(p);
            pThis->mUnk1D4 = 0.0f;
            pThis->mUnk1D0++;
        }
        break;
    case 4:
        if (fn_8024E9C8(p[4].mpUnk6C) != 0) {
            pThis->mUnk1D4 = 60.0f;
            fn_801C48F4(pThis, &pThis->mState164.mpCallback);
        }
        break;
    }
}

extern "C" void fn_802713E0(RPBsbRangeBoard* pThis, RPBsbRangeBoardTarget* pEntry, float f);
extern "C" void fn_80271294(RPBsbRangeBoard* pThis, RPBsbRangeBoardTarget* pEntry, float f);
extern "C" void fn_8025E4CC(void* pObj, s32 arg, float f1, float f2);
extern "C" void fn_80252E7C(RPBsbRangeBoardTarget* pEntry, RPBsbRangeBoardTarget* pOther);

extern "C" void fn_80280470(RPBsbRangeBoard* pThis, float f) {
    RPBsbRangeBoardTarget* p = pThis->mpTargets;
    for (s32 i = 0; i < 0x32; i++) {
        RPBsbRangeBoardObj4* obj = p->mpUnk4[1];
        if (pThis->mAlt1E0.mUnk1E0 == i) {
            if (obj->mUnkAD == 0) {
                fn_802713E0(pThis, p, f);
            } else {
                fn_80271294(pThis, p, f);
                fn_8025E4CC(pThis->mpUnk120, 0, f, 0.0f);
            }
        } else {
            fn_80271294(pThis, p, f);
        }
        for (s32 j = i + 1; j < 0x32; j++) {
            fn_80252E7C(p, pThis->mpTargets + j);
        }
        p++;
    }
}

extern "C" void fn_80280560(RPBsbRangeBoard* pThis, float f) {
    fn_80280470(pThis, f);
    pThis->mpUnk11C->unk30(f);
    pThis->unk90(pThis->mpUnk118->mpUnkEC);
    fn_80268754(pThis->mpUnk118);
}

extern "C" void fn_8027E5D4(RPBsbRangeBoard* pThis) {
    RPBsbRangeBoardObj6C* a;
    u32 state;
    void* b;
    RPBsbRangeBoardObj64* c;
    RPBsbRangeBoardObj6CInner* d;
    void* e;
    RPBsbRangeBoardObj118* f;
    u32 flags;
    RPBsbRangeBoardTarget* p;
    float value;

    value = pThis->mUnk1D8Float - pThis->mUnk1DCFloat;
    p = pThis->mpTargets;
    state = (u32)pThis->mUnk1D0;
    a = p[1].mpUnk6C;
    f = p[1].mpUnk84;
    b = p[4].mpUnk60;
    c = p[4].mpUnk64;
    d = a->mpUnk0;
    e = (void*)p[4].mUnk30;
    flags = f->mUnk188;
    pThis->mUnk1D8Float = value;
    switch (state) {
    case 0:
        if (value < 0.0f) {
            fn_80265108(b, -1);
            fn_801C48F4(pThis, &pThis->mState164.mpCallback);
        }
        break;
    case 1:
        if (c->mUnk10 != 0) {
            break;
        }
        if ((flags & 0x40000) || (flags & 0x80000)) {
            fn_8024F460(p);
            fn_80274E54(e);
            fn_801C48F4(pThis, &pThis->mState184.mpCallback);
        } else {
            p[1].mpUnk8C->mUnkF4 = 1;
            fn_80257568(d, p[1].mpUnk8C);
            fn_801C48F4(pThis, &pThis->mState164.mpCallback);
        }
        break;
    }
}

extern "C" void fn_8027E908(RPBsbRangeBoard* pThis) {
    RPBsbRangeBoardObj118* a;
    void* b;
    void* c;
    void* e;
    RPBsbRangeBoardObj120* d;
    float value;
    RPBsbRangeBoardTarget* p;

    value = pThis->mUnk1D4 - pThis->mUnk1DCFloat;
    p = pThis->mpTargets;
    a = p[1].mpUnk84;
    e = (void*)p[4].mUnk30;
    b = p[4].mpUnk60;
    c = p[1].mpUnk70;
    d = p[1].mpUnk8C;
    pThis->mUnk1D4 = value;
    switch (pThis->mUnk1D0) {
    case 0:
        if (value < 0.0f) {
            fn_80271170(p, 0x56);
            pThis->mUnk1D4 = lbl_804BE580;
            pThis->mUnk1D0 = 0xA;
        }
        break;
    case 1:
        if (value < 0.0f) {
            fn_80273F24(c, 0x11, 0);
            fn_8025E2A8(d, 2);
            fn_80271170(p, 0x58);
            pThis->mUnk1D0 = 0xA;
            pThis->mUnk1D4 = lbl_804BE58C;
        }
        break;
    case 0xA:
        if (value < 0.0f) {
            u32 flags = a->mUnk188;
            if (flags & 0x40) {
                fn_8024F460(p);
                if (flags & 0x20000) {
                    fn_80274E54(e);
                    fn_801C48F4(pThis, &pThis->mState184.mpCallback);
                } else {
                    fn_801C48F4(pThis, &pThis->mpUnk12C);
                }
            } else {
                fn_80265108(b, -1);
                f32 f0;
                f32 f1;
                f1 = 80.0f;
                f0 = 0.0f;
                pThis->mUnk1D4 = f1;
                pThis->mUnk1D8Float = f0;
                fn_801C48F4(pThis, &pThis->mState1A4.mpCallback);
            }
        }
        break;
    }
}

extern "C" void fn_8027EA84(RPBsbRangeBoard* pThis) {
    void* q;
    RPBsbRangeBoardTarget* p = pThis->mpTargets;
    u32 flags = p[1].mpUnk84->mUnk188;
    q = p[1].mpUnk70;
    RPBsbRangeBoardObj120* r = p[1].mpUnk8C;
    if (flags & 0x8) {
        fn_80273F24(q, 0x10, 0);
        fn_8025E2A8(r, 0);
        float f = 90.0f;
        pThis->mUnk1D0 = 0;
        pThis->mUnk1D4 = f;
    } else {
        if ((flags & 0x2000) || (flags & 0x4000)) {
            pThis->mUnk1D4 = lbl_804BE588;
        } else {
            pThis->mUnk1D4 = lbl_804BE584;
        }
        pThis->mUnk1D0 = 1;
    }
}

extern "C" void fn_8027EB2C(RPBsbRangeBoard* pThis) {
    void* b;
    RPBsbRangeBoardObj118* c;
    void* d;
    RPBsbRangeBoardObj64* e;
    RPBsbRangeBoardObj120* f;
    RPBsbEnvironment* h;
    RPBsbRangeBoardTarget* p;
    u32 aa;
    u32 sel;
    void* g;
    float value;

    value = pThis->mUnk1D4 - pThis->mUnk1DCFloat;
    p = pThis->mpTargets;
    b = p[4].mpUnk60;
    c = p[1].mpUnk84;
    d = p[4].mpUnk34;
    e = p[4].mpUnk64;
    aa = (u32)p[1].mpUnk6C->mpUnk0;
    f = p[1].mpUnk8C;
    g = (void*)p[4].mUnk30;
    h = lbl_804BF840;
    sel = 0;

    pThis->mUnk1D4 = value;
    switch (pThis->mUnk1D0) {
    case 0:
        if (value < 0.0f) {
            u32 flags = c->mUnk188;
            u32 one = 0;
            if (flags & 0x10) {
                one = 1;
                sel = 1;
                fn_80271170(p, 0x57);
                fn_8025E2A8(f, 1);
            } else if (flags & 0x80) {
                sel = 1;
                fn_8025E2A8(f, 3);
            } else if (flags & 0x100) {
                sel = 2;
                fn_8025E2A8(f, 4);
            } else if (flags & 0x400) {
                sel = 2;
                fn_8025E2A8(f, 4);
            } else if (flags & 0x200) {
                sel = 3;
                fn_8025E2A8(f, 5);
            } else if (flags & 0x800) {
                sel = 4;
                fn_8025E2A8(f, 6);
            } else if (flags & 0x1000) {
                sel = 4;
                fn_8025E2A8(f, 7);
                if (fn_80271EE8(p) != 0) {
                    h->setViews(1, 1);
                }
            }
            u32 flag = 0;
            if (sel != 0) {
                fn_80289B44(e, p[1].mpUnk8C->mpUnk10C, sel, one);
                flag = 1;
                fn_8027DA40(d, sel, one);
            }
            fn_80268838(c);
            fn_8024F4C4(p, 0, 0);
            if (flag != 0) {
                p[1].mpUnk8C->mUnkF4 = 0;
                fn_80257610(aa, 0);
            }
            fn_80265108(b, -1);
            f32 f0;
            f32 f1;
            f1 = lbl_804BE578;
            f0 = 0.0f;
            pThis->mUnk1D4 = f1;
            pThis->mUnk1D8Float = f0;
            pThis->mUnk1D0++;
        }
        break;
    case 1:
        u32 flags = c->mUnk188;
        if (e->mUnk10 == 0) {
            if (fn_8024E9A4(p[4].mpUnk6C) == 0) {
                if (flags & 0x20000) {
                    fn_8024F460(p);
                    fn_80274E54(g);
                    fn_801C48F4(pThis, &pThis->mState184.mpCallback);
                } else {
                    fn_801C48F4(pThis, &pThis->mState164.mpCallback);
                }
            }
        }
        break;
    }
}

/**
 * @brief Does nothing
 */
extern "C" void fn_8027E418() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_8027E414() {}

/**
 * @brief Object of this unit that extends the node
 *
 * TODO(fork): placeholder name, taken from the destructor's address.
 */
class Unk8027E3BC : public Unk803C17F8 {
public:
    virtual ~Unk8027E3BC(); // at 0x8
};

/**
 * @brief Destructor
 */
Unk8027E3BC::~Unk8027E3BC() {}

/**
 * @brief Runs one step of the batting character state machine
 *
 * @param pObj Object
 * @return 0
 */
extern "C" int fn_8027E0B8(RPBsbRangeBoardLine* pObj) {
    u32 flags = 0;
    RPBsbRangeBoard* pBoard = (RPBsbRangeBoard*)pObj->mpUnk24;

    if (pBoard != NULL) {
        RPBsbRangeBoardObj118* pScore = pBoard->mpUnk118;
        if (pScore != NULL) {
            flags = pScore->mUnk188;
        }
    }

    switch (pObj->mUnk18) {
    case 0:
        if (pObj->mUnk1C > 8.0f) {
            if (fn_80256EDC(pObj->mpUnk2C, pObj->mpUnk30, 100.0f) != 0) {
                fn_80271170(pObj->mpUnk24, 0x34);
            }
            fn_801BFD20(pObj);
        }
        break;
    case 1: {
        nw4r::math::VEC3 pos;
        fn_80254AD0(&pos, ((RPBsbField*)pObj->mpUnk30)->mpData);
        if (fn_80257074(pObj->mpUnk2C, &pos) != 0) {
            fn_80271170(pObj->mpUnk24, 0x33);
            fn_801BFD20(pObj);
        } else if ((flags & 4) != 0) {
            fn_801BFD20(pObj);
        }
        break;
    }
    case 2:
        if ((flags & 4) != 0) {
            fn_801BFD20(pObj);
        } else {
            switch (pObj->mUnk14) {
            case 0: {
                nw4r::math::VEC3 pos;
                fn_80254AD0(&pos, ((RPBsbField*)pObj->mpUnk30)->mpData);
                if (fn_80257074(pObj->mpUnk2C, &pos) != 0) {
                    if (((RPBsbField*)pObj->mpUnk30)->mpData->mUnkAB != 0) {
                        fn_801BFD20(pObj);
                    } else {
                        pObj->mUnk14 += 1;
                    }
                }
                break;
            }
            case 1: {
                RPBsbField* pField = (RPBsbField*)pObj->mpUnk30;
                if (pField->mpData->mUnkAA != 0) {
                    if (pField->mpData2->mUnk0C == 6) {
                        fn_80271170(pObj->mpUnk24, 0x33);
                    }
                    fn_801BFD20(pObj);
                }
                break;
            }
            }
        }
        break;
    case 3:
        switch (pObj->mUnk14) {
        case 0:
            if (fn_80265008(pObj->mpUnk28) != 0) {
                pObj->mUnk1C = 0.0f;
                pObj->mUnk14 += 1;
            }
            break;
        case 1:
            if (pObj->mUnk1C > 18.0f) {
                if ((flags & 0x800) == 0) {
                    fn_80271170(pObj->mpUnk24, 0x35);
                }
                fn_801BFD20(pObj);
            }
            break;
        }
        break;
    case 4:
        switch (pObj->mUnk14) {
        case 0:
            if (fn_80264F58(pObj->mpUnk28, &pObj->mUnk20) != 0) {
                pObj->mUnk14 += 1;
            }
            break;
        case 1: {
            s32 value;
            if (fn_80265074(pObj->mpUnk28, &value) != 0) {
                if (pObj->mUnk20 == value) {
                    fn_80271170(pObj->mpUnk24, 0x36);
                }
                fn_801BFD20(pObj);
            }
            break;
        }
        case 2:
            if (pObj->mUnk1C > 18.0f) {
                fn_80271170(pObj->mpUnk24, 0x36);
                fn_801BFD20(pObj);
            }
            break;
        }
        break;
    }

    pObj->mUnk1C += 1.0f;
    return 0;
}
