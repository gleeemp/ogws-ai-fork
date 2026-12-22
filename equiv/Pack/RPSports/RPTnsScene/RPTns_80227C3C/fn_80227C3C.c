// Behaviour-equivalent tier: updates one player's entry of the tennis scene
// state machine, selects the scene state and reports both sides to the score
// display.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80227C3C.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>

extern "C" {
// Extern Functions
void fn_80220B38(void* pObj, s32 arg);
void* fn_8021CAB4(void* pObj);
void fn_8021BA8C(void* pObj, s32 arg);
void fn_80216C9C(void* pObj, void* pArg, s32 arg);
void fn_80227918(void* pObj, s32 arg);
void fn_80243960(Unk803C4D00* pObj, s32 index, u32 value);

// Extern Data
extern Unk80244BF768* lbl_804BF768;
extern Unk802356E4At770* lbl_804BF770;
}

// fabricated: the header names the per-player state words at 0x68 and the two
// 5-word tables at 0x38 one word at a time; this view groups them as the loops
// index them.
struct Unk80227C3CState {
    u32 table[2][5]; // at 0x38
    u32 field_0x60;  // at 0x60
    u32 field_0x64;  // at 0x64
    s32 state[2];    // at 0x68
};

/**
 * @brief Updates one player entry and the scene selection state
 *
 * @param pObj Object
 * @param pArg Argument object
 * @param arg Player index
 */
extern "C" void fn_80227C3C(Unk80227C3C* pObj, Unk80227C3CArg* pArg, s32 arg) {
    s32 idx = (s32)pObj->field_0x9C;

    if (arg == ((s32)pObj->field_0x14 ^ (pObj->field_0x18[idx] & 1))) {
        pObj->field_0x98 = (u32)idx;
    }

    pObj->field_0xA0 = pArg->vec;

    fn_80220B38(lbl_804BF768->mppPlayer, 1);

    pObj->field_0x94 = (u32)arg;

    s32 other = arg ^ 1;
    Unk80244D94Player** pPlayers = lbl_804BF768->mppPlayer;
    Unk80244D94Player* pA = pPlayers[pObj->field_0x28[other] + 1];
    void* valA = fn_8021CAB4(pA);
    Unk80244D94Player* pB = pPlayers[pObj->field_0x28[arg] + 1];
    void* valB = fn_8021CAB4(pB);

    fn_8021BA8C(pA, 0);
    fn_8021BA8C(valA, 0);
    fn_8021BA8C(pB, 1);
    fn_8021BA8C(valB, 1);

    pObj->field_0x84 = -1;

    fn_80216C9C(pObj, pArg, 6);

    Unk80227C3CState* pState = (Unk80227C3CState*)&pObj->field_0x38;
    s32 state = pState->state[arg] + 1;
    pState->state[arg] = state;

    if (state == 4) {
        if (pState->state[other] == 4) {
            pState->state[arg] = 3;
            pState->state[other] = 3;
        } else if (pState->state[other] < 3) {
            pObj->field_0x88 = 1;
            pObj->field_0x7C++;
            fn_80220B38(lbl_804BF768->mppPlayer, 0);
            fn_80227918(pObj, arg);
        }
    } else if (state == 5) {
        pObj->field_0x88 = 1;
        pObj->field_0x7C++;
        fn_80220B38(lbl_804BF768->mppPlayer, 0);
        fn_80227918(pObj, arg);
    }

    if (pState->state[arg] == 3 && pState->state[other] == 3) {
        pObj->field_0x90++;
    }

    s32 prev = (s32)pObj->field_0xAC;
    s32 max = lbl_804BF770->mUnk0C;

    pObj->field_0x70 = 0;

    for (s32 i = 1; i >= 0; i--) {
        s32 a = pState->state[i];
        s32 b = pState->state[i ^ 1];

        if ((a == 3 && b < 3) || (a == 4 && b == 3)) {
            s32 val = (s32)pState->table[i][pObj->field_0x78];

            if (prev == val + 1 && (s32)pObj->field_0x78 + 1 == max) {
                pObj->field_0x70 = 2;
            } else {
                pObj->field_0x70 = (i == (s32)pObj->field_0x8) ? 3 : 4;
            }
            break;
        }
    }

    for (s32 i = 1; i >= 0; i--) {
        s32 id = pState->state[i];

        if (pObj->field_0x88 >= 1 && pObj->field_0x88 <= 3) {
            id = 5;
        }

        fn_80243960(lbl_804BF768->mpUnk30->mpUnk14, i, (u32)id);
    }
}
