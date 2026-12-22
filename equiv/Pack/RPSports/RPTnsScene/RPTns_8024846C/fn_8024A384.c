#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8024846C.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

//! Name table copied by fn_8024A384 (fabricated)
struct RPNameTable4 {
    const char* names[4]; // at 0x0
};

//! Name table copied by fn_8024A384 (fabricated)
struct RPNameTable11 {
    const char* names[11]; // at 0x0
};

extern "C" RPNameTable4 lbl_8038C670;
extern "C" RPNameTable11 lbl_8038C680;
extern "C" const char* lbl_804C30E8;
extern "C" const char* lbl_804C30EC;
extern "C" char lbl_8038C6AC[];

/**
 * @brief Creates the layout, its animation objects, panes and text boxes
 */
extern "C" void fn_8024A384(Unk803C4E7C* pObj) {
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    pAccessor->mountArchive(
        RPSysResourceManager::GetFileFromArchive(
            RPUtlGameResourceMgr::instance()->getArchive(1),
            lbl_8038C6AC + 0x113, NULL),
        NULL);
    pObj->mpLayout =
        RPSysLayout::create(NULL, pAccessor, lbl_8038C6AC + 0x11E);

    RPNameTable4 anmNames = lbl_8038C670;
    pObj->mpAnmObj =
        pObj->mpLayout->createAnmObj(NULL, pAccessor, anmNames.names[3]);
    pObj->mpAnm14 =
        pObj->mpLayout->createAnmObj(NULL, pAccessor, anmNames.names[2]);
    pObj->mpAnm10 =
        pObj->mpLayout->createAnmObj(NULL, pAccessor, anmNames.names[1]);
    pObj->mpAnm0C =
        pObj->mpLayout->createAnmObj(NULL, pAccessor, anmNames.names[0]);

    RPNameTable11 paneNames = lbl_8038C680;
    pObj->mpPane44 = pObj->mpLayout->findPane(paneNames.names[10]);
    pObj->mpPane40 = pObj->mpLayout->findPane(paneNames.names[9]);
    pObj->mpPane3C = pObj->mpLayout->findPane(paneNames.names[8]);
    pObj->mpPane38 = pObj->mpLayout->findPane(paneNames.names[7]);
    pObj->mpPane34 = pObj->mpLayout->findPane(paneNames.names[6]);
    pObj->mpPane24[3] = pObj->mpLayout->findPane(paneNames.names[5]);
    pObj->mpPane24[2] = pObj->mpLayout->findPane(paneNames.names[4]);
    pObj->mpPane24[1] = pObj->mpLayout->findPane(paneNames.names[3]);
    pObj->mpPane24[0] = pObj->mpLayout->findPane(paneNames.names[2]);
    pObj->mpPane = pObj->mpLayout->findPane(paneNames.names[1]);
    pObj->mpPane1C = pObj->mpLayout->findPane(paneNames.names[0]);

    const char* textNames[2] = {lbl_804C30E8, lbl_804C30EC};
    pObj->mpText4C = pObj->mpLayout->findTextBox(textNames[1]);
    pObj->mpText48 = pObj->mpLayout->findTextBox(textNames[0]);
}
