#include <Pack/RPSports/RPTnsScene/RPTnsRandom.h>
#include <Pack/RPSports/RPTnsScene.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8021A5E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8024B734.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023E50C.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>
#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPKernel/RPSysKokeshiLocation.h>
#include <Pack/RPKernel/RPSysKokeshiManager.h>
#include <Pack/RPKernel/RPSysKokeshiOverloadInfo.h>
#include <Pack/RPKernel/RPSysMiddleDB.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8024846C.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80214F44.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80225530.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>
#include <egg/core.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <nw4r/lyt/lyt_pane.h>

extern "C" void fn_8024C804(Unk803C4F48* pObj);
extern "C" void fn_80249068(Unk803C4E38* pObj, s32 playerNo,
                            RPSysKokeshiIcon* pIcon);
extern "C" void fn_8024CF30(Unk803C4F48* pObj);
extern "C" void fn_8024D358(Unk803C4F48* pObj);
extern "C" s32 fn_801F8E04(void* pMgr);
extern "C" void fn_8024C914(Unk803C4F48* pObj);
extern "C" void fn_8022750C(Unk803C4230* pObj,
                            const RPSysKokeshiOverloadInfo* pOverloadInfo);
extern "C" void fn_8022775C(Unk803C4230* pObj, RPGrpModel* pModelA,
                            RPGrpModel* pModelB, RPGrpModel* pModelC);
extern "C" Unk803C4230* fn_80227778(Unk803C4230* pObj,
                                    const RPSysKokeshiGenInfo* pGenInfo,
                                    Unk803C4230Owner* pOwner);
extern "C" void fn_80248D00(Unk803C4E38* pObj, s32 arg);
extern "C" void fn_80248EBC(Unk803C4E38* pObj, f32 value);
extern "C" void fn_80249024(Unk803C4E38* pObj, s32 arg);
extern "C" void* fn_801F9390(void* pMgr, s32 id);
extern "C" f32 fn_801F7F18(void* pPlayer);
extern Unk802356E4At770* lbl_804BF770;
extern void* lbl_804BF740;

/**
 * @brief Object with a virtual release function
 */
class UnkVirtObject {
public:
    virtual void v0();
    virtual void v1(); // at 0x8
    virtual void v2();
    virtual void v3(); // at 0xC
};

/**
 * @brief Gets an element of a pointer array
 *
 * @param pObj Object to read
 * @param index Element index
 * @return Element, or the fallback pointer
 */
extern "C" void* fn_8024C450(Unk803C4F48* pObj, int index) {
    void* p = pObj->mpUnkC4[index];

    if (p != NULL) {
        return p;
    }

    return pObj->mpUnkC4[8];
}

/**
 * @brief Gets an element of a pointer array
 */
extern "C" void* fn_8024C474(Unk803C4F48* pObj, int index) {
    return pObj->mpUnkB0[index];
}

/**
 * @brief Gets an element of a pointer array
 */
extern "C" void* fn_8024C484(Unk803C4F48* pObj, int index) {
    void* p = pObj->mpUnk8C[index];

    if (p != NULL) {
        return p;
    }

    return pObj->mpUnk8C[8];
}

/**
 * @brief Gets an element of a pointer array
 */
extern "C" void* fn_8024C4A8(Unk803C4F48* pObj, int index) {
    return pObj->mpUnk78[index];
}

/**
 * @brief Gets an element of a pointer array
 */
extern "C" void* fn_8024C4B8(Unk803C4F48* pObj, int index) {
    void* p = pObj->mpUnkFC[index];

    if (p != NULL) {
        return p;
    }

    return pObj->mpUnkFC[8];
}

/**
 * @brief Gets an element of a pointer array
 */
extern "C" void* fn_8024C4DC(Unk803C4F48* pObj, int index) {
    return pObj->mpUnkE8[index];
}

/**
 * @brief Gets an element of a pointer array
 */
extern "C" void* fn_8024C4EC(Unk803C4F48* pObj, int index) {
    void* p = pObj->mpUnk54[index];

    if (p != NULL) {
        return p;
    }

    return pObj->mpUnk54[8];
}

