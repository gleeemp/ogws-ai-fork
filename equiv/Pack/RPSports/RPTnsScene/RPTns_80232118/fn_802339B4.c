#include <Pack/types_pack.h>

// Behaviour-equivalent tier: the scene's per-frame update. Refreshes the two
// objects named by the game manager with the current entry's parameters, then,
// for entry type 3, either sets the scene to state 0x12 or runs the path
// update and sets state 0x11. Types and externs as the unit RPTns_80232118
// declares them.

struct TnsEntry {
    u8 unk_00[0x4];   // at 0x0
    s32 mType;        // at 0x4
    u8 unk_08[0x30];  // at 0x8
    void* mpParamA;   // at 0x38
    u8 unk_3C[0x8];   // at 0x3C
    void* mpParamB;   // at 0x44
};

struct TnsSceneObj {
    u8 unk_00[0x180];       // at 0x0
    TnsEntry* mpEntry;      // at 0x180
};

struct TnsGameMgr {
    u8 unk_00[0x18];        // at 0x0
    u8* mpField18;          // at 0x18
    u8 unk_1C[0x08];        // at 0x1C
    TnsSceneObj* mpField24; // at 0x24
    u8 unk_28[0x8];         // at 0x28
    u8* mpField30;          // at 0x30
};

struct TnsBloomCfg {
    u8 unk_00[0x1C];        // at 0x0
    s32 mUnk1C;             // at 0x1C
};

extern "C" void* lbl_804BF768;
extern "C" TnsBloomCfg* lbl_804BF770;
extern "C" void* lbl_804BF740;

extern "C" void fn_80246EEC(void* pObj, void* pArg);
extern "C" void fn_80247450(void* pObj, void* pArg);
extern "C" void fn_80234128(void* pObj, s32 code);
extern "C" void fn_80206AE8(void* pObj);
extern "C" void fn_80206A10(void* pObj, s32 arg, void* pArg);
extern "C" void fn_80206A30(void* pObj, s32 arg);
extern "C" void fn_801F9150(void* pObj, void* pArg1, void* pArg2);

extern "C" void fn_802339B4() {
    TnsGameMgr* pMgr = (TnsGameMgr*)lbl_804BF768;
    TnsEntry* pEntry = pMgr->mpField24->mpEntry;

    void* pObj = *(void**)(pMgr->mpField30 + 0x1C);
    if (pObj != NULL) {
        fn_80246EEC(pObj, pEntry->mpParamA);
    }

    pObj = *(void**)(pMgr->mpField30 + 0x20);
    if (pObj != NULL) {
        fn_80247450(pObj, pEntry->mpParamB);
    }

    if (pEntry->mType != 3) {
        return;
    }

    if (lbl_804BF770->mUnk1C != 0) {
        fn_80234128(pMgr->mpField24, 0x12);
        return;
    }

    u8 local[0x30];
    u8* pSub = *(u8**)(pMgr->mpField18 + 0x4);
    void* pArg = *(void**)(pSub + 0x38);
    void* pArg2 = *(void**)((u8*)pArg + 0x4);
    fn_80206AE8(local);
    fn_80206A10(local, 0, pEntry->mpParamA);
    fn_801F9150(lbl_804BF740, local, pArg2);
    fn_80234128(pMgr->mpField24, 0x11);
    fn_80206A30(local, -1);
}
