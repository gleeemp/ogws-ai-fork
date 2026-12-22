// Behaviour-equivalent tier: stores the player data of a sport from a key
// entry - one replay word per record, dispatched on the sport and, for Baseball
// batting practice, on the game mode.
#include <types.h>

#include <Pack/RPSystem.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsStaticMem.h>
#include <Pack/RPSports/RPSportsCommon/Unk80206A70.h>

// Declarations of data defined in this unit
extern "C" u32 lbl_803C34D8[];
extern "C" Unk801E7290* lbl_804BF708;

// Declarations of functions defined in other units
extern "C" void fn_801F7B08(void* pThis, u16 value);
extern "C" u32 fn_80206A20(void* pStream, s32 idx);
extern "C" void* fn_80206A30(void* pStream, s32 freeFlag);

struct Unk801F7B80 {
    u8 pad_00[0x4];                          // at 0x0
    s32 mSport;                              // at 0x4
    RPSysPlayer* mpPlayer;                    // at 0x8
    u8 pad_0C[0x1C - 0xC];                    // at 0xC
    RPSportsPlayerData* mpDefaultData;        // at 0x1C
    u32 mUnk20;                              // at 0x20
    u32 mUnk24;                              // at 0x24
    u8 pad_28[0x2A - 0x28];                   // at 0x28
    u8 mUnk2A[0x39 - 0x2A];                   // at 0x2A
    u8 mUnk39;                               // at 0x39
};

//! Gets the player data used by this unit's object
#define GET_PLAYER_DATA(p)                                                     \
    ((p)->mpPlayer != NULL ? (p)->mpPlayer->getSportsPlayerData()              \
                           : (p)->mpDefaultData)

/**
 * @brief Stores the player data of a sport from a key entry
 */
extern "C" void fn_801F7B80(Unk801F7B80* pObj, Unk80206A70* pEntry) {
    Unk80206A70 key;
    key.mKey = pEntry->mKey;
    key.mpVtbl = lbl_803C34D8;

    s32 game = lbl_804BF708->mGame;
    switch (pObj->mSport) {
    case 0:
        switch (game) {
        case 0: {
            u8 runs = fn_80206A20(&key, 0);
            GET_PLAYER_DATA(pObj)->setBsbHomerunRunsBest(runs);
            u16 dist = fn_80206A20(&key, 1);
            GET_PLAYER_DATA(pObj)->setBsbHomerunDistBest(dist);
            break;
        }
        case 1: {
            u8 score = fn_80206A20(&key, 0);
            GET_PLAYER_DATA(pObj)->setBsbUchiwakeBest(score);
            break;
        }
        case 2: {
            u8 score = fn_80206A20(&key, 0);
            GET_PLAYER_DATA(pObj)->setBsbRenzokuBest(score);
            break;
        }
        }
        break;
    case 3: {
        u16 value = fn_80206A20(&key, 0);
        fn_801F7B08(pObj, value);
        pObj->mUnk20 = fn_80206A20(&key, 1);
        pObj->mUnk24 = fn_80206A20(&key, 2);
        break;
    }
    default: {
        u16 value = fn_80206A20(&key, 0);
        fn_801F7B08(pObj, value);
        break;
    }
    }
    fn_80206A30(&key, -1);
}
