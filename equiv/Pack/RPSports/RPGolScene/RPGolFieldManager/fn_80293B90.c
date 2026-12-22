// Behaviour-equivalent tier: the golf field manager's resource load. It builds the field's archive path
// (the second half is left out when the path is NULL), records whether that file is in the archive and
// takes the matching heap chunk at +0x18; then the same for a second file whose result goes to a global;
// sets up the scene, the map and the shadow/tee sub-objects; resets the ten mato pins one by one; and
// clears the flag the +0x58 sub-object keeps at +0x8.
// TODO(fork): the two `pSuffix == NULL` arms are dead code, since each suffix is the address of a string in
// lbl_8038E2BC: retail keeps them as words (6 each) and no input can reach them, so a run stops at 87% coverage.
#include <Pack/types_pack.h>
#include <Pack/RPSports/RPGolScene/RPGolFieldManager.h>

extern "C" {
char* fn_8029D978();
char* fn_802AAD34(u8* pObj, int index, const char* pFmt, ...);
BOOL hasFile__20RPGolResourceManagerFPCcQ220RPGolResourceManager8EArchive(
    const char* pName, int archive);
void* fn_801BF658(void* pChunk, u16 field4, void* pHeap);
void fn_80291F34(void* pObj);
void fn_802917D4(void* pObj);
void fn_802A7248(void* pObj, void* pFile);
void fn_80293008(void* pObj);
void fn_80292068(void* pObj);
void fn_802B8CCC(void* pObj);
void fn_802B76D4(void* pObj);
void fn_802C7234(RPGolFieldMatoPinEntry* pEntry);
void fn_801C2510(void* pObj);
}

extern "C" char lbl_8038E2BC[];
extern "C" u8* lbl_804BF918;
extern "C" void* lbl_804BF908;
extern "C" void* sCurrentHeap__Q23EGG4Heap;

//! Builds the archive path of the field's file, with or without the language suffix
static char* MakeFilePath(const char* pSuffix) {
    const char* pLang = fn_8029D978();
    if (pSuffix != NULL) {
        return fn_802AAD34(lbl_804BF918, 0, lbl_8038E2BC + 0xB3,
                           lbl_8038E2BC + 0xCA, pLang, pSuffix);
    }
    return fn_802AAD34(lbl_804BF918, 0, lbl_8038E2BC + 0xC0,
                       lbl_8038E2BC + 0xCA, pLang);
}

extern "C" void fn_80293B90(RPGolFieldManager* pObj) {
    char* pName = MakeFilePath(lbl_8038E2BC + 0xD5);

    pObj->mpUnk18 = fn_801BF658(
        (void*)hasFile__20RPGolResourceManagerFPCcQ220RPGolResourceManager8EArchive(
            pName, 2),
        1, sCurrentHeap__Q23EGG4Heap);
    fn_80291F34(pObj);
    fn_802917D4(pObj);

    pName = MakeFilePath(lbl_8038E2BC + 0xD1);
    fn_802A7248(lbl_804BF908,
                (void*)hasFile__20RPGolResourceManagerFPCcQ220RPGolResourceManager8EArchive(
                    pName, 2));
    fn_80293008(pObj);
    fn_80292068(pObj);
    fn_802B8CCC(pObj->mpUnk68);
    fn_802B76D4(pObj->mpUnk54);

    for (s32 i = 0; i < 10; i++) {
        fn_802C7234(&pObj->mpMatoPins[i]);
    }

    fn_801C2510(pObj->mpUnk58);
    *(u8*)pObj->mpUnk58->mpUnk8 = 0;
}
