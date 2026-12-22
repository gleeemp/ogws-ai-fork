#include <Pack/RPSports/RPBowScene/RPBowSound.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>
#include <string.h>

// Declarations of functions defined in other units
extern "C" void fn_8031641C(void* pObj, u32 arg);
extern "C" void fn_803165D8(void* pObj);
extern "C" f32 fn_8031B3C0(void* pObj);
extern "C" void fn_80320EF8(void* pObj);
extern "C" void fn_80320EFC(void* pObj);
extern "C" void fn_8032F514(void* pObj);
extern "C" void fn_803381DC(void* pObj);
extern "C" s32 fn_801F93FC(void* pObj);
extern "C" void fn_80347BA8(void* pObj);
extern "C" void fn_80327330(void* pLane, void* pPinStatus);
extern "C" void ResetPinSetterState(void* pLane, u8 state);
extern "C" void fn_803305D8(void* pObj);
extern "C" void fn_8032F6DC(void* pObj, void* p1, void* p2);
extern "C" void fn_803231A4(void* p1, void* p2, void* p3, void* p4,
                            void* p5, u8 arg, f32 f);
extern "C" void fn_8031C078(void* pObj);
extern "C" void fn_80316B08(void* pObj, s32 index, u8 value);
extern "C" void fn_80316C04(void* pObj, s32 value);

// Declarations of data defined in other units
extern f32 lbl_804BCE80[];
extern void* lbl_804BF740;
extern const f32 lbl_804C62A0;

/**
 * @brief Object operated on by this unit
 *
 * The members are the sub-objects fn_803380DC stores, in its argument order, followed by
 * the play state (0x34), its frame timer (0x38) and the flags the state machine of
 * fn_8033763C reads and writes.
 */
struct Unk803363D0 {
    // total size: 0x6C
    u8 pad_00[0x4];         // offset 0x0, size 0x4
    void* pUnk_0x04;        // offset 0x4, size 0x4
    void* pUnk_0x08;        // offset 0x8, size 0x4
    void* pUnk_0x0C;        // offset 0xC, size 0x4
    void* pUnk_0x10;        // offset 0x10, size 0x4
    void* pUnk_0x14;        // offset 0x14, size 0x4
    void* pUnk_0x18;        // offset 0x18, size 0x4
    void* pUnk_0x1C;        // offset 0x1C, size 0x4
    void* pUnk_0x20;        // offset 0x20, size 0x4
    void* pUnk_0x24;        // offset 0x24, size 0x4
    void* pUnk_0x28;        // offset 0x28, size 0x4
    RPBowSoundActor* pSound; // offset 0x2C, size 0x4
    u8 field_0x30;         // offset 0x30, size 0x1
    u8 pad_31[0x34 - 0x31]; // offset 0x31, size 0x3
    s32 field_0x34;         // offset 0x34, size 0x4
    s32 field_0x38;         // offset 0x38, size 0x4
    u8 field_0x3C;         // offset 0x3C, size 0x1
    u8 pad_3D[0x40 - 0x3D]; // offset 0x3D, size 0x3
    u8* pField_0x40;       // offset 0x40, size 0x4
    s32 field_0x44;        // offset 0x44, size 0x4
    s32 field_0x48;        // offset 0x48, size 0x4
    s32 field_0x4C;        // offset 0x4C, size 0x4
    u8 field_0x50;         // offset 0x50, size 0x1
    u8 field_0x51;         // offset 0x51, size 0x1
    u8 field_0x52;         // offset 0x52, size 0x1
    u8 pad_53[0x54 - 0x53]; // offset 0x53, size 0x1
    f32 field_0x54;        // offset 0x54, size 0x4
    f32 field_0x58;        // offset 0x58, size 0x4
    s32 field_0x5C;        // offset 0x5C, size 0x4
    u8 pad_60[0x61 - 0x60]; // offset 0x60, size 0x1
    u8 field_0x61;         // offset 0x61, size 0x1
    u8 pad_62[0x64 - 0x62]; // offset 0x62, size 0x2
    s32 field_0x64;        // offset 0x64, size 0x4
    s32 field_0x68;        // offset 0x68, size 0x4
};

/**
 * @brief Unused stub
 */
extern "C" void fn_80337EA0() {}

/**
 * @brief Returns one element of a global float array
 */
extern "C" f32 fn_80337E90() {
    return lbl_804BCE80[0x24];
}

/**
 * @brief Handles a state transition of this object
 *
 * @param pObj Unknown object
 * @param state New state
 * @param event Event that triggered the transition
 */
extern "C" void fn_8033758C(Unk803363D0* pObj, u32 state, int event) {
    if (event == 2) {
        fn_8031B3C0(pObj->pUnk_0x10);
        fn_8031641C(pObj->pUnk_0x08, state);
    }

    if (state == 1 && event == 6) {
        fn_803165D8(pObj->pUnk_0x08);
        fn_803381DC(pObj->pUnk_0x1C);

        if (pObj->field_0x34 == 2) {
            fn_80320EF8(pObj->pUnk_0x18);
        }
    }

    if (state == 4 && event == 3) {
        fn_8032F514(pObj->pUnk_0x04);
        fn_80320EFC(pObj->pUnk_0x18);
    }
}

/**
 * @brief Stores the given fields and creates an audio actor for the object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_803380DC(Unk803363D0* pObj, void* arg0, void* arg1, void* arg2,
                            void* arg3, void* arg4, void* arg5, void* arg6, void* arg7,
                            void* arg8, void* arg9) {
    pObj->pUnk_0x08 = arg2;
    pObj->pUnk_0x04 = arg3;
    pObj->pUnk_0x0C = arg4;
    pObj->pUnk_0x10 = arg5;
    pObj->pUnk_0x14 = arg6;
    pObj->pUnk_0x18 = arg7;
    pObj->pUnk_0x1C = arg8;
    pObj->pUnk_0x20 = arg9;
    pObj->pUnk_0x24 = arg1;
    pObj->pUnk_0x28 = arg0;

    pObj->pSound = new RPBowSoundActor;
}

/**
 * @brief Initializes the lane state of this object
 *
 * @param pThis Unknown object
 */
