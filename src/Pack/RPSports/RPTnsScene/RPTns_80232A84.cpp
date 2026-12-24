#include <Pack/RPSports/RPTnsScene/RPTns_80232118.h>

#include <Pack/RPGraphics/RPGrpDrawPathBloom.h>

#include <Pack/RPGraphics/RPGrpDrawPathLightMap.h>

#include <Pack/RPGraphics/RPGrpDrawPathManager.h>

#include <Pack/RPGraphics/RPGrpModelManager.h>

#include <Pack/RPKernel/RPSysKokeshiManager.h>

#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>

#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

#include <Pack/RPGraphics/RPGrpRenderer.h>

#include <Pack/RPGraphics/RPGrpScreen.h>

#include <Pack/RPGraphics/RPGrpView.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80222B40.h>

#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80233BF4.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80234488.h>

#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8022B7D4.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8022F1EC.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8023A7D4.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8023E50C.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8024B0A4.h>

#include <Pack/types_pack.h>

#include <decomp/decomp.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80232A84.h>

extern "C" s32 fn_802341BC(void* pObj, s32 code);
extern "C" s32 fn_80234204(void* pObj, s32 code, s32 arg);
extern "C" void fn_801F8750(void* pObj);
extern "C" void fn_80246F80(void* pObj);
extern "C" void fn_801EE838(void* pObj);
extern "C" void fn_802474E4(void* pObj);
extern "C" void fn_801E746C(void* pObj, u16 value);
extern "C" void fn_801E7440(void* pObj);
extern "C" void fn_80246EEC(void* pObj, u32 flags);
extern "C" void fn_80247450(void* pObj, u32 flags);
extern "C" void fn_80234128(void* pObj, s32 code);
extern "C" void fn_80206AE8(void* pObj, void* pSrc);
extern "C" void fn_80206A10(void* pObj, s32 arg, u32 flags);
extern "C" void fn_80206A30(void* pObj, s32 arg);
extern "C" void fn_801F9150(void* pObj, void* pArg1, s32 player);
extern "C" s32 fn_80234160(void* pObj, s32 code);
extern "C" void fn_801F8890(void* pObj, s32 arg);
extern "C" s32 fn_801F8748(void* pObj);
extern "C" void fn_80234130(void* pObj, s32 code, s32 arg);
extern "C" void fn_802474F4(void* pObj);
extern "C" void fn_80246F90(void* pObj);
extern "C" void fn_80216DB8(void* pObj);
extern "C" void fn_802209F4(void* pObj, s32 arg);
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 elemSize, u32 count);

