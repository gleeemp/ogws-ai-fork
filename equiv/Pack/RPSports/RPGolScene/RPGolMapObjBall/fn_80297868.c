// Behaviour-equivalent tier: passes the current player's club item and swing
// state to the selected club's sample query, then forwards the answer to the
// ball object.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayerManager.h>

//! Item interface of the selected club (only the slots this function calls)
class RPGolClubItemView {
public:
    virtual void v0(); // at 0x8
    virtual void v1(f32* pValues, u16 mode, f32* pA, f32* pB); // at 0xC
};

extern "C" const f32 lbl_804C4030;
extern "C" RPGolPlayerManager* lbl_804BF8D0;
extern "C" RPGolClub* lbl_804BF900;
extern "C" void fn_8029A204(void* pObj, f32* pA, s32 value, f32 b, f32 c);

/**
 * @brief Samples the selected club for the current player and updates the ball
 *
 * @param pObj Ball object
 * @param id Player id
 */
extern "C" void fn_80297868(void* pObj, u32 id) {
    RPGolPlayer* pPlayer = lbl_804BF8D0->mpCurrentPlayer;
    RPGolClubItemView* pItem = reinterpret_cast<RPGolClubItemView*>(
        lbl_804BF900->mItems[lbl_804BF900->mIndex]);

    f32 a;
    f32 b;
    pItem->v1(pPlayer->mUnk40, pPlayer->mUnk6C, &a, &b);
    fn_8029A204(pObj, &a, (s32)id, b, lbl_804C4030);
}