// TODO(fork): 97.08% registers: retail reloads *(pThis+8) for the 0x44 store, swaps the arg2/arg3 saves (r23/r29) and puts the index in r24, the value pointer in r28.
extern "C" void fn_80337EA4(u8* pThis, u32, u32 arg1, u32 arg3, u32 arg2,
                            u32 arg4, u32, u32 arg6) {
    if (fn_801F93FC(lbl_804BF740) == 0) {
        fn_80347BA8(*(void**)(pThis + 0x24));
    }

    if ((s32)arg4 >= 10) {
        arg4 = 9;
    }

    if (arg6 != 0) {
        *(u32*)(pThis + 0x34) = 0;
        *(u32*)(pThis + 0x38) = -1;
    } else {
        *(u32*)(pThis + 0x34) = 1;
        *(u32*)(pThis + 0x38) = -1;
    }

    *(u32*)(pThis + 0x38) = 0;

    s32 idx = fn_801F93FC(lbl_804BF740);
    u8* pLane = *(u8**)(pThis + 0x14);
    u32 value = *(u32*)(*(u8**)(pThis + 0x24) + idx * 4 + 0xC);

    *(u32*)(pLane + 0x4) = 4;
    *(u32*)(pLane + 0x8) = 0;
    memset(pLane + 0xC, 0, 0x380);

    *(u8*)(pLane + 0x3CA) = arg3;
    *(u32*)(pLane + 0x398) = -1;
    *(u32*)(pLane + 0x394) = -1;
    *(u32*)(pLane + 0x390) = -1;
    *(u32*)(pLane + 0x38C) = -1;
    *(u32*)(pLane + 0x39C) = 10;
    *(u32*)(pLane + 0x3B4) = -1;
    *(u32*)(pLane + 0x3B8) = -1;
    *(u32*)(pLane + 0x3BC) = -1;
    *(u32*)(pLane + 0x3C0) = -1;
    *(u32*)(pLane + 0x3C4) = 10;
    *(u8*)(pLane + 0x3C8) = 0;
    *(u8*)(pLane + 0x3C9) = 0;
    *(u32*)(pLane + 0x3A0) = -1;
    *(u32*)(pLane + 0x3A4) = -1;
    *(u32*)(pLane + 0x3A8) = -1;
    *(u32*)(pLane + 0x3AC) = -1;
    *(u32*)(pLane + 0x3B0) = 10;
    *(u32*)(pLane + 0x3CC) = arg4;
    *(u32*)(pLane + 0x3D8) = 0;
    *(u32*)(pLane + 0x3DC) = value;

    *(u32*)(*(u8**)(pThis + 0x14) + 0x3D8) = fn_801F93FC(lbl_804BF740);
    *(u32*)(*(u8**)(pThis + 0x1C) + 0x294C) = 3;

    fn_80327330(*(void**)(pThis + 0x1C), *(u8**)(pThis + 0x14) + 0x38C);
    ResetPinSetterState(*(void**)(pThis + 0x1C), 0);
    fn_803305D8(*(void**)(pThis + 0x4));
    fn_8032F6DC(*(void**)(pThis + 0x4), *(void**)(pThis + 0x28),
                *(void**)(pThis + 0x14));
    fn_803231A4(*(void**)(pThis + 0x18), *(void**)(pThis + 0x24),
                *(void**)(pThis + 0x20), *(void**)(pThis + 0x1C),
                *(void**)(pThis + 0xC), *(u8*)arg2, lbl_804C62A0);
    fn_8031C078(*(void**)(pThis + 0x10));

    *(u8*)(pThis + 0x3C) = arg1;

    u8* pValues = (u8*)arg2;
    for (s32 i = 0; i < 4; i++) {
        fn_80316B08(*(void**)(pThis + 0x8), i, *pValues);
        pValues++;
    }

    *(u32*)(pThis + 0x40) = arg2;
    *(u32*)(pThis + 0x44) = 3;
    *(u32*)(pThis + 0x48) = 0;
    *(u32*)(pThis + 0x4C) = 0;
    fn_80316C04(*(void**)(pThis + 0x8), 1);

    u8* pObj = *(u8**)(pThis + 0x8);
    *(u8*)(pObj + 0x1F3) = 0;
    *(u32*)(*(u8**)(pObj + 0x4) + 0x44) = 2;
    *(u8*)(pThis + 0x51) = 0;
    *(u8*)(pThis + 0x52) = arg6;
    f32 zero = lbl_804C62A0;
    *(f32*)(pThis + 0x58) = zero;
    *(f32*)(pThis + 0x54) = zero;
    *(u32*)(pThis + 0x68) = 0;
    *(u8*)(*(u8**)(pThis + 0x1C) + 0x1FF3) = 0;
    *(u8*)(pThis + 0x50) = 1;
}

// Declarations for fn_80337204
extern "C" void fn_8031FDC4(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_8031F28C(void* pObj, s32 arg1);
extern "C" void fn_8031EFE4(void* pMtx, void* pObj);
extern "C" s32 fn_80347AC4(void* pObj);
extern "C" u32 fn_80347B0C(void* pObj);
extern "C" void fn_80347C9C(void* pObj, s32 arg);
extern "C" u32 ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
    void* pArchive, const char* pName);
extern "C" void setRemote__13RPSndAudioMgrFUl(void* pMgr, u32 remote);
extern u8 lbl_80392CC0[];
extern u8 spInstance__13RPSndAudioMgr[];

/**
 * @brief Updates the lane state of this object each frame
 *
 * @param pThis Unknown object
 */
