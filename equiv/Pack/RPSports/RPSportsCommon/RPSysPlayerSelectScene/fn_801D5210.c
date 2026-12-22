// Behaviour-equivalent tier: the player-select scene resource setup.
#include <decomp/decomp.h>

#include <Pack/RPGraphics.h>
#include <Pack/RPKernel.h>
#include <Pack/RPSystem/RPSysProjectLocal.h>
#include <Pack/RPSystem/RPSysPlayerMgr.h>
#include <Pack/RPSystem/RPSysQueuedScene.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPSystem/RPSysSceneMgr.h>
#include <Pack/RPSystem/RPSysSceneCreator.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsMenuBgModel.h>

extern "C" RPSportsPlayerSelectMenu* lbl_804BF700;
extern "C" void* lbl_804BF6F8;
extern "C" void* lbl_804BF710;
extern "C" char lbl_803846D0[];

extern "C" void fn_801D59B8(void* pObj, void* pArchive);
extern "C" void fn_801EA90C(void* pObj, void* pArchive);
extern "C" void fn_801E4CFC(void* pObj, void* pArchive);
extern "C" void fn_801DDE24(void* pObj, void* pArchive, void* pMessage);
extern "C" void fn_801E2BF4(void* pObj, void* pArchive, void* pMessage);
extern "C" void fn_801DA100(void* pObj, void* pArchive);
extern "C" void fn_801E6EC0(void* pObj, void* pArchive, void* pStaticArchive);
extern "C" void fn_801EA0D8(void* pObj);

/**
 * @brief Creates the resources of the player select scene
 *
 * @param pObj Scene
 */
extern "C" void fn_801D5210(RPSysPlayerSelectScene* pObj) {
    EGG::Archive* pLocalArchive;
    EGG::Archive* pStaticArchive;
    EGG::Archive* pCommonArchive;
    void* pMessageResource;
    void* pBreff;
    void* pBreft;

    pLocalArchive = RPSysResourceManager::LoadGameLocalArchive();
    pStaticArchive = RPSysResourceManager::instance()->GetStaticLocalArchive();
    pCommonArchive = RPSysResourceManager::LoadGameCommonArchive();
    pMessageResource =
        RPSysResourceManager::GetMessageResource(lbl_803846D0 + 0x95);

    pObj->mpMessage = new RPSysMessage(pMessageResource, NULL);

    if (pObj->mpUnk68 != NULL) {
        fn_801D59B8(pObj->mpUnk68, pCommonArchive);
        fn_801EA90C(pObj->mpUnk6C, pCommonArchive);
    } else if (lbl_804BF6F8 != NULL) {
        fn_801E4CFC(lbl_804BF6F8, pCommonArchive);
    }

    if (pObj->mPack == 0) {
        RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create();

        pAccessor->mountArchive(RPSysResourceManager::GetFileFromArchive(
            pLocalArchive, lbl_803846D0 + 0x1B));

        pObj->mpLayout =
            RPSysLayout::create(NULL, pAccessor, lbl_803846D0 + 0x2A);
    }

    pObj->mpUnk74->unk08(pLocalArchive);
    pObj->mpUnk78->unk08(pStaticArchive);
    pObj->mpUnk7C->unk08(pStaticArchive);

    fn_801DDE24(pObj->mpUnk80, pLocalArchive, pObj->mpMessage);
    fn_801E2BF4(pObj->mpUnk84, pLocalArchive, pObj->mpMessage);
    fn_801DA100(pObj->mpUnk88, pCommonArchive);
    fn_801E6EC0(lbl_804BF700, pLocalArchive, pStaticArchive);
    fn_801EA0D8(lbl_804BF710);

    pBreff = RPSysResourceManager::GetFileFromArchive(
        pCommonArchive, lbl_803846D0 + 0xA8);
    pBreft = RPSysResourceManager::GetFileFromArchive(
        pCommonArchive, lbl_803846D0 + 0xBC);

    pObj->getEffectCreator()->setEffectResource(pBreff, pBreft);
}