/**
 * @brief Gets an element of a two-dimensional pointer array
 */
struct Unk8024C510 {
    void* mUnk0;        // at 0x0
    void* mArray[4][4]; // at 0x4
};

extern "C" void* fn_8024C510(Unk8024C510* pObj, int row, int column) {
    void* p = pObj->mArray[row][column];

    if (p != NULL) {
        return p;
    }

    return pObj->mArray[0][0];
}
/**
 * @brief One entry group of the object: eight pointers and the fallback an empty slot uses
 */
struct Unk8024C53CGroup {
    void* mpEntries[8]; // at 0x0
    void* mpFallback;   // at 0x20
};

/**
 * @brief Entry reachable from one of the object's groups
 */
struct Unk8024C53CEntry {
    char unk00[0x28]; // at 0x0
    s32 mIndex;       // at 0x28
};

/**
 * @brief Record the object builds for one entry
 */
struct Unk8024C53COut {
    void* mpA; // at 0x0
    void* mpB; // at 0x4
    void* mpC; // at 0x8
    void* mpD; // at 0xC
};

/**
 * @brief Object whose four entry groups fn_8024C53C reads
 */
struct Unk8024C53CObject {
    char unk00[0x54];         // at 0x0
    Unk8024C53CGroup mGroupA; // at 0x54
    char unk78[0x8C - 0x78];  // at 0x78
    Unk8024C53CGroup mGroupB; // at 0x8C
    char unkB0[0xC4 - 0xB0];  // at 0xB0
    Unk8024C53CGroup mGroupC; // at 0xC4
    char unkE8[0xFC - 0xE8];  // at 0xE8
    Unk8024C53CGroup mGroupD; // at 0xFC
};

/**
 * @brief Builds the record of the entry that follows the one at an index
 *
 * @param pObj Object to read
 * @param pOut Record the four groups fill
 * @param index Index of the entry the search starts from
 */
extern "C" void fn_8024C53C(Unk8024C53CObject* pObj, Unk8024C53COut* pOut, s32 index) {
    s32 count = fn_801F8E04(lbl_804BF730->mpUnk90);

    void* pSlot = pObj->mGroupD.mpEntries[index];
    Unk8024C53CEntry* pEntry = (Unk8024C53CEntry*)(pSlot != NULL ? pSlot : pObj->mGroupD.mpFallback);

    if (pEntry == NULL) {
        pOut->mpA = pObj->mGroupA.mpFallback;
        pOut->mpB = pObj->mGroupD.mpFallback;
        pOut->mpC = pObj->mGroupB.mpFallback;
        pOut->mpD = pObj->mGroupC.mpFallback;
        return;
    }

    s32 target = pEntry->mIndex + 1;
    if (target >= count) {
        target = count - 2;
    }

    s32 i = 7;
    do {
        pSlot = pObj->mGroupD.mpEntries[i];
        pEntry = (Unk8024C53CEntry*)(pSlot != NULL ? pSlot : pObj->mGroupD.mpFallback);

        if (pEntry == NULL) {
            pOut->mpA = pObj->mGroupA.mpFallback;
            pOut->mpB = pObj->mGroupD.mpFallback;
            pOut->mpC = pObj->mGroupB.mpFallback;
            pOut->mpD = pObj->mGroupC.mpFallback;
            return;
        }

        if (target == pEntry->mIndex) {
            pSlot = pObj->mGroupA.mpEntries[i];
            pOut->mpA = pSlot != NULL ? pSlot : pObj->mGroupA.mpFallback;
            pSlot = pObj->mGroupD.mpEntries[i];
            pOut->mpB = pSlot != NULL ? pSlot : pObj->mGroupD.mpFallback;
            pSlot = pObj->mGroupB.mpEntries[i];
            pOut->mpC = pSlot != NULL ? pSlot : pObj->mGroupB.mpFallback;
            pSlot = pObj->mGroupC.mpEntries[i];
            pOut->mpD = pSlot != NULL ? pSlot : pObj->mGroupC.mpFallback;
            return;
        }
    } while (--i >= 0);

    pSlot = pObj->mGroupA.mpEntries[index];
    pOut->mpA = pSlot != NULL ? pSlot : pObj->mGroupA.mpFallback;
    pSlot = pObj->mGroupD.mpEntries[index];
    pOut->mpB = pSlot != NULL ? pSlot : pObj->mGroupD.mpFallback;
    pSlot = pObj->mGroupB.mpEntries[index];
    pOut->mpC = pSlot != NULL ? pSlot : pObj->mGroupB.mpFallback;
    pSlot = pObj->mGroupC.mpEntries[index];
    pOut->mpD = pSlot != NULL ? pSlot : pObj->mGroupC.mpFallback;
}

