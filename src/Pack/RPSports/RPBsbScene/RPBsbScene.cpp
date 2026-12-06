#include <Pack/types_pack.h>

#include <Pack/RPUtility/RPUtlShadowDrawer.h>

#include <egg/core/eggDisposer.h>
#include <egg/core/eggScene.h>

// Extern Functions
extern "C" void fn_801BFAF0();
extern "C" void fn_801BFB4C();
extern "C" void fn_801BFC5C();
extern "C" void fn_801BFCB0(void* pArg);
extern "C" void fn_801BFD00(void* pObj, u32 unk);
extern "C" void fn_801BFD48(void* pObj, u32 mask, int value);
extern "C" void* attachArchive__13RPSndAudioMgrFPCcbPQ34nw4r3snd9SoundHeap(
    void* pThis, const char* pPath, bool staticPath, void* pHeap);
extern "C" void* fn_801C15D4(void* pObj, void* pArg, int arg);
extern "C" void changeScene__13RPSndAudioMgrFv(void* pThis);
extern "C" void fn_801BFAE4();
extern "C" void fn_801C16CC();
extern "C" void fn_80285634();
extern "C" void fn_801C161C(void* pObj);
extern "C" void fn_801C1654(void* pObj);
extern "C" void fn_80284870(u8* pDst, u8* pSrc);
extern "C" void setEffectResource__18RPSysEffectCreatorFPvPv(void* pThis,
                                                           void* pProjectA,
                                                           void* pProjectB);

// Extern Data
extern RPUtlShadowDrawer lbl_804A4508;
extern void* lbl_804BF840;
extern void* lbl_804BF698;
extern u8 lbl_8038C8A0[];
extern void* lbl_804BDE10;
extern void* lbl_804BDE14;
extern void* spInstance__13RPSndAudioMgr;

/**
 * @brief Layout object of fn_8024E334, called through its virtual table
 */
class Unk8024E334Lyt {
public:
    virtual void v08(); // at 0x08
    virtual void v0C(); // at 0x0C
    virtual void v10(); // at 0x10
    virtual void v14(); // at 0x14
    virtual void v18(); // at 0x18
    virtual void v1C(); // at 0x1C
    virtual void v20(); // at 0x20
    virtual void v24(); // at 0x24
};

struct Unk8024E334Obj {
    u8 pad00[0xA0]; // at 0x00
    void* unkA0;    // at 0xA0
};

/**
 * @brief Base of the callback object registered in lbl_804BF840
 */
struct UnkCallbackBase {
    u8 pad00[0x28]; // at 0x00
};

/**
 * @brief Callback object registered in lbl_804BF840, whose virtual table
 * follows its base
 */
class UnkCallback : UnkCallbackBase {
public:
    virtual void v08(); // at 0x08
    virtual void v0C(); // at 0x0C
    virtual void v10(); // at 0x10
    virtual void v14(); // at 0x14
    virtual void v18(); // at 0x18
    virtual void v1C(); // at 0x1C
    virtual void v20(); // at 0x20
    virtual void v24(); // at 0x24
    virtual void v28(); // at 0x28
    virtual void v2C(); // at 0x2C
    virtual void v30(); // at 0x30
    virtual void v34(); // at 0x34
    virtual void v38(); // at 0x38
    virtual void v3C(); // at 0x3C
    virtual void v40(); // at 0x40
    virtual void v44(); // at 0x44
    virtual void v48(); // at 0x48
    virtual void v4C(); // at 0x4C
    virtual void v50(); // at 0x50
    virtual void v54(); // at 0x54
};

/**
 * @brief Leaves the match scene and hands control back to the menu
 *
 * @param pObj Object to leave with
 */
extern "C" void fn_8024E334(Unk8024E334Obj* pObj) {
    changeScene__13RPSndAudioMgrFv(spInstance__13RPSndAudioMgr);
    ((Unk8024E334Lyt*)pObj->unkA0)->v24();
    UnkCallback* pCallback = (UnkCallback*)lbl_804BF840;
    pCallback->v54();
    fn_80285634();
    fn_801C16CC();
    fn_801BFAE4();
}

/**
 * @brief Initializes the shadow matrix
 */
extern "C" void fn_8024E398() {
    lbl_804A4508.initMtx();
    fn_801BFAF0();
}

/**
 * @brief Initializes the shadow matrix
 */
extern "C" void fn_8024E3C4() {
    lbl_804A4508.initMtx();
    fn_801BFB4C();
}