extern "C" void fn_80337204(u8* pThis) {
    if (*(s32*)(pThis + 0x38) == 0) {
        u8* pLane = *(u8**)(pThis + 0x14);
        s32 value = *(s32*)(pLane + 0x3CC);

        if (value < 0) {
            value = *(s32*)(pLane + 0x8) * 0xE0;
            value = *(s32*)(pLane + value + 0xDC);
        }

        u8* pMgr = *(u8**)(pThis + 0x10);

        if (*(s32*)(pMgr + 0x328) != 8) {
            *(s32*)(pMgr + 0x328) = 8;
            *(s32*)(pMgr + 0x32C) = -1;
            *(u8*)(pMgr + 0x334) = 0;
        }

        *(s32*)(pMgr + 0x338) = value;

        u8* pAudio = *(u8**)(pThis + 0x4);
        *(u8*)(pAudio + 0x11) = 1;
        *(u8*)(pAudio + 0x22) = 0;

        fn_8031FDC4(*(void**)(pThis + 0xC), 1, 0);

        pLane = *(u8**)(pThis + 0x14);
        value = *(s32*)(pLane + 0x3CC);

        if (value < 0) {
            value = *(s32*)(pLane + 0x8) * 0xE0;
            value = *(s32*)(pLane + value + 0xDC);
        }

        *(s32*)(*(u8**)(pThis + 0x1C) + 0x294C) = value + 3;
        fn_80327330(*(void**)(pThis + 0x1C), *(u8**)(pThis + 0x14) + 0x38C);
        ResetPinSetterState(*(void**)(pThis + 0x1C), 0);
        fn_80347C9C(*(void**)(pThis + 0x24), fn_801F93FC(lbl_804BF740));
        *(s32*)(*(u8**)(pThis + 0xC) + 0x8) = fn_801F93FC(lbl_804BF740);

        u8* pUnk = *(u8**)(pThis + 0x8);
        s32 offset = *(s32*)(pUnk + 0x30);
        s32 idx = fn_801F93FC(lbl_804BF740);
        *(s32*)(offset + 0x78) =
            *(s32*)(*(u8**)(pThis + 0x24) + idx * 4 + 0xC);

        u8* pSnd = spInstance__13RPSndAudioMgr;
        u8* pStr = lbl_80392CC0;

        if (*(u8*)(pSnd + 0x970) != 0 && pStr[0x4B] == 'B' &&
            pStr[0x4C] == 'g' && pStr[0x4D] == 'm') {
        } else {
            (*(void (**)(void*, void*))(*(u8**)pSnd + 0xBC))(pSnd,
                                                             pSnd + 0x92C);
        }
    }

    s32 flag = 0;

    if (fn_80347AC4(*(void**)(pThis + 0x24)) != 0 &&
        *(s32*)(pThis + 0x38) > 10) {
        u32 remote1 = fn_80347B0C(*(void**)(pThis + 0x24));
        u8* pSnd = spInstance__13RPSndAudioMgr;
        u32 id1 = ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
            *(void**)(pSnd + 0x100), (const char*)lbl_80392CC0);

        if ((u32)(id1 + 0x10000) == 0xFFFF) {
            system_halt("@STRING@changeNameToIdRP__13RPSndAudioMgrFPCc", 0xCE,
                        "@STRING@changeNameToIdRP__13RPSndAudioMgrFPCc@0",
                        (const char*)lbl_80392CC0);
        }

        if ((*(s32(**)(void*, void*, u32))(*(u8**)pSnd + 0xB4))(
                pSnd, pSnd + 0x928, id1) != 0) {
            setRemote__13RPSndAudioMgrFUl(pSnd, remote1);
        }

        u32 remote2 = fn_80347B0C(*(void**)(pThis + 0x24));
        pSnd = spInstance__13RPSndAudioMgr;
        u32 id2 = ConvertLabelStringToSoundId__Q34nw4r3snd12SoundArchiveCFPCc(
            *(void**)(pSnd + 0x100), (const char*)lbl_80392CC0 + 0x23);

        if ((u32)(id2 + 0x10000) == 0xFFFF) {
            system_halt("@STRING@changeNameToIdRP__13RPSndAudioMgrFPCc", 0xCE,
                        "@STRING@changeNameToIdRP__13RPSndAudioMgrFPCc@0",
                        (const char*)lbl_80392CC0 + 0x23);
        }

        if ((*(s32(**)(void*, void*, u32))(*(u8**)pSnd + 0xB4))(
                pSnd, pSnd + 0x928, id2) != 0) {
            setRemote__13RPSndAudioMgrFUl(pSnd, remote2);
        }

        flag = 1;
    }

    if (*(s32*)(pThis + 0x38) == 0x258) {
        flag = 1;
    }

    if (flag != 0) {
        *(s32*)(pThis + 0x34) = 2;
        *(s32*)(pThis + 0x38) = -1;

        u8* pAudio = *(u8**)(pThis + 0x4);
        *(u8*)(pAudio + 0x11) = 0;
        *(u8*)(pAudio + 0x22) = 0;
        *(u8*)(pAudio + 0x7) = 0;
        *(u8*)(pAudio + 0x22) = 0;
    }

    fn_8031B3C0(*(void**)(pThis + 0x10));
    fn_8031F28C(*(void**)(pThis + 0xC), 0);

    u8 mtx[0x30];
    fn_8031EFE4(mtx, *(void**)(pThis + 0xC));

    u8* pLane = *(u8**)(pThis + 0x1C);
    *(s32*)(pLane + 0x1EFC) = *(s32*)(mtx + 0x0);
    *(s32*)(pLane + 0x1F00) = *(s32*)(mtx + 0x4);
    *(s32*)(pLane + 0x1F04) = *(s32*)(mtx + 0x8);
    *(s32*)(pLane + 0x1F08) = *(s32*)(mtx + 0xC);
    *(s32*)(pLane + 0x1F0C) = *(s32*)(mtx + 0x10);
    *(s32*)(pLane + 0x1F10) = *(s32*)(mtx + 0x14);
    *(s32*)(pLane + 0x1F14) = *(s32*)(mtx + 0x18);
    *(s32*)(pLane + 0x1F18) = *(s32*)(mtx + 0x1C);
    *(s32*)(pLane + 0x1F1C) = *(s32*)(mtx + 0x20);
    *(s32*)(pLane + 0x1F20) = *(s32*)(mtx + 0x24);
    *(s32*)(pLane + 0x1F24) = *(s32*)(mtx + 0x28);
    *(s32*)(pLane + 0x1F28) = *(s32*)(mtx + 0x2C);
}

// Declarations for fn_8033763C
extern "C" void fn_803363D0(Unk803363D0* pObj);
extern "C" void fn_80335DB0(Unk803363D0* pObj);
extern "C" s32 fn_801F54FC(void* pObj);
extern "C" s32 fn_801F54B8(void* pObj);
extern "C" void fn_8031FCB4(nw4r::math::VEC3* pVec, void* pObj);
extern "C" f32 fn_8031B388(void* pObj);
extern "C" void fn_8031B3F4(void* pObj);
extern "C" void fn_8031663C(void* pObj, void* pArg);
extern "C" void fn_8032F6F8(void* pObj);
extern "C" void fn_8032AE54(void* pObj);
extern "C" void fn_80206AE8(nw4r::math::MTX34* pMtx);
extern "C" void fn_80206A10(nw4r::math::MTX34* pMtx, s32 arg1, u16 arg2);
extern "C" void fn_80206A30(nw4r::math::MTX34* pMtx, s32 arg);
extern "C" void fn_801F9150(void* pLayout, nw4r::math::MTX34* pMtx, s32 arg);
extern "C" void fn_801EE838(void* pObj);
extern "C" void fn_801E746C(void* pObj, u16 arg);
extern "C" void fn_801E7440(void* pObj);
extern "C" void fn_8033A558(void* pLane);
extern "C" void fn_8033FD0C(void* pDraw, s32 count);
extern "C" void fn_8033FE5C(void* pDraw, s32 index, void* pMtx);
extern "C" void fn_80315990(s32 arg);
extern void* lbl_804BF708;
extern const f32 lbl_804C62A4;

