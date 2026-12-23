#include <types.h>

#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>
#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytPicture.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsButtonA.h>

/**
 * @brief Settings object fn_80351444 and fn_80351830 read
 *
 * TODO(fork): placeholder name; this is the scene object, not one of the menu
 * objects, and only the members the two updates read are typed.
 */
struct Unk80351444Arg {
    // total size: 0xC48
    char unk00[0x34];           // at 0x0
    u8 mUnk34;                  // at 0x34
    char unk35[0xC1C - 0x35];   // at 0x35
    u8 mUnkC1C;                 // at 0xC1C
    char unkC1D[0xC20 - 0xC1D]; // at 0xC1D
    u32 mMask[5];               // at 0xC20
    u8 mUnkC34;                 // at 0xC34
    char unkC35[0xC38 - 0xC35]; // at 0xC35
    s32 mUnkC38;                // at 0xC38
    char unkC3C[0xC44 - 0xC3C]; // at 0xC3C
    u8 mUnkC44;                 // at 0xC44
};

/**
 * @brief One animation entry of Unk80351B70
 *
 * TODO(fork): placeholder name. fn_80351B70 stores two panes and one animation
 * object in each entry, fn_80351830 reads the panes in pairs.
 */
struct Unk80351B70Entry {
    // total size: 0xC
    nw4r::lyt::Pane* mpPane;  // at 0x0
    nw4r::lyt::Pane* mpPane2; // at 0x4
    RPSysLytAnmObj* mpAnmObj; // at 0x8
};

/**
 * @brief Object driven by fn_80351830 and built by fn_80351B70
 *
 * TODO(fork): placeholder name; the object has no symbol. The host I/O socket
 * base at 0xC comes from the deleting destructor fn_80351CAC.
 */
struct Unk80351B70 {
    // total size: 0x200
    char unk00[0x4];               // at 0x0
    u8 mUnk4;                      // at 0x4
    char unk05[0xC - 0x5];         // at 0x5
    IRPSysHostIOSocket socket;     // at 0xC
    RPSysLayout* mpLayout;         // at 0x10
    s32 mState;                    // at 0x14
    nw4r::lyt::Pane* mpPane;       // at 0x18
    Unk80351B70Entry mEntries[10]; // at 0x1C
    nw4r::lyt::Pane* mPanes[0x5B]; // at 0x94
};

/**
 * @brief Drives the layout animation state and the per-pane visibility
 *
 * @param pObj Object
 * @param pArg Settings object
 */
extern "C" void fn_80351830(Unk80351B70* pObj, Unk80351444Arg* pArg) {

    if ((pObj->mState == 0 || pObj->mState == 3) && pObj->mUnk4 != 0) {
        pObj->mpLayout->startDynAnmIn(0);
        pObj->mState = 1;
        pObj->mpLayout->unbindAllAnmObj();

        pObj->mpLayout->bindAnmObj(pObj->mEntries[pArg->mUnkC38].mpAnmObj);
        pObj->mEntries[pArg->mUnkC38].mpAnmObj->restart();
    }
    if ((pObj->mState == 1 || pObj->mState == 2) && pObj->mUnk4 == 0) {
        pObj->mpLayout->startDynAnmOut(0);
        pObj->mState = 3;
    }
    if (pObj->mState == 1 && pObj->mpLayout->isFinishedDynAnmIn()) {
        pObj->mState = 2;
    }
    if (pObj->mState == 3 && pObj->mpLayout->isFinishedDynAnmOut()) {
        pObj->mState = 0;
    }

    for (int i = 0; i < 10; i++) {
        if (pObj->mEntries[i].mpPane != NULL) {
            pObj->mEntries[i].mpPane->SetVisible(pArg->mUnkC38 >= i);
        }
        if (pObj->mEntries[i].mpPane2 != NULL) {
            pObj->mEntries[i].mpPane2->SetVisible(pArg->mUnkC38 >= i);
        }
    }

    const u32* pMask = pArg->mMask;

    for (int i = 0; i < 0x5B; i++) {
        pObj->mPanes[i]->SetVisible((pMask[i / 30] & (1 << (i % 30))) != 0);
    }

    pObj->mpLayout->calc();
}