/**
 * @brief Loads the models and icons of the four player slots
 *
 * @param pObj Object to update
 */
// TODO(fork): 99.5% registers: only the order of the loop's induction-variable setup and
// decrements differs; the body and the constructor inlining match.
extern "C" void fn_8024C804(Unk803C4F48* pObj) {
    for (s32 i = 3; i >= 0; i--) {
        RPSysKokeshiOverloadInfo info(RPSysKokeshiManager::ClothesType_Favorite);

        pObj->mpGrid[i][0]->mpUnk04 = lbl_804BF768->mppSndObject[i + 1];
        fn_8022750C(pObj->mpGrid[i][0], &info);

        if (pObj->mpUnk78[i] != NULL) {
            pObj->mpUnk78[i]->LoadResource();
        }
    }

    RPSysKokeshiOverloadInfo info(RPSysKokeshiManager::ClothesType_Favorite);

    pObj->mpUnk54[8]->mpUnk04 = lbl_804BF768->mppSndObject[1];
    fn_8022750C(pObj->mpUnk54[8], &info);

    if (pObj->mpUnk8C[8] != NULL) {
        pObj->mpUnk8C[8]->LoadResource();
    }
}

// TODO(fork): 93.32% inlining: the local overload-info constructor calls its out-of-line constructor where retail inlines the vtable and clothes stores
/**
 * @brief Loads the models and icons of the effect slots
 *
 * @param pObj Object to update
 */
