// Behaviour-equivalent tier: the guide object's setup. It loads the guide's layout
// archive, mounts it, creates the message and the layout, then fills the animation,
// pane and textbox arrays from the name table and clears the five textboxes.
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

#include <Pack/RPSports/RPBsbScene/RPBsbGuide.h>

// Extern Data
extern u8 lbl_8038E09C[];
extern const char* lbl_803C7658[];
extern wchar_t lbl_804BE800;

/**
 * @brief Creates the layout, its panes, texts and animations
 */
void Unk803C76C8::unk10() {
    RPSysLytResAccessor* pAccessor;
    void* pFile;
    u16 i;
    const char** ppNames = lbl_803C7658;
    const char** pName = ppNames;

    pFile = RPSysResourceManager::GetFileFromArchive(
        RPSysResourceManager::LoadGameLocalArchive(-1, NULL),
        (const char*)(lbl_8038E09C + 0x112));
    pAccessor = RPSysLytResAccessor::create(NULL);
    pAccessor->mountArchive(pFile, NULL);
    void* pMsgRes = RPSysResourceManager::GetMessageResource(
        (const char*)(lbl_8038E09C + 0x11F));

    mpMessage = new RPSysMessage(pMsgRes, NULL);
    mpLayout = RPSysLayout::create(
        NULL, pAccessor, (const char*)(lbl_8038E09C + 0x132));

    for (i = 0; i < 8; i++) {
        mppAnmObj[i] = mpLayout->createAnmObj(NULL, pAccessor, pName[i]);
    }
    pName = ppNames + 8;
    for (i = 0; i < 7; i++) {
        mppPane[i] = mpLayout->findPane(pName[i]);
    }
    pName = ppNames + 15;
    for (i = 0; i < 5; i++) {
        mppTextBox[i] = mpLayout->findTextBox(pName[i]);
        mppTextBox[i]->setText(&lbl_804BE800, 0);
    }
}
