#include <Pack/RPGraphics.h>

#include <egg/core.h>

/**
 * @brief Deserializes this object from a binary file
 *
 * @param rBinary Binary file contents
 */
void RPGrpModelMisc::SetBinaryInner(const Bin& /* rBinary */) {
    // Stubbed out in revision 1
}

/**
 * @brief Serializes this object to a binary file
 *
 * @param[out] pBinary Binary file contents
 */
void RPGrpModelMisc::GetBinaryInner(Bin* /* pBinary */) const {
    // Stubbed out in revision 1
}

//! @addtogroup rp_graphics
//! @{

/**
 * @brief Gets the draw path manager of the specified model scene
 *
 * @param drawScene Model scene index
 */
RPGrpDrawPathManager*
RPGrpModelManager::GetDrawPathManager(u8 drawScene) const {
    return *(RPGrpDrawPathManager**)((u8*)mpModelScenes[drawScene] + 0x14);
}

//! @}

/**
 * @brief Field view of RPGrpModelManager used by its unnamed functions
 */
struct RPGrpModelManagerView {
    RPGrpModelScene* mpModelScenes[8];        // at 0x0
    RPGrpModelResManager* mpModelResManager;  // at 0x20
    EGG::Allocator* mpAllocator;              // at 0x24
    void* unk28;                             // at 0x28
    u8 unk2C;                                // at 0x2C
    u8 pad2D[3];                             // at 0x2D
    void* unk30;                             // at 0x30
    RPGrpModelMisc* mpModelMisc;             // at 0x34
};

extern "C" void* fn_801ADE80(RPGrpModelManager* pManager, u8 index) {
    RPGrpModelScene* pScene = *(RPGrpModelScene**)((u8*)pManager + index * 4);
    return *(void**)((u8*)pScene + 0x10);
}

extern "C" void* fn_801ADE90(RPGrpModelManager* pManager, u8 index) {
    RPGrpModelScene* pScene = *(RPGrpModelScene**)((u8*)pManager + index * 4);
    return *(void**)((u8*)pScene + 0xC);
}

extern "C" void* fn_801AE354(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

/**
 * @brief Dummy view of a scene's virtual interface
 */
class UnkScnObjBase {
public:
    char pad[0xA4];
};

class UnkScnObj : public UnkScnObjBase {
public:
    virtual void v0(); // at 0x8
    virtual void v1(); // at 0xC
    virtual void v2(); // at 0x10
    virtual void v3(); // at 0x14
    virtual void v4(); // at 0x18
};

extern "C" void fn_801ADF18(RPGrpModelScene** pScenes) {
    for (int i = 0; i < 8; i++) {
        RPGrpModelScene* pScene = pScenes[i];
        if (pScene != NULL) {
            ((UnkScnObj*)pScene)->v4();
        }
    }
}

// TODO(fork): defined under its mangled name: symbols.txt names it without the `Fv`, so a C++
// destructor of RPGrpModelMisc would not pair with the retail symbol.
extern "C" void* __dt__14RPGrpModelMisc(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern void* spAllocator__10RPGrpModel;
extern void* lbl_804BF630;
extern void* spCurrent__20RPGrpModelResManager;
extern void* spCurrent__17RPGrpModelManager;

extern "C" void fn_801ADEB0() {
    spAllocator__10RPGrpModel = NULL;
    lbl_804BF630 = NULL;
    spCurrent__20RPGrpModelResManager = NULL;
    spCurrent__17RPGrpModelManager = NULL;
}

extern "C" void fn_801ADEC8(RPGrpModelManager* pManager) {
    ((RPGrpModelManagerView*)pManager)->mpModelResManager->TerminateAll();

    if (RPGrpModelManager::GetCurrent() == pManager) {
        spAllocator__10RPGrpModel = NULL;
        lbl_804BF630 = NULL;
        spCurrent__20RPGrpModelResManager = NULL;
        spCurrent__17RPGrpModelManager = NULL;
    }
}

extern "C" void fn_801B23E0();
extern "C" void fn_801B1C44(RPGrpModelScene* pScene);
extern "C" void fn_801B1DBC(RPGrpModelScene* pScene);

extern "C" void fn_801ADF78(RPGrpModelScene** pScenes) {
    fn_801B23E0();

    for (int i = 0; i < 8; i++) {
        if (pScenes[i] != NULL) {
            fn_801B1C44(pScenes[i]);
        }
    }
}

extern "C" void fn_801AE160(RPGrpModelScene** pScenes) {
    for (int i = 0; i < 8; i++) {
        if (pScenes[i] != NULL) {
            fn_801B1DBC(pScenes[i]);
        }
    }
}

extern void* spEntryTail__10RPGrpModel;
extern void* spEntryHead__10RPGrpModel;

extern "C" void fn_801B19F0(RPGrpModelScene* pScene, void* pEntry);


extern void* sAllocator__Q23EGG10G3DUtility;
extern void* spGenList__10RPGrpModel;
extern u8 lbl_803BA3E8[];

extern "C" void fn_801AE21C(RPGrpModelManager* pManager) {
    RPGrpModelManagerView* pView = (RPGrpModelManagerView*)pManager;

    spCurrent__17RPGrpModelManager = pManager;
    spCurrent__20RPGrpModelResManager = pView->mpModelResManager;
    spAllocator__10RPGrpModel = pView->mpAllocator;
    spEntryTail__10RPGrpModel = NULL;
    spEntryHead__10RPGrpModel = NULL;
    lbl_804BF630 = pView->unk28;
    sAllocator__Q23EGG10G3DUtility = pView->mpAllocator;
}

extern "C" void* fn_801AE250(RPGrpModelManager* pManager,
                            EGG::Allocator* pAllocator, void* pUnk) {
    RPGrpModelManagerView* pView = (RPGrpModelManagerView*)pManager;

    pView->mpAllocator = pAllocator;
    pView->unk30 = lbl_803BA3E8;
    pView->unk28 = pUnk;
    pView->unk2C = 0;
    spGenList__10RPGrpModel = NULL;

    pView->mpModelResManager = new RPGrpModelResManager();
    pView->mpModelResManager->Configure();

    for (int i = 0; i < 8; i++) {
        pView->mpModelScenes[i] = NULL;
    }

    pView->mpModelMisc = new RPGrpModelMisc();
    return pManager;
}

extern "C" RPGrpModelScene* fn_801B1F00(RPGrpModelScene* pScene, void* p1,
                                        void* p2, void* p3, void* p4);

extern "C" void fn_801AE1B4(RPGrpModelManager* pManager, u8 index, void* p1,
                            void* p2, void* p3, void* p4) {
    RPGrpModelScene* pScene = (RPGrpModelScene*)::operator new(0xA8);

    if (pScene != NULL) {
        pScene = fn_801B1F00(pScene, p1, p2, p3, p4);
    }

    ((RPGrpModelManagerView*)pManager)->mpModelScenes[index] = pScene;
}

/**
 * @brief Dummy view of nw4r::g3d::ScnRoot's vtable
 */
class UnkScnRoot {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(int a, int b); // at 0x20
};

extern "C" void fn_801ADFD0(RPGrpModelScene** pScenes) {
    for (int i = 0; i < 8; i++) {
        if (pScenes[i] != NULL) {
            (*(UnkScnRoot**)(*(void**)((u8*)pScenes[i] + 0x9C)))->v6(2, 1);
            (*(EGG::ScnRootEx**)((u8*)pScenes[i] + 0x9C))->CalcWorld();
            (*(UnkScnRoot**)(*(void**)((u8*)pScenes[i] + 0x9C)))->v6(2, 0);
        }
    }
}

