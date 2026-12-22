// Behaviour-equivalent tier: the bowling scene's resource and lane-object setup, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <egg/audio/eggAudioFxMgr.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPBowScene/RPBowScene.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>
#include <Pack/types_pack.h>

extern char lbl_803921D4[];
extern "C" void* lbl_804BF9A8;
extern "C" void* lbl_804BFA00;
extern "C" void CreateLightTexture__19RPSysKokeshiManagerFUc(u8 value);
extern "C" void fn_801DAABC(void* pObj, void* pArg);
extern "C" void fn_80341390(void* pMgr, void* pRes);
extern "C" void* __ct__11Unk803C19E0Fv(void* pObj, int a, int b, int c);
extern "C" void fn_801C478C(void* pObj, int a, const char* pName, void* pArg, int b);
extern "C" u32 fn_80340C34(void* pLane);
extern "C" void setEffectResource__18RPSysEffectCreatorFPvPv(void* pObj, void* a, void* b);
extern "C" void fn_80316C7C(void* pObj);
extern "C" void* fn_801ADE90(void* pMgr, u8 index);
extern "C" void fn_801DABE8(void* pA, void* pB);
extern "C" void SetupBallManagerLaneObjects__Q27Bowling22RPBowGlobalLaneManagerFPvPv(void* pMgr, void* a, void* b);
extern "C" void fn_803295D0__7BowlingFPQ27Bowling11LaneBvhDataPvPv(void* pLane, void* a, void* b);
extern "C" void fn_8032F2B8(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
extern "C" void fn_803380DC(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
extern "C" void fn_80346440(void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*);
extern "C" void fn_8034C8D4(void*, void*, void*, void*, void*, void*, void*);
extern "C" void fn_8034D094();
extern "C" void* __ct__12RPSysMessageFPCvPQ23EGG4Heap(void* pObj, void* pRes, void* pHeap);
extern "C" void fn_8034FAF4(void* pLyt, void* pAccessor, void* pArg, void* pUnk);
extern "C" void fn_80330824(void* pObj, void* value);
extern "C" void fn_80320E00(void* pArg);
extern "C" void* fn_80320D9C(void* pArg, const char* pName);

extern "C" void fn_80314104(RPBowScene* pScene) {
    fn_80320E00(lbl_804BF9A8);

    RPGrpModelManager* pModelMgr = RPGrpModelManager::GetCurrent();
    CreateLightTexture__19RPSysKokeshiManagerFUc(0);

    void* pBmp = fn_80320D9C(lbl_804BF9A8, lbl_803921D4 + 0x1AE);
    RPGrpDrawPathManager* pPathMgr = pModelMgr->GetDrawPathManager(0);
    fn_801DAABC(*(void**)((u8*)*(void**)((u8*)pPathMgr + 0x18) + 0xC), pBmp);

    fn_80341390(pScene->unkPtr_0xC8, fn_80320D9C(lbl_804BF9A8, lbl_803921D4 + 0x1C9));
    fn_80341390(pScene->unkPtr_0xCC, fn_80320D9C(lbl_804BF9A8, lbl_803921D4 + 0x1DF));

    void* pNew = ::operator new(4);
    if (pNew != NULL) {
        pNew = __ct__11Unk803C19E0Fv(pNew, 3, 0x1090, 0x4000);
    }
    pScene->unkPtr_0xDC = pNew;
    fn_801C478C(pNew, 0, lbl_803921D4 + 0x1ED, *(void**)((u8*)lbl_804BF9A8 + 4), 0x2BE4);

    fn_801C478C(pScene->unkPtr_0xDC, 1, lbl_803921D4 + 0x1C9,
                *(void**)((u8*)pScene->unkPtr_0xC8 + 8), (u32)fn_80340C34(pScene->unkPtr_0xC8));
    fn_801C478C(pScene->unkPtr_0xDC, 2, lbl_803921D4 + 0x1DF,
                *(void**)((u8*)pScene->unkPtr_0xCC + 8), (u32)fn_80340C34(pScene->unkPtr_0xCC));

    void* pBreff = fn_80320D9C(lbl_804BF9A8, lbl_803921D4 + 0x200);
    void* pBreft = fn_80320D9C(lbl_804BF9A8, lbl_803921D4 + 0x21C);
    setEffectResource__18RPSysEffectCreatorFPvPv(*(void**)((u8*)pScene + 0x34), pBreff, pBreft);

    fn_80316C7C(pScene->unkPtr_0xF4);
    fn_801DABE8(fn_801ADE90(pModelMgr, 0), fn_80320D9C(lbl_804BF9A8, lbl_803921D4 + 0x238));

    RPSndAudioMgr::instance()->attachArchive(lbl_803921D4 + 0x257, false, NULL);

    {
        RPSndAudioMgr* pMgr = RPSndAudioMgr::instance();
        void (*pFn)(RPSndAudioMgr*, int, int, int) =
            *(void (**)(RPSndAudioMgr*, int, int, int))((u8*)*(void**)pMgr + 0x98);
        pFn(pMgr, 0, 0, 0);
    }

    void* pCol = fn_80320D9C(lbl_804BF9A8, lbl_803921D4 + 0x26A);
    void* pCol2 = fn_80320D9C(lbl_804BF9A8, lbl_803921D4 + 0x27C);
    if (pScene->mpLanes != NULL) {
        SetupBallManagerLaneObjects__Q27Bowling22RPBowGlobalLaneManagerFPvPv(pScene->mpLanes, pCol, pCol2);
    }
    if (pScene->unkLaneCtx_0xA8 != NULL) {
        fn_803295D0__7BowlingFPQ27Bowling11LaneBvhDataPvPv(*(void**)((u8*)pScene->unkLaneCtx_0xA8 + 8), pCol, pCol2);
    }
    if (pScene->unkLaneCtx_0xAC != NULL) {
        fn_803295D0__7BowlingFPQ27Bowling11LaneBvhDataPvPv(*(void**)((u8*)pScene->unkLaneCtx_0xAC + 8), pCol, pCol2);
    }

    fn_8032F2B8(pScene->unkPtr_0xB4, pScene, pScene->unkPtr_0x114, pScene->unkPtr_0xF4, pScene->unkPtr_0xF8,
                *(void**)((u8*)pScene->unkPtr_0xF4 + 8), pScene->unkPtr_0xEC, pScene->unkPtr_0xFC,
                pScene->unkPtr_0xA0, pScene->mpLanes, pScene->unkPtr_0xE4, pScene->unkPtr_0xB0);
    fn_803380DC(pScene->unkPtr_0xB8, pScene, pScene->unkPtr_0x114, pScene->unkPtr_0xF4, pScene->unkPtr_0xF8,
                *(void**)((u8*)pScene->unkPtr_0xF4 + 8), pScene->unkPtr_0xEC, pScene->unkPtr_0x100,
                pScene->unkPtr_0xA0, pScene->unkLaneCtx_0xA8, pScene->unkPtr_0xE4);
    fn_80346440(pScene->unkPtr_0xBC, pScene, pScene->unkPtr_0x114, pScene->unkPtr_0xF4, pScene->unkPtr_0xF8,
                *(void**)((u8*)pScene->unkPtr_0xF4 + 8), pScene->unkPtr_0xEC, pScene->unkPtr_0x104,
                pScene->unkPtr_0xA0, pScene->unkLaneCtx_0xAC, pScene->unkPtr_0xE4, pScene->unkPtr_0xC8, (void*)1);
    fn_80346440(pScene->unkPtr_0xC0, pScene, pScene->unkPtr_0x114, pScene->unkPtr_0xF4, pScene->unkPtr_0xF8,
                *(void**)((u8*)pScene->unkPtr_0xF4 + 8), pScene->unkPtr_0xEC, pScene->unkPtr_0x108,
                pScene->unkPtr_0xA0, pScene->unkLaneCtx_0xAC, pScene->unkPtr_0xE4, pScene->unkPtr_0xCC, (void*)0);

    fn_8034C8D4(pScene->unkPtr_0xC4, pScene->unkPtr_0xF4, pScene->unkPtr_0xF0, pScene->unkPtr_0xEC,
                *(void**)((u8*)pScene->unkPtr_0xEC + 0x178), *(void**)((u8*)pScene->unkPtr_0xF4 + 8),
                pScene->unkLaneCtx_0xA8);
    fn_8034D094();

    void* pMsgRes = RPSysResourceManager::GetMessageResource(lbl_803921D4 + 0x291);
    void* pMsg = ::operator new(0x20);
    if (pMsg != NULL) {
        pMsg = __ct__12RPSysMessageFPCvPQ23EGG4Heap(pMsg, pMsgRes, NULL);
    }
    pScene->unkPtr_0xE0 = pMsg;
    fn_8034FAF4(lbl_804BFA00, *(void**)((u8*)lbl_804BF9A8 + 0xC),
                *(void**)((u8*)RPSysResourceManager::instance() + 0x30), pMsg);
    fn_80330824(pScene->unkPtr_0xF8, pScene->unkPtr_0xE0);
}
