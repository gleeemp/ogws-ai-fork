// Behaviour-equivalent tier: the bowling unit's scene update, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>

// Extern Data
extern u8 lbl_804BF9D9;
extern u8 lbl_804BF9E0;
extern u8 lbl_804BF9E9;
extern u8 lbl_804BF9F8;
extern "C" u8* spInstance__13RPSndAudioMgr;
extern "C" void* lbl_804BF740;

// Extern Functions
extern "C" void fn_801EE518(void* pObj, s32 arg);
extern "C" f32 fn_801EFA00(void* pObj, s32 arg);
extern "C" void fn_801EF944(void* pObj, s32 arg);
extern "C" void* fn_801F9390(void* pLayout, s32 index);
extern "C" s32 fn_801F7E54(void* pObj);
extern "C" void fn_801F7E38(void* pObj, u32 value);
extern "C" u32 fn_801F7E1C(void* pObj);
extern "C" void fn_801F7E00(void* pObj, u32 value);
extern "C" u32 OSGetTick();
extern "C" void fn_8031B3C0(void* pObj);
extern "C" void fn_8031EFE4(u32* pMtx, void* pObj);
extern "C" void fn_8031F28C(void* pObj, s32 arg);
extern "C" void fn_8031FDC4(void* pObj, s32 arg0, s32 arg1);
extern "C" f32 fn_8032AFE4(void* pObj, u32 idx, f32 value);
// Bowling::fn_80327330 and Bowling::ResetPinSetterState, under their symbol names
extern "C" void fn_80327330__7BowlingFPQ27Bowling11LaneContextPQ27Bowling9PinStatus(void* pLane, void* pStatus);
extern "C" void ResetPinSetterState__7BowlingFPQ27Bowling11LaneContextUc(void* pLane, u8 state);

// Pin status written before the pin setter is reset
struct PinStatusLocal {
    u32 pinBits[4]; // at 0x0
    s32 pinCount;   // at 0x10
};

// Lane context, only the fields this body reaches
struct LaneCtxLocal {
    u8 pad_00[0x1EF8];   // at 0x0
    u32 mThrowState;     // at 0x1EF8
    u32 mBallMtx[12];    // at 0x1EFC, a 3x4 matrix copied word for word
};

// Holder of the lane context
struct LaneHolderLocal {
    u8 pad_00[0x4];                // at 0x0
    LaneCtxLocal* mpLane;          // at 0x4
};

// Object holding the manager used by the scene update
struct LocalObj {
    u8 pad_00[0x68]; // at 0x0
    void* mp68;      // at 0x68
};

// Object selecting the lane the camera looks at
struct SelObj {
    virtual s32 vf08(); // at 0x8
    u8 pad_04[0x14];    // at 0x4
    s32 mCount;         // at 0x18
};

// Object holding the state of the lanes
struct StateObj {
    u8 pad_00[0x328];  // at 0x0
    s32 mUnk328;       // at 0x328
    s32 mUnk32C;       // at 0x32C
    u8 pad_330[0x4];   // at 0x330
    u8 mUnk334;        // at 0x334
};

// Object switched by the byte fields below
struct FlagsObj {
    u8 mBytes[0x24]; // at 0x0
};

// Scene object updated by fn_8032B6B4
struct Unk8032B6B4 {
    u8 pad_00[0x4];          // at 0x0
    FlagsObj* mpFlags;       // at 0x4
    u8 pad_08[0x4];          // at 0x8
    void* mpRenderer;        // at 0xC
    StateObj* mpState;       // at 0x10
    SelObj* mpSel;           // at 0x14
    u8 pad_18[0x4];          // at 0x18
    LaneHolderLocal* mpLane; // at 0x1C
    u8 pad_20[0xC];          // at 0x20
    LocalObj* mpLocal;       // at 0x2C
    u8 pad_30[0xC];          // at 0x30
    s32 mUnk3C;              // at 0x3C
    s32 mUnk40;              // at 0x40
};

/**
 * @brief Updates the scene object through its sound and counter states
 *
 * @param pObj Scene object
 */
