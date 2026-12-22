#include <Pack/types_pack.h>

// Behaviour-equivalent tier: the scene's load step. Loads the model and path
// files for the scene's five slots, sets up the light, fog and kokeshi
// output, then binds the slot picked by the bloom variant to the draw path.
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

extern "C" void* spInstance__20RPUtlGameResourceMgr;
extern "C" void* spCurrent__20RPGrpModelResManager;
extern "C" void* spCurrent__17RPGrpModelManager;
extern "C" void* spInstance__19RPSysKokeshiManager;
extern "C" TnsBloomCfg* lbl_804BF770;
extern "C" char lbl_8038B6E8[];
extern "C" const f32 lbl_804C2ACC;

extern "C" void* getFile__20RPUtlGameResourceMgrFPCcUl(void* pObj, const char* name, u32 arg);
extern "C" u32 CreateData__20RPGrpModelResManagerFQ220RPGrpModelResManager4TypePvUl(
    void* pObj, u32 type, void* pData, u32 arg);
extern "C" void* fn_801ADE90(void* pObj, u32 arg);
extern "C" void* fn_801ADE80(void* pObj, u32 arg);
extern "C" void LoadScnLight__17RPGrpLightManagerFUsPCcfUl(void* pObj, u16 handle,
                                                          const char* name, f32 f, u32 arg);
extern "C" void LoadScnFog__15RPGrpFogManagerFUsPCcf(void* pObj, u16 handle,
                                                    const char* name, f32 f);
extern "C" void CreateLightTexture__19RPSysKokeshiManagerFUc(u8 arg);
extern "C" TnsDrawPathMgr* GetDrawPathManager__17RPGrpModelManagerCFUc(void* pObj, u8 arg);
extern "C" void fn_801DABE8(void* pObj, u32 arg);
extern "C" void fn_801DAABC(u32 arg0, u32 arg1);

#define TNS_NAME(off) ((const char*)lbl_8038B6E8 + (off))

extern "C" void fn_80232248(TnsSceneObj* pObj) {
    void* pRes = spInstance__20RPUtlGameResourceMgr;
    void* pData = getFile__20RPUtlGameResourceMgrFPCcUl(pRes, TNS_NAME(0x3C), 0);
    u16 handle = (u16)CreateData__20RPGrpModelResManagerFQ220RPGrpModelResManager4TypePvUl(
        spCurrent__20RPGrpModelResManager, 0xC, pData, 0);

    void* pModelMgr = spCurrent__17RPGrpModelManager;
    LoadScnLight__17RPGrpLightManagerFUsPCcfUl(fn_801ADE90(pModelMgr, 0), handle,
                                               TNS_NAME(0x4C), lbl_804C2ACC, 0xFFFFFFFF);
    LoadScnFog__15RPGrpFogManagerFUsPCcf(fn_801ADE80(pModelMgr, 0), handle,
                                         TNS_NAME(0x4C), lbl_804C2ACC);

    pObj->mSlots[0].mpModelData = getFile__20RPUtlGameResourceMgrFPCcUl(pRes, TNS_NAME(0x55), 0);
    pObj->mSlots[0].mpPathData = getFile__20RPUtlGameResourceMgrFPCcUl(pRes, TNS_NAME(0x74), 0);
    pObj->mSlots[1].mpModelData = getFile__20RPUtlGameResourceMgrFPCcUl(pRes, TNS_NAME(0x8F), 0);
    pObj->mSlots[1].mpPathData = getFile__20RPUtlGameResourceMgrFPCcUl(pRes, TNS_NAME(0xB5), 0);
    pObj->mSlots[2].mpModelData = getFile__20RPUtlGameResourceMgrFPCcUl(pRes, TNS_NAME(0xD7), 0);
    pObj->mSlots[2].mpPathData = getFile__20RPUtlGameResourceMgrFPCcUl(pRes, TNS_NAME(0xF8), 0);

    CreateLightTexture__19RPSysKokeshiManagerFUc(0);
    *(u8*)((u8*)spInstance__19RPSysKokeshiManager + 0x34) = 0x20;

    u32 index = 0;
    if (lbl_804BF770->mBloomName == 1) {
        index = 2;
    }

    void* pModel = fn_801ADE90(spCurrent__17RPGrpModelManager, 0);
    TnsDrawPathMgr* pDrawPathMgr =
        GetDrawPathManager__17RPGrpModelManagerCFUc(spCurrent__17RPGrpModelManager, 0);
    u8* pEntry = pDrawPathMgr->mpEntry;
    fn_801DABE8(pModel, (u32)pObj->mSlots[index].mpModelData);
    fn_801DAABC(*(u32*)(pEntry + 0xC), (u32)pObj->mSlots[index].mpPathData);
}
