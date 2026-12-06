#include <Pack/RPSports/RPBowScene/bowling.h>

// Declarations of functions defined in other units
extern "C" void __ct__Q23EGG8DisposerFv(void* pObj);
extern "C" void __ct__17RPSndMoveValueF32Fv(void* pObj);
extern "C" void List_Append__Q24nw4r2utFPQ34nw4r2ut4ListPv(void* pList,
                                                           void* pObj);
extern "C" void __construct_array(void* pArray, void* pCtor, void* pDtor,
                                  u32 elemSize, u32 count);
extern "C" void __ct__Q34nw4r3snd11SoundHandleFv(void* pHandle);
extern "C" void __dt__Q34nw4r3snd11SoundHandleFv(void* pHandle);
extern "C" void fn_8031641C(void* pObj, u32 arg);
extern "C" void fn_803165D8(void* pObj);
extern "C" void fn_8031B3C0(void* pObj);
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
extern u8 __vt__19RPSndAudioActorBase[];
extern u8 sActorList__19RPSndAudioActorBase[];
extern u8 lbl_803C3FF8[];
extern u8 lbl_803CA588[];
extern void* lbl_804BF740;
extern f32 lbl_804C62A0;

/**
 * @brief Object operated on by this unit
 */
struct Unk803363D0 {
    // total size: 0x38
    u8 pad_00[0x4];         // offset 0x0, size 0x4
    void* pUnk_0x04;        // offset 0x4, size 0x4
    void* pUnk_0x08;        // offset 0x8, size 0x4
    u8 pad_0C[0x4];         // offset 0xC, size 0x4
    void* pUnk_0x10;        // offset 0x10, size 0x4
    u8 pad_14[0x4];         // offset 0x14, size 0x4
    void* pUnk_0x18;        // offset 0x18, size 0x4
    void* pUnk_0x1C;        // offset 0x1C, size 0x4
    u8 pad_20[0x34 - 0x20]; // offset 0x20, size 0x14
    s32 field_0x34;         // offset 0x34, size 0x4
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
 * @param pThis Unknown object
 */
extern "C" void fn_803380DC(u8* pThis, u32 arg0, u32 arg1, u32 arg2,
                            u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7,
                            u32 arg8, u32 arg9) {
    *(u32*)(pThis + 0x8) = arg2;
    *(u32*)(pThis + 0x4) = arg3;
    *(u32*)(pThis + 0xC) = arg4;
    *(u32*)(pThis + 0x10) = arg5;
    *(u32*)(pThis + 0x14) = arg6;
    *(u32*)(pThis + 0x18) = arg7;
    *(u32*)(pThis + 0x1C) = arg8;
    *(u32*)(pThis + 0x20) = arg9;
    *(u32*)(pThis + 0x24) = arg1;
    *(u32*)(pThis + 0x28) = arg0;

    u8* pObj = (u8*)::operator new(0x6C);
    if (pObj != NULL) {
        __ct__Q23EGG8DisposerFv(pObj);
        *(void**)pObj = __vt__19RPSndAudioActorBase;
        __ct__17RPSndMoveValueF32Fv(pObj + 0x20);
        *(u8*)(pObj + 0x10) = 0;
        *(u32*)(pObj + 0x14) = 1;
        List_Append__Q24nw4r2utFPQ34nw4r2ut4ListPv(
            sActorList__19RPSndAudioActorBase, pObj);
        *(void**)(pObj + 0x3C) = lbl_803C3FF8;
        __construct_array(pObj + 0x48,
                          (void*)__ct__Q34nw4r3snd11SoundHandleFv,
                          (void*)__dt__Q34nw4r3snd11SoundHandleFv, 4, 8);
        *(u32*)(pObj + 0x40) = 8;
        *(u32*)(pObj + 0x44) = 8;
        *(void**)pObj = lbl_803CA588;
        *(void**)(pObj + 0x3C) = lbl_803CA588 + 0x24;
    }
    *(void**)(pThis + 0x2C) = pObj;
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
