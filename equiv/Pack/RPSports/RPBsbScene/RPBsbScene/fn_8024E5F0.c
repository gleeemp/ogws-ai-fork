#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPBsbScene/RPBsbEnvironment.h>

// Extern Functions
extern "C" void fn_801C161C(void* pObj);
extern "C" void fn_801C1654(void* pObj);
extern "C" void* fn_801C15D4(void* pObj, void* pArg, int arg);
extern "C" void* attachArchive__13RPSndAudioMgrFPCcbPQ34nw4r3snd9SoundHeap(
    void* pThis, const char* pPath, bool staticPath, void* pHeap);
extern "C" void setEffectResource__18RPSysEffectCreatorFPvPv(void* pThis,
                                                           void* pProjectA,
                                                           void* pProjectB);

// Extern Data
extern RPBsbEnvironment* lbl_804BF840;
extern void* spInstance__13RPSndAudioMgr;
extern void* lbl_804BF698;
extern u8 lbl_8038C8A0[];
extern void* lbl_804BDE10;
extern void* lbl_804BDE14;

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
    virtual void v8(void);  // at 0x8
    virtual void vC(void);  // at 0xC
    virtual void v10(void); // at 0x10
};

/**
 * @brief Object whose sound and effects are set up
 */
struct Unk8024E5F0Obj {
    u8 pad00[0x34];             // at 0x00
    void* mpEffectCreator;      // at 0x34
    u8 pad38[0x68];             // at 0x38
    Unk8024E5F0VObj* mpLayout; // at 0xA0
};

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
    lbl_804BF840->unk44();
    pObj->mpLayout->v10();
    void* pEffect = pObj->mpEffectCreator;
    void* pArg = fn_801C15D4(pSndMgr, lbl_804BDE14, 0);
    setEffectResource__18RPSysEffectCreatorFPvPv(
        pEffect, fn_801C15D4(pSndMgr, lbl_804BDE10, 0), pArg);
}