/**
 * @brief Object whose sound and effects are set up
 */
struct Unk8024E5F0Obj {
    u8 pad00[0x34];          // at 0x00
    void* unk34;             // at 0x34
    u8 pad38[0x68];          // at 0x38
    void* unkA0;             // at 0xA0
};

/**
 * @brief Audio manager view, called through its virtual table at 0x98
 */
class Unk8024E5F0Mgr {
public:
    virtual void v8(int arg, int arg2, void* pHeap); // at 0x8
    virtual void vC(int arg, int arg2, void* pHeap); // at 0xC
    virtual void v10(int arg, int arg2, void* pHeap); // at 0x10
    virtual void v14(int arg, int arg2, void* pHeap); // at 0x14
    virtual void v18(int arg, int arg2, void* pHeap); // at 0x18
    virtual void v1C(int arg, int arg2, void* pHeap); // at 0x1C
    virtual void v20(int arg, int arg2, void* pHeap); // at 0x20
    virtual void v24(int arg, int arg2, void* pHeap); // at 0x24
    virtual void v28(int arg, int arg2, void* pHeap); // at 0x28
    virtual void v2C(int arg, int arg2, void* pHeap); // at 0x2C
    virtual void v30(int arg, int arg2, void* pHeap); // at 0x30
    virtual void v34(int arg, int arg2, void* pHeap); // at 0x34
    virtual void v38(int arg, int arg2, void* pHeap); // at 0x38
    virtual void v3C(int arg, int arg2, void* pHeap); // at 0x3C
    virtual void v40(int arg, int arg2, void* pHeap); // at 0x40
    virtual void v44(int arg, int arg2, void* pHeap); // at 0x44
    virtual void v48(int arg, int arg2, void* pHeap); // at 0x48
    virtual void v4C(int arg, int arg2, void* pHeap); // at 0x4C
    virtual void v50(int arg, int arg2, void* pHeap); // at 0x50
    virtual void v54(int arg, int arg2, void* pHeap); // at 0x54
    virtual void v58(int arg, int arg2, void* pHeap); // at 0x58
    virtual void v5C(int arg, int arg2, void* pHeap); // at 0x5C
    virtual void v60(int arg, int arg2, void* pHeap); // at 0x60
    virtual void v64(int arg, int arg2, void* pHeap); // at 0x64
    virtual void v68(int arg, int arg2, void* pHeap); // at 0x68
    virtual void v6C(int arg, int arg2, void* pHeap); // at 0x6C
    virtual void v70(int arg, int arg2, void* pHeap); // at 0x70
    virtual void v74(int arg, int arg2, void* pHeap); // at 0x74
    virtual void v78(int arg, int arg2, void* pHeap); // at 0x78
    virtual void v7C(int arg, int arg2, void* pHeap); // at 0x7C
    virtual void v80(int arg, int arg2, void* pHeap); // at 0x80
    virtual void v84(int arg, int arg2, void* pHeap); // at 0x84
    virtual void v88(int arg, int arg2, void* pHeap); // at 0x88
    virtual void v8C(int arg, int arg2, void* pHeap); // at 0x8C
    virtual void v90(int arg, int arg2, void* pHeap); // at 0x90
    virtual void v94(int arg, int arg2, void* pHeap); // at 0x94
    virtual void v98(int arg, int arg2, void* pHeap); // at 0x98
};

/**
 * @brief Layout object of fn_8024E5F0, called through its virtual table
 */
class Unk8024E5F0VObj {
public:
    virtual void v8(void); // at 0x8
    virtual void vC(void); // at 0xC
    virtual void v10(void); // at 0x10
};

// TODO(fork): 95.69% registers: pObj and the sound manager hold r29/r31 in retail,
// the other way round here; the loads that precede the first call are ordered differently.
/**
 * @brief Initializes the sound and effect resources of the match
 *
 * @param pObj Object to update
 */
extern "C" void fn_8024E5F0(Unk8024E5F0Obj* pObj) {
    void* pSndMgr = lbl_804BF698;

    fn_801C1654(pSndMgr);
    fn_801C161C(pSndMgr);
    attachArchive__13RPSndAudioMgrFPCcbPQ34nw4r3snd9SoundHeap(
        spInstance__13RPSndAudioMgr, (const char*)(lbl_8038C8A0 + 0x3A), false,
        NULL);
    ((Unk8024E5F0Mgr*)spInstance__13RPSndAudioMgr)->v98(0, 0, NULL);
    UnkCallback* pCallback = (UnkCallback*)lbl_804BF840;
    pCallback->v44();
    ((Unk8024E5F0VObj*)pObj->unkA0)->v10();
    void* pEffect = pObj->unk34;
    void* pArg = fn_801C15D4(pSndMgr, lbl_804BDE14, 0);
    setEffectResource__18RPSysEffectCreatorFPvPv(
        pEffect, fn_801C15D4(pSndMgr, lbl_804BDE10, 0), pArg);
}

