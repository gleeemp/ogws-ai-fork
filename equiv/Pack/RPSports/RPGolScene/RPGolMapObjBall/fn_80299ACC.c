// Behaviour-equivalent tier: starts the ball's sound and animation and plays
// the power bar's releasing club swing when the swing is in state 3.
#include <types.h>
#include <nw4r/math.h>

#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayerManager.h>
#include <Pack/RPSports/RPGolScene/RPGolPowerBar.h>

//! Ball fields read and written by this function
struct RPGolBallAccObj {
    char unk00[0x58];          // at 0x0
    s32 field_58;              // at 0x58
    char unk5C[0x8C - 0x5C];   // at 0x5C
    f32 field_8C;              // at 0x8C
    char unk90[0x129 - 0x90];  // at 0x90
    u8 field_129;              // at 0x129
    char unk12A[0x138 - 0x12A]; // at 0x12A
    RPGolPowerBar* field_138;  // at 0x138
};

//! Item interface of the selected club (only the slots this function calls)
class RPGolClubItemView {
public:
    virtual void v0(); // at 0x8
    virtual void v1(void* pCtx, u16 h, nw4r::math::VEC3* pVec,
                    f32* pScale); // at 0xC
    virtual void v2(void* pArg, f32 value); // at 0x10
};

extern "C" const f32 lbl_804C4030;
extern "C" const f32 lbl_804C40F4;
extern "C" RPGolPlayerManager* lbl_804BF8D0;
extern "C" RPGolClub* lbl_804BF900;
extern "C" RPGolBallAccObj* lbl_804BF878;
extern "C" RPGolBallAccObj* lbl_804BF87C;

extern "C" f32 fn_802B2A40(RPGolPowerBar* pBar, s32 flag);
extern "C" void fn_8029A0E0(RPGolBallAccObj* pObj,
                            const nw4r::math::VEC3* pVec, f32 f1, f32 f2);
extern "C" void fn_8029A5EC(void* pA, void* pB, s32 flag);
extern "C" void fn_80299C70(RPGolBallAccObj* pObj, s32 arg1, s32 arg2);

/**
 * @brief Advances the ball's sound, animation and club swing
 *
 * @param pObj Ball object
 */
extern "C" void fn_80299ACC(RPGolBallAccObj* pObj) {
    RPGolClubItemView* pItem;

    fn_802B2A40(pObj->field_138, 0);

    RPGolPlayer* pPlayer = lbl_804BF8D0->mpCurrentPlayer;
    pItem = reinterpret_cast<RPGolClubItemView*>(
        lbl_804BF900->mItems[lbl_804BF900->mIndex]);

    nw4r::math::VEC3 vec;
    f32 scale;
    pItem->v1(pPlayer->mUnk40, pPlayer->mUnk6C, &vec, &scale);

    fn_8029A0E0(lbl_804BF87C, &vec, scale, lbl_804C4030);
    fn_8029A5EC(lbl_804BF878, lbl_804BF87C, (s32)pObj);

    pObj->field_129 = 1;
    fn_80299C70(pObj, pObj->field_58 + 1, 1);

    if (pObj->field_138->field_0x1A4 == 3) {
        f32 value = pObj->field_138->field_0x1A8;
        if (pObj->field_138->field_0x1BC != 1) {
            value *= lbl_804C40F4;
        }

        pItem = reinterpret_cast<RPGolClubItemView*>(
            lbl_804BF900->mItems[lbl_804BF900->mIndex]);
        pItem->v2(&pObj->field_8C, value);

        fn_8029A5EC(lbl_804BF878, pObj, NULL);
        pObj->field_138 = NULL;
    }
}