/**
 * @brief Advances the bowling play state machine and submits the pin and ball
 * transforms of this frame
 *
 * @param pThis Object of the mode selected in the scene
 * @return Whether the object reached state 8
 */
extern "C" s32 fn_8033763C(Unk803363D0* pThis) {
    *(f32*)((u8*)pThis->pUnk_0x0C + 0x44) = Bowling::gBowlingPhysicsData.field_1C;
    *(f32*)((u8*)pThis->pUnk_0x18 + 0x4E8) = Bowling::gBowlingPhysicsData.field_1C;

    *(s32*)((u8*)pThis->pUnk_0x1C + 0x207C) = fn_80347B0C(pThis->pUnk_0x24);
    *(s32*)((u8*)pThis->pUnk_0x04 + 0x7C) = fn_80347B0C(pThis->pUnk_0x24);

    s32 flag = 0;
    if (fn_801F54FC(*(void**)((u8*)pThis->pUnk_0x28 + 0x6C)) != 0 ||
        fn_801F54B8(*(void**)((u8*)pThis->pUnk_0x28 + 0x6C)) != 0) {
        flag = 1;
    }

    *(u8*)((u8*)pThis->pUnk_0x1C + 0x1FF3) = 0;

    if (flag != 0) {
        switch (pThis->field_0x34) {
        case 0:
            fn_80337204((u8*)pThis);
            break;

        case 1: {
            if (pThis->field_0x38 == 0) {
                u8* pMgr = (u8*)pThis->pUnk_0x10;

                if (*(s32*)(pMgr + 0x328) != 2) {
                    *(s32*)(pMgr + 0x328) = 2;
                    *(s32*)(pMgr + 0x32C) = -1;
                    *(u8*)(pMgr + 0x334) = 0;
                }

                fn_8031FDC4(pThis->pUnk_0x0C, 0, 1);
                *(s32*)((u8*)pThis->pUnk_0x1C + 0x1EF8) = 0;

                u8* pAudio = (u8*)pThis->pUnk_0x04;
                *(u8*)(pAudio + 0xC) = 1;
                *(u8*)(pAudio + 0x22) = 0;

                fn_80347C9C(pThis->pUnk_0x24, fn_801F93FC(lbl_804BF740));
                *(s32*)((u8*)pThis->pUnk_0x0C + 0x8) = fn_801F93FC(lbl_804BF740);

                u8* pUnk = (u8*)pThis->pUnk_0x08;
                s32 offset = *(s32*)(pUnk + 0x30);
                s32 idx = fn_801F93FC(lbl_804BF740);
                *(s32*)((u8*)offset + 0x78) =
                    *(s32*)((u8*)pThis->pUnk_0x24 + idx * 4 + 0xC);

                pThis->field_0x50 = 1;
            }

            if (*(u8*)((u8*)pThis->pUnk_0x04 + 0x22) != 0) {
                *(u8*)((u8*)pThis->pUnk_0x04 + 0xC) = 0;
                *(u8*)((u8*)pThis->pUnk_0x04 + 0x22) = 0;
                pThis->field_0x34 = 1;
                pThis->field_0x38 = -1;
            }

            fn_8031B3C0(pThis->pUnk_0x10);
            fn_8031F28C(pThis->pUnk_0x0C, 0);

            Bowling::LaneContext* pLane = (Bowling::LaneContext*)pThis->pUnk_0x1C;
            nw4r::math::MTX34 mtx;
            fn_8031EFE4(&mtx, pThis->pUnk_0x0C);
            pLane->throwContext.ballMtx = mtx;
            break;
        }

        case 2:
            fn_803363D0(pThis);
            break;

        case 3: {
            if (pThis->field_0x38 == 0) {
                *(u8*)((u8*)pThis->pUnk_0x04 + 0x8) = 1;
                *(u8*)((u8*)pThis->pUnk_0x04 + 0x22) = 0;
                pThis->field_0x64 = 0;
                RPSndAudioMgr::instance()->startSystemSe(0x87u);
            }

            if (pThis->field_0x38 > 0x41) {
                if (fn_80347AC4(pThis->pUnk_0x24) != 0) {
                    *(u8*)((u8*)pThis->pUnk_0x04 + 0x8) = 0;
                    *(u8*)((u8*)pThis->pUnk_0x04 + 0x22) = 0;

                    if (pThis->field_0x64 == 0) {
                        RPSndAudioMgr::instance()->startSystemSe(0x88u);
                        pThis->field_0x64++;
                    }
                }

                if (*(u8*)((u8*)pThis->pUnk_0x04 + 0x22) != 0) {
                    pThis->field_0x34 = 2;
                    pThis->field_0x38 = -1;
                    *(u8*)((u8*)pThis->pUnk_0x04 + 0x8) = 0;
                    *(u8*)((u8*)pThis->pUnk_0x04 + 0x22) = 0;
                }
            }

            fn_8031B3C0(pThis->pUnk_0x10);
            fn_8031F28C(pThis->pUnk_0x0C, 0);
            break;
        }

        case 4:
            fn_80335DB0(pThis);
            break;

        case 5: {
            if (pThis->field_0x38 == 0) {
                fn_8032AE54(pThis->pUnk_0x14);

                if (pThis->field_0x52 != 0) {
                    nw4r::math::MTX34 mtx;
                    fn_80206AE8(&mtx);
                    fn_80206A10(&mtx, 0, *(u16*)((u8*)pThis->pUnk_0x14 + 0xD8));
                    fn_801F9150(lbl_804BF740, &mtx, fn_801F93FC(lbl_804BF740));
                    fn_801EE838(pThis->pUnk_0x28);
                    fn_80206A30(&mtx, -1);
                } else if (lbl_804BF708 != NULL) {
                    fn_801E746C(lbl_804BF708,
                                (u16)(s32) * (f32*)((u8*)pThis->pUnk_0x14 + 0x3E0));
                    fn_801E7440(lbl_804BF708);
                }
            }
            break;
        }

        case 6: {
            if (pThis->field_0x38 == 0) {
                *(u8*)((u8*)pThis->pUnk_0x04 + 0xF) = 1;
                *(u8*)((u8*)pThis->pUnk_0x04 + 0x22) = 0;
                fn_80347C9C(pThis->pUnk_0x24, 0);
            }

            s32 flag2 = 0;
            if (fn_80347AC4(pThis->pUnk_0x24) != 0 && pThis->field_0x38 > 0x78) {
                flag2 = 1;
            }

            if (flag2 != 0) {
                *(u8*)((u8*)pThis->pUnk_0x04 + 0xF) = 0;
                *(u8*)((u8*)pThis->pUnk_0x04 + 0x22) = 0;
                pThis->field_0x34 = 8;
                pThis->field_0x38 = -1;
            }
            break;
        }

        case 7: {
            if (pThis->field_0x38 == 0) {
                *(u8*)((u8*)pThis->pUnk_0x04 + 0x1D) = 1;
                *(u8*)((u8*)pThis->pUnk_0x04 + 0x22) = 0;
            } else if (*(u8*)((u8*)pThis->pUnk_0x04 + 0x22) != 0) {
                *(u8*)((u8*)pThis->pUnk_0x04 + 0x1D) = 0;
                *(u8*)((u8*)pThis->pUnk_0x04 + 0x22) = 0;
                pThis->field_0x34 = 6;
                pThis->field_0x38 = -1;
            }
            break;
        }
        }

        pThis->field_0x38++;
    } else {
        fn_8031B3C0(pThis->pUnk_0x10);
        fn_8031F28C(pThis->pUnk_0x0C, 0);
    }

    if (pThis->field_0x34 <= 5) {
        (*(void (**)(void*, s32))(*(u8**)pThis->pSound + 0x4C))(pThis->pSound, 0x3B);
    }

    fn_80315990(pThis->field_0x34 == 6 || pThis->field_0x34 == 7);
    fn_8033A558(pThis->pUnk_0x1C);

    Bowling::LaneContext* pLane = (Bowling::LaneContext*)pThis->pUnk_0x1C;
    Unk803CA7C0* pDraw = (Unk803CA7C0*)*(void**)((u8*)pThis->pUnk_0x08 + 0x10);

    s32 count = 0;
    for (s32 i = 0; i < 100; i++) {
        bool active = false;
        if (i < pLane->pinCount) {
            active = pLane->pPinManager->pPinBodies[i]->isActive != 0;
        }

        if (!active) {
            continue;
        }

        nw4r::math::MTX34 mtx;
        if (i < pLane->pinCount) {
            Bowling::PinPhysicsBody* pPin = pLane->pPinManager->pPinBodies[i];
            mtx = nw4r::math::MTX34(
                pPin->basisX.x, pPin->basisY.x, pPin->basisZ.x, pPin->position.x,
                pPin->basisX.y, pPin->basisY.y, pPin->basisZ.y, pPin->position.y,
                pPin->basisX.z, pPin->basisY.z, pPin->basisZ.z, pPin->position.z);
        } else {
            PSMTXIdentity(mtx);
        }

        pLane->VF_0x14();
        fn_8033FE5C(pDraw, count, &mtx);
        count++;
    }
    fn_8033FD0C(pDraw, count);

    Bowling::RPBowActiveBall* pBall =
        (Bowling::RPBowActiveBall*)*(void**)((u8*)pThis->pUnk_0x08 + 0x30);
    nw4r::math::MTX34 ballMtx = pLane->throwContext.ballMtx;
    pBall->mtx = ballMtx;
    pBall->field_0x74 = Bowling::gBowlingPhysicsData.field_110;

    pBall->alpha = fn_8031B388(pThis->pUnk_0x10);

    nw4r::math::VEC3 vec;
    fn_8031FCB4(&vec, pThis->pUnk_0x0C);
    u8* pMgr = (u8*)pThis->pUnk_0x10;
    *(f32*)(pMgr + 0x17C) = vec.x;
    *(f32*)(pMgr + 0x180) = vec.y;
    *(f32*)(pMgr + 0x184) = vec.z;
    *(f32*)(pMgr + 0x188) = pLane->throwContext.ballMtx._03;
    *(f32*)(pMgr + 0x18C) = pLane->throwContext.ballMtx._13;
    *(f32*)(pMgr + 0x190) = pLane->throwContext.ballMtx._23;
    fn_8031B3F4(pMgr);

    f32 scale = lbl_804C62A4 * lbl_804BCE80[5];
    *(f32*)((u8*)*(void**)((u8*)pThis->pUnk_0x08 + 0x4) + 0x4C) = scale;

    fn_8031663C(pThis->pUnk_0x08, *(void**)((u8*)pThis->pUnk_0x10 + 0x178));
    fn_8032F6F8(pThis->pUnk_0x04);

    return pThis->field_0x34 == 8;
}