extern "C" void fn_8024C914(Unk803C4F48* pObj) {
    RPSysResourceManager* pResourceManager =
        RP_GET_INSTANCE(RPSysResourceManager);
    EGG::Archive* pKokeshiArchive = pResourceManager->GetKokeshiArchive();

    void* pFile = RPUtlGameResourceMgr::instance()->getFile("G3D/ava_head.brres", 0);
    RPGrpModelResManager* pModelResManager = RPGrpModelResManager::GetCurrent();
    RPGrpHandle fileHandle = pModelResManager->CreateData(
        RPGrpModelResManager::Type_ResFile, pFile, 0);
    void* pMdlRes = pModelResManager->GetPtr(
        RPGrpModelResManager::Type_ResMdl, fileHandle, 0);
    RPGrpHandle headHandle = pModelResManager->CreateData(
        RPGrpModelResManager::Type_ResMdl, pMdlRes, 0);

    const char* pBodyName = RP_GET_INSTANCE(RPSysKokeshiManager)
                                ->GetBodyManager()
                                ->GetBodyFileName(2, RFLSex_Male);
    pFile = RPSysResourceManager::GetFileFromArchive(pKokeshiArchive,
                                                     pBodyName, 0);
    fileHandle = pModelResManager->CreateData(
        RPGrpModelResManager::Type_ResFile, pFile, 0);
    pMdlRes = pModelResManager->GetPtr(RPGrpModelResManager::Type_ResMdl,
                                       fileHandle, 0);
    RPGrpHandle bodyHandle = pModelResManager->CreateData(
        RPGrpModelResManager::Type_ResMdl, pMdlRes, 0);

    const char* pHandName =
        RP_GET_INSTANCE(RPSysKokeshiManager)->GetHandFileName(1);
    pFile = RPSysResourceManager::GetFileFromArchive(pKokeshiArchive,
                                                     pHandName, 0);
    fileHandle = pModelResManager->CreateData(
        RPGrpModelResManager::Type_ResFile, pFile, 0);
    pMdlRes = pModelResManager->GetPtr(RPGrpModelResManager::Type_ResMdl,
                                       fileHandle, 0);
    RPGrpHandle handHandle = pModelResManager->CreateData(
        RPGrpModelResManager::Type_ResMdl, pMdlRes, 0);

    for (s32 i = 4; i >= 0; i--) {
        for (s32 j = 3; j >= 0; j--) {
            if (i == 4) {
                RPGrpModel* pHead = RPGrpModel::Construct(headHandle, 2, 0,
                                                          0x100);
                RPGrpModel* pBody = RPGrpModel::Construct(bodyHandle, 2, 0,
                                                          0x100);
                RPGrpModel* pHand = RPGrpModel::Construct(handHandle, 2, 0,
                                                          0x100);

                RP_GET_INSTANCE(RPSysKokeshiManager)
                    ->SetMatTevColorEffect(pHead, 0, 0x46, 0x46, 0x5A);
                RP_GET_INSTANCE(RPSysKokeshiManager)
                    ->SetMatTevColorEffect(pBody, 0, 0x46, 0x46, 0x5A);
                RP_GET_INSTANCE(RPSysKokeshiManager)
                    ->SetMatTevColorEffect(pHand, 0, 0x46, 0x46, 0x5A);

                pObj->mpGrid[i][j]->mpUnk04 =
                    lbl_804BF768->mppSndObject[j + 1];
                fn_8022775C(pObj->mpGrid[i][j], pHead, pBody, pHand);
                fn_8022750C(pObj->mpGrid[i][j], NULL);
            } else {
                RPSysKokeshiOverloadInfo info;
                info.SetClothesType(RPSysKokeshiManager::ClothesType_P4);

                pObj->mpGrid[i][j]->mpUnk04 =
                    lbl_804BF768->mppSndObject[j + 1];
                fn_8022750C(pObj->mpGrid[i][j], &info);
            }
        }

        if (pObj->mpUnk78[i] != NULL) {
            pObj->mpUnk78[i]->LoadResource();
        }

        if (pObj->mpUnkB0[i] != NULL) {
            pObj->mpUnkB0[i]->LoadResource();
        }
    }

    for (s32 i = 8; i >= 0; i--) {
        RPSysKokeshiOverloadInfo info;
        info.SetClothesType(RPSysKokeshiManager::ClothesType_P4);

        pObj->mpUnk54[i]->mpUnk04 = lbl_804BF768->mppSndObject[1];
        fn_8022750C(pObj->mpUnk54[i], &info);

        if (pObj->mpUnk8C[i] != NULL) {
            pObj->mpUnk8C[i]->LoadResource();
        }

        if (pObj->mpUnkC4[i] != NULL) {
            pObj->mpUnkC4[i]->LoadResource();
        }
    }
}

/**
 * @brief Selects and runs one of the update functions
 *
 * @param pObj Object to update
 */
extern "C" void fn_8024CCA4(Unk803C4F48* pObj) {
    if (lbl_804BF770->mUnk8 == 0) {
        fn_8024C914(pObj);
    } else {
        fn_8024C804(pObj);
    }
}

/**
 * @brief Destructor
 */
Unk803C4F48::~Unk803C4F48() {}

/**
 * @brief Tests whether an index is already taken in a slot array
 *
 * @param pSlots Slots to search
 * @param count Number of slots
 * @param index Index to look for
 */
static inline bool IsUsed(const s32* pSlots, s32 count, s32 index) {
    const s32* pEnd = pSlots + count;

    for (const s32* p = pSlots; p < pEnd; p++) {
        if (index == *p) {
            return true;
        }
    }

    return false;
}

/**
 * @brief Finds an unused slot of an array, starting the search at a random index
 *
 * @param pOwner Object the slots belong to
 * @param pSlots Slots to search
 * @param count Number of slots
 * @return Index of a free slot, or 0 when every slot is taken
 */
