// Behaviour-equivalent tier: the golf main scene's resource loading, written from the
// disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysEffectCreator.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPSports/RPGolScene/RPGolMain.h>
#include <Pack/RPSports/RPGolScene/RPGolResourceManager.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

// The unit's own object, as RPGolMain.cpp declares it (only the fields this body reaches)
struct UnkGolMainContext;
struct UnkGolMain {
    u8 pad_0x00[0x4];               // offset 0x0, size 0x4
    void* pField_0x04;              // offset 0x4, size 0x4
    void* pField_0x08;              // offset 0x8, size 0x4
    void* pField_0x0C;              // offset 0xC, size 0x4
    u8 field_0x10;                  // offset 0x10, size 0x1
    u8 field_0x11;                  // offset 0x11, size 0x1
    u8 pad_0x12[0x2];               // offset 0x12, size 0x2
    UnkGolMainContext* pField_0x14; // offset 0x14, size 0x4
};

// Declarations of functions and data used by fn_8028E40C
extern "C" char* fn_8029D978(void);
extern "C" char* fn_802AAD34(u8* pObj, int index, const char* pFmt, ...);
extern "C" void fn_8029507C(void* pObj);
extern "C" void fn_802AAC44(void* pObj);
extern "C" void fn_80293B90(void* pObj);
extern "C" void fn_8029B91C(void* pObj);
extern "C" void fn_802AA044(void* pObj);
extern "C" void fn_802A3254(void* pObj);
extern "C" void fn_8028EECC(void* pObj);
extern "C" void fn_802AC2AC(void* pObj);
extern "C" void fn_8029CAA8(void* pObj);
extern "C" void fn_80295038(void* pObj);
extern "C" void fn_802BAF54(u8* pThis, u32 arg1, u32 arg2, s32 arg3);
extern "C" u8 lbl_8038E250[];
extern "C" u8* lbl_804BF730;
extern void* lbl_804BF910;
extern u32 lbl_804BF918;
extern void* lbl_804BF948;
extern void* lbl_804BF860;
extern void* lbl_804BF868;
extern void* lbl_804BF870;
extern void* lbl_804BF890;
extern void* lbl_804BF8C4;
extern void* lbl_804BF8D0;
extern void* lbl_804BF900;
extern void* lbl_804BF920;

extern "C" void fn_8028E40C(UnkGolMain* pObj) {
    u8* pMgr = (u8*)lbl_804BF918;

    RPGolResourceManager::getGameArchive(
        fn_802AAD34(pMgr, 0, (const char*)lbl_8038E250 + 0x24, fn_8029D978()));

    RPSndAudioMgr* pSnd = RPSndAudioMgr::instance();

    pSnd->attachArchive((const char*)lbl_8038E250 + 0x37, false, NULL);
    pSnd->loadGroup(0u, NULL, 0);

    u8* pArchiveMgr = (u8*)lbl_804BF948;

    void* pData =
        RPSysResourceManager::GetMessageResource((const char*)lbl_8038E250 + 0x4A);

    pObj->pField_0x0C = new RPSysMessage(pData, NULL);

    EGG::Archive* pArchive = RPSysResourceManager::LoadGameLocalArchive(-1, NULL);
    RPSysResourceManager* pResMgr = RPSysResourceManager::instance();

    fn_802BAF54(pArchiveMgr, (u32)pArchive, *(u32*)((u8*)pResMgr + 0x30),
                (s32)pObj->pField_0x0C);

    fn_8029507C(lbl_804BF870);
    fn_802AAC44(lbl_804BF910);
    fn_80293B90(lbl_804BF868);
    fn_8029B91C(lbl_804BF890);
    fn_802AA044(lbl_804BF900);
    fn_802A3254(lbl_804BF8D0);
    fn_8028EECC(lbl_804BF860);
    fn_802AC2AC(lbl_804BF920);
    fn_8029CAA8(lbl_804BF8C4);

    void* pFile1 = RPGolResourceManager::hasFile(
        (const char*)lbl_8038E250, RPGolResourceManager::EArchive_GameCommon);
    void* pFile2 = RPGolResourceManager::hasFile(
        (const char*)lbl_8038E250 + 0x12, RPGolResourceManager::EArchive_GameCommon);

    RPSysEffectCreator* pCreator = (RPSysEffectCreator*)*(u32*)(lbl_804BF730 + 0x34);
    pCreator->setEffectResource(pFile1, pFile2);

    fn_80295038(lbl_804BF870);
}
