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
#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80234488.h>
#include <Pack/types_pack.h>

#include <decomp/decomp.h>

// Functions of other units, as this unit calls them
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __ct__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pStub);
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(RP_DEBUG_STUB_2* pStub,
                                          int freeFlag);

extern "C" void* fn_801ADE90(void* pObj, u32 arg);
extern "C" u8* GetDrawPathManager__17RPGrpModelManagerCFUc(void* pObj,
                                                          u8 index);
extern "C" u8* getFile__20RPUtlGameResourceMgrFPCcUl(void* pObj,
                                                     const char* pName,
                                                     u32 arg);
extern "C" void fn_801DABE8(void* pObj, u32 arg);
extern "C" u32 fn_801ADE7C(void* pObj);
extern "C" u32 CreateData__20RPGrpModelResManagerFQ220RPGrpModelResManager4TypePvUl(
    void* pObj, s32 type, void* pData, u32 size);
extern "C" void LoadScnLight__17RPGrpLightManagerFUsPCcfUl(
    void* pObj, u16 handle, const char* pName, f32 value, u32 arg);
extern "C" void* fn_801ADE80(void* pObj, u32 arg);
extern "C" void LoadScnFog__15RPGrpFogManagerFUsPCcf(
    void* pObj, u16 handle, const char* pName, f32 value);
extern "C" void CreateLightTexture__19RPSysKokeshiManagerFUc(u8 arg);
extern "C" void fn_801DAABC(u32 arg0, u32 arg1);
extern "C" s32 fn_802341BC(void* pObj, s32 code);
extern "C" s32 fn_80234204(void* pObj, s32 code, s32 arg);
extern "C" void fn_801F8750(void* pObj);
extern "C" void fn_80246F80(void* pObj);
extern "C" void fn_801EE838(void* pObj);
extern "C" void fn_802474E4(void* pObj);
extern "C" void fn_801E746C(void* pObj, u16 value);
extern "C" void fn_801E7440(void* pObj);
extern "C" void fn_80246EEC(void* pObj, void* pArg);
extern "C" void fn_80247450(void* pObj, void* pArg);
extern "C" void fn_80234128(void* pObj, s32 code);
extern "C" void fn_80206AE8(void* pObj);
extern "C" void fn_80206A10(void* pObj, s32 arg, void* pArg);
extern "C" void fn_80206A30(void* pObj, s32 arg);
extern "C" void fn_801F9150(void* pObj, void* pArg1, void* pArg2);
extern "C" s32 fn_80234160(void* pObj, s32 code);
extern "C" void fn_801F8890(void* pObj, s32 arg);
extern "C" s32 fn_801F8748(void* pObj);
extern "C" void fn_80234130(void* pObj, s32 code, s32 arg);
extern "C" void fn_802474F4(void* pObj);
extern "C" void fn_80246F90(void* pObj);
extern "C" void fn_80216DB8(void* pObj);
extern "C" void fn_802209F4(void* pObj, s32 arg);
extern "C" void fn_801AF454(RPGrpRenderer* pRenderer);
extern "C" void fn_801AF58C(RPGrpRenderer* pRenderer, u8 viewNo,
                            RPGrpScreen* pScreen);
extern "C" void fn_801AF628(RPGrpRenderer* pRenderer, u8 viewNo,
                            RPGrpCamera* pCamera, RPGrpScreen* pScreen);
extern "C" void fn_801AE1B4(RPGrpModelManager* pManager, u8 index, void* p1,
                            void* p2, void* p3, void* p4);
extern "C" void fn_801BE514(u32 drawGroup);
extern "C" Unk803C42D0* fn_80228BA8(Unk803C42D0* pObj, s32 mode);

// Data of other units, as this unit reads it
extern "C" u32 lbl_803C4668[];
extern "C" u32 lbl_803C46C0[];
extern "C" char lbl_8038B6E8[];
extern "C" void* spInstance__13RPSndAudioMgr;
extern "C" void* spCurrent__20RPGrpModelResManager;
extern "C" const f32 lbl_804C2ACC;
extern "C" void* lbl_804BF730;
extern "C" void* lbl_804BF768;
extern "C" void* lbl_804BF708;
extern "C" void* lbl_804BF740;