/**
 * @brief Object whose field and layout are updated by fn_8024E554
 */
struct Unk8024E554Obj {
    u8 pad00[0x9C];          // at 0x00
    u32 unk9C;               // at 0x9C
    void* unkA0;             // at 0xA0
};

/**
 * @brief Data prefix of the object that receives the dispatch
 */
struct Unk8024E554ShadowData {
    u8 pad00[0x28]; // at 0x00
};

/**
 * @brief Dispatched object of fn_8024E554, whose virtual table follows its data
 */
class Unk8024E554Shadow : public Unk8024E554ShadowData {
public:
    virtual void v00(); // at 0x08
    virtual void v04(); // at 0x0C
    virtual void v08(); // at 0x10
    virtual void v0C(); // at 0x14
    virtual void v10(); // at 0x18
    virtual void v14(); // at 0x1C
    virtual void v18(); // at 0x20
    virtual void v1C(); // at 0x24
    virtual void v20(); // at 0x28
    virtual void v24(); // at 0x2C
    virtual void v28(); // at 0x30
    virtual void v2C(); // at 0x34
    virtual void v30(); // at 0x38
    virtual void v34(); // at 0x3C
    virtual void v38(); // at 0x40
    virtual void v3C(); // at 0x44
    virtual void v40(); // at 0x48
};

/**
 * @brief Layout object of fn_8024E554, called through its virtual table
 */
class Unk8024E554Lyt {
public:
    virtual void v0(); // at 0x08
    virtual void v1(); // at 0x0C
    virtual void v2(); // at 0x10
    virtual void v3(); // at 0x14
};

/**
 * @brief Updates the field and its shadow
 *
 * @param pObj Object to update
 */
extern "C" void fn_8024E554(Unk8024E554Obj* pObj) {
    u8 sp8[0x20];

    fn_801BFD00(pObj, pObj->unk9C);
    void* pShadow = lbl_804BF840;
    fn_80284870(sp8, (u8*)pShadow);
    fn_801BFCB0(sp8);
    fn_801BFC5C();
    ((Unk8024E554Lyt*)pObj->unkA0)->v3();
    fn_801BFD48(pObj->unkA0, 0x4000, 0);
    ((Unk8024E554Shadow*)pShadow)->v40();
    fn_801BFD48((u8*)pShadow + 0x2C, 0x3FFD, 0);
}

/**
 * @brief Destroys the scene and frees it when requested
 *
 * @param pObj Object to destroy
 * @param size Size passed to the deleting destructor
 */
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void __dt__Q23EGG5SceneFv(void* pObj, int freeFlag);

extern "C" void* fn_8024E8E0(EGG::Scene* pObj, int size) {
    // The destructive destructor rechecks the pointer it receives
    if (pObj != NULL) {
        if (pObj != NULL) {
            if (pObj != NULL) {
                __dt__Q23EGG5SceneFv(pObj, 0);
            }
        }

        if (size > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Destroys the disposer and frees it when requested
 *
 * @param pObj Object to destroy
 * @param size Size passed to the deleting destructor
 */
// TODO(fork): mangled ctor/dtor kept: `p->~T()` passes freeFlag -1 and `new (p) T` adds a
// null check, so only the class's own body reproduces retail's flag 0.
extern "C" void* __dt__Q23EGG8DisposerFv(void* pDisposer, int freeFlag);

extern "C" void* fn_8024E940(EGG::Disposer* pObj, int size) {
    // The destructive destructor rechecks the pointer it receives
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__Q23EGG8DisposerFv(pObj, 0);
        }

        if (size > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

/**
 * @brief Adjusts the pointer to the scene and destroys it
 *
 * @param pObj Object to destroy
 * @param size Size passed to the deleting destructor
 */
extern "C" void* fn_8024E99C(void* pObj, int size) {
    void* (*pDtor)(EGG::Scene*, int) = fn_8024E8E0;
    return pDtor((EGG::Scene*)((char*)pObj - 0x24), size);
}
