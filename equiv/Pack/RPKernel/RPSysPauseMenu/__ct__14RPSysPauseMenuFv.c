// Behaviour-equivalent tier: builds the pause menu. It clears four header fields, then each animation entry's
// pointer block (the last two words of the entry are the next entry's, which land in its cleared flags), and then
// allocates the frame cursor at 0x258 bytes and constructs it in place with fn_801C9C8C when the allocation
// succeeds. The class's member names and the compiled header's offsets disagree over this constructor (the header
// gives an entry 0x1C bytes but eight words of members, so mUtlCursor/mUNK_0x74 sit on "mAnm[2].mBounding/mTextBox"
// and the constructor reads them as its own mUNK_0x74 plus the entry loop's index); the body therefore names the
// fields it touches by their offsets, as retail's stores run. Not linked to the game's build.
#include <Pack/RPKernel.h>

//! Size of the frame cursor, in bytes
#define CURSOR_SIZE 0x258

extern "C" void* __nw__FUl(u32 size);
extern "C" void* fn_801C9C8C(void* pObj);

//! The six words of a menu entry, from its first pointer to the next entry's flags
struct PauseMenuEntryBlock {
    nw4r::lyt::Pane* pPane;         // at 0x4 of the entry
    RPSysLytBounding* pBounding;    // at 0x8
    RPSysLytTextBox* pTextBox;      // at 0xC
    RPSysLytAnmObj* pAnmObj[2];     // at 0x10
    RPSysLytAnmObj* pUNK_0x18;      // at 0x18
};

extern "C" void __ct__14RPSysPauseMenuFv(RPSysPauseMenu* pMenu) {
    // state, layout, then the pane the frame animation is bound to
    *(s32*)((u8*)pMenu + 0x74) = 0;
    *(u32*)((u8*)pMenu + 0x00) = 0;
    *(RPSysLayout**)((u8*)pMenu + 0x04) = NULL;
    *(nw4r::lyt::Pane**)((u8*)pMenu + 0x14) = NULL;

    // the entries start at 0x1C and are spaced 0x1C apart: each pass clears its pointer block, and its last two
    // words are the next entry's flags
    for (int i = 0; i < 3; i++) {
        PauseMenuEntryBlock& rBlock = *(PauseMenuEntryBlock*)((u8*)pMenu + 0x20 + i * 0x1C);
        rBlock.pPane = NULL;
        rBlock.pBounding = NULL;
        rBlock.pTextBox = NULL;
        rBlock.pAnmObj[0] = NULL;
        rBlock.pAnmObj[1] = NULL;
        rBlock.pUNK_0x18 = NULL;
    }

    void* pCursor = __nw__FUl(CURSOR_SIZE);
    if (pCursor != NULL) {
        pCursor = fn_801C9C8C(pCursor);
    }
    *(void**)((u8*)pMenu + 0x70) = pCursor;
}
