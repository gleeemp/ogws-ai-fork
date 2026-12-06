#include <Pack/RPSports/RPTnsScene.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

#include <nw4r/lyt.h>

extern "C" {
// Extern Functions
void __dt__15RP_DEBUG_STUB_2Fv(void* pObj, int freeFlag);
void __dl__FPv(void* pBlock);
void fn_802400A4(void* pObj);

// Data left in the retail binary, not yet reproduced from source
extern const char lbl_8038C4B8[];              // Resource, animation and pane names
extern const char* const lbl_8038C568[3];      // Pane names
extern const char lbl_8038C574[];              // Archive and layout names
extern const char* const lbl_804C2F28;         // Animation name
extern const char* const lbl_804C2F2C;         // Animation name
extern const char* const lbl_804C2F30;         // Text box name
extern const char* const lbl_804C2F34;         // Text box name
extern char lbl_803C4DE8[];                    // Virtual function table
extern RPUtlGameResourceMgr* spInstance__20RPUtlGameResourceMgr; // Resource manager
}

/**
 * @brief Animation controller, as seen by this unit
 */
struct RPSysFrameCtrlView {
    u8 mPlayMode;    // offset 0x0, size 0x1
    u8 mFlags;       // offset 0x1, size 0x1
    s16 mIsEnabled;  // offset 0x2, size 0x2
    s16 mStartFrame; // offset 0x4, size 0x2
    s16 mEndFrame;   // offset 0x6, size 0x2
    s16 mLoopFrame;  // offset 0x8, size 0x2
    f32 mUpdateRate; // offset 0xC, size 0x4
    f32 mFrame;      // offset 0x10, size 0x4
};

/**
 * @brief Layout animation object, as seen by this unit
 */
struct RPSysLytAnmObjView {
    u8 pad_00[0x4];           // offset 0x0, size 0x4
    RPSysFrameCtrlView mCtrl; // offset 0x4, size 0x14
};

/**
 * @brief Object operated on by this unit
 */
struct Unk80247C44 {
    // total size: 0x30
    void** ppVtbl;                 // offset 0x0, size 0x4
    u32 field_0x04;                // offset 0x4, size 0x4
    RPSysLayout* mpLayout;         // offset 0x8, size 0x4
    RPSysLytAnmObj* mpAnmObj[2];   // offset 0xC, size 0x8
    nw4r::lyt::Pane* mpPane[3];    // offset 0x14, size 0xC
    RPSysLytTextBox* mpTextBox[2]; // offset 0x20, size 0x8
    u32 mState;                    // offset 0x28, size 0x4
    s32 mCount;                    // offset 0x2C, size 0x4
};

/**
 * @brief Rewinds the first animation of the object and plays it
 *
 * @param pObj Object to update
 */
extern "C" void fn_80247DE4(Unk80247C44* pObj) {
    RPSysLytAnmObjView* pAnmObjView;

    pObj->mState = 4;
    pObj->mCount = 0x50;

    pObj->mpLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(pObj->mpAnmObj[0], pObj->mpPane[0], true);

    pAnmObjView = (RPSysLytAnmObjView*)pObj->mpAnmObj[0];
    pAnmObjView->mCtrl.mFrame = pAnmObjView->mCtrl.mStartFrame;
    pAnmObjView->mCtrl.mFlags = 0;
    pAnmObjView->mCtrl.mIsEnabled = 1;

    pAnmObjView = (RPSysLytAnmObjView*)pObj->mpAnmObj[0];
    pAnmObjView->mCtrl.mIsEnabled = 0;
}

/**
 * @brief Creates the layout of the object, its animations, panes and text boxes
 *
 * @param pObj Object to initialize
 */
extern "C" void fn_80247E74(Unk80247C44* pObj) {
    const char* pAnmNames[2];
    const char* pPaneNames[3];
    const char* pTextNames[2];
    EGG::Archive* pArchive;
    RPSysLytResAccessor* pAccessor;
    s32 i;

    pAccessor = RPSysLytResAccessor::create(NULL);

    pArchive = *(EGG::Archive**)((u8*)spInstance__20RPUtlGameResourceMgr + 0x8);
    pAccessor->mountArchive(
        RPSysResourceManager::GetFileFromArchive(pArchive,
                                                 lbl_8038C574 + 0x73),
        NULL);

    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, lbl_8038C574 + 0x7E);

    pAnmNames[0] = lbl_804C2F28;
    pAnmNames[1] = lbl_804C2F2C;

    for (i = 1; i >= 0; i--) {
        pObj->mpAnmObj[i] =
            pObj->mpLayout->createAnmObj(NULL, pAccessor, pAnmNames[i]);
    }

    struct Unk12 { u32 words[3]; };
    *(Unk12*)pPaneNames = *(Unk12*)&lbl_8038C568[0];

    for (i = 2; i >= 0; i--) {
        pObj->mpPane[i] = pObj->mpLayout->findPane(pPaneNames[i]);
    }

    pTextNames[0] = lbl_804C2F30;
    pTextNames[1] = lbl_804C2F34;

    for (i = 1; i >= 0; i--) {
        pObj->mpTextBox[i] = pObj->mpLayout->findTextBox(pTextNames[i]);
    }
}

/**
 * @brief Constructs the object
 *
 * @param pObj Object to construct
 */
extern "C" Unk80247C44* fn_80247FB0(Unk80247C44* pObj) {
    fn_802400A4(pObj);

    pObj->mState = 0;
    pObj->ppVtbl = (void**)lbl_803C4DE8;

    return pObj;
}

/**
 * @brief Destroys the object and optionally frees it
 *
 * @param pObj Object to destroy
 * @param freeFlag Whether the object should be freed
 * @return Destroyed object
 */
extern "C" void* fn_80247FF4(Unk80247C44* pObj, int freeFlag) {
    if (pObj != NULL) {
        // Base destructor, guarded the way the base class guards it
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}