// TODO(fork): 58.8% other: the two-phase probe (up to n, then down from the start) does not
// reproduce retail's nested loops yet.
extern "C" s32 fn_8024CCBC(void* pOwner, s32* pSlots, s32 count) {
    (void)pOwner; // unused

    s32 n = fn_801F8E04(lbl_804BF730->mpUnk90);
    s32 start;
    s32 index;

    start = RPTnsRandom::getS32(n);
    index = start;

    while (IsUsed(pSlots, count, index)) {
        if (++index < n) {
            continue;
        }

        index = start - 1;

        if (index < 0) {
            return 0;
        }

        while (IsUsed(pSlots, count, index)) {
            if (--index < 0) {
                return 0;
            }
        }

        return index;
    }

    return index;
}

/**
 * @brief Finds an unused slot of an array, starting the search at a given index
 *
 * @param pOwner Object the slots belong to
 * @param index Index the search starts from
 * @param pSlots Slots to search
 * @param count Number of slots
 * @return Index of a free slot, or 0 when every slot is taken
 */
// TODO(fork): 58.6% registers: retail keeps the forward candidate in r6 and the ring bound in r5;
// every declaration order swept gives the pair the other way round.
extern "C" s32 fn_8024CE14(void* pOwner, s32 start, s32* pSlots, s32 count) {
    (void)pOwner; // unused

    s32 n = fn_801F8E04(lbl_804BF730->mpUnk90);
    s32 index = start;

    while (IsUsed(pSlots, count, index)) {
        if (++index < n) {
            continue;
        }

        index = start - 1;

        if (index < 0) {
            return 0;
        }

        while (IsUsed(pSlots, count, index)) {
            if (--index < 0) {
                return 0;
            }
        }

        return index;
    }

    return index;
}

/**
 * @brief Builds the effect slots, the icons and the trial objects
 *
 * @param pObj Object to build
 */
extern "C" void fn_8024CF30(Unk803C4F48* pObj) {
    for (s32 i = 4; i >= 0; i--) {
        Unk803C4E38* pRecord = new Unk803C4E38();
        pObj->mpUnkE8[i] = pRecord;
    }

    Unk803C4E38* pFallbackRecord = new Unk803C4E38();
    pObj->mpUnkFC[8] = pFallbackRecord;

    RPSysKokeshiGenInfo genInfo;
    genInfo.SetIconWidth(128);
    genInfo.SetIconHeight(128);
    genInfo.SetIconMipMap(true);
    genInfo.SetIconBGType(RFLIconBG_Direct);
    genInfo.SetIconView(RPSysKokeshiManager::IconView_Front);
    genInfo.SetGenType(RPSysKokeshiManager::GenType_Player);
    genInfo.SetPlayerNo(0);

    pObj->mpUnk78[0] = new RPSysKokeshiIcon(&genInfo);
    genInfo.SetPlayerNo(1);
    pObj->mpUnk78[1] = new RPSysKokeshiIcon(&genInfo);
    genInfo.SetPlayerNo(2);
    pObj->mpUnk78[2] = new RPSysKokeshiIcon(&genInfo);
    genInfo.SetPlayerNo(3);
    pObj->mpUnk78[3] = new RPSysKokeshiIcon(&genInfo);

    RPSysMiddleDB* pMiddleDB = lbl_804BF730->mpUnk90->mpMiddleDB;
    RPSysKokeshiLocation location;
    location.SetDataSource(RFLDataSource_Middle);
    location.SetMiddleDB(pMiddleDB);
    genInfo.SetLocation(location);
    genInfo.SetGenType(RPSysKokeshiManager::GenType_Friend);

    fn_801F8E04(lbl_804BF730->mpUnk90);
    fn_80248D00(pObj->mpUnkFC[8], 0);
    pMiddleDB->SetCurrentIndex(pObj->mpUnkFC[8]->mUnk2C);
    pObj->mpUnk8C[8] = new RPSysKokeshiIcon(&genInfo);

    for (s32 i = 3; i >= 0; i--) {
        genInfo = pObj->mpUnk78[i]->GetGenInfo();
        genInfo.SetGenType(RPSysKokeshiManager::GenType_Direct);
        genInfo.SetBodyType(2);
        genInfo.SetHandType(RPSysKokeshiManager::HandType_Sphere);
        genInfo.SetExpressionFlag(0x21);
        genInfo.SetResolution((RFLResolution)0xE0);
        genInfo.SetViewNo(2);

        Unk803C4230* pTrial = (Unk803C4230*)::operator new(0x164);
        if (pTrial != NULL) {
            pTrial = fn_80227778(
                pTrial, &genInfo, (Unk803C4230Owner*)pObj->mpUnkE8[i]);
        }
        pObj->mpGrid[i][0] = pTrial;
    }

    genInfo = pObj->mpUnk8C[8]->GetGenInfo();
    genInfo.SetGenType(RPSysKokeshiManager::GenType_Direct);
    genInfo.SetBodyType(2);
    genInfo.SetHandType(RPSysKokeshiManager::HandType_Sphere);
    genInfo.SetExpressionFlag(0x21);
    genInfo.SetResolution((RFLResolution)0xE0);
    genInfo.SetViewNo(2);

    Unk803C4230* pFallback = (Unk803C4230*)::operator new(0x164);
    if (pFallback != NULL) {
        pFallback = fn_80227778(pFallback, &genInfo,
                                (Unk803C4230Owner*)pObj->mpUnkFC[8]);
    }
    pObj->mpUnk54[8] = pFallback;
}

