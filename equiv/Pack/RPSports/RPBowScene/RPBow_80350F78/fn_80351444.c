#include <types.h>

#include <Pack/RPKernel/RPSysKokeshiGenInfo.h>
#include <Pack/RPKernel/RPSysKokeshiIcon.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytPicture.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsButtonA.h>

// Declarations of data defined in other units
extern "C" {
f32 lbl_803CAB88[];
f32 lbl_804C6958[];
int sTVMode__Q23EGG6Screen;
}

/**
 * @brief Object driven by fn_80351444 and built by fn_8035170C
 *
 * TODO(fork): placeholder name; the object has no symbol. Only the members
 * fn_80351444 touches are typed.
 */
struct Unk8035170C {
    // total size: 0x44
    char unk00[0x4];             // at 0x0
    u8 mUnk4;                    // at 0x4
    char unk05[0xC - 0x5];       // at 0x5
    IRPSysHostIOSocket socket;   // at 0xC
    RPSysLayout* mpLayout;       // at 0x10
    s32 mState;                  // at 0x14
    nw4r::lyt::Pane* mpPane;     // at 0x18
    nw4r::lyt::Pane* mPanes[10]; // at 0x1C
};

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
 * @brief Drives the layout animation state and the per-pane visibility
 *
 * @param pObj Object
 * @param pArg Settings object
 */
extern "C" void fn_80351444(Unk8035170C* pObj, Unk80351444Arg* pArg) {
    // Layout index 0..255: zero while the settings object's flag at 0xC44 is set
    u32 layoutIndex = pArg->mUnkC44 != 0 ? 0 : pArg->mUnkC1C;
    s32 animFrame;
    bool reverse = layoutIndex == 0 || pArg->mUnk34 != 0;

    animFrame = -pArg->mUnkC34;
    pObj->mpLayout->reverseAnmHDirection(reverse);

    if (pObj->mState == 0 || pObj->mState == 3) {
        if (pObj->mUnk4 != 0) {
            pObj->mpLayout->startDynAnmIn(animFrame);
            pObj->mState = 1;
        }
    }
    if (pObj->mState == 1 || pObj->mState == 2) {
        if (pObj->mUnk4 == 0) {
            pObj->mpLayout->startDynAnmOut(animFrame);
            pObj->mState = 3;
        }
    }
    if (pObj->mState == 1 && pObj->mpLayout->isFinishedDynAnmIn()) {
        pObj->mState = 2;
    }
    if (pObj->mState == 3 && pObj->mpLayout->isFinishedDynAnmOut()) {
        pObj->mState = 0;
    }

    for (int i = 0; i < 10; i++) {
        pObj->mPanes[i]->SetVisible((pArg->mMask[0] & (1u << i)) != 0);
    }

    // Translate pairs per index; the 16:9 table starts four floats in.
    // The z component is the 0.0f constant at lbl_804C6958.
    const f32* pTable = lbl_803CAB88 + (sTVMode__Q23EGG6Screen != 0 ? 4 : 0);
    nw4r::lyt::Pane* pPane = pObj->mpPane;

    pPane->SetTranslate(nw4r::math::VEC3(pTable[layoutIndex * 2], pTable[layoutIndex * 2 + 1], lbl_804C6958[0]));

    pObj->mpLayout->calc();
}