// Forward declarations
extern "C" void fn_80232A20(void* pObj);
extern "C" void fn_802328F4(EGG::IBinary<EGG::DrawPathBloom>* pBinary,
                            const void* pFile);

/**
 * @brief Scene manager held at lbl_804BF770
 *
 * TODO(fork): placeholder type and member name. Evidence: the object is
 * allocated with 0x2C bytes by fn_80216B64, and its word at 0x20 picks the
 * bloom binary of fn_80232118 (1 is the "b" variant). The word at 0x1C is
 * read by fn_802339B4 and fn_80233AA0 as a flag.
 */
class Unk804BF770 {
public:
    u8 unk_00[0x1C];  // at 0x0
    s32 mUnk1C;       // at 0x1C
    s32 mBloomName;   // at 0x20
};

extern Unk804BF770* lbl_804BF770;

/**
 * @brief Object with a virtual function table, as seen by this unit
 */
class TnsVObj {
public:
    virtual void v0();  // at 0x08
    virtual void v1();  // at 0x0C
    virtual void v2();  // at 0x10
    virtual void v3();  // at 0x14
    virtual void v4();  // at 0x18
    virtual void v5();  // at 0x1C
    virtual void v6();  // at 0x20
    virtual void v7();  // at 0x24
    virtual void v8();  // at 0x28
    virtual void v9();  // at 0x2C
    virtual void v10(); // at 0x30
    virtual void v11(void*, void*);                   // at 0x34
    virtual void v12(float, void*, void*, void*, void*); // at 0x38
    virtual void v13();                              // at 0x3C
    virtual void v14();                              // at 0x40
};

/**
 * @brief Sound object as seen by this unit
 */
class TnsSoundObj {
public:
    virtual void s0();        // at 0x08
    virtual void s1();        // at 0x0C
    virtual void s2();        // at 0x10
    virtual void s3();        // at 0x14
    virtual void s4(s32 arg); // at 0x18
};

/**
 * @brief Game manager as seen by this unit
 */
struct TnsGameMgr {
    u8 pad00[0x8];
    u8* mpField08;  // at 0x08
    u8 pad0C[0x4];
    u32 field10;    // at 0x10
    u8* mpField14;  // at 0x14
    u8* mpField18;  // at 0x18
    u8 pad1C[0x4];
    u8* mpField20;  // at 0x20
    u8* mpField24;  // at 0x24
    u8 pad28[0x8];
    u8* mpField30;  // at 0x30
};

/**
 * @brief Node of the lists owned by this unit
 */
struct TListNode {
    u32* mpValue;      // at 0x0
    TListNode* mpNext; // at 0x4
    TListNode* mpPrev; // at 0x8
};

/**
 * @brief List of nodes, as seen by this unit
 */
struct TListNodeList {
    TListNode* mpNodeArray; // at 0x0
    TListNode* mpLastNode;  // at 0x4
    TListNode mHead;        // at 0x8
    u32* mpValue;           // at 0x14
    TListNode* mpFreeNode;  // at 0x18
    u32 field_0x1C;         // at 0x1C
    TListNode* field_0x20;  // at 0x20
    TListNode* field_0x24;  // at 0x24

    /**
     * @brief Removes a node from the active list and releases it
     */
    bool remove(TListNode* pNode) {
        for (TListNode* pIt = mHead.mpNext; pIt != NULL;
             pIt = pIt->mpNext) {
            if (*(u32*)pIt->mpValue != (u32)pNode) {
                continue;
            }

            if (pIt->mpNext != NULL) {
                pIt->mpNext->mpPrev = pIt->mpPrev;
            }
            if (pIt->mpPrev != NULL) {
                pIt->mpPrev->mpNext = pIt->mpNext;
            }
            if (pIt == field_0x24) {
                field_0x24 = field_0x24->mpNext;
            }
            pIt->mpNext = mpFreeNode;
            mpFreeNode = pIt;
            return true;
        }

        return false;
    }

    /**
     * @brief Inserts a node at the front of the active list
     */
    bool insert(TListNode* pNode) {
        TListNode* pFree = mpFreeNode;
        if (pFree != NULL) {
            mpFreeNode = pFree->mpNext;
        }
        if (pFree == NULL) {
            return false;
        }

        *pFree->mpValue = (u32)pNode;
        pFree->mpNext = mHead.mpNext;
        pFree->mpPrev = &mHead;
        if (mHead.mpNext != NULL) {
            mHead.mpNext->mpPrev = pFree;
        }
        mHead.mpNext = pFree;
        return true;
    }