extern "C" void fn_8032B6B4(Unk8032B6B4* pObj) {
    if (pObj->mUnk40 == 0) {
        fn_801EE518(pObj->mpLocal, 0);
        lbl_804BF9E9 = 0;

        for (s32 i = 0; i < pObj->mpSel->vf08(); i++) {
            f32 value = fn_801EFA00(pObj->mpLocal->mp68, i);
            fn_8032AFE4(pObj->mpSel, i, value);
            fn_801EF944(pObj->mpLocal->mp68, i);
        }

        for (s32 i = 0; i < pObj->mpSel->vf08(); i++) {
            void* pPane = fn_801F9390(lbl_804BF740, i);
            s32 value = fn_801F7E54(pPane);
            u16 limit = (u16)*(s32*)((u8*)pObj->mpSel + i * 0x344 +
                                    pObj->mpSel->mCount * 0x4C + 0xBC);

            if ((u16)value <= limit) {
                fn_801F7E38(pPane, limit);
            }

            if (limit == 0x12C) {
                *(u8*)((u8*)pPane + 0x3A) = 1;

                if ((u8)fn_801F7E1C(pPane) < 0xFF) {
                    fn_801F7E00(pPane, (u8)(fn_801F7E1C(pPane) + 1));
                }
            }

            if ((u16)value < limit) {
                *(u8*)((u8*)pObj->mpSel + i + 0x2C) = 1;
            } else {
                *(u8*)((u8*)pObj->mpSel + i + 0x2C) = 0;
            }
        }

        fn_8031FDC4(pObj->mpRenderer, 0, 1);

        LaneCtxLocal* pLane = pObj->mpLane->mpLane;

        PinStatusLocal status;
        status.pinBits[3] = -1;
        status.pinBits[2] = -1;
        status.pinBits[1] = -1;
        status.pinBits[0] = -1;
        status.pinCount = 10;
        fn_80327330__7BowlingFPQ27Bowling11LaneContextPQ27Bowling9PinStatus(pLane, &status);

        pObj->mpLane->mpLane->mThrowState = 0;
        ResetPinSetterState__7BowlingFPQ27Bowling11LaneContextUc(pObj->mpLane->mpLane, 0);

        FlagsObj* pFlags = pObj->mpFlags;
        pFlags->mBytes[0x9] = 1;
        pFlags->mBytes[0x22] = 0;
        pFlags = pObj->mpFlags;
        pFlags->mBytes[0x23] = 1;
        pFlags = pObj->mpFlags;
        pFlags->mBytes[0x1] = 1;
        pFlags->mBytes[0x22] = 0;

        StateObj* pState = pObj->mpState;

        if (pState->mUnk328 != 9) {
            pState->mUnk328 = 9;
            pState->mUnk32C = -1;
            pState->mUnk334 = 0;
        }

        u8* pHandle = *(u8**)((u8*)spInstance__13RPSndAudioMgr + 0x924);
        if (pHandle != NULL) {
            ((RPSndAudioMgrVt*)pHandle)->V04(0x1E);
        }

        u8* pSnd = spInstance__13RPSndAudioMgr;
        u8* pStream = *(u8**)(pSnd + 0x924);
        if (pStream == NULL ||
            (pStream != NULL ? *(u32*)(pStream + 0x78) : 0xFFFFFFFF) != 0x3F) {
            if (*(u8*)(pSnd + 0x970) == 0) {
                if (pStream != NULL) {
                    ((RPSndAudioMgrVt*)pStream)->V04(0);
                }

                *(u32*)(pSnd + 0x940) = OSGetTick();
                *(u32*)(pSnd + 0x944) = 0;
                ((RPSndAudioMgrVt*)pSnd)->V44(pSnd + 0x924, 0x3F);
            }
        }
    }

    bool flag = false;
    if (pObj->mUnk40 != 0 && pObj->mpFlags->mBytes[0x22] != 0) {
        flag = true;
    }

    if (flag) {
        FlagsObj* pClear = pObj->mpFlags;
        pClear->mBytes[0x9] = 0;
        pClear->mBytes[0x22] = 0;
        pClear = pObj->mpFlags;
        pClear->mBytes[0x1] = 0;
        pClear->mBytes[0x22] = 0;
        pObj->mUnk3C = 7;
        pObj->mUnk40 = -1;
    }

    if (pObj->mUnk40 == 0) {
        fn_8031B3C0(pObj->mpState);
        fn_8031F28C(pObj->mpRenderer, 0);

        u32 mtx[12];
        fn_8031EFE4(mtx, pObj->mpRenderer);
        for (s32 i = 0; i < 12; i++) {
            pObj->mpLane->mpLane->mBallMtx[i] = mtx[i];
        }
    }

    lbl_804BF9E0 = 0;
    lbl_804BF9D9 = 0;
    lbl_804BF9F8 = 1;
}
