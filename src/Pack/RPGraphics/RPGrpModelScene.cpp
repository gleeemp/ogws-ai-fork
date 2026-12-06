#include <Pack/RPGraphics.h>

#include <egg/core.h>

extern u8 lbl_803BA698[];

class T1966Vt50Base {
public:
    char pad[0x50];
};

class T1966Vt50 : public T1966Vt50Base {
public:
    virtual void v0(int);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
};

extern "C" void fn_801B23E0() {}

extern "C" void* fn_801B23E4(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void* fn_801B2424(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void fn_801B1D84(void* pScene) {
    (*(EGG::ScnRootEx**)((u8*)pScene + 0x9C))->UpdateFrame();
    (*(EGG::ScnRootEx**)((u8*)pScene + 0x9C))->CalcWorld();
}

extern "C" void fn_801B1C44(void* pScene) {
    *((u8*)pScene + 2) = 0;
    (*(EGG::ScnRootEx**)((u8*)pScene + 0x9C))->CalcVtx();
    (*(EGG::ScnRootEx**)((u8*)pScene + 0x9C))->CalcMaterial();
}

extern "C" void fn_801B1A94(u8* pScene, u8* pArg) {
    u32 index = *pArg;
    *(void**)(pScene + 0x18 + index * 4) = NULL;
}

extern "C" void fn_801B1AAC(u8* pScene, void* pArg) {
    u32 index = *(u8*)pArg;
    *(void**)(pScene + 0x18 + index * 4) = pArg;
}

struct T1966List {
    void* mpHead;
    void* mpTail;
};

struct T1966Node {
    char pad[0x14];
    void* mpNext;
};

extern "C" void fn_801B19F0(void* pObj, void* pNode) {
    T1966List* pList = *(T1966List**)((u8*)pObj + 0xA0);
    if (pList->mpTail != NULL) {
        ((T1966Node*)pList->mpTail)->mpNext = pNode;
    } else {
        pList->mpHead = pNode;
    }
    pList->mpTail = pNode;
}

extern "C" void* fn_801B1E80(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        void* pRoot = *(void**)((u8*)pObj + 0x9C);
        *(void**)((u8*)pObj + 0xA4) = lbl_803BA698;

        if (pRoot != NULL) {
            ((T1966Vt50*)pRoot)->v0(1);
        }

        if (freeFlag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void fn_801B1AC0(void* pScene) {
    ((T1966Vt50*)*(void**)((u8*)pScene + 0x9C))->v2();
}

/**
 * @brief Entry of the per-scene draw list array
 */
struct T2102ListEntry {
    void* mpHead; // at 0x0
    void* mpTail; // at 0x4
};

/**
 * @brief Dummy views of the vtables walked by the scene's unnamed functions
 */
class T2102NodeBase {
public:
    char pad[0x44];
};

class T2102Node : public T2102NodeBase {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
};

class T2102SceneBase {
public:
    char pad[0xA4];
};

class T2102SceneVt : public T2102SceneBase {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(void* pNode);
};

class T2102ScnRootVt {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11(u32 arg, void* pObj);
};


/**
 * @brief Field view of EGG::ScnRootEx used by fn_801B1AD4
 */
struct T2102ScnRootView {
    char pad[0x14];
    u16 mDrawSettings; // at 0x14
};


extern "C" void fn_801B1AD4(void* pScene) {
    for (int i = 0; i < *(u8*)((u8*)pScene + 0x0); i++) {
        u8* pNode = (u8*)(*(T2102ListEntry**)((u8*)pScene + 0xA0))[i].mpHead;
        while (pNode != NULL) {
            ((T2102Node*)pNode)->v30();
            if (*(u16*)(pNode + 8) & 1) {
                ((T2102SceneVt*)pScene)->v6(pNode);
            }
            pNode = *(u8**)(pNode + 0x14);
        }
    }

    (*(EGG::ScnRootEx**)((u8*)pScene + 0x9C))->GatherDrawScnObj();
    (*(EGG::ScnRootEx**)((u8*)pScene + 0x9C))->ZSort();

    if (*(u8*)((u8*)pScene + 3) & 4) {
        ((T2102ScnRootView*)*(void**)((u8*)pScene + 0x9C))->mDrawSettings |= 4;
        ((T2102ScnRootView*)*(void**)((u8*)pScene + 0x9C))->mDrawSettings |= 0x20;
    } else {
        ((T2102ScnRootView*)*(void**)((u8*)pScene + 0x9C))->mDrawSettings &= ~0x4;
        ((T2102ScnRootView*)*(void**)((u8*)pScene + 0x9C))->mDrawSettings &= ~0x20;
    }

    (*(EGG::ScnRootEx**)((u8*)pScene + 0x9C))->DrawOpa();
    (*(EGG::ScnRootEx**)((u8*)pScene + 0x9C))->DrawXlu();
}

extern "C" nw4r::g3d::Camera GetCamera__Q34nw4r3g3d7ScnRootFi(void* pRoot, int idx);
extern "C" void Calc__21RPGrpProjectionObjectFQ34nw4r3g3d6Camera(void* pObj,
                                                                nw4r::g3d::Camera camera);
extern "C" void pushBackDrawPath__Q23EGG11ScnRendererFv(void* pRenderer);
extern "C" void pushBackToScnGroup__Q23EGG8IScnProcFPQ34nw4r3g3d8ScnGroup(void* pProc,
                                                                        void* pGroup);

/**
 * @brief Field view of RPGrpModelScene used by its unnamed functions
 */
struct T2102SceneView {
    u8 mCount;               // at 0x0
    u8 unk1;                 // at 0x1
    u8 unk2;                 // at 0x2
    u8 unk3;                 // at 0x3
    char pad4[0x10];
    void* mpProc;            // at 0x14
    void* mpProjObjs[0x20];  // at 0x18
    void* mpRoot;            // at 0x98
    void* mpScnRenderer;     // at 0x9C
    T2102ListEntry* mpLists; // at 0xA0
};

extern "C" void fn_801B1C84(void* pScene) {
    for (int i = 0; i < *(u8*)((u8*)pScene + 0x0); i++) {
        T2102ListEntry* pEntry = &(*(T2102ListEntry**)((u8*)pScene + 0xA0))[i];
        if (pEntry->mpTail == NULL) {
            continue;
        }

        *(void**)((u8*)pEntry->mpTail + 0x14) = NULL;

        for (u8* pNode = (u8*)pEntry->mpHead; pNode != NULL;
             pNode = *(u8**)(pNode + 0x14)) {
            T2102ScnRootVt* pMgr = *(T2102ScnRootVt**)((u8*)pScene + 0x98);
            void* pObj = *(void**)(pNode + 0x40);
            pMgr->v11(*(u32*)((u8*)pMgr + 0xE4), *(void**)((u8*)pObj + 8));
            *(u8*)((u8*)pScene + 3) |= 1;
        }
    }

    *(u8*)((u8*)pScene + 2) = 0;

    T2102SceneView* pView = (T2102SceneView*)pScene;
    for (int i = 0; i < 0x20; i++) {
        if (pView->mpProjObjs[i] != NULL) {
            nw4r::g3d::Camera camera = GetCamera__Q34nw4r3g3d7ScnRootFi(
                pView->mpRoot, i);
            Calc__21RPGrpProjectionObjectFQ34nw4r3g3d6Camera(
                pView->mpProjObjs[i], camera);
        }
    }

    pushBackDrawPath__Q23EGG11ScnRendererFv(*(void**)((u8*)pScene + 0x9C));
    pushBackToScnGroup__Q23EGG8IScnProcFPQ34nw4r3g3d8ScnGroup(
        *(void**)((u8*)pScene + 0x14), *(void**)((u8*)pScene + 0x98));
}

struct T2102PrioArg {
    char pad0[2];
    u8 mIndex;  // at 0x2
    u8 mOpaOfs; // at 0x3
    u8 mXluOfs; // at 0x4
    char pad1[0x3B];
    void* mpObj; // at 0x40
};

class T2102ScnRootVt13 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12(s32);
};

extern "C" void fn_801B1DBC(void* pScene) {
    for (int i = 0; i < *(u8*)((u8*)pScene + 0x0); i++) {
        T2102ListEntry* pEntry = &(*(T2102ListEntry**)((u8*)pScene + 0xA0))[i];
        for (u8* pNode = (u8*)pEntry->mpHead; pNode != NULL;
             pNode = *(u8**)(pNode + 0x14)) {
            *(u16*)(pNode + 8) &= ~2;
        }
        pEntry->mpTail = NULL;
        pEntry->mpHead = NULL;
    }

    T2102ScnRootVt13* pMgr = *(T2102ScnRootVt13**)((u8*)pScene + 0x98);
    s32 n;
    while ((n = *(s32*)((u8*)pMgr + 0xE4)) != 0) {
        if (n != 0) {
            pMgr->v12(n - 1);
        }
    }

    *(u8*)((u8*)pScene + 3) |= 0x10;
}

extern "C" void fn_801B1A14(void* pScene, T2102PrioArg* pArg) {
    u8 index = pArg->mIndex;
    u8* pTableOpa = *(u8**)((u8*)pScene + 4);
    nw4r::g3d::ScnObj* pObj = *(nw4r::g3d::ScnObj**)((u8*)pArg->mpObj + 8);
    u8 tableOpa = pTableOpa[index];
    u8 prioOpa = tableOpa + pArg->mOpaOfs;
    pObj->SetPriorityDrawOpa(prioOpa);

    u8* pTableXlu = *(u8**)((u8*)pScene + 8);
    pObj = *(nw4r::g3d::ScnObj**)((u8*)pArg->mpObj + 8);
    u8 tableXlu = pTableXlu[index];
    u8 prioXlu = tableXlu + pArg->mXluOfs;
    pObj->SetPriorityDrawXlu(prioXlu);
}

void RPGrpModelScene::DrawPrepare(const RPGrpCamera* pCamera,
                                  const RPGrpScreen* pScreen) {
    T2102SceneView* pView = (T2102SceneView*)this;
    ((EGG::ScnRootEx*)pView->mpScnRenderer)
        ->SetCurrentCamera(pView->unk2++, pCamera->GetSavedCameraMatrix(),
                           *pScreen);
    ((EGG::ScnRootEx*)pView->mpScnRenderer)->CalcView();
}
