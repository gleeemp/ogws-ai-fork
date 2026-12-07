#include <Pack/RPSports/RPSportsCommon.h>

// Extern Functions
extern "C" void fn_801ECC00(void* pObj);
extern "C" void* fn_801ED1F4(void* pObj, int flags);
extern "C" void __dt__Q23EGG5SceneFv(void* pObj, int flag);

/**
 * @brief Unused stub
 */
extern "C" void fn_801ECBFC() {}

/**
 * @brief Deleting destructor
 *
 * @param pObj Object
 * @param flags Delete flags
 * @return Object
 */
extern "C" void* fn_801ED1F4(void* pObj, int flags) {
    if (pObj) {
        if (pObj) {
            __dt__Q23EGG5SceneFv(pObj, 0);
        }
        if (flags > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Adjusts the object pointer and forwards it
 *
 * @param pObj Object
 */
extern "C" void fn_801ED250(void* pObj) {
    ((void (*)(void*))fn_801ECC00)((char*)pObj - 0x24);
}

/**
 * @brief Adjusts the object pointer and forwards it
 *
 * @param pObj Object
 */
extern "C" void fn_801ED258(void* pObj) {
    ((void (*)(void*))fn_801ED1F4)((char*)pObj - 0x24);
}

#include <Pack/RPKernel/RPSysLayout.h>

// Extern Functions
extern "C" void fn_8020489C(void* pObj);
extern "C" u8 fn_801CEA8C();
extern "C" int fn_801CEA94();
extern "C" void fn_80204268(void* pObj);
extern "C" void fn_80204254(void* pObj);
extern "C" void fn_8020427C(void* pObj);
extern "C" int fn_80205504(void* pObj);
extern "C" int fn_80205518(void* pObj);
extern "C" void fn_801D57E4(void* pObj);
extern "C" void* spInstance__17RPSysSceneCreator;
extern "C" void changeSceneAfterFade__17RPSysSceneCreatorFlb(void* pCreator,
                                                            long scene,
                                                            bool flag);

/**
 * @brief Interface of the virtual object at offset 0x44
 */
class Unk801ECCCCIface {
public:
    virtual void unk08(); // at 0x8
    virtual void unk0C(void* p1, void* p2, void* p3); // at 0xC
    virtual void unk10(void* pArg); // at 0x10
    virtual void unk14(); // at 0x14
    virtual void unk18(); // at 0x18

    u8 pad_18[0x9C - 0x18]; // at 0x18
    void* mUnk9C;           // at 0x9C
};

/**
 * @brief Object operated on by the update function
 */
struct Unk801ECCCC {
    u8 pad_00[0x44];                   // offset 0x0, size 0x44
    Unk801ECCCCIface* pIface;          // offset 0x44, size 0x4
    void* field_0x48;                  // offset 0x48, size 0x4
    RPGrpScreen* pScreen;              // offset 0x4C, size 0x4
    RPSysLytResAccessor* pAccessor;    // offset 0x50, size 0x4
    void* field_0x54;                  // offset 0x54, size 0x4
    RPSysLayout* pLayout;              // offset 0x58, size 0x4
};

/**
 * @brief Updates this scene
 *
 * @param pObj Object
 */
extern "C" void fn_801ECCCC(Unk801ECCCC* pObj) {
    pObj->pLayout->calc();
    fn_8020489C(pObj->pIface);
    pObj->pIface->unk14();
    if (fn_80205504(pObj->pIface)) {
        changeSceneAfterFade__17RPSysSceneCreatorFlb(spInstance__17RPSysSceneCreator, 0xC,
                                                     false);
    } else if (fn_80205518(pObj->pIface)) {
        changeSceneAfterFade__17RPSysSceneCreatorFlb(spInstance__17RPSysSceneCreator, 9,
                                                     false);
    }
    fn_801D57E4(pObj->field_0x54);
}

/**
 * @brief Draws and handles input for this scene
 *
 * @param pObj Object
 */
extern "C" void fn_801ECC00(void* pObjRaw) {
    Unk801ECCCC* pObj = (Unk801ECCCC*)pObjRaw;
    if (fn_801CEA8C() == 1 && fn_801CEA94() == 5) {
        pObj->pLayout->draw();
        pObj->pIface->unk18();
    }
    if (fn_801CEA8C() == 2 && fn_801CEA94() == 6) {
        fn_80204268(pObj->pIface);
    }
    if (fn_801CEA8C() == 3 && fn_801CEA94() == 5) {
        fn_80204254(pObj->pIface);
    }
    if (fn_801CEA8C() == 4 && fn_801CEA94() == 5) {
        fn_8020427C(pObj->pIface);
    }
}

// Extern Functions
extern "C" void fn_801E72D0(void* pObj);
extern "C" void fn_801D5888(void* pObj);
extern "C" void fn_8020552C(void* pObj);

// Extern Data
extern "C" char lbl_80387880[];

/**
 * @brief State object reset by the scene's Reset hook
 */
struct Unk804BF708 {
    u8 pad_00[0x4]; // at 0x0
    u32 unk4;       // at 0x4
    u32 unk8;       // at 0x8
};

extern "C" Unk804BF708* lbl_804BF708;

// TODO(fork): 55% registers: the audio tail needs two changeNameToIdRP
// conversions (one before the stream-ID compare, one as the startSound
// argument), not the single one startStream(pName) inlines.
/**
 * @brief Re-initializes this scene
 *
 * @param pScene Scene
 */
extern "C" void fn_801ECD64(Unk801ECCCC* pScene) {
    fn_801E72D0(lbl_804BF708);
    lbl_804BF708->unk8 = 1;

    pScene->pIface->unk10(pScene->pScreen);
    pScene->pIface->mUnk9C = pScene->field_0x48;
    fn_8020552C(pScene->pIface);

    RPSysCursorDrawMgr::instance()->startDpdCheck();
    RPSysCursorDrawMgr::instance()->createActiveCursor();

    fn_801D5888(pScene->field_0x54);

    RPSndAudioMgr* pAudio = RPSndAudioMgr::instance();
    if (pAudio->getStreamSoundId() !=
        pAudio->changeNameToIdRP(lbl_80387880)) {
        pAudio->startStream(lbl_80387880);
    }
}

// Extern Functions
extern "C" void* LoadGameCommonArchive__20RPSysResourceManagerFlPQ23EGG4Heap(long id,
                                                                             void* pHeap);
extern "C" void* LoadGameLocalArchive__20RPSysResourceManagerFlPQ23EGG4Heap(long id,
                                                                           void* pHeap);
extern "C" void* spInstance__20RPSysResourceManager;
extern "C" void* GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(
    void* pArchive, const char* pName, u32* pSize);
extern "C" void* create__19RPSysLytResAccessorFPQ23EGG4Heap(void* pHeap);
extern "C" void mountArchive__19RPSysLytResAccessorFPvPCc(void* pAccessor, void* pFile,
                                                          const char* pName);
extern "C" void* create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
    void* pHeap, void* pAccessor, const char* pName);
extern "C" void fn_801D59B8(void* pObj, int arg);
extern "C" char lbl_80387880[];

/**
 * @brief Loads this scene's resources
 *
 * @param pObj Object
 */
extern "C" void fn_801ECEF0(Unk801ECCCC* pObj) {
    void* pCommon = LoadGameCommonArchive__20RPSysResourceManagerFlPQ23EGG4Heap(-1, NULL);
    void* pLocal = LoadGameLocalArchive__20RPSysResourceManagerFlPQ23EGG4Heap(-1, NULL);
    pObj->pIface->unk0C(
        pCommon, pLocal,
        *(void**)((char*)spInstance__20RPSysResourceManager + 0x30));
    *(u32*)((char*)pObj->pIface + 0x9C) = *(u32*)((char*)pObj + 0x48);
    fn_801D59B8(pObj->field_0x54, 0);
    void* pAccessor = create__19RPSysLytResAccessorFPQ23EGG4Heap(NULL);
    void* pFile =
        GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(pLocal,
                                                                         lbl_80387880 + 0x17,
                                                                         NULL);
    mountArchive__19RPSysLytResAccessorFPvPCc(pAccessor, pFile, NULL);
    pObj->pLayout = (RPSysLayout*)create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        NULL, pAccessor, lbl_80387880 + 0x26);
}

// Extern Functions
extern "C" void fn_801AE1B4(RPGrpModelManager* pManager, u8 index, void* p1,
                            void* p2, void* p3, void* p4);
extern "C" void fn_801AF628(RPGrpRenderer* pRenderer, u8 viewNo,
                            RPGrpCamera* pCamera, RPGrpScreen* pScreen);
extern "C" void fn_801AF58C(RPGrpRenderer* pRenderer, u8 viewNo,
                            RPGrpScreen* pScreen);
extern "C" void fn_801AF454(RPGrpRenderer* pRenderer);
extern "C" void* fn_801D8654(void* pObj, int arg);
extern "C" void* fn_801C9C8C(void* pObj);
extern "C" void* fn_801D5BB0(void* pObj, int a1, int a2, int a3);
extern "C" u8 lbl_803C3470[];

/**
 * @brief Configures this scene
 *
 * @param pScene Scene
 */
extern "C" void fn_801ECFD4(Unk801ECCCC* pScene) {
    RPGrpRenderer* pRenderer = RPGrpRenderer::GetCurrent();

    RPGrpModelResManager::GetCurrent()->CreateResourceList(0x100);

    RPGrpModelManager* pModelMgr = RPGrpModelManager::GetCurrent();
    fn_801AE1B4(pModelMgr, 2, NULL, (void*)1, NULL, NULL);
    fn_801AE1B4(pModelMgr, 0, NULL, (void*)1, NULL, NULL);

    RPGrpScreen* pScreen = new RPGrpScreen();
    pScene->pScreen = pScreen;
    pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);

    fn_801AF628(pRenderer, 2, NULL, pScene->pScreen);
    fn_801AF58C(pRenderer, 1, pScene->pScreen);
    fn_801AF58C(pRenderer, 3, pScene->pScreen);

    pScene->pAccessor = RPSysLytResAccessor::create(NULL);

    pRenderer->GetView(2)->SetDrawScene(2);
    pRenderer->GetView(2)->SetProjType(RPGrpView::EProjType_Ortho);

    void* pObj = ::operator new(0x288);
    if (pObj != NULL) {
        pObj = fn_801D8654(pObj, 0);
    }
    pScene->field_0x48 = pObj;

    pObj = ::operator new(0x340);
    if (pObj != NULL) {
        *(void**)pObj = lbl_803C3470;
        fn_801C9C8C((u8*)pObj + 0xA8);
    }
    pScene->pIface = (Unk801ECCCCIface*)pObj;
    pScene->pIface->unk08();

    pObj = ::operator new(0x28);
    if (pObj != NULL) {
        pObj = fn_801D5BB0(pObj, 0, 0, 1);
    }
    pScene->field_0x54 = pObj;

    pScreen = new RPGrpScreen();
    pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);
    fn_801AF58C(RPGrpRenderer::GetCurrent(), 4, pScreen);

    RPGrpRenderer::GetCurrent()->GetView(4)->SetDrawScene(4);

    fn_801AF454(pRenderer);
}
