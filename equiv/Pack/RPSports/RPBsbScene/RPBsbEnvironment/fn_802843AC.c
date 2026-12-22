// Behaviour-equivalent tier: the environment's screen-size snapshot, written from the
// disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsbEnvironment.h>

// Declarations of data defined in other units
extern f32 lbl_804C3D7C;

// A screen this unit made: header words at 0x0, then at 0x40 the projection
// frustum's size (two floats). The size is the 0x40/0x44 pair the frame update
// lerps towards, and halves of each float are what the shorts below take.
struct RPBsbScreenSize {
    u8 unk00[0x40]; // at 0x0
    f32 width;      // at 0x40
    f32 height;     // at 0x44
};

/**
 * @brief Copies the environment's screen-size shorts aside, then refreshes them
 *
 * @param pObj Environment
 *
 * The four shorts at 0xC4..0xCA move to 0xCC..0xD2, the blend factor at 0xA4 is
 * cleared, and the four are rewritten from the width and height of the screen the
 * index at 0xA8 selects (which is read once, whatever it holds). A size becomes a
 * short whose top half is the float's second word and whose bottom half is the
 * float's integer part, the top half folded into it. TODO(fork): retail takes the
 * index from the word at 0xA8, whose every observed value differs from either of the
 * environment's two screen slots; which base those slots sit on is unresolved.
 */
extern "C" void fn_802843AC(RPBsbEnvironment* pObj) {
    s16 size0 = pObj->mSize0;
    s16 size1 = pObj->mSize1;
    u16 size2 = pObj->mSize2;
    u16 size3 = pObj->mSize3;

    RPBsbScreenSize* pScreen =
        ((RPBsbScreenSize**)&pObj->mpScreen0)[pObj->mScreenIndex];

    int width = (int)pScreen->width;
    int height = (int)pScreen->height;

    pObj->mOldSize0 = size0;
    pObj->mOldSize1 = size1;
    pObj->mOldSize2 = size2;
    pObj->mOldSize3 = size3;

    pObj->mSize0 = (s16)((s16)((u32)height >> 16) + (s16)height);
    pObj->mSize1 = (s16)((s16)((u32)width >> 16) + (s16)width);
    pObj->mSize2 = (u16)(u32)height;
    pObj->mSize3 = (u16)(u32)width;
    pObj->mBlend = lbl_804C3D7C;
}
