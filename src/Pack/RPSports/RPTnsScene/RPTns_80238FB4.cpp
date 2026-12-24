#include <Pack/types_pack.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80234488.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>

#include <macros.h>

#include <egg/core.h>

#include <revolution/GX.h>
#include <revolution/OS.h>

#include <string.h>

// Extern Functions
extern "C" s32 fn_801F93FC(void* pArg);
extern "C" void fn_80220A2C(void* pObj, s32 arg);
extern "C" void fn_80220B9C(void* pObj, s32 index, s32 arg);
extern "C" void fn_80220C80(void* pObj, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern "C" void fn_80231E30(void* pObj, s32 arg);
extern "C" BOOL fn_80234128(void* pObj, s32 arg);
extern "C" BOOL fn_802341BC(void* pObj, s32 arg);

// Extern Data
extern "C" void* lbl_804BF740;
extern "C" Unk80244BF768* lbl_804BF768;
extern Unk802356E4At770* lbl_804BF770;
extern "C" void* lbl_803C39D8[];
extern u8* lbl_804BDDD0;

/**
 * @brief Object holding the generated display list
 */
struct Unk802390B0 {
    u8 unk00[0xC]; // at 0x0
    u8* mpData;     // at 0xC
    u32 mSize;      // at 0x10
};

/**
 * @brief Builds the display list of the scene's shape and stores it
 *
 * @param pObj Object receiving the display list
 */
extern "C" void fn_802390B0(Unk802390B0* pObj) {
    u8 buf[0x400] ALIGN(32);

    memset(buf, 0, sizeof(buf));
    DCInvalidateRange(buf, sizeof(buf));
    GXBeginDisplayList(buf, sizeof(buf));

    GXBegin(GX_QUADS, GX_VTXFMT0, 0x18);
    {
        GXPosition3u8(3, 0, 4);
        GXPosition3u8(2, 0, 0);
        GXPosition3u8(1, 0, 1);
        GXPosition3u8(0, 0, 5);

        GXPosition3u8(0, 1, 1);
        GXPosition3u8(1, 1, 2);
        GXPosition3u8(7, 1, 6);
        GXPosition3u8(6, 1, 5);

        GXPosition3u8(1, 2, 3);
        GXPosition3u8(2, 2, 7);
        GXPosition3u8(4, 2, 6);
        GXPosition3u8(7, 2, 2);

        GXPosition3u8(6, 3, 9);
        GXPosition3u8(5, 3, 8);
        GXPosition3u8(3, 3, 4);
        GXPosition3u8(0, 3, 5);

        GXPosition3u8(5, 4, 10);
        GXPosition3u8(4, 4, 9);
        GXPosition3u8(2, 4, 5);
        GXPosition3u8(3, 4, 6);

        GXPosition3u8(4, 5, 11);
        GXPosition3u8(5, 5, 10);
        GXPosition3u8(6, 5, 6);
        GXPosition3u8(7, 5, 7);
    }

    u32 size = (GXEndDisplayList() + 0x1F) & ~0x1F;
    pObj->mSize = size;
    pObj->mpData = new (32) u8[size];
    memcpy(pObj->mpData, buf, pObj->mSize);
    DCFlushRange(pObj->mpData, pObj->mSize);
}

/**
 * @brief Sets up the tennis scene's player animations and camera mode
 */
// TODO(fork): 99.21% registers: pContext/pPlayers sit in r30/r28 where retail has r28/r30, and the loop
// counter follows pContext; the rest of the instruction stream is retail's.
void Unk803C4930::unk0C() {
    Unk80244BF768* pContext = lbl_804BF768;
    Unk802356E4At770* pSystem = lbl_804BF770;
    Unk80244D94Player** pPlayers = pContext->GetPlayers();
    int count = fn_801F93FC(lbl_804BF740);

    if (fn_802341BC(lbl_804BF768->mpMgr, 0x6A)) {
        fn_80231E30(pContext->mpUnk14, NULL);

        lbl_804BDDD0 = (u8*)&lbl_803C39D8[3];

        fn_80220C80(pPlayers, 0, count + 1, 1, 3);

        s32 i = 3;
        do {
            fn_80220B9C(pPlayers, i, 0);
        } while (--i >= 1);

        fn_80220A2C(pPlayers, 4);
    }

    if (pSystem->mUnk1C != 0) {
        fn_80234128(lbl_804BF768->mpMgr, 5);
    } else {
        fn_80234128(lbl_804BF768->mpMgr, 3);
    }
}