extern "C" s32 fn_801F93FC(void* pArg);
extern "C" void fn_80220A2C(void* pObj, s32 arg);
extern "C" void fn_80220B9C(void* pObj, s32 index, s32 arg);
extern "C" void fn_80220C80(void* pObj, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern "C" void fn_80231E30(void* pObj, s32 arg);
extern "C" void fn_80240074(void* pObj);

// Data of other units, as this unit reads it
extern "C" u8* lbl_804BDDF0;
extern "C" u8* lbl_804BDDF8;
extern "C" u8 lbl_803C4418[];
extern "C" u8 lbl_804A60C0[];
extern "C" Unk80244BF768* lbl_804BF768;
extern "C" Unk802356E4At770* lbl_804BF770;
extern "C" void* lbl_804BF708;
extern "C" void* lbl_804BF740;

// Forward declarations
extern "C" void fn_80232A20(void* pObj);

extern "C" TListNode* fn_80233604(TListNode* pNode);

/**
 * @brief Walks the unit's list and dispatches one virtual function per node
 */
#define TNS_LIST_DISPATCH(name, vfunc)                                        \
    extern "C" void name(Unk803C46B0* pObj) {                                  \
        TListNodeList* pList = pObj->mpList;                                   \
        void* pValue;                                                         \
        pList->field_0x20 = NULL;                                              \
        pList->field_0x24 = pList->mHead.mpNext;                               \
        while (pValue = pObj->mpList->nextValue()) {                           \
            ((TnsVObj*)pValue)->vfunc();                                      \
        }                                                                     \
    }

/**
 * @brief Gets the scene state
 */
static inline Unk802356E4At770* GetSystem() {
    return lbl_804BF770;
}

/**
 * @brief Gets the object that stores the score
 */
static inline void* GetSave() {
    return lbl_804BF708;
}

/**
 * @brief Rounds a value to the nearest integer
 */
static inline s32 RoundF32(f32 value) {
    if (value >= 0.0f) {
        return (s32)(value + 0.5f);
    }
    return (s32)(value - 0.5f);
}

/**
 * @brief Updates the match state 0x4710: the start of a match
 */
void Unk803C4710::unk0C() {
    Unk80244BF768* pContext = lbl_804BF768;
    Unk80244D94Player** pPlayers = pContext->GetPlayers();
    Unk802356E4At770* pSystem = GetSystem();
    int count = fn_801F93FC(lbl_804BF740);

    if (fn_802341BC(lbl_804BF768->mpMgr, 0x6D)) {
        fn_80231E30(pContext->mpUnk14, NULL);
        lbl_804BDDF8 = lbl_804A60C0;
        lbl_804BDDF0 = lbl_803C4418;
        fn_80220C80(pPlayers, 0, count + 1, 1, 1);
        fn_80220C80(pPlayers, 1, 0x11, 2, 2);
        fn_80220B9C(pPlayers, 2, 0);
        fn_80220B9C(pPlayers, 3, 0);
        fn_80240074(pContext->mpUnk30->mpUnk0C);
        fn_80220A2C(pPlayers, 4);
    }

    if (pSystem->mUnk1C != 0) {
        fn_80234128(lbl_804BF768->mpMgr, 5);
    } else {
        fn_80234128(lbl_804BF768->mpMgr, 3);
    }
}

/**
 * @brief Updates the match state 0x4700: the wait for the menu
 */
void Unk803C4700::unk0C() {
    Unk802356E4At770* pSystem = GetSystem();
    Unk80244BF768* pContext = lbl_804BF768;
    Unk802356E4Record* pRecord = pContext->mpMgr->GetUnk180();
    Unk80244D94Player** pPlayers = pContext->GetPlayers();

    if (fn_802341BC(pContext->mpMgr, 0x8D)) {
        pContext->mpUnk14->mpUnk18->mpActor->mUnk74 &= ~1;
        fn_801F8890(lbl_804BF730->mpUnk70, 0x46);
    }

    if (fn_80234160(lbl_804BF768->mpMgr, 0x90)) {
        int ret = fn_801F8748(lbl_804BF730->mpUnk70);

        if (ret != 0) {
            return;
        }

        fn_80234130(lbl_804BF768->mpMgr, 0x90, ret);
    }

    if (fn_802341BC(lbl_804BF768->mpMgr, 0xA5)) {
        if (pSystem->mUnk1C != 0) {
            fn_802474F4(pContext->mpUnk30->mpUnk20);
            fn_80247450(pContext->mpUnk30->mpUnk20, pRecord->mUnk44);
        } else {
            fn_80246F90(pContext->mpUnk30->mpUnk1C);
        }
    }

    if (fn_802341BC(lbl_804BF768->mpMgr, 0xB1)) {
        fn_80216DB8(pRecord);
        fn_802209F4(pPlayers, 4);
        fn_80234128(lbl_804BF768->mpMgr, 0x10);
    }
}

/**
 * @brief Updates the match state 0x46F0: the score displays
 */
void Unk803C46F0::unk0C() {
    Unk80244BF768* pContext = lbl_804BF768;
    void* pDisplay = pContext->mpUnk30->mpUnk1C;
    Unk802356E4Record* pRecord = pContext->GetMgr()->GetUnk180();
    if (pDisplay != NULL) {
        fn_80246EEC(pDisplay, pRecord->mUnk38);
    }

    pDisplay = pContext->mpUnk30->mpUnk20;
    if (pDisplay != NULL) {
        fn_80247450(pDisplay, pRecord->mUnk44);
    }

    if (pRecord->mKind == 3) {
        if (lbl_804BF770->mUnk1C != 0) {
            fn_80234128(lbl_804BF768->mpMgr, 0x12);
        } else {
            u8 buf[0x30];
            Unk80244D94Record* pSrc = pContext->GetPlayers()[1]->mpRecord;
            s32 player = pSrc->mPlayer;

            fn_80206AE8(buf, pSrc);
            fn_80206A10(buf, 0, pRecord->mUnk38);
            fn_801F9150(lbl_804BF740, buf, player);
            fn_80234128(lbl_804BF768->mpMgr, 0x11);
            fn_80206A30(buf, -1);
        }
    }
}

/**
 * @brief Updates the match state 0x46E0: the fade out
 */
void Unk803C46E0::unk0C() {
    Unk80244BF768* pContext = lbl_804BF768;
    Unk80244D94Player** pPlayers = pContext->GetPlayers();

    if (fn_802341BC(pContext->mpMgr, 0xF2)) {
        pPlayers[2]->mUnkC0 &= ~1;

        RPSndAudioMgr::instance()->stopStream(5);
    }

    if (fn_80234204(lbl_804BF768->mpMgr, 0xF5, 0x3C) == 0) {
        if (fn_802341BC(lbl_804BF768->mpMgr, 0xFC)) {
            fn_801F8750(lbl_804BF730->mpUnk70);
        }

        if (fn_80234204(lbl_804BF768->mpMgr, 0xFF, 0xB4) == 0) {
            if (fn_802341BC(lbl_804BF768->mpMgr, 0x10C)) {
                fn_80246F80(pContext->mpUnk30->mpUnk1C);
                fn_801EE838(lbl_804BF730);
                pContext->mUnk10 = 1;
            }
        }
    }
}

/**
 * @brief Updates the match state 0x46D0: the end of a match
 */
void Unk803C46D0::unk0C() {
    Unk80244BF768* pContext = lbl_804BF768;
    Unk80244D94Player** pPlayers = pContext->GetPlayers();
    Unk802356E4Record* pRecord = pContext->GetMgr()->GetUnk180();

    if (fn_802341BC(pContext->GetMgr(), 0x122)) {
        pPlayers[2]->mUnkC0 &= ~1;
    }

    if (fn_80234204(lbl_804BF768->mpMgr, 0x125, 0x3C) == 0) {
        if (fn_802341BC(lbl_804BF768->mpMgr, 0x12F)) {
            fn_801F8750(lbl_804BF730->mpUnk70);

            RPSndAudioMgr::instance()->stopStream(5);
        }

        if (fn_80234204(lbl_804BF768->mpMgr, 0x132, 0xB4) == 0) {
            if (fn_802341BC(lbl_804BF768->mpMgr, 0x139)) {
                fn_802474E4(pContext->mpUnk30->mpUnk20);
            }

            void* pSave = GetSave();
            fn_801E746C(pSave, (u16)RoundF32(ToMsec(pRecord->mUnk50)));
            fn_801E7440(pSave);
        }
    }
}

/**
 * @brief Does nothing
 */
void Unk803C46C0::unk0C() {}

/**
 * @brief Constructor of the message node, vtable lbl_803C46C0
 */
Unk803C46C0::Unk803C46C0() {}

/**
 * @brief Destructor of the node whose vtable lbl_803C46B0 holds it
 */
Unk803C46B0::~Unk803C46B0() {}

/**
 * @brief Constructs one node of a node array
 */
extern "C" TListNode* fn_80233604(TListNode* pNode) {
    pNode->mpValue = new u32;
    pNode->mpNext = NULL;
    pNode->mpPrev = NULL;
    return pNode;
}

/**
 * @brief Constructs the scene's sub-objects and node list
 */
Unk803C46B0::Unk803C46B0() {
    u8* pEntry = (u8*)this + 0x24;
    s32 i = 9;
    do {
        *(u32*)(pEntry + 4) = 0;
        pEntry -= 4;
    } while (--i >= 0);

    mpSlots[3] = NULL;
    mpSlots[4] = NULL;
    mpSlots[5] = NULL;
    mpSlots[6] = NULL;
    mpSlots[0] = NULL;
    mpSlots[2] = NULL;
    mpSlots[7] = NULL;
    mpSlots[1] = NULL;
    mpSlots[8] = NULL;

    TListNodeList* pList = (TListNodeList*)::operator new(0x28);
    if (pList != NULL) {
        pList->mHead.mpValue = new u32;
        pList->mHead.mpNext = NULL;
        pList->mHead.mpPrev = NULL;
        pList->mpValue = new u32;
        pList->mpFreeNode = NULL;
        pList->field_0x1C = 0;

        TListNode* pNodes = (TListNode*)__construct_new_array(
            ::operator new[](0x7C), (void*)fn_80233604, NULL, 0xC, 9);
        pList->mpNodeArray = pNodes;
        pList->mpLastNode = &pNodes[8];

        pList->mHead.mpNext = NULL;
        pList->mHead.mpPrev = NULL;
        pList->field_0x1C = 0;
        pList->mpFreeNode = pNodes;

        TListNode* pNode = pNodes;
        do {
            pNode->mpNext = pNode + 1;
            pNode++;
        } while (pNode < pList->mpLastNode);

        pNode->mpNext = NULL;
        pList->field_0x20 = NULL;
        pList->field_0x24 = NULL;
    }
    mpList = pList;

    Unk803C4108* pSub = new Unk803C4108;
    mpSlots[3] = pSub;
    mpEntries[3] = pSub;

    switch (lbl_804BF770->mUnk8) {
    case 0: {
        Unk803C4314* p0 = new Unk803C4314;
        mpSlots[1] = p0;
        mpEntries[1] = p0;

        Unk8024B084* p1 = new Unk8024B084;
        mpSlots[8] = p1;
        mpEntries[8] = p1;

        Unk803C49F8* p2 = new Unk803C49F8(0);
        mpSlots[4] = p2;
        mpEntries[4] = p2;

        if (lbl_804BF770->mUnk20 == 1) {
            Unk803C49F8* p3 = new Unk803C49F8(1);
            mpSlots[5] = p3;
            mpEntries[5] = p3;

            Unk803C49F8* p4 = new Unk803C49F8(2);
            mpSlots[6] = p4;
            mpEntries[6] = p4;
        }
        break;
    }
    case 1: {
        Unk803C49F8* p0 = new Unk803C49F8(0);
        mpSlots[4] = p0;
        mpEntries[4] = p0;

        Unk803C49F8* p1 = new Unk803C49F8(1);
        mpSlots[5] = p1;
        mpEntries[5] = p1;

        Unk803C49F8* p2 = new Unk803C49F8(2);
        mpSlots[6] = p2;
        mpEntries[6] = p2;
        break;
    }
    case 2: {
        Unk803C4570* p0 = new Unk803C4570;
        mpSlots[0] = p0;
        mpEntries[0] = p0;

        Unk803C49F8* p1 = new Unk803C49F8(0);
        mpSlots[4] = p1;
        mpEntries[4] = p1;

        Unk803C49F8* p2 = new Unk803C49F8(1);
        mpSlots[5] = p2;
        mpEntries[5] = p2;

        Unk803C49F8* p3 = new Unk803C49F8(2);
        mpSlots[6] = p3;
        mpEntries[6] = p3;
        break;
    }
    case 3: {
        Unk803C494C* p0 = new Unk803C494C;
        mpSlots[2] = p0;
        mpEntries[2] = p0;

        Unk803C4A4C* p1 = new Unk803C4A4C;
        mpSlots[7] = p1;
        mpEntries[7] = p1;
        break;
    }
    }
}

/**
 * @brief Calls a virtual function of each of the 9 sub-objects
 */
extern "C" void fn_80233218(Unk803C46B0* pObj) {
    for (s32 i = 8; i >= 0; i--) {
        if (pObj->mpEntries[i] != NULL) {
            ((TnsVObj*)pObj->mpEntries[i])->v2();
        }
    }
}

/**
 * @brief Resets the 9 sub-objects of the unit
 */
extern "C" void fn_802331B4(Unk803C46B0* pObj) {
    for (s32 i = 8; i >= 0; i--) {
        if (pObj->mpEntries[i] != NULL) {
            ((TListNode*)pObj->mpEntries[i])->mpNext = NULL;
            fn_80232A20(pObj->mpEntries[i]);
        }
    }
}

/**
 * @brief Removes one entry from the unit's list and releases it
 */

/**
 * @brief Adds one entry of the unit's list back to the active list
 */

/**
 * @brief Initializes the free list of the unit's list
 */
extern "C" void fn_80233168(Unk803C46B0* pObj) {
    TListNodeList* pList = pObj->mpList;
    pList->mHead.mpNext = NULL;
    pList->mHead.mpPrev = NULL;
    pList->field_0x1C = 0;
    pList->mpFreeNode = pList->mpNodeArray;

    TListNode* pNode = pList->mpNodeArray;
    do {
        pNode->mpNext = pNode + 1;
        pNode++;
    } while (pNode < pList->mpLastNode);

    pNode->mpNext = NULL;
    pList->field_0x20 = NULL;
    pList->field_0x24 = NULL;
}

/**
 * @brief Removes one entry from the unit's list and releases it
 */
extern "C" void fn_802330D0(Unk803C46B0* pObj, s32 index) {
    if (((TListNode*)pObj->mpEntries[index])->mpNext != NULL) {
        return;
    }

    if (!pObj->mpList->insert((TListNode*)pObj->mpEntries[index])) {
        return;
    }

    TListNode* pNode = (TListNode*)pObj->mpEntries[index];
    pNode->mpNext = (TListNode*)1;
    ((TnsVObj*)pNode)->v13();
}

/**
 * @brief Removes one entry from the unit's list and releases it
 */
extern "C" void fn_80233020(Unk803C46B0* pObj, s32 index) {
    if (pObj->mpList->remove((TListNode*)pObj->mpEntries[index])) {
        TListNode* pNode = (TListNode*)pObj->mpEntries[index];
        pNode->mpNext = NULL;
        ((TnsVObj*)pNode)->v14();
    }
}
extern "C" void* fn_80232FFC(Unk803C46B0* pObj, s32 index) {
    TListNode* pNode = (TListNode*)pObj->mpEntries[index];
    if (pNode != NULL) {
        return pNode->mpNext;
    }
    return NULL;
}
TNS_LIST_DISPATCH(fn_80232F78, v3)

/**
 * @brief Returns the value of one node of the unit's list
 */
TNS_LIST_DISPATCH(fn_80232EF4, v4)
TNS_LIST_DISPATCH(fn_80232E70, v5)
TNS_LIST_DISPATCH(fn_80232DEC, v6)
TNS_LIST_DISPATCH(fn_80232D68, v7)
TNS_LIST_DISPATCH(fn_80232CE4, v9)
TNS_LIST_DISPATCH(fn_80232C60, v10)
TNS_LIST_DISPATCH(fn_80232BDC, v8)

/**
 * @brief Dispatches a call with two arguments to every node of the unit's list
 */
extern "C" void fn_80232B38(u8* pObj, void* p1, void* p2) {
    TListNodeList* pList = *(TListNodeList**)(pObj + 0x4C);
    void* pValue;

    pList->field_0x20 = NULL;
    pList->field_0x24 = pList->mHead.mpNext;
    while (pValue = (*(TListNodeList**)(pObj + 0x4C))->nextValue()) {
        ((TnsVObj*)pValue)->v11(p1, p2);
    }
}

/**
 * @brief Dispatches a call with arguments to every node of the unit's list
 */
extern "C" void fn_80232A84(Unk803C46B0* pObj, f32 value, void* p1, void* p2, void* p3,
                           void* p4) {
    TListNodeList* pList = pObj->mpList;
    void* pValue;

    pList->field_0x20 = NULL;
    pList->field_0x24 = pList->mHead.mpNext;
    while (pValue = pObj->mpList->nextValue()) {
        ((TnsVObj*)pValue)->v12(value, p1, p2, p3, p4);
    }
}