// Declarations for fn_803363D0
/**
 * @brief Interface of the object at offset 0x14 of Unk803363D0
 * TODO(fork): placeholder; only the two virtual slots this unit calls are declared.
 */
class IRPBowLane {
public:
    virtual ~IRPBowLane(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
    virtual s32 VF_0x10();  // at 0x10
    virtual void VF_0x14(); // at 0x14
    virtual s32 VF_0x18();  // at 0x18
};
extern "C" void fn_8032212C(void* pObj);
extern "C" u8 fn_80322114(void* pObj);
extern "C" void fn_80322B68(void* pObj, f32 f1, s32 arg, f32 f2);
extern "C" void fn_801EE518(void* pObj, s32 arg);
extern "C" void fn_80324994(void* pPinStatus, void* pLane);
extern "C" s32 fn_80324B10(void* pLane);
extern "C" f32 fn_80347A80(void* pObj);
extern "C" s32 fn_803479A8(void* pObj);
extern "C" s32 fn_80347898(void* pObj);
extern "C" s32 fn_80347808(void* pObj);
extern "C" s32 fn_803477C0(void* pObj);
extern "C" s32 fn_80347778(void* pObj);
extern "C" s32 fn_803478E0(void* pObj);
extern "C" s32 fn_80347A38(void* pObj);
extern "C" void fn_801F5524(void* pObj, s32 arg1, s32 arg2);
extern const f32 lbl_804C62A4;
extern const f32 lbl_804C62A8;
extern const f32 lbl_804C62AC;
extern const f32 lbl_804C62B0;
extern const f32 lbl_804C62B4;
extern void* lbl_804BF708;

/**
 * @brief Runs one frame of the bowling lane gameplay
 *
 * @param pThis Object of the mode selected in the scene
 */
extern "C" void fn_803363D0(Unk803363D0* pThis) {
    if (pThis->field_0x38 == 0) {
        u8* pMgr = (u8*)pThis->pUnk_0x10;

        if (*(s32*)(pMgr + 0x328) != 3) {
            *(s32*)(pMgr + 0x328) = 3;
            *(s32*)(pMgr + 0x32C) = -1;
            *(u8*)(pMgr + 0x334) = 0;
        }

        fn_803231A4(pThis->pUnk_0x18, pThis->pUnk_0x24, pThis->pUnk_0x20,
                    pThis->pUnk_0x1C, pThis->pUnk_0x0C,
                    pThis->pField_0x40[fn_801F93FC(lbl_804BF740)],
                    lbl_804C62A0);

        u8* pObj18 = (u8*)pThis->pUnk_0x18;
        f32 f1 = pThis->field_0x58;
        f32 f0 = pThis->field_0x54;
        *(f32*)(pObj18 + 0x4F0) = f0;
        *(f32*)(pObj18 + 0x4EC) = f1;

        fn_8031FDC4(pThis->pUnk_0x0C, 1, 0);

        u8* pLane14 = (u8*)pThis->pUnk_0x14;
        s32 value = *(s32*)(pLane14 + 0x3CC);
        if (value < 0) {
            value = *(s32*)(pLane14 + *(s32*)(pLane14 + 0x8) * 0xE0 + 0xDC);
        }

        u8* pLaneCtx = (u8*)pThis->pUnk_0x1C;
        *(s32*)(pLaneCtx + 0x294C) = value + 3;

        fn_80327330(pLaneCtx, pLane14 + 0x38C);
        ResetPinSetterState(pLaneCtx, 0);

        *(s32*)(pLaneCtx + 0x1EC4) = 0;
        *(s32*)(pLaneCtx + 0x1EC0) = 0;
        *(u8*)(pLaneCtx + 0x29D8) = 1;

        fn_80347C9C(pThis->pUnk_0x24, fn_801F93FC(lbl_804BF740));
        pThis->field_0x5C = 0;

        if (pThis->field_0x50 != 0) {
            *(u8*)((u8*)pThis->pUnk_0x04 + 0x1C) = 1;
            *(u8*)((u8*)pThis->pUnk_0x04 + 0x22) = 0;
            *(u8*)((u8*)pThis->pUnk_0x24 + 0x8) = 0;
        } else {
            *(u8*)((u8*)pThis->pUnk_0x04 + 0xD) = 1;
            *(u8*)((u8*)pThis->pUnk_0x04 + 0x22) = 0;
            RPSndAudioMgr::instance()->startStream(0x42);
            RPSndAudioMgr::instance()->getWaveSoundHandle()->Stop(0x19);

            *(u8*)(pLaneCtx + 0x2951) = 0;
            *(u8*)(pLaneCtx + 0x2950) = 0;
            *(s32*)(pMgr + 0x234) = 0;
            pThis->field_0x30 = 0;
            *(s32*)(pLaneCtx + 0x2938) = 0;
            *(s32*)(pLaneCtx + 0x293C) = 0;
            *(s32*)(pLaneCtx + 0x2940) = 0;
            *(s32*)(pLaneCtx + 0x2944) = 0;
            *(s32*)(pLaneCtx + 0x2948) = 0xA;
        }
    } else if (pThis->field_0x50 != 0 &&
               *(u8*)((u8*)pThis->pUnk_0x04 + 0x22) != 0) {
        *(u8*)((u8*)pThis->pUnk_0x04 + 0x1C) = 0;
        *(u8*)((u8*)pThis->pUnk_0x04 + 0x22) = 0;
        *(u8*)((u8*)pThis->pUnk_0x04 + 0xD) = 1;
        *(u8*)((u8*)pThis->pUnk_0x04 + 0x22) = 0;
        *(u8*)((u8*)pThis->pUnk_0x24 + 0x8) = 1;
        pThis->field_0x50 = 0;
        RPSndAudioMgr::instance()->getWaveSoundHandle()->Stop(0x19);
    }

    u8* pObj18 = (u8*)pThis->pUnk_0x18;
    u8* pObj04 = (u8*)pThis->pUnk_0x04;
    u8* pObj0C = (u8*)pThis->pUnk_0x0C;
    u8* pMgr = (u8*)pThis->pUnk_0x10;
    u8* pLaneCtx = (u8*)pThis->pUnk_0x1C;

    fn_80322B68(pObj18, lbl_804C62A4 * lbl_804BCE80[5], 1, lbl_804C62A8);

    pThis->field_0x54 = *(f32*)(pObj18 + 0x4F0);
    pThis->field_0x58 = *(f32*)(pObj18 + 0x4EC);
    *(f32*)(pObj0C + 0x48) = *(f32*)(pObj18 + 0x4EC);
    *(f32*)(pMgr + 0x19C) = *(f32*)(pObj18 + 0x4EC);
    *(f32*)(pObj0C + 0x4C) = *(f32*)(pObj18 + 0x4F0);
    *(f32*)(pMgr + 0x198) = *(f32*)(pObj18 + 0x4F0);
    *(u8*)(pMgr + 0x1A8) = *(u8*)(pObj18 + 0x50C);
    *(u8*)(pObj04 + 0x2C) = *(u8*)(pObj18 + 0x50C);

    if (pThis->field_0x50 == 0) {
        *(u8*)(pObj04 + 0xD) = (*(u8*)(pObj18 + 0x50C) == 0);
        *(u8*)(pObj04 + 0x22) = 0;
    }

    if (fn_8031B3C0(pMgr) > lbl_804C62AC || pThis->field_0x38 >= 0xA) {
        fn_8031F28C(pObj0C, 0);
    }

    fn_8032212C(pObj18);

    if (*(u8*)(pObj18 + 0x4F8) != 0) {
        if (*(s32*)(pMgr + 0x328) != 4) {
            *(s32*)(pMgr + 0x328) = 4;
            *(s32*)(pMgr + 0x32C) = -1;
            *(u8*)(pMgr + 0x334) = 0;
        }

        *(u8*)(pObj04 + 0x21) = 0;
        *(u8*)(pObj04 + 0x25) = 0;
        *(u8*)(pObj04 + 0x22) = 0;
        fn_801EE518(pThis->pUnk_0x28, 0);
    } else if (pThis->field_0x50 == 0) {
        *(u8*)(pObj04 + 0x21) = 1;
        *(u8*)(pObj04 + 0x25) = (*(s32*)(pObj18 + 0x4F4) == 1);
        *(u8*)(pObj04 + 0x22) = 0;
    }

    if (*(u8*)(pObj18 + 0x4F9) != 0) {
        *(u8*)(pObj04 + 0x3) = 0;
        *(u8*)(pObj04 + 0x22) = 0;
        *(u8*)(pObj04 + 0x2) = 0;
        *(u8*)(pObj04 + 0x22) = 0;

        if (*(u8*)(pObj18 + 0x4FA) != 0) {
            if (*(s32*)(pMgr + 0x328) != 5) {
                *(s32*)(pMgr + 0x328) = 5;
                *(s32*)(pMgr + 0x32C) = -1;
                *(u8*)(pMgr + 0x334) = 0;
            }

            *(u8*)(pMgr + 0x348) = 0;
            pThis->field_0x34 = 3;
            pThis->field_0x38 = -1;
            fn_801EE518(pThis->pUnk_0x28, 1);
        } else {
            u8* pLane14 = (u8*)pThis->pUnk_0x14;
            s32 value = *(s32*)(pLane14 + 0x3CC);
            if (value < 0) {
                value = *(s32*)(pLane14 + *(s32*)(pLane14 + 0x8) * 0xE0 + 0xDC);
            }

            *(f32*)(pMgr + 0x194) = lbl_804C62B0;
            *(s32*)(pMgr + 0x1A0) = value;
        }

        *(u8*)(pObj04 + 0xD) = 0;
        *(u8*)(pObj04 + 0x22) = 0;
    }

    u8* pTraj = (u8*) * (void**)((u8*)pThis->pUnk_0x08 + 0xC);

    if (pThis->field_0x38 == 0) {
        ((Bowling::RPBowTrajectoryGuide*)pTraj)->Reset();
    }

    *(f32*)(pTraj + 0x54) = *(f32*)(pObj18 + 0x4F0);
    *(f32*)(pTraj + 0x58) = *(f32*)(pObj18 + 0x4EC);
    *(s32*)(pTraj + 0x4C) = (*(s32*)(pObj18 + 0x4F4) == 1);
    *(u8*)(pTraj + 0x5C) = *(u8*)(pObj18 + 0x50C);
    *(f32*)(pTraj + 0x64) = lbl_804C62A0;
    *(f32*)(pTraj + 0x68) = lbl_804C62A4 * lbl_804BCE80[5];
    *(u8*)(pTraj + 0x50) =
        (*(u8*)(pObj18 + 0x4F8) == 0 && pThis->field_0x50 == 0);

    if (*(u8*)(pObj18 + 0x4F9) != 0) {
        *(u8*)(pObj04 + 0x6) = 0;
        *(u8*)(pObj04 + 0x22) = 0;
    } else {
        pThis->field_0x5C++;
        u8 anm = fn_80322114(pObj18);
        *(u8*)(pObj04 + 0x2F) = anm;

        if ((s32)fn_80347A80(pThis->pUnk_0x24) == 0) {
            if (*(u8*)(pObj18 + 0x50C) != 0) {
                pThis->field_0x5C = 0;
            }

            if (pThis->field_0x5C > 0x28 && *(u8*)(pObj18 + 0x4F8) == 0 &&
                pThis->field_0x50 == 0) {
                *(u8*)(pObj04 + 0x6) = 1;
                *(u8*)(pObj04 + 0x22) = 0;
            } else {
                *(u8*)(pObj04 + 0x6) = 0;
                *(u8*)(pObj04 + 0x22) = 0;
            }
        } else if (*(u8*)(pObj04 + 0x6) == 0) {
            bool flag =
                fn_80347A80(pThis->pUnk_0x24) > lbl_804C62B4 ||
                fn_803479A8(pThis->pUnk_0x24) != 0 ||
                fn_80347898(pThis->pUnk_0x24) != 0 ||
                fn_80347808(pThis->pUnk_0x24) != 0 ||
                fn_803477C0(pThis->pUnk_0x24) != 0 ||
                fn_80347778(pThis->pUnk_0x24) != 0 ||
                fn_803478E0(pThis->pUnk_0x24) != 0 ||
                fn_80347A38(pThis->pUnk_0x24) != 0;

            if (flag) {
                pThis->field_0x5C = 0;
            }

            if (pThis->field_0x5C == 0x12C) {
                *(u8*)(pObj04 + 0x6) = 1;
                *(u8*)(pObj04 + 0x22) = 0;
            }
        } else if (pThis->field_0x5C > 0x186) {
            bool flag =
                fn_80347A80(pThis->pUnk_0x24) > lbl_804C62B4 ||
                fn_803479A8(pThis->pUnk_0x24) != 0 ||
                fn_80347898(pThis->pUnk_0x24) != 0 ||
                fn_80347808(pThis->pUnk_0x24) != 0 ||
                fn_803477C0(pThis->pUnk_0x24) != 0 ||
                fn_80347778(pThis->pUnk_0x24) != 0 ||
                fn_803478E0(pThis->pUnk_0x24) != 0 ||
                fn_80347A38(pThis->pUnk_0x24) != 0;

            if (flag) {
                *(u8*)(pObj04 + 0x6) = 0;
                *(u8*)(pObj04 + 0x22) = 0;
                pThis->field_0x5C = 0;
            }
        }
    }

    s32 flag2 = 0;
    if (*(u8*)(pLaneCtx + 0x1FF0) != 0) {
        flag2 = 1;
        fn_801EE518(pThis->pUnk_0x28, 1);
    }

    if (pThis->field_0x30 == 0 &&
        (*(u8*)(pLaneCtx + 0x1FF1) != 0 || *(u8*)(pLaneCtx + 0x1FA1) != 0 ||
         *(s32*)(pLaneCtx + 0x1FFC) != 0)) {
        RPSndAudioMgr::instance()->getStreamHandle()->Stop(5);
        pThis->field_0x30 = 1;
    }

    if (fn_80324B10(pLaneCtx) == 0 && *(u8*)(pLaneCtx + 0x2950) == 0 &&
        flag2 == 0) {
        // nothing to do
    } else {
        fn_801EE518(pThis->pUnk_0x28, 1);

        if (pThis->field_0x30 == 0) {
            RPSndAudioMgr::instance()->getStreamHandle()->Stop(5);
        }

        *(u8*)(pObj04 + 0xD) = 0;
        *(u8*)(pObj04 + 0x22) = 0;

        Bowling::PinStatus status;
        fn_80324994(&status, pLaneCtx);

        u8* pLane14 = (u8*)pThis->pUnk_0x14;
        s32 idx = *(s32*)(pLane14 + 0x8);
        u8* pEntry = pLane14 + idx * 0xE0;

        if (*(u8*)(pLane14 + 0x3CA) != 0) {
            status.pinBits[3] = 0;
            status.pinBits[2] = 0;
            status.pinBits[1] = 0;
            status.pinBits[0] = 0;
        }

        u8* pArray = pEntry + 0xC;
        s32 n = *(s32*)pArray;

        u8* pDst = pArray + n * 0x14;
        *(u32*)(pDst + 4) = status.pinBits[0];
        *(u32*)(pDst + 8) = status.pinBits[1];
        *(u32*)(pDst + 0xC) = status.pinBits[2];
        *(u32*)(pDst + 0x10) = status.pinBits[3];
        *(u32*)(pDst + 0x14) = status.pinCount;
        *(s32*)pArray = n + 1;

        *(u32*)(pLane14 + 0x3A0) = status.pinBits[0];
        *(u32*)(pLane14 + 0x3A4) = status.pinBits[1];
        *(u32*)(pLane14 + 0x3A8) = status.pinBits[2];
        *(u32*)(pLane14 + 0x3AC) = status.pinBits[3];
        *(u32*)(pLane14 + 0x3B0) = status.pinCount;
        *(u32*)(pLane14 + 0x38C) = status.pinBits[0];
        *(u32*)(pLane14 + 0x390) = status.pinBits[1];
        *(u32*)(pLane14 + 0x394) = status.pinBits[2];
        *(u32*)(pLane14 + 0x398) = status.pinBits[3];
        *(u32*)(pLane14 + 0x39C) = status.pinCount;
        *(u8*)(pLane14 + 0x3D0) = 0;
        *(u8*)(pLane14 + 0x3D1) = 0;

        if (status.GetStandingPinCount() == 0) {
            *(u8*)(pLane14 + 0x3D0) = 1;
        }

        s32 fallen = status.pinCount - status.GetStandingPinCount();
        *(s32*)(pLane14 + 0x3D4) = fallen;
        *(s32*)(pEntry + 0xCC) += fallen;

        if (*(u8*)(pLane14 + 0x3D0) != 0) {
            *(s32*)(pEntry + 0xCC) += fallen;
        }

        *(u8*)(pEntry + 0xC + n + 0xD3) = *(u8*)(pLane14 + 0x3D0);
        *(u8*)(pLane14 + 0x3C9) = 0;
        *(u8*)(pLane14 + 0x3C8) = 0;

        if (n == 0xA) {
            *(s32*)(pLane14 + 0x398) = -1;
            *(s32*)(pLane14 + 0x394) = -1;
            *(s32*)(pLane14 + 0x390) = -1;
            *(s32*)(pLane14 + 0x38C) = -1;
            *(s32*)(pLane14 + 0x39C) = 0xA;
            *(s32*)(pLane14 + 0x3B4) = -1;
            *(s32*)(pLane14 + 0x3B8) = -1;
            *(s32*)(pLane14 + 0x3BC) = -1;
            *(s32*)(pLane14 + 0x3C0) = -1;
            *(s32*)(pLane14 + 0x3C4) = 0xA;
            *(u8*)(pLane14 + 0x3C9) = 0;
            *(u8*)(pLane14 + 0x3C8) = 1;
            *(s32*)(pLane14 + 0x8) = *(s32*)(pLane14 + 0x8) + 1;
        } else {
            *(s32*)(pLane14 + 0xD0) = *(s32*)(pLane14 + 0xD0) + 1;
            *(u8*)(pLane14 + 0x3C9) = 1;

            s32 sum = 0;
            s32 count = *(s32*)(pLane14 + 0xD0) + 4;
            for (s32 i = 1; i <= count; i++) {
                sum += i;
            }

            *(s32*)(pLane14 + 0x398) = -1;
            *(s32*)(pLane14 + 0x394) = -1;
            *(s32*)(pLane14 + 0x390) = -1;
            *(s32*)(pLane14 + 0x38C) = -1;
            *(s32*)(pLane14 + 0x39C) = sum;
        }

        *(s32*)(pLane14 + 0x3B4) = *(s32*)(pLane14 + 0x38C);
        *(s32*)(pLane14 + 0x3B8) = *(s32*)(pLane14 + 0x390);
        *(s32*)(pLane14 + 0x3BC) = *(s32*)(pLane14 + 0x394);
        *(s32*)(pLane14 + 0x3C0) = *(s32*)(pLane14 + 0x398);
        *(s32*)(pLane14 + 0x3C4) = *(s32*)(pLane14 + 0x39C);

        Bowling::PinStatus status2;
        fn_80324994(&status2, pLaneCtx);
        *(u32*)(pLaneCtx + 0x2938) = status2.pinBits[0];
        *(u32*)(pLaneCtx + 0x293C) = status2.pinBits[1];
        *(u32*)(pLaneCtx + 0x2940) = status2.pinBits[2];
        *(u32*)(pLaneCtx + 0x2944) = status2.pinBits[3];
        *(u32*)(pLaneCtx + 0x2948) = status2.pinCount;

        s32 flag3 = 0;
        if (*(u8*)(pLaneCtx + 0x2950) == 0) {
            flag3 = 1;
        } else if (((IRPBowLane*)pThis->pUnk_0x14)->VF_0x18() == 0) {
            flag3 = flag2 != 0;
        }

        *(u8*)(pThis + 0x61) = flag3;
        pThis->field_0x34 = 4;
        pThis->field_0x38 = -1;
        pThis->field_0x51 = 0;

        if (((IRPBowLane*)pThis->pUnk_0x14)->VF_0x10() != 0) {
            *(u8*)(pThis + 0x61) = 0;
            pThis->field_0x51 = 1;
        }

        if (pThis->field_0x51 != 0) {
            fn_801F5524(*(void**)((u8*)pThis->pUnk_0x28 + 0x6C), 1, 1);
        }

        pThis->field_0x58 = lbl_804C62A0;
        pThis->field_0x54 = lbl_804C62A0;
    }

    if (*(s32*)(pLaneCtx + 0x1FFC) != 0 && *(s32*)(pMgr + 0x234) == 0) {
        *(s32*)(pMgr + 0x234) = 1;
    }
}