/**
 * @brief Builds the records, icons and trial objects of the effect slots
 *
 * @param pObj Object to build
 */
// TODO(fork): 92.79% registers: mwcc allocates twelve callee-saved registers
// (frame 0x170) where retail uses fifteen (0x180), and strength-reduces both
// slot stores through one pointer; the decoded body is otherwise complete.
extern "C" void fn_8024D358(Unk803C4F48* pObj) {
    for (s32 i = 4; i >= 0; i--) {
        Unk803C4E38* pRecord = new Unk803C4E38();
        pObj->mpUnkE8[i] = pRecord;
    }

    for (s32 i = 8; i >= 0; i--) {
        Unk803C4E38* pRecord = new Unk803C4E38();
        pObj->mpUnkFC[i] = pRecord;
    }

    RPSysKokeshiGenInfo genInfo;
    genInfo.SetIconWidth(128);
    genInfo.SetIconHeight(128);
    genInfo.SetIconMipMap(true);
    genInfo.SetIconBGType(RFLIconBG_Direct);
    genInfo.SetIconView(RPSysKokeshiManager::IconView_Front);
    genInfo.SetGenType(RPSysKokeshiManager::GenType_Player);

    RPSysKokeshiGenInfo genInfo2 = genInfo;
    genInfo2.SetIconEdge(true);
    genInfo2.SetIconEdgeWidth(6);

    for (s32 i = 0; i < 4; i++) {
        genInfo.SetPlayerNo(i);
        pObj->mpUnk78[i] = new RPSysKokeshiIcon(&genInfo);

        genInfo2.SetPlayerNo(i);
        genInfo2.SetIconEdgeColor(RPSysLayout::getPlayerColor(i));
        genInfo2.SetIconBGColor(RPSysLayout::getPlayerColor(i));
        pObj->mpUnkB0[i] = new RPSysKokeshiIcon(&genInfo2);
    }

    pObj->mpUnk78[4] = NULL;
    pObj->mpUnkB0[4] = NULL;

    RPSysMiddleDB* pMiddleDB = lbl_804BF730->mpUnk90->mpMiddleDB;
    RPSysKokeshiLocation location;
    location.SetDataSource(RFLDataSource_Middle);
    location.SetMiddleDB(pMiddleDB);
    genInfo.SetLocation(location);
    genInfo.SetGenType(RPSysKokeshiManager::GenType_Friend);
    genInfo2.SetLocation(location);
    genInfo2.SetGenType(RPSysKokeshiManager::GenType_Friend);

    s32 numPlayers = fn_801F8E04(lbl_804BF730->mpUnk90);

    genInfo2.SetIconEdgeColor(RPSysLayout::getCpuColor());
    genInfo2.SetIconBGColor(RPSysLayout::getCpuColor());

    s32 slotA[9];
    s32 slotB[9];

    for (s32 i = 0; i < 4; i++) {
        Unk803C4E38* pRecord = pObj->mpUnkFC[i];
        Unk803C4E38* pRecord2 = pObj->mpUnkFC[i + 4];

        if (i < lbl_804BF770->mUnk24) {
            void* pPlayer = fn_801F9390(lbl_804BF740, i);
            fn_80248EBC(pRecord, fn_801F7F18(pPlayer));
            slotA[i * 2] = (s32)pRecord->mUnk2C;
            s32 start = (s32)pRecord->mUnk28;
            slotB[i * 2] = start;
            s32 index = fn_8024CE14(pObj, start, slotB, i * 2 + 1);
            slotB[i * 2 + 1] = index;
            fn_80248D00(pRecord2, index);
            slotA[i * 2 + 1] = (s32)pRecord2->mUnk2C;
        } else {
            s32 indexA = fn_8024CCBC(pObj, slotA, i * 2);
            slotA[i * 2] = indexA;
            fn_80249024(pRecord, indexA);
            s32 start = (s32)pRecord->mUnk28;
            slotB[i * 2] = start;
            s32 index = fn_8024CE14(pObj, start, slotB, i * 2 + 1);
            slotB[i * 2 + 1] = index;
            fn_80248D00(pRecord2, index);
            slotA[i * 2 + 1] = (s32)pRecord2->mUnk2C;
        }

        pMiddleDB->SetCurrentIndex((u16)slotA[i * 2]);
        pObj->mpUnk8C[i] = new RPSysKokeshiIcon(&genInfo);
        pMiddleDB->SetCurrentIndex((u16)slotA[i * 2]);
        pObj->mpUnkC4[i] = new RPSysKokeshiIcon(&genInfo2);
        pMiddleDB->SetCurrentIndex((u16)slotA[i * 2 + 1]);
        pObj->mpUnk8C[i + 4] = new RPSysKokeshiIcon(&genInfo);
        pMiddleDB->SetCurrentIndex((u16)slotA[i * 2 + 1]);
        pObj->mpUnkC4[i + 4] = new RPSysKokeshiIcon(&genInfo2);
    }

    s32 maxIndex = 0;
    s32 i = 7;
    do {
        s32 index = (s32)pObj->mpUnkFC[i]->mUnk28;
        if (index > maxIndex) {
            maxIndex = index;
        }
    } while (--i >= 0);

    s32 fallbackIndex = numPlayers - 1;
    if (maxIndex == numPlayers - 1) {
        fallbackIndex = numPlayers - 2;
        while (true) {
            bool found = false;
            s32 i = 7;
            do {
                if ((s32)pObj->mpUnkFC[i]->mUnk28 == fallbackIndex) {
                    found = true;
                    break;
                }
            } while (--i >= 0);
            if (!found) {
                break;
            }
            fallbackIndex--;
            if (fallbackIndex <= 0) {
                break;
            }
        }
    } else if (maxIndex != numPlayers - 2) {
        fallbackIndex =
            maxIndex + RPTnsRandom::getS32(numPlayers - 1 - maxIndex) + 1;
    }

    fn_80248D00(pObj->mpUnkFC[8], fallbackIndex);
    s32 fallbackSlot = (s32)pObj->mpUnkFC[8]->mUnk2C;
    pMiddleDB->SetCurrentIndex((u16)fallbackSlot);
    pObj->mpUnk8C[8] = new RPSysKokeshiIcon(&genInfo);
    pMiddleDB->SetCurrentIndex((u16)fallbackSlot);
    pObj->mpUnkC4[8] = new RPSysKokeshiIcon(&genInfo2);

    for (s32 i = 4; i >= 0; i--) {
        if (i == 4) {
            for (s32 j = 3; j >= 0; j--) {
                Unk803C4230* pTrial = (Unk803C4230*)::operator new(0x164);
                if (pTrial != NULL) {
                    pTrial = fn_80227778(
                        pTrial, NULL, (Unk803C4230Owner*)pObj->mpUnkE8[i]);
                }
                pObj->mpGrid[i][j] = pTrial;
                pTrial->mUnkB4 = 0.0f;
                pTrial->mUnkB8 = 1;
            }
        } else {
            genInfo = pObj->mpUnk78[i]->GetGenInfo();
            genInfo.SetGenType(RPSysKokeshiManager::GenType_Direct);
            genInfo.SetBodyType(2);
            genInfo.SetHandType(RPSysKokeshiManager::HandType_Sphere);
            genInfo.SetExpressionFlag(0x21);
            genInfo.SetResolution((RFLResolution)0xE0);
            genInfo.SetViewNo(2);

            for (s32 j = 3; j >= 0; j--) {
                Unk803C4230* pTrial = (Unk803C4230*)::operator new(0x164);
                if (pTrial != NULL) {
                    pTrial = fn_80227778(
                        pTrial, &genInfo,
                        (Unk803C4230Owner*)pObj->mpUnkE8[i]);
                }
                pObj->mpGrid[i][j] = pTrial;
            }
        }
    }

    for (s32 i = 8; i >= 0; i--) {
        genInfo = pObj->mpUnk8C[i]->GetGenInfo();
        genInfo.SetGenType(RPSysKokeshiManager::GenType_Direct);
        genInfo.SetBodyType(2);
        genInfo.SetHandType(RPSysKokeshiManager::HandType_Sphere);
        genInfo.SetExpressionFlag(0x21);
        genInfo.SetResolution((RFLResolution)0xE0);
        genInfo.SetViewNo(2);

        Unk803C4230* pTrial = (Unk803C4230*)::operator new(0x164);
        if (pTrial != NULL) {
            pTrial = fn_80227778(pTrial, &genInfo,
                                 (Unk803C4230Owner*)pObj->mpUnkFC[i]);
        }
        pObj->mpUnk54[i] = pTrial;
    }
}