    /**
     * @brief Returns the value of the next node and advances the iterator
     */
    void* nextValue() {
        TListNode* pNode = field_0x24;
        if (pNode == NULL) {
            return NULL;
        }

        field_0x20 = pNode;
        field_0x24 = pNode->mpNext;
        return (void*)*pNode->mpValue;
    }
};

/**
 * @brief Scene object whose slots hold the entries of the unit's list
 */
struct TnsSlot {
    void* mpModelData; // at 0x0
    void* mpPathData;  // at 0x4
};

struct TnsSceneObj {
    u8 pad_00[0x4];          // at 0x0
    TListNode* mpEntries[8]; // at 0x4
    TnsSlot mSlots[5];       // at 0x24
    TListNodeList* mpList;   // at 0x4C
};



// fabricated: selects between the two bloom resource names stored at lbl_8038B6E8
static const char* nameFor(const char* pBase, s32 mode) {
    if (mode == 1) {
        return pBase;
    }
    return pBase + 0x1F;
}

/**
 * @brief Loads the bloom binary of the scene and hands it to its draw path
 */
extern "C" void fn_80232118() {
    RPUtlGameResourceMgr* pResMgr = RPUtlGameResourceMgr::instance();
    const char* pName = nameFor(lbl_8038B6E8, lbl_804BF770->mBloomName);

    RPGrpDrawPathBloom* pBloomPath =
        RPGrpModelManager::GetCurrent()->GetDrawPathManager(0)
            ->GetDrawPathBloom();
    void* pFile = pResMgr->getFile(pName, 0);

    // The bloom's binary interface is the draw path's second base, at 0x7C;
    // TODO(fork): R4 kept, the base conversion that says so emits the null
    // check retail does not have, and only this cast reproduces the bytes.
    EGG::IBinary<EGG::DrawPathBloom>* pBinary =
        (EGG::IBinary<EGG::DrawPathBloom>*)((u8*)pBloomPath->GetBloom() + 0x7C);

    ((void (*)(EGG::IBinary<EGG::DrawPathBloom>*, const void*))fn_802328F4)(
        pBinary, pFile);
}

// TODO(fork): 93.81% registers: every instruction of the target is here, the residue is the
// nonvolatile colouring - retail holds the index in r31 and the manager in r30, this compiler the
// other way round, which also moves the scaled offset from r30 to r31. Five declaration orders and
// a local copy of the index all land 93.81-93.93% with that one exchange.
// Retry: the sweep is exhausted - all 24 declaration orders of the four locals, with and
// without a local copy of the slot index, span 93.81-93.93% and never put the index in r31.
/**
 * @brief Points one of the scene's slots at the current model
 *
 * @param pObj Scene object
 * @param index Slot index
 */
extern "C" void fn_802321A0(TnsSceneObj* pObj, s32 index) {
    RPGrpModelManager* pMgr;
    void* pModel;
    u8* pDrawPath;
    u8* pEntry;

    if (index == 0 && *(s32*)((u8*)lbl_804BF770 + 0x20) == 1) {
        index = 2;
    }

    pMgr = RPGrpModelManager::GetCurrent();
    pModel = fn_801ADE90(pMgr, 0);
    pDrawPath = (u8*)pMgr->GetDrawPathManager(0);
    pEntry = *(u8**)(pDrawPath + 0x18);
    fn_801DABE8(pModel, (u32)pObj->mSlots[index].mpModelData);
    fn_801DAABC(*(u32*)(pEntry + 0xC), (u32)pObj->mSlots[index].mpPathData);
}

// TODO(fork): 99.60% registers: retail keeps the slot index in r30 and its scaled
// offset in r29; ours has them swapped. The pEntry offsets are scaffolding.
/**
 * @brief Initializes the scene's model, light and fog resources
 */
