#ifndef RP_KERNEL_TUTORIAL_WIN_MGR_H
#define RP_KERNEL_TUTORIAL_WIN_MGR_H
#include <Pack/types_pack.h>

#include <egg/core.h>

#include <nw4r/lyt.h>

//! @addtogroup rp_kernel
//! @{

class RPSysLayout;
class RPSysLytAnmObj;
class RPSysLytResAccessor;
class RPSysLytTextBox;

/**
 * @brief Tutorial message window manager (0x284 bytes)
 *
 * @details Owns the two message windows: their layouts, the in and out
 * animations of each, and the panes that place the text.
 *
 * TODO(fork): the class name is this unit's file name, and no string or symbol
 * carries it; mUnk264..mUnk278 keep the unit's own placeholder names.
 */
class RPSysTutorialWinMgr {
public:
    /**
     * @brief Constructor
     *
     * @param pHeap Heap to allocate the window resources from
     */
    RPSysTutorialWinMgr(EGG::Heap* pHeap);

    /**
     * @brief Destructor
     */
    virtual ~RPSysTutorialWinMgr() {} // at 0x8

    /**
     * @brief Gets the state flags
     */
    u32 getFlags() const {
        return mFlags;
    }

    EGG::Heap* mpHeap;                  // at 0x4
    RPSysLytResAccessor* mpResAccessor; // at 0x8
    //! Layouts of the blue and the white window, in that order
    RPSysLayout* mpLayout[2]; // at 0xC
    //! In and out animations of each window
    RPSysLytAnmObj* mpAnmObj[2][2]; // at 0x14
    //! Texture window pane of each window
    nw4r::lyt::Pane* mpPaneTexWind[2]; // at 0x24
    //! Position pane of the message text, per window
    nw4r::lyt::Pane* mpPaneTwPosition[2][3]; // at 0x2C
    //! Message text box of each window
    RPSysLytTextBox* mpTextBox[2]; // at 0x44
    u32 mFlags;                    // at 0x4C
    u32 mUnk50;                    // at 0x50
    u32 mUnk54;                    // at 0x54
    u16 mUnk58;                    // at 0x58
    u16 mUnk5A;                    // at 0x5A
    u16 mUnk5C;                    // at 0x5C
    u16 mUnk5E;                    // at 0x5E
    u16 mUnk60;                    // at 0x60
    u16 mUnk62;                    // at 0x62
    char unk64[0x162 - 0x64];      // at 0x64
    u16 mUnk162;                   // at 0x162
    char unk164[0x264 - 0x164];    // at 0x164
    u32 mUnk264;                   // at 0x264
    u32 mUnk268;                   // at 0x268
    u32 mUnk26C;                   // at 0x26C
    u32 mUnk270;                   // at 0x270
    u32 mUnk274;                   // at 0x274
    u32 mUnk278;                   // at 0x278
    u8 mUnk27C[2];                 // at 0x27C
    u8 mUnk27E;                    // at 0x27E
    u8 unk27F;                     // at 0x27F
    void* mpUnk280;                // at 0x280
};

//! @}

#endif