/**
 * @brief Constructor
 */
Unk803C4F48::Unk803C4F48() {
    s32 i = 4;
    do {
        s32 j = 3;
        do {
            mpGrid[i][j] = NULL;
        } while (--j >= 0);

        mpUnk78[i] = NULL;
        mpUnkB0[i] = NULL;
        mpUnkE8[i] = NULL;
    } while (--i >= 0);

    s32 k = 8;
    do {
        mpUnk54[k] = NULL;
        mpUnk8C[k] = NULL;
        mpUnkC4[k] = NULL;
        mpUnkFC[k] = NULL;
    } while (--k >= 0);

    if (lbl_804BF770->mUnk8 == 0) {
        fn_8024D358(this);
    } else {
        fn_8024CF30(this);
    }
}

/**
 * @brief Fills the player records and resets the trial objects
 *
 * @param pObj Object to update
 */
extern "C" void fn_8024C728(Unk803C4F48* pObj) {
    s32 slot;
    fn_80249068(pObj->mpUnkE8[0], 0, pObj->mpUnk78[0]);
    fn_80249068(pObj->mpUnkE8[1], 1, pObj->mpUnk78[1]);
    fn_80249068(pObj->mpUnkE8[2], 2, pObj->mpUnk78[2]);
    fn_80249068(pObj->mpUnkE8[3], 3, pObj->mpUnk78[3]);

    for (s32 i = 4; i >= 0; i--) {
        for (s32 j = 3; j >= 0; j--) {
            if (pObj->mpGrid[i][j] != NULL) {
                pObj->mpGrid[i][j]->unk0C();
            }
        }
    }

    for (slot = 8; slot >= 0; slot--) {
        if (pObj->mpUnk54[slot] != NULL) {
            pObj->mpUnk54[slot]->unk0C();
        }
    }
}
