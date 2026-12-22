// Behaviour-equivalent tier: loads the player-select menu's layout, binds its
// animation and message, and passes the archive to the two layout sub-objects.
#include <types.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPSystem/RPSysResourceManager.h>

//! Sub-object with a virtual table, as seen by this unit
struct RPSportsSelectSub {
    virtual void v0(void* pArg); // at 0x8
};

//! Layout of the player-select menu object at the offsets this function uses
struct RPSportsSelectObj {
    u8 unk00[0xF4];                      // at 0x0
    s32 field_F4;                        // at 0xF4
    u8 unkF8[0x114 - 0xF8];              // at 0xF8
    nw4r::lyt::Pane* mpPane;             // at 0x114
    u8 unk118[0x128 - 0x118];            // at 0x118
    RPSysLayout* mpLayout;               // at 0x128
    void* field_12C;                     // at 0x12C
    RPSysLytAnmObj* mpAnmObj;            // at 0x130
    RPSportsSelectSub sub_134;           // at 0x134
    u8 unk138[0x38C - 0x138];            // at 0x138
    RPSportsSelectSub sub_38C;           // at 0x38C
    u8 unk390[0x5DC - 0x390];            // at 0x390
    RPSysMessage* mpMessage;             // at 0x5DC
    RPSysLytResAccessor* mpResAccessor;  // at 0x5E0
    u8 unk5E4[0x610 - 0x5E4];            // at 0x5E4
};

extern "C" u8 lbl_80386A18[];
extern "C" void fn_801E5D3C(RPSportsSelectObj* pObj, RPSysLayout* pLayout);

/**
 * @brief Creates the player-select menu layout, animation and message
 *
 * @param pObj Player-select menu object
 * @param pArchive Local archive holding the layout
 * @param pArg Argument passed to the two layout sub-objects
 */
extern "C" void fn_801E6EC0(RPSportsSelectObj* pObj, EGG::Archive* pArchive,
                            void* pArg) {
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        pArchive, (const char*)lbl_80386A18 + 0x45C, NULL);

    pObj->mpResAccessor->mountArchive(pFile, NULL);

    RPSysLayout* pLayout = RPSysLayout::create(
        NULL, pObj->mpResAccessor, (const char*)lbl_80386A18 + 0x46D);
    pObj->mpLayout = pLayout;

    RPSysLytAnmObj* pAnmObj = pLayout->createAnmObj(
        NULL, pObj->mpResAccessor, (const char*)lbl_80386A18 + 0x483);
    pObj->mpAnmObj = pAnmObj;
    pAnmObj->mFrameCtrl.setPlayMode(RPSysFrameCtrl::EPlayMode_OneTime);

    pLayout->bindAnmObjToPane(pAnmObj, (const char*)lbl_80386A18 + 0x4A4, true);

    pObj->field_F4 =
        pAnmObj->mFrameCtrl.mEndFrame - pAnmObj->mFrameCtrl.mStartFrame;

    fn_801E5D3C(pObj, pLayout);

    pObj->sub_134.v0(pArg);
    pObj->sub_38C.v0(pArg);

    pObj->mpPane =
        pObj->mpLayout->findPane((const char*)lbl_80386A18 + 0x4A4);

    void* pMessageRes =
        RPSysResourceManager::GetMessageResource((const char*)lbl_80386A18 +
                                                 0x4AF);
    pObj->mpMessage = new RPSysMessage(pMessageRes, NULL);
}