extern "C" void fn_80232248(TnsSceneObj* pObj) {
    const char* pBase = lbl_8038B6E8;
    RPUtlGameResourceMgr* pResMgr = RPUtlGameResourceMgr::instance();

    void* pData = getFile__20RPUtlGameResourceMgrFPCcUl(
        pResMgr, (const char*)(pBase + 0x3C), 0);
    u32 handle = CreateData__20RPGrpModelResManagerFQ220RPGrpModelResManager4TypePvUl(
        spCurrent__20RPGrpModelResManager, 0xC, pData, 0);

    RPGrpModelManager* pMgr = RPGrpModelManager::GetCurrent();
    LoadScnLight__17RPGrpLightManagerFUsPCcfUl(
        fn_801ADE90(pMgr, 0), (u16)handle, (const char*)(pBase + 0x4C),
        0.0f, 0xFFFFFFFF);

    LoadScnFog__15RPGrpFogManagerFUsPCcf(fn_801ADE80(pMgr, 0), (u16)handle,
                                         (const char*)(pBase + 0x4C),
                                         0.0f);

    pObj->mSlots[0].mpModelData = getFile__20RPUtlGameResourceMgrFPCcUl(
        pResMgr, (const char*)(pBase + 0x55), 0);
    pObj->mSlots[0].mpPathData = getFile__20RPUtlGameResourceMgrFPCcUl(
        pResMgr, (const char*)(pBase + 0x74), 0);
    pObj->mSlots[1].mpModelData = getFile__20RPUtlGameResourceMgrFPCcUl(
        pResMgr, (const char*)(pBase + 0x8F), 0);
    pObj->mSlots[1].mpPathData = getFile__20RPUtlGameResourceMgrFPCcUl(
        pResMgr, (const char*)(pBase + 0xB5), 0);
    pObj->mSlots[2].mpModelData = getFile__20RPUtlGameResourceMgrFPCcUl(
        pResMgr, (const char*)(pBase + 0xD7), 0);
    pObj->mSlots[2].mpPathData = getFile__20RPUtlGameResourceMgrFPCcUl(
        pResMgr, (const char*)(pBase + 0xF8), 0);

    CreateLightTexture__19RPSysKokeshiManagerFUc(0);
    RPSysKokeshiManager::instance()->SetOutputAlpha(0x20);

    u32 index = 0;
    if (*(s32*)((u8*)lbl_804BF770 + 0x20) == 1) {
        index = 2;
    }

    pMgr = RPGrpModelManager::GetCurrent();
    void* pModel = fn_801ADE90(pMgr, 0);
    u8* pDrawPath = (u8*)pMgr->GetDrawPathManager(0);
    u8* pEntry = *(u8**)(pDrawPath + 0x18);
    fn_801DABE8(pModel, (u32)pObj->mSlots[index].mpModelData);
    fn_801DAABC(*(u32*)(pEntry + 0xC), (u32)pObj->mSlots[index].mpPathData);
}

/**
 * @brief Checks the type name of the binary and passes it on
 *
 * TODO(fork): stand-in for the out-of-line EGG::IBinary<EGG::DrawPathBloom>
 * copy retail keeps in this unit; the class's own SetBinary cannot be
 * specialized here (the compiler refuses the redefinition), so the body is
 * written once, with the real types.
 */
extern "C" void fn_802328F4(EGG::IBinary<EGG::DrawPathBloom>* pBinary,
                            const void* pFile) {
    if (pFile == NULL) {
        system_halt(lbl_8038B6E8 + 0x115, 0x56, lbl_8038B6E8 + 0x122);
    }

    const EGG::IBinary<EGG::DrawPathBloom>::Bin* pBin =
        (const EGG::IBinary<EGG::DrawPathBloom>::Bin*)pFile;

    if (pBinary->GetBinaryType()[0] != pBin->magic[0] ||
        pBinary->GetBinaryType()[1] != pBin->magic[1] ||
        pBinary->GetBinaryType()[2] != pBin->magic[2] ||
        pBinary->GetBinaryType()[3] != pBin->magic[3]) {
        system_halt(lbl_8038B6E8 + 0x115, 0x5D, lbl_8038B6E8 + 0x126);
    }

    pBinary->SetBinaryInner(*pBin);
}

/**
 * @brief Builds the scene's five screens and its two scene objects
 */
