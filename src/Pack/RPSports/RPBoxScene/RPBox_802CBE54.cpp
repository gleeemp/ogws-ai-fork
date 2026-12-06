#include <egg/core.h>
#include <Pack/types_pack.h>

// Extern Data
//! @brief Pointer to the boxing scene
extern "C" void* lbl_804BF958;

// Extern Functions
//! @brief Returns the controller ID assigned to the player at the given index
extern "C" s8 fn_802F5AB0(void* pPlayer);

/**
 * @brief Player entry held by the object below
 */
struct Unk802CC03CPlayer {
    char pad0[0xB4];
    void* mpUnkB4; // at 0xB4
};

/**
 * @brief Per-scene object that holds the players
 */
struct Unk802CC03CLocal {
    char pad0[0x414];
    Unk802CC03CPlayer* mpPlayers[2]; // at 0x414
};

/**
 * @brief Scene the global above points at
 */
struct Unk802CC03CScene {
    char pad0[0x9C];
    Unk802CC03CLocal* mpLocal; // at 0x9C
};

/**
 * @brief Object operated on by fn_802CC03C
 */
struct Unk802CC03C {
    s32 mUnk0; // at 0x0
    char pad4[0x38 - 0x4];
    s32 mUnk38; // at 0x38
};

//! @brief Buttons the players below have to press
static const u32 BTN_A_B = EGG::cCORE_BUTTON_A | EGG::cCORE_BUTTON_B;

/**
 * @brief Checks whether the players of the given mode press A or B
 *
 * @param pObj Unknown object
 *
 * @return Whether a player presses A or B
 */
extern "C" bool fn_802CC03C(Unk802CC03C* pObj) {
    bool press = false;

    if (pObj->mUnk0 == 0 || pObj->mUnk0 == 7) {
        s32 player = fn_802F5AB0(
            ((Unk802CC03CScene*)lbl_804BF958)->mpLocal->mpPlayers[0]->mpUnkB4);

        press = EGG::CoreControllerMgr::instance()
                    ->getNthController(player)
                    ->downTrigger(BTN_A_B);
    } else if (pObj->mUnk0 == 1) {
        for (s32 i = 0; i < 2; i++) {
            if ((pObj->mUnk38 != 1 || i != 0) &&
                (pObj->mUnk38 != 2 || i != 1) && pObj->mUnk38 != 3) {
                continue;
            }

            Unk802CC03CLocal* pLocal =
                ((Unk802CC03CScene*)lbl_804BF958)->mpLocal;
            s32 player = fn_802F5AB0(pLocal->mpPlayers[i]->mpUnkB4);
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
