#include <types.h>

#include <Pack/RPSystem/RPSysPlayerMgr.h>
#include <Pack/RPSystem/RPSysPlayerSelectScene.h>
#include <Pack/RPSystem/RPSysQueuedScene.h>

#include <Pack/RPSports/RPSportsCommon/RPSportsObj.h>

/**
 * @brief Sub-object at 0x80 of the player select scene, as seen by this unit
 */
struct Unk801D80 {
    u8 pad_00[0x4]; // at 0x0
    s32 field_0x04; // at 0x4
    u8 pad_08[0x4]; // at 0x8
    s32 field_0x0C; // at 0xC
    s32 field_0x10; // at 0x10
};

/**
 * @brief Mii model data, as seen by this unit
 */
struct Unk801D4020_Mii {
    u8 pad_00[0x94];      // at 0x0
    RFLCreateID createID; // at 0x94
};

/**
 * @brief Player record, as seen by this unit
 */
struct Unk801D4020_Record {
    Unk801D4020_Mii* pMii; // at 0x0
    u32 field_0x4;         // at 0x4
    u8 pad_08[0x2];        // at 0x8
    s8 dataSrc;            // at 0xA
    u8 pad_0B;             // at 0xB
    u16 index;             // at 0xC
    u16 pad_0E;            // at 0xE
};

/**
 * @brief Pair returned by fn_801E2274
 */
struct PairE2274 {
    int idx;
    int id;
};

// Functions defined in other units
extern "C" void fn_801E23B0(void* pObj, bool display);
extern "C" PairE2274 fn_801E2274(void* pObj);
extern "C" void fn_801D9BC0(void* pObj);
extern "C" void fn_801D983C(void* pObj, int source, u16 slot, int index);
extern "C" void* fn_801D973C(void* pObj, s32 idx);
extern "C" void fn_801D3720(RPSysPlayerSelectScene* pObj, s32 state,
                            s32 value);

/**
 * @brief Shows the selected Mii and advances the player select scene
 *
 * @param pObj Scene
 */
extern "C" void fn_801D41B0(RPSysPlayerSelectScene* pObj) {
    RPSportsObj* pMenu = (RPSportsObj*)pObj->mpUnk84;

    fn_801E23B0(pMenu, pObj->isSceneDisplay());
    fn_801D9BC0(pObj->mpUnk88);

    if (pMenu->mState == 0x10) {
        PairE2274 pair = fn_801E2274(pMenu);
        fn_801D983C(pObj->mpUnk88, pair.idx, pair.id, pObj->mPlayer);

        Unk801D4020_Record record =
            *(Unk801D4020_Record*)fn_801D973C(pObj->mpUnk88, pObj->mPlayer);

        RFLCreateID createID;
        for (s32 i = 0; i < 8; i++) {
            createID.data[i] = record.pMii->createID.data[i];
        }
        RPSysPlayerMgr::instance()->setAvatar(record.dataSrc, record.index,
                                             createID, pObj->mPlayer);
        RPSysPlayerMgr::instance()->loadData(pObj->mPlayer);

        if (pObj->mPack == 0) {
            pObj->mState = 7;
        } else if (pObj->mPlayer + 1 >= pObj->mpUnk80->field_0x10 + 1) {
            fn_801D3720(pObj, 0xB, 1);
        } else {
            fn_801D3720(pObj, 4, 1);
        }
    } else if (pMenu->mState == 0x13) {
        if (pObj->mPlayer == 0) {
            if (pObj->mPack == 0 &&
                RPSysQueuedScene::instance()->getNextSceneID() == 0xB) {
                pObj->mState = 0xE;
            } else {
                pObj->mState = 0;
            }
        } else if (pObj->mPack == 0) {
            pObj->mState = 8;
        } else {
            pObj->mState = 5;
        }
    }
}