Unk803C4658::Unk803C4658() {
    RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();
    RPGrpModelManager* pModelMgr = RPGrpModelManager::GetCurrent();

    fn_801BE514(0);

    u16 width = EGG::Screen::GetSizeXMax();
    u16 height = EGG::Screen::GetSizeYMax();
    s32 halfW = width >> 1;
    s32 halfH = height >> 1;

    mpScreens[0] = new RPGrpScreen(lbl_804C2ACC, lbl_804C2ACC, (f32)width,
                                   (f32)height);
    mpScreens[0]->SetCanvasMode(EGG::Frustum::CANVAS_CC);

    mpScreens[1] = new RPGrpScreen((f32)(s16)-halfW, (f32)halfH, (f32)width,
                                   (f32)height, mpScreens[0]);
    mpScreens[1]->SetCanvasMode(EGG::Frustum::CANVAS_CC);

    mpScreens[2] = new RPGrpScreen(lbl_804C2ACC, (f32)halfH, (f32)width,
                                   (f32)height, mpScreens[0]);
    mpScreens[2]->SetCanvasMode(EGG::Frustum::CANVAS_CC);

    mpScreens[3] = new RPGrpScreen((f32)(s16)-halfW, (f32)halfH, (f32)width,
                                   (f32)height, mpScreens[0]);
    mpScreens[3]->SetCanvasMode(EGG::Frustum::CANVAS_LU);

    mpScreens[4] = new RPGrpScreen((f32)(s16)-halfW, (f32)halfH, (f32)width,
                                   (f32)height, mpScreens[0]);
    mpScreens[4]->SetCanvasMode(EGG::Frustum::CANVAS_CC);

    fn_801AE1B4(pModelMgr, 0, (void*)0x63, (void*)2, NULL, NULL);
    fn_801AE1B4(pModelMgr, 1, (void*)1, (void*)1, NULL, NULL);
    fn_801AE1B4(pModelMgr, 2, (void*)1, (void*)1, NULL, NULL);

    Unk803C42D0* pScene = (Unk803C42D0*)::operator new(0x70);
    if (pScene != NULL) {
        pScene = fn_80228BA8(pScene, 0);
    }
    mpUnk18 = pScene;

    pScene = (Unk803C42D0*)::operator new(0x70);
    if (pScene != NULL) {
        pScene = fn_80228BA8(pScene, 1);
    }
    mpUnk1C = pScene;

    fn_801AF628(pRenderer, 0, mpUnk18->mpCamera, mpScreens[1]);
    fn_801AF628(pRenderer, 1, mpUnk1C->mpCamera, mpScreens[2]);
    fn_801AF628(pRenderer, 2, mpUnk18->mpCamera, mpScreens[1]);
    pRenderer->GetView(2)->SetDrawScene(1);
    fn_801AF628(pRenderer, 3, mpUnk1C->mpCamera, mpScreens[2]);
    pRenderer->GetView(3)->SetDrawScene(2);
    fn_801AF58C(pRenderer, 6, mpScreens[3]);
    fn_801AF58C(pRenderer, 8, mpScreens[3]);
    fn_801AF58C(pRenderer, 4, mpScreens[1]);
    fn_801AF58C(pRenderer, 5, mpScreens[2]);
    fn_801AF58C(pRenderer, 7, mpScreens[4]);
    pRenderer->GetView(7)->SetDrawScene(0);
    fn_801AF454(pRenderer);

    mpUnk18->mUnk3C = (s32)pRenderer->GetView(0);
    mpUnk1C->mUnk3C = (s32)pRenderer->GetView(1);
    mUnk20 = 0;
}

/**
 * @brief Updates the scene's models and sound for one frame
 */


/**
 * @brief Updates one entry of the scene's model list
 */


/**
 * @brief Updates the scene's objects for one frame
 */


/**
 * @brief Updates the scene's objects for one frame
 */


/**
 * @brief Initializes the scene's models, lights and fog
 */


/**
 * @brief Loads one model file and hands it to the draw-path object
 */


/**
 * @brief Updates the model of one draw path
 */


/**
 * @brief Does nothing
 */
extern "C" void fn_80232A30() {}

/**
 * @brief Constructs the debug stub
 */
