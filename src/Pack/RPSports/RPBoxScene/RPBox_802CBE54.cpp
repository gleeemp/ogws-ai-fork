#include <egg/core.h>
#include <Pack/types_pack.h>
#include <Pack/RPSports/RPBoxScene/RPBoxGlovePriv.h>
#include <Pack/RPSports/RPBoxScene/RPBox_802CB9F4.h>

// Extern Data
//! @brief Singleton the boxing HUD message is submitted to
extern "C" void* lbl_804BF990;

//! @brief Message types selected by the boxing effect
extern "C" const u32 lbl_8038FB98[2][2];
extern "C" const u32 lbl_8038FBA8[2][2][2];

// Extern Functions
//! @brief Returns the controller ID assigned to the player at the given index
extern "C" s8 fn_802F5AB0(void* pPlayer);
//! @brief Initializes the message block members to defaults
extern "C" void fn_80306A48(Unk80306A48* pObj);
//! @brief Submits a message block to the boxing HUD
extern "C" void fn_80306FB4(void* pObj, void* pSrc);

/**
 * @brief Object operated on by fn_802CC03C and fn_802CBE54
 */
struct Unk802CC03C {
    s32 mUnk0; // at 0x0
    char pad4[0x38 - 0x4];
    s32 mUnk38; // at 0x38
};

//! @brief Stores a screen position in the message block
// fabricated: only exists to reproduce the by-value VEC2 copy
static inline void SetMsgPos(Unk80306A48& rMsg, nw4r::math::VEC2 pos) {
    rMsg.m0C = pos.x;
    rMsg.m10 = pos.y;
}

//! @brief Buttons the players below have to press
static const u32 BTN_A_B = EGG::cCORE_BUTTON_A | EGG::cCORE_BUTTON_B;

/**
 * @brief Checks whether the players of the given mode press A or B
 *
 * @param pObj Unknown object
 *
 * @return Whether a player presses A or B
 */
// TODO(fork): 94.52% scheduling: the mUnk0 load and compare are scheduled after the prologue saves
extern "C" bool fn_802CC03C(Unk802CC03C* pObj) {
    bool press = false;

    if (pObj->mUnk0 == 0 || pObj->mUnk0 == 7) {
        s32 player = fn_802F5AB0(
            ((UnkBoxScene*)lbl_804BF958)->mpMgr->mpPlayers[0]->mpUnkB4);

        press = EGG::CoreControllerMgr::instance()
                    ->getNthController(player)
                    ->downTrigger(BTN_A_B);
    } else if (pObj->mUnk0 == 1) {
        for (s32 i = 0; i < 2; i++) {
            if ((pObj->mUnk38 != 1 || i != 0) &&
                (pObj->mUnk38 != 2 || i != 1) && pObj->mUnk38 != 3) {
                continue;
            }

            UnkBoxMgr* pMgr = ((UnkBoxScene*)lbl_804BF958)->mpMgr;
            s32 player = fn_802F5AB0(pMgr->mpPlayers[(u8)i]->mpUnkB4);
            if (player == -1) {
                continue;
            }

            press = press | EGG::CoreControllerMgr::instance()
                                ->getNthController(player)
                                ->downTrigger(BTN_A_B);
        }
    }

    return press;
}

/**
 * @brief Submits a player-related message to the boxing HUD
 *
 * @param pObj Object whose type selects the message table
 * @param a Message row
 * @param b Player index
 * @param c Whether the first or second entry is selected
 */
// TODO(fork): 98.36% scheduling: cmpwi on mUnk0 is scheduled before the m08 store
extern "C" void fn_802CBE54(Unk802CC03C* pObj, s32 a, u8 b, u32 c) {
    UnkBoxer* pPlayer = ((UnkBoxScene*)lbl_804BF958)->mpMgr->mpPlayers[b];

    if (pPlayer->mLook.mUnk1A == -1) {
        return;
    }

    Unk80306A48 msg;
    Unk80306A48 copy;

    fn_80306A48(&msg);
    s32 type = pObj->mUnk0;
    msg.m08 = 0x78;

    if (type == 0 || type == 7) {
        msg.m04 = lbl_8038FB98[a][!c];
        msg.m00 = 0;
    } else {
        msg.m04 = lbl_8038FBA8[b][a][!c];
        msg.m00 = 0;
    }

    if (a == 1 && pPlayer->mLook.mUnk1A != -1) {
        nw4r::math::VEC3 pos;
        ((UnkBoxScene*)lbl_804BF958)->mpViews[(u8)pPlayer->mLook.mUnk1A]
            ->GetWorldToScreen(&pos, pPlayer->mpHead->mpHolder->mPos);

        nw4r::math::VEC2 screen;
        screen.x = pos.x;
        screen.y = pos.y;
        SetMsgPos(msg, screen);
    }

    copy.m00 = msg.m00;
    copy.m04 = msg.m04;
    copy.m08 = msg.m08;
    copy.m0Cw = msg.m0Cw;
    copy.m10w = msg.m10w;
    copy.m14 = msg.m14;
    copy.m18 = msg.m18;
    copy.m1C = msg.m1C;
    copy.m20 = msg.m20;
    copy.m24 = msg.m24;
    copy.m28 = msg.m28;
    copy.m2C = msg.m2C;
    copy.m30 = msg.m30;
    copy.m34 = msg.m34;
    copy.m38 = msg.m38;
    copy.m3C = msg.m3C;
    copy.m40 = msg.m40;
    copy.m44 = msg.m44;

    fn_80306FB4(lbl_804BF990, &copy);
}
