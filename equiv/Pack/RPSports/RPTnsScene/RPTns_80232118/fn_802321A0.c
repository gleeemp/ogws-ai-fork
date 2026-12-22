#include <Pack/types_pack.h>

// Behaviour-equivalent tier: points one of the scene's slots at the current
// model. Index 0 is redirected to slot 2 when the bloom variant is 1. Binds the
// slot's model and path files to the current draw path entry.
// Types and externs as the unit RPTns_80232118 declares them.

struct TnsSlot {
    void* mpModelData; // at 0x0
    void* mpPathData;  // at 0x4
};

struct TnsSceneObj {
    u8 pad_00[0x24];   // at 0x0
    TnsSlot mSlots[5]; // at 0x24
};

struct TnsBloomCfg {
    u8 unk_00[0x20];   // at 0x0
    s32 mBloomName;    // at 0x20
};

struct TnsDrawPathMgr {
    u8 unk_00[0x18];   // at 0x0
    u8* mpEntry;       // at 0x18
};

extern "C" void* spCurrent__17RPGrpModelManager;
extern "C" TnsBloomCfg* lbl_804BF770;

extern "C" void* fn_801ADE90(void* pObj, u32 arg);
extern "C" TnsDrawPathMgr* GetDrawPathManager__17RPGrpModelManagerCFUc(void* pObj, u8 arg);
extern "C" void fn_801DABE8(void* pObj, u32 arg);
extern "C" void fn_801DAABC(u32 arg0, u32 arg1);

extern "C" void fn_802321A0(TnsSceneObj* pObj, s32 index) {
    if (index == 0 && lbl_804BF770->mBloomName == 1) {
        index = 2;
    }

    void* pModel = fn_801ADE90(spCurrent__17RPGrpModelManager, 0);
    TnsDrawPathMgr* pDrawPathMgr =
        GetDrawPathManager__17RPGrpModelManagerCFUc(spCurrent__17RPGrpModelManager, 0);
    u8* pEntry = pDrawPathMgr->mpEntry;
    fn_801DABE8(pModel, (u32)pObj->mSlots[index].mpModelData);
    fn_801DAABC(*(u32*)(pEntry + 0xC), (u32)pObj->mSlots[index].mpPathData);
}
