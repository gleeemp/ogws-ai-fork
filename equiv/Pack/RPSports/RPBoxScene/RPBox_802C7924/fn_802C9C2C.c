// Behaviour-equivalent tier: the boxing scene's per-frame draw step for its two player
// entries and the shared entry at 0x430.
//
// In modes 2..4 it advances each player entry (in the mode-4 order, second first); in mode 7
// it first opens a shadow quad and draws the shadow of every enabled entry; in modes 5..7 it
// resets both players. Each per-entry call is guarded by bit 0 of the entry's flag word.
#include <Pack/RPSports/RPBoxScene/RPBox_802C7924.h>

#include <egg/gfxe/eggShadowTexture.h>

// The entry's flag word: the first halfword of the 0x10-byte entry the holder starts at +0x10
struct BoxEntry {
    u8 unk00[0xC];    // at 0x0
    u16 mFlags;       // at 0xC
};

// Extern Functions
extern u8 lbl_804BF615;
extern s32 lbl_804BDC0C;

extern "C" void fn_802D984C(void* pEntry);
extern "C" void fn_802D9850(void* pEntry);
extern "C" void fn_802E436C(void* pObj);
extern "C" void fn_802F8F10(void* pObj);

/**
 * @brief Draws or advances the scene's entries for the current mode
 *
 * @param pObj Scene object
 */
extern "C" void fn_802C9C2C(Unk802C7924Obj* pObj) {
    Unk802C7924Obj* pRoot = pObj;

    switch (lbl_804BF615) {
    case 2:
    case 3:
    case 4:
        if (lbl_804BDC0C == 7) {
            EGG::ShadowTexture::BeginDrawQuad(EGG::ShadowTexture::cBlend_0);

            for (int i = 0; i < 2; i++) {
                Unk802C9BCC_Sub* pSub = pObj->unk414;
                if (((BoxEntry*)pSub)->mFlags & 1) {
                    fn_802E436C(pSub->unkB4);
                }
                pObj = (Unk802C7924Obj*)((u8*)pObj + 4);
            }

            if (((BoxEntry*)pRoot->unk430)->mFlags & 1) {
                fn_802F8F10(pRoot->unk430);
            }
        }

        if (lbl_804BF615 == 4) {
            fn_802D9850(pObj->unk414);
            fn_802D9850(pObj->unk418);
        } else {
            fn_802D9850(pObj->unk418);
            fn_802D9850(pObj->unk414);
        }
        break;
    case 5:
    case 6:
    case 7:
        for (int i = 0; i < 2; i++) {
            fn_802D984C(pObj->unk414);
            pObj = (Unk802C7924Obj*)((u8*)pObj + 4);
        }
        break;
    }
}