extern "C" void* fn_80232A34(void* pObj) {
    __ct__15RP_DEBUG_STUB_2Fv((RP_DEBUG_STUB_2*)pObj);
    *(u32*)((u8*)pObj + 0x4) = 0;
    *(u32*)pObj = (u32)lbl_803C4668;
    return pObj;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_80232A78() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_80232A7C() {}

/**
 * @brief Does nothing
 */
extern "C" void fn_80232A80() {}

/**
 * @brief Walks the unit's list and dispatches one virtual function per node
 */
#define TNS_LIST_DISPATCH(name, vfunc)                                        \
    extern "C" void name(u8* pObj) {                                           \
        TListNodeList* pList = *(TListNodeList**)(pObj + 0x4C);               \
        void* pValue;                                                         \
        pList->field_0x20 = NULL;                                              \
        pList->field_0x24 = pList->mHead.mpNext;                               \
        while (pValue = (*(TListNodeList**)(pObj + 0x4C))->nextValue()) {     \
            ((TnsVObj*)pValue)->vfunc();                                      \
        }                                                                     \
    }

TNS_LIST_DISPATCH(fn_80232BDC, v8)
TNS_LIST_DISPATCH(fn_80232C60, v10)
TNS_LIST_DISPATCH(fn_80232CE4, v9)
TNS_LIST_DISPATCH(fn_80232D68, v7)
TNS_LIST_DISPATCH(fn_80232DEC, v6)
TNS_LIST_DISPATCH(fn_80232E70, v5)
TNS_LIST_DISPATCH(fn_80232EF4, v4)
TNS_LIST_DISPATCH(fn_80232F78, v3)

/**
 * @brief Returns the value of one node of the unit's list
 */
extern "C" void* fn_80232FFC(u8* pObj, s32 index) {
    void* pNode = *(void**)(pObj + index * 4 + 0x4);
    if (pNode != NULL) {
        return *(void**)((u8*)pNode + 0x4);
    }
    return NULL;
}

/**
 * @brief Removes one entry from the unit's list and releases it
 */
extern "C" void fn_80233020(TnsSceneObj* pObj, s32 index) {
    if (pObj->mpList->remove(pObj->mpEntries[index])) {
        TListNode* pNode = pObj->mpEntries[index];
        pNode->mpNext = NULL;
        ((TnsVObj*)pNode)->v14();
    }
}

/**
 * @brief Removes one entry from the unit's list and releases it
 */
extern "C" void fn_802330D0(TnsSceneObj* pObj, s32 index) {
    if (pObj->mpEntries[index]->mpNext != NULL) {
        return;
    }

    if (!pObj->mpList->insert(pObj->mpEntries[index])) {
        return;
    }

    TListNode* pNode = pObj->mpEntries[index];
    pNode->mpNext = (TListNode*)1;
    ((TnsVObj*)pNode)->v13();
}

/**
 * @brief Resets the 9 sub-objects of the unit
 */
extern "C" void fn_802331B4(u8* pObj) {
    u8* pEntry = pObj + 0x20;
    s32 i = 8;
    do {
        void* pSub = *(void**)(pEntry + 0x4);
        if (pSub != NULL) {
            *(u32*)((u8*)pSub + 0x4) = 0;
            ((void (*)(void*))fn_80232A20)(*(void**)(pEntry + 0x4));
        }
        pEntry -= 4;
    } while (--i >= 0);
}

/**
 * @brief Calls a virtual function of each of the 9 sub-objects
 */
extern "C" void fn_80233218(u8* pObj) {
    u8* pEntry = pObj + 0x20;
    s32 i = 8;
    do {
        TnsVObj* pSub = *(TnsVObj**)(pEntry + 0x4);
        if (pSub != NULL) {
            pSub->v2();
        }
        pEntry -= 4;
    } while (--i >= 0);
}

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
 * @brief Destructor of the node whose vtable lbl_803C46B0 holds it
 */
Unk803C46B0::~Unk803C46B0() {}

/**
 * @brief Constructor of the message node, vtable lbl_803C46C0
 */
Unk803C46C0::Unk803C46C0() {}

/**
 * @brief Deleting destructor
 */
extern "C" void* fn_802336DC(void* pObj, s32 flag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_2Fv((RP_DEBUG_STUB_2*)pObj, 0);
        if (flag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Does nothing
 */
extern "C" void fn_80233734() {}

/**
 * @brief Updates the scene from the game manager's state
 */
// TODO(fork): 99.84% registers: prologue, loads, multiply and the rounding all match; the sound
// global is the only value whose register differs (retail reuses r30, the freed entry pointer; we
// take r29, freed one statement earlier).
extern "C" void fn_80233738() {
    u8* pObj;
    u8* pEntry;
    TnsGameMgr* pMgr = (TnsGameMgr*)lbl_804BF768;

    pObj = pMgr->mpField18;
    pEntry = *(u8**)(pMgr->mpField24 + 0x180);

    if (fn_802341BC(pMgr->mpField24, 0x122) != 0) {
        u8* pSub = *(u8**)(pObj + 0x8);
        *(u32*)(pSub + 0xC0) &= ~1u;
    }

    if (fn_80234204(((TnsGameMgr*)lbl_804BF768)->mpField24, 0x125, 0x3C) == 0) {
        if (fn_802341BC(((TnsGameMgr*)lbl_804BF768)->mpField24, 0x12F) != 0) {
            fn_801F8750(*(void**)((u8*)lbl_804BF730 + 0x70));

            TnsSoundObj* pSound = *(TnsSoundObj**)((u8*)spInstance__13RPSndAudioMgr +
                                                   0x924);
            if (pSound != NULL) {
                if (pSound != NULL) {
                    pSound->s4(5);
                }
            }
        }

        if (fn_80234204(((TnsGameMgr*)lbl_804BF768)->mpField24, 0x132, 0xB4) == 0) {
            if (fn_802341BC(((TnsGameMgr*)lbl_804BF768)->mpField24, 0x139) != 0) {
                fn_802474E4(*(void**)(pMgr->mpField30 + 0x20));
            }

            f32 value = *(f32*)(pEntry + 0x50);
            value = 1000.0f * value;
            void* pSound2 = lbl_804BF708;
            s32 rounded;
            if (value >= 0.0f) {
                rounded = (s32)(value + 0.5f);
            } else {
                rounded = (s32)(value - 0.5f);
            }
            fn_801E746C(pSound2, (u16)rounded);
            fn_801E7440(pSound2);
        }
    }
}

/**
 * @brief Updates the scene's sound and effects
 */
extern "C" void fn_802338A4() {
    u8* pObj;
    TnsGameMgr* pMgr;
    pObj = ((TnsGameMgr*)lbl_804BF768)->mpField18;
    pMgr = (TnsGameMgr*)lbl_804BF768;

    if (fn_802341BC(((TnsGameMgr*)lbl_804BF768)->mpField24, 0xF2) != 0) {
        u8* pSub = *(u8**)(pObj + 0x8);
        *(u32*)(pSub + 0xC0) &= ~1u;

        TnsSoundObj* pSound =
            *(TnsSoundObj**)((u8*)spInstance__13RPSndAudioMgr + 0x924);
        if (pSound != NULL) {
            if (pSound != NULL) {
                pSound->s4(5);
            }
        }
    }

    if (fn_80234204(((TnsGameMgr*)lbl_804BF768)->mpField24, 0xF5, 0x3C) == 0) {
        if (fn_802341BC(((TnsGameMgr*)lbl_804BF768)->mpField24, 0xFC) != 0) {
            fn_801F8750(*(void**)((u8*)lbl_804BF730 + 0x70));
        }

        if (fn_80234204(((TnsGameMgr*)lbl_804BF768)->mpField24, 0xFF, 0xB4) == 0) {
            if (fn_802341BC(((TnsGameMgr*)lbl_804BF768)->mpField24, 0x10C) != 0) {
                fn_80246F80(*(void**)(pMgr->mpField30 + 0x1C));
                fn_801EE838(lbl_804BF730);
                pMgr->field10 = 1;
            }
        }
    }
}

/**
 * @brief Updates the scene's objects and their parameters
 */
extern "C" void fn_802339B4() {
    TnsGameMgr* pMgr = (TnsGameMgr*)lbl_804BF768;
    void* pObj = *(void**)(pMgr->mpField30 + 0x1C);
    u8* pEntry = *(u8**)(pMgr->mpField24 + 0x180);

    if (pObj != NULL) {
        fn_80246EEC(pObj, *(void**)(pEntry + 0x38));
    }

    pObj = *(void**)(pMgr->mpField30 + 0x20);
    if (pObj != NULL) {
        fn_80247450(pObj, *(void**)(pEntry + 0x44));
    }

    if (*(s32*)(pEntry + 0x4) == 3) {
        if (*(s32*)((u8*)lbl_804BF770 + 0x1C) != 0) {
            fn_80234128(((TnsGameMgr*)lbl_804BF768)->mpField24, 0x12);
        } else {
            u8 local[0x30];
            u8* pSub = *(u8**)(pMgr->mpField18 + 0x4);
            void* pArg = *(void**)(pSub + 0x38);
            void* pArg2 = *(void**)((u8*)pArg + 0x4);
            fn_80206AE8(local);
            fn_80206A10(local, 0, *(void**)(pEntry + 0x38));
            fn_801F9150(lbl_804BF740, local, pArg2);
            fn_80234128(((TnsGameMgr*)lbl_804BF768)->mpField24, 0x11);
            fn_80206A30(local, -1);
        }
    }
}

/**
 * @brief Updates the scene's object state
 */
extern "C" void fn_80233AA0() {
    u8* pEntry;
    u8* pObj;
    u8* pSysMgr;
    TnsGameMgr* pMgr = (TnsGameMgr*)lbl_804BF768;
    pSysMgr = (u8*)lbl_804BF770;
    pObj = pMgr->mpField18;
    pEntry = *(u8**)((u8*)pMgr->mpField24 + 0x180);

    if (fn_802341BC(pMgr->mpField24, 0x8D) != 0) {
        u8* pSub = *(u8**)(pMgr->mpField14 + 0x18);
        u8* pData = *(u8**)(pSub + 0x50);
        *(u32*)(pData + 0x74) &= ~1u;
        fn_801F8890(*(void**)((u8*)lbl_804BF730 + 0x70), 0x46);
    }

    if (fn_80234160(((TnsGameMgr*)lbl_804BF768)->mpField24, 0x90) != 0) {
        s32 result = fn_801F8748(*(void**)((u8*)lbl_804BF730 + 0x70));
        if (result != 0) {
            return;
        }
        fn_80234130(((TnsGameMgr*)lbl_804BF768)->mpField24, 0x90, result);
    }

    if (fn_802341BC(((TnsGameMgr*)lbl_804BF768)->mpField24, 0xA5) != 0) {
        if (*(s32*)(pSysMgr + 0x1C) != 0) {
            fn_802474F4(*(void**)(pMgr->mpField30 + 0x20));
            fn_80247450(*(void**)(pMgr->mpField30 + 0x20),
                        *(void**)(pEntry + 0x44));
        } else {
            fn_80246F90(*(void**)(pMgr->mpField30 + 0x1C));
        }
    }

    if (fn_802341BC(((TnsGameMgr*)lbl_804BF768)->mpField24, 0xB1) != 0) {
        fn_80216DB8(pEntry);
        fn_802209F4(pObj, 4);
        fn_80234128(((TnsGameMgr*)lbl_804BF768)->mpField24, 0x10);
    }
}

/**
 * @brief Destructor of the node whose vtable lbl_803C4658 holds it
 */
Unk803C4658::~Unk803C4658() {}

/**
 * @brief Removes one entry from the unit's list and releases it
 */


/**
 * @brief Adds one entry of the unit's list back to the active list
 */


/**
 * @brief Initializes the free list of the unit's list
 */
extern "C" void fn_80233168(u8* pObj) {
    TListNodeList* pList = *(TListNodeList**)(pObj + 0x4C);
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
 * @brief Dispatches a call with arguments to every node of the unit's list
 */
extern "C" void fn_80232A84(u8* pObj, f32 value, void* p1, void* p2, void* p3,
                           void* p4) {
    TListNodeList* pList = *(TListNodeList**)(pObj + 0x4C);
    void* pValue;

    pList->field_0x20 = NULL;
    pList->field_0x24 = pList->mHead.mpNext;
    while (pValue = (*(TListNodeList**)(pObj + 0x4C))->nextValue()) {
        ((TnsVObj*)pValue)->v12(value, p1, p2, p3, p4);
    }
}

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
 * @brief Calls the fourth virtual function of the object
 */
extern "C" void fn_80232A20(void* pObj) {
    ((TnsVObj*)pObj)->v1();
}
