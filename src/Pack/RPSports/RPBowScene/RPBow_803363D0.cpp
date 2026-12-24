#include <Pack/RPSports/RPBowScene/RPBowSound.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPAudio.h>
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
// TODO(fork): 99.93% registers: the 0x44 store reloads *(pThis+8) like retail and the pin loop
// indexes arg2 instead of walking a pointer, which is all retail shows. What is left is one pair
// of callee-saved copies: retail saves r6 to r29 and r7 to r23, this listing the other way round.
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
                *(void**)(pThis + 0xC), *(u8*)arg2, 0.0f);
    fn_8031C078(*(void**)(pThis + 0x10));

    *(u8*)(pThis + 0x3C) = arg1;

    for (s32 i = 0; i < 4; i++) {
        fn_80316B08(*(void**)(pThis + 0x8), i, *(u8*)(arg2 + i));
    }

    *(u32*)(pThis + 0x40) = arg2;
    *(u32*)(pThis + 0x44) = 3;
    *(u32*)(pThis + 0x48) = 0;
    *(u32*)(pThis + 0x4C) = 0;
    fn_80316C04(*(void**)(pThis + 0x8), 1);

    *(u8*)(*(u8**)(pThis + 0x8) + 0x1F3) = 0;
    *(u32*)(*(u8**)(*(u8**)(pThis + 0x8) + 0x4) + 0x44) = 2;
    *(u8*)(pThis + 0x51) = 0;
    *(u8*)(pThis + 0x52) = arg6;
    f32 zero = 0.0f;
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
namespace Bowling {
void fn_80327330(LaneContext* pLane, PinStatus* pStatus);
void ResetPinSetterState(LaneContext* pLane, u8 state);
} // namespace Bowling

/**
 * @brief Updates the lane state of this object each frame
 *
 * @param pThis Unknown object
 */
// TODO(fork): 99.96% registers: the first block's table-offset local takes r27
// where retail has r28; the sound calls and the string pool match.
extern "C" void fn_80337204(u8* pThis) {
    if (*(s32*)(pThis + 0x38) == 0) {
        u8* pLane = *(u8**)(pThis + 0x14);
        u8* pMgr;
        s32 value = *(s32*)(pLane + 0x3CC);

        value = value >= 0 ? value
                          : *(s32*)(pLane + *(s32*)(pLane + 0x8) * 0xE0 + 0xDC);

        pMgr = *(u8**)(pThis + 0x10);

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

        value = value >= 0 ? value
                          : *(s32*)(pLane + *(s32*)(pLane + 0x8) * 0xE0 + 0xDC);

        *(s32*)(*(u8**)(pThis + 0x1C) + 0x294C) = value + 3;
        Bowling::fn_80327330((Bowling::LaneContext*)*(void**)(pThis + 0x1C),
                             (Bowling::PinStatus*)(*(u8**)(pThis + 0x14) +
                                                   0x38C));
        Bowling::ResetPinSetterState((Bowling::LaneContext*)*(void**)(pThis + 0x1C),
                                     0);
        fn_80347C9C(*(void**)(pThis + 0x24), fn_801F93FC(lbl_804BF740));
        *(s32*)(*(u8**)(pThis + 0xC) + 0x8) = fn_801F93FC(lbl_804BF740);

        u8* pUnk = *(u8**)(pThis + 0x8);
        s32 offset = *(s32*)(pUnk + 0x30);
        s32 idx = fn_801F93FC(lbl_804BF740);
        *(s32*)(offset + 0x78) =
            *(s32*)(*(u8**)(pThis + 0x24) + idx * 4 + 0xC);

        RPSndAudioMgr* pSnd = RPSndAudioMgr::instance();

        const char* pName = "FANFARE_Training_Nagitaoshi";

        pSnd->startWaveSound(pName);
    }

    s32 flag = 0;

    if (fn_80347AC4(*(void**)(pThis + 0x24)) != 0 &&
        *(s32*)(pThis + 0x38) > 10) {
        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            "SE_TR_Common_Sports_DemoSkipButton",
            fn_80347B0C(*(void**)(pThis + 0x24)));

        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            "SE_TR_Common_Sports_DemoSkipButton_TVSP",
            fn_80347B0C(*(void**)(pThis + 0x24)));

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
        pAudio = *(u8**)(pThis + 0x4);
        *(u8*)(pAudio + 0x7) = 0;
        *(u8*)(pAudio + 0x22) = 0;
    }

    fn_8031B3C0(*(void**)(pThis + 0x10));
    fn_8031F28C(*(void**)(pThis + 0xC), 0);

    nw4r::math::MTX34 mtx;
    fn_8031EFE4(&mtx, *(void**)(pThis + 0xC));

    Bowling::LaneContext* pLane = (Bowling::LaneContext*)*(void**)(pThis + 0x1C);
    pLane->throwContext.ballMtx = mtx;
}

// Declarations for fn_8033763C
extern "C" void fn_803363D0(Unk803363D0* pObj);
extern "C" void fn_80335DB0(struct Unk80335DB0* p);
extern "C" s32 fn_801F54FC(void* pObj);
extern "C" s32 fn_801F54B8(void* pObj);
extern "C" void fn_8031FCB4(nw4r::math::VEC3* pVec, void* pObj);
extern "C" f32 fn_8031B388(void* pObj);
extern "C" void fn_8031B3F4(void* pObj);
extern "C" void fn_8031663C(void* pObj, void* pFrustum, void* pArg);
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

/**
 * @brief Advances the bowling play state machine and submits the pin and ball
 * transforms of this frame
 *
 * @param pThis Object of the mode selected in the scene
 * @return Whether the object reached state 8
 */
// TODO(fork): 96.12% layout: only the stack slot map is left. Retail's locals,
// top down, are the pin matrix at 0xd8, the ball copy at 0xa8, the case-1 matrix
// at 0x78, the case-5 one at 0x50, the identity at 0x20 and the vector at 0x14;
// ours packs pinMtx, case 1, case 5, ident, ball and vec in declaration order
// from 0xd8, so the ball copy lands at 0x18. The case-5 local is really an
// Unk80206A70 (its constructor, its value setter and its destructor are called
// on it), which would make that slot 0x28 instead of 0x30, but switching to it
// alone takes the score down: the ball copy has to sit second for the rest to
// fall into place, and MWCC reuses the pin slot when the copy is declared early
// (frame then 0x100 instead of 0x130). The draw loop also keeps the pin-matrix
// address in r31, retail keeps it in r31 across the loop and counts in r30.
extern "C" s32 fn_8033763C(Unk803363D0* pThis) {
    *(f32*)((u8*)pThis->pUnk_0x0C + 0x44) = Bowling::gBowlingPhysicsData.field_1C;
    *(f32*)((u8*)pThis->pUnk_0x18 + 0x4E8) = Bowling::gBowlingPhysicsData.field_1C;

    *(s32*)((u8*)pThis->pUnk_0x1C + 0x207C) = fn_80347B0C(pThis->pUnk_0x24);
    *(s32*)((u8*)pThis->pUnk_0x04 + 0x7C) = fn_80347B0C(pThis->pUnk_0x24);

    nw4r::math::MTX34 pinMtx;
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

            u8* pAudio2 = (u8*)pThis->pUnk_0x04;
            if (*(u8*)(pAudio2 + 0x22) != 0) {
                *(u8*)(pAudio2 + 0xC) = 0;
                *(u8*)(pAudio2 + 0x22) = 0;
                pThis->field_0x34 = 1;
                pThis->field_0x38 = -1;
            }

            fn_8031B3C0(pThis->pUnk_0x10);
            fn_8031F28C(pThis->pUnk_0x0C, 0);

            nw4r::math::MTX34 mtx;
            fn_8031EFE4(&mtx, pThis->pUnk_0x0C);
            ((Bowling::LaneContext*)pThis->pUnk_0x1C)->throwContext.ballMtx = mtx;
            break;
        }

        case 2:
            fn_803363D0(pThis);
            break;

        case 3: {
            if (pThis->field_0x38 == 0) {
                u8* pAudio3 = (u8*)pThis->pUnk_0x04;
                *(u8*)(pAudio3 + 0x8) = 1;
                *(u8*)(pAudio3 + 0x22) = 0;
                pThis->field_0x64 = 0;
                RPSndAudioMgr::instance()->startSystemSe(0x87u);
            }

            if (pThis->field_0x38 > 0x41) {
                if (fn_80347AC4(pThis->pUnk_0x24) != 0) {
                    u8* pAudio4 = (u8*)pThis->pUnk_0x04;
                    *(u8*)(pAudio4 + 0x8) = 0;
                    *(u8*)(pAudio4 + 0x22) = 0;

                    if (pThis->field_0x64 == 0) {
                        RPSndAudioMgr::instance()->startSystemSe(0x88u);
                        pThis->field_0x64++;
                    }
                }

                u8* pAudio5 = (u8*)pThis->pUnk_0x04;
                if (*(u8*)(pAudio5 + 0x22) != 0) {
                    pThis->field_0x34 = 2;
                    pThis->field_0x38 = -1;
                    *(u8*)(pAudio5 + 0x8) = 0;
                    *(u8*)(pAudio5 + 0x22) = 0;
                }
            }

            fn_8031B3C0(pThis->pUnk_0x10);
            fn_8031F28C(pThis->pUnk_0x0C, 0);
            break;
        }

        case 4:
            fn_80335DB0(reinterpret_cast<Unk80335DB0*>(pThis));
            break;

        case 5: {
            if (pThis->field_0x38 == 0) {
                fn_8032AE54(pThis->pUnk_0x14);

                if (pThis->field_0x52 != 0) {
                    nw4r::math::MTX34 mtx;
                    fn_80206AE8(&mtx);
                    fn_80206A10(&mtx, 0,
                                (u16) * (u32*)((u8*)pThis->pUnk_0x14 + 0xD8));
                    fn_801F9150(lbl_804BF740, &mtx, fn_801F93FC(lbl_804BF740));
                    fn_801EE838(pThis->pUnk_0x28);
                    fn_80206A30(&mtx, -1);
                } else if (lbl_804BF708 != NULL) {
                    fn_801E746C(lbl_804BF708,
                                (u16) * (f32*)((u8*)pThis->pUnk_0x14 + 0x3E0));
                    fn_801E7440(lbl_804BF708);
                }
            }
            break;
        }

        case 6: {
            if (pThis->field_0x38 == 0) {
                u8* pAudio6 = (u8*)pThis->pUnk_0x04;
                *(u8*)(pAudio6 + 0xF) = 1;
                *(u8*)(pAudio6 + 0x22) = 0;
                fn_80347C9C(pThis->pUnk_0x24, 0);
            }

            s32 flag2 = 0;
            if (fn_80347AC4(pThis->pUnk_0x24) != 0 && pThis->field_0x38 > 0x78) {
                flag2 = 1;
            }

            if (flag2 != 0) {
                u8* pAudio7 = (u8*)pThis->pUnk_0x04;
                *(u8*)(pAudio7 + 0xF) = 0;
                *(u8*)(pAudio7 + 0x22) = 0;
                pThis->field_0x34 = 8;
                pThis->field_0x38 = -1;
            }
            break;
        }

        case 7: {
            if (pThis->field_0x38 == 0) {
                u8* pAudio8 = (u8*)pThis->pUnk_0x04;
                *(u8*)(pAudio8 + 0x1D) = 1;
                *(u8*)(pAudio8 + 0x22) = 0;
            } else {
                u8* pAudio9 = (u8*)pThis->pUnk_0x04;
                if (*(u8*)(pAudio9 + 0x22) != 0) {
                    *(u8*)(pAudio9 + 0x1D) = 0;
                    *(u8*)(pAudio9 + 0x22) = 0;
                    pThis->field_0x34 = 6;
                    pThis->field_0x38 = -1;
                }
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
        pThis->pSound->holdSound((unsigned int)0x3B);
    }

    if (pThis->field_0x34 == 6 || pThis->field_0x34 == 7) {
        fn_80315990(1);
    } else {
        fn_80315990(0);
    }
    fn_8033A558(pThis->pUnk_0x1C);

    Bowling::LaneContext* pLane = (Bowling::LaneContext*)pThis->pUnk_0x1C;
    Unk803CA7C0* pDraw = (Unk803CA7C0*)*(void**)((u8*)pThis->pUnk_0x08 + 0x10);

    s32 count = 0;
    for (s32 i = 0; i < 100; i++) {
        u8 active = i >= ((Bowling::LaneContext*)pThis->pUnk_0x1C)->pinCount
                        ? 0
                        : ((Bowling::LaneContext*)pThis->pUnk_0x1C)
                              ->pPinManager->pPinBodies[i]
                              ->isActive;

        if (active == 0) {
            continue;
        }

        nw4r::math::MTX34 ident;
        if (i >= ((Bowling::LaneContext*)pThis->pUnk_0x1C)->pinCount) {
            PSMTXIdentity(ident);
            pinMtx = ident;
        } else {
            Bowling::PinPhysicsBody* pPin =
                ((Bowling::LaneContext*)pThis->pUnk_0x1C)->pPinManager->pPinBodies[i];

            f32 t01, t02, t03, t10, t11, t12, t13, t20, t21, t22, t23;
            t23 = pPin->position.z;
            t22 = pPin->basisZ.z;
            t21 = pPin->basisY.z;
            t20 = pPin->basisX.z;
            t13 = pPin->position.y;
            t12 = pPin->basisZ.y;
            t11 = pPin->basisY.y;
            t10 = pPin->basisX.y;
            t03 = pPin->position.x;
            t02 = pPin->basisZ.x;
            t01 = pPin->basisY.x;

            pinMtx.m[0][0] = pPin->basisX.x;
            pinMtx.m[0][1] = t01;
            pinMtx.m[0][2] = t02;
            pinMtx.m[0][3] = t03;
            pinMtx.m[1][0] = t10;
            pinMtx.m[1][1] = t11;
            pinMtx.m[1][2] = t12;
            pinMtx.m[1][3] = t13;
            pinMtx.m[2][0] = t20;
            pinMtx.m[2][1] = t21;
            pinMtx.m[2][2] = t22;
            pinMtx.m[2][3] = t23;
        }

        ((Bowling::LaneContext*)pThis->pUnk_0x1C)->VF_0x14();
        fn_8033FE5C(pDraw, count, &pinMtx);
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

    f32 scale = 0.5f * lbl_804BCE80[5];
    *(f32*)((u8*)*(void**)((u8*)pThis->pUnk_0x08 + 0x4) + 0x4C) = scale;

    fn_8031663C(pThis->pUnk_0x08, *(void**)((u8*)pThis->pUnk_0x10 + 0x178),
                pThis->pUnk_0x10);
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
extern void* lbl_804BF708;

/**
 * @brief Runs one frame of the bowling lane gameplay
 *
 * @param pThis Object of the mode selected in the scene
 */
// TODO(fork): 87.88% registers: the trajectory block reads the state object
// through one cached pointer now, which is worth three instructions. What is
// left is the callee-saved set: ours saves r23-r31 where retail saves r27-r31,
// so four values stay live across calls that retail recomputes (the pin-record
// block keeps pArray/pDst in r23/r24 where retail re-reads the base), the two
// eight-call flag chains build their boolean in the opposite branch direction
// (BOOL instead of bool changed nothing), and retail's startStream slot is 0xB8
// against our 0xB4, so RPSndAudioMgr is missing a virtual before it. The frame
// is 0x90 against retail's 0x80 with every local at the same offset, so the
// difference is 0x10 of unused reserve at the top; the PinStatus reset block
// stores its five words at 0x50/0x44 where retail uses 0x44/0x48/0x4C/0x50/0x54.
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
                    0.0f);

        f32 f0 = pThis->field_0x54;
        f32 f1 = pThis->field_0x58;
        *(f32*)((u8*)pThis->pUnk_0x18 + 0x4F0) = f0;
        *(f32*)((u8*)pThis->pUnk_0x18 + 0x4EC) = f1;

        fn_8031FDC4(pThis->pUnk_0x0C, 1, 0);

        s32 value = *(s32*)((u8*)pThis->pUnk_0x14 + 0x3CC);

        value = value >= 0 ? value
                          : *(s32*)((u8*)pThis->pUnk_0x14 +
                                    *(s32*)((u8*)pThis->pUnk_0x14 + 0x8) * 0xE0 + 0xDC);

        *(s32*)((u8*)pThis->pUnk_0x1C + 0x294C) = value + 3;

        fn_80327330((u8*)pThis->pUnk_0x1C, (u8*)pThis->pUnk_0x14 + 0x38C);
        ResetPinSetterState((u8*)pThis->pUnk_0x1C, 0);

        *(s32*)((u8*)pThis->pUnk_0x1C + 0x1EC4) = 0;
        *(s32*)((u8*)pThis->pUnk_0x1C + 0x1EC0) = 0;
        *(u8*)((u8*)pThis->pUnk_0x1C + 0x29D8) = 1;

        fn_80347C9C(pThis->pUnk_0x24, fn_801F93FC(lbl_804BF740));
        pThis->field_0x5C = 0;

        if (pThis->field_0x50 != 0) {
            u8* pAudio = (u8*)pThis->pUnk_0x04;
            *(u8*)(pAudio + 0x1C) = 1;
            *(u8*)(pAudio + 0x22) = 0;
            *(u8*)((u8*)pThis->pUnk_0x24 + 0x8) = 0;
        } else {
            u8* pAudio2 = (u8*)pThis->pUnk_0x04;
            *(u8*)(pAudio2 + 0xD) = 1;
            *(u8*)(pAudio2 + 0x22) = 0;
            RPSndAudioMgr::instance()->startStream(0x42);
            RPSndAudioMgr::instance()->getWaveSoundHandle()->Stop(0x19);

            *(u8*)((u8*)pThis->pUnk_0x1C + 0x2951) = 0;
            *(u8*)((u8*)pThis->pUnk_0x1C + 0x2950) = 0;
            *(s32*)((u8*)pThis->pUnk_0x10 + 0x234) = 0;
            pThis->field_0x30 = 0;
            Bowling::PinStatus reset;
            reset.pinBits[0] = 0;
            reset.pinBits[1] = 0;
            reset.pinBits[2] = 0;
            reset.pinBits[3] = 0;
            reset.pinCount = 0xA;
            *(Bowling::PinStatus*)((u8*)pThis->pUnk_0x1C + 0x2938) = reset;
        }
    } else if (pThis->field_0x50 != 0 &&
               *(u8*)((u8*)pThis->pUnk_0x04 + 0x22) != 0) {
        u8* pAudio3 = (u8*)pThis->pUnk_0x04;
        *(u8*)(pAudio3 + 0x1C) = 0;
        *(u8*)(pAudio3 + 0x22) = 0;
        *(u8*)(pAudio3 + 0xD) = 1;
        *(u8*)(pAudio3 + 0x22) = 0;
        *(u8*)((u8*)pThis->pUnk_0x24 + 0x8) = 1;
        pThis->field_0x50 = 0;
        RPSndAudioMgr::instance()->getWaveSoundHandle()->Stop(0x19);
    }

    fn_80322B68((u8*)pThis->pUnk_0x18, 0.5f * lbl_804BCE80[5], 1, 0.6f);

    pThis->field_0x54 = *(f32*)((u8*)pThis->pUnk_0x18 + 0x4F0);
    pThis->field_0x58 = *(f32*)((u8*)pThis->pUnk_0x18 + 0x4EC);
    *(f32*)((u8*)pThis->pUnk_0x0C + 0x48) = *(f32*)((u8*)pThis->pUnk_0x18 + 0x4EC);
    *(f32*)((u8*)pThis->pUnk_0x10 + 0x19C) = *(f32*)((u8*)pThis->pUnk_0x18 + 0x4EC);
    *(f32*)((u8*)pThis->pUnk_0x0C + 0x4C) = *(f32*)((u8*)pThis->pUnk_0x18 + 0x4F0);
    *(f32*)((u8*)pThis->pUnk_0x10 + 0x198) = *(f32*)((u8*)pThis->pUnk_0x18 + 0x4F0);
    *(u8*)((u8*)pThis->pUnk_0x10 + 0x1A8) = *(u8*)((u8*)pThis->pUnk_0x18 + 0x50C);
    *(u8*)((u8*)pThis->pUnk_0x04 + 0x2C) = *(u8*)((u8*)pThis->pUnk_0x18 + 0x50C);

    if (pThis->field_0x50 == 0) {
        u8* pAudio4 = (u8*)pThis->pUnk_0x04;
        *(u8*)(pAudio4 + 0xD) = (*(u8*)((u8*)pThis->pUnk_0x18 + 0x50C) == 0);
        *(u8*)(pAudio4 + 0x22) = 0;
    }

    if (fn_8031B3C0((u8*)pThis->pUnk_0x10) > 0.02f || pThis->field_0x38 >= 0xA) {
        fn_8031F28C((u8*)pThis->pUnk_0x0C, 0);
    }

    fn_8032212C((u8*)pThis->pUnk_0x18);

    if (*(u8*)((u8*)pThis->pUnk_0x18 + 0x4F8) != 0) {
        u8* pMgr2 = (u8*)pThis->pUnk_0x10;
        if (*(s32*)(pMgr2 + 0x328) != 4) {
            *(s32*)(pMgr2 + 0x328) = 4;
            *(s32*)(pMgr2 + 0x32C) = -1;
            *(u8*)(pMgr2 + 0x334) = 0;
        }

        u8* pAudio5 = (u8*)pThis->pUnk_0x04;
        *(u8*)(pAudio5 + 0x21) = 0;
        *(u8*)(pAudio5 + 0x25) = 0;
        *(u8*)(pAudio5 + 0x22) = 0;
        fn_801EE518(pThis->pUnk_0x28, 0);
    } else if (pThis->field_0x50 == 0) {
        u8* pAudio6 = (u8*)pThis->pUnk_0x04;
        *(u8*)(pAudio6 + 0x21) = 1;
        *(u8*)(pAudio6 + 0x25) = (*(s32*)((u8*)pThis->pUnk_0x18 + 0x4F4) == 1);
        *(u8*)(pAudio6 + 0x22) = 0;
    }

    if (*(u8*)((u8*)pThis->pUnk_0x18 + 0x4F9) != 0) {
        u8* pAudio7 = (u8*)pThis->pUnk_0x04;
        *(u8*)(pAudio7 + 0x3) = 0;
        *(u8*)(pAudio7 + 0x22) = 0;
        *(u8*)(pAudio7 + 0x2) = 0;
        *(u8*)(pAudio7 + 0x22) = 0;

        if (*(u8*)((u8*)pThis->pUnk_0x18 + 0x4FA) != 0) {
            u8* pMgr3 = (u8*)pThis->pUnk_0x10;
            if (*(s32*)(pMgr3 + 0x328) != 5) {
                *(s32*)(pMgr3 + 0x328) = 5;
                *(s32*)(pMgr3 + 0x32C) = -1;
                *(u8*)(pMgr3 + 0x334) = 0;
            }

            *(u8*)((u8*)pThis->pUnk_0x10 + 0x348) = 0;
            pThis->field_0x34 = 3;
            pThis->field_0x38 = -1;
            fn_801EE518(pThis->pUnk_0x28, 1);
        } else {
            u8* pLane14 = (u8*)pThis->pUnk_0x14;
            s32 value = *(s32*)(pLane14 + 0x3CC);
            if (value < 0) {
                value = *(s32*)(pLane14 + *(s32*)(pLane14 + 0x8) * 0xE0 + 0xDC);
            }

            *(f32*)((u8*)pThis->pUnk_0x10 + 0x194) = 1.0f;
            *(s32*)((u8*)pThis->pUnk_0x10 + 0x1A0) = value;
        }

        u8* pAudio8 = (u8*)pThis->pUnk_0x04;
        *(u8*)(pAudio8 + 0xD) = 0;
        *(u8*)(pAudio8 + 0x22) = 0;
    }

    u8* pTraj = (u8*) * (void**)((u8*)pThis->pUnk_0x08 + 0xC);

    if (pThis->field_0x38 == 0) {
        ((Bowling::RPBowTrajectoryGuide*)pTraj)->Reset();
    }

    u8* pState = (u8*)pThis->pUnk_0x18;
    *(f32*)(pTraj + 0x54) = *(f32*)(pState + 0x4F0);
    *(f32*)(pTraj + 0x58) = *(f32*)(pState + 0x4EC);
    *(s32*)(pTraj + 0x4C) = (*(s32*)(pState + 0x4F4) == 1);
    *(u8*)(pTraj + 0x5C) = *(u8*)(pState + 0x50C);
    *(f32*)(pTraj + 0x64) = 0.0f;
    *(f32*)(pTraj + 0x68) = 0.5f * lbl_804BCE80[5];
    *(u8*)(pTraj + 0x50) =
        (*(u8*)((u8*)pThis->pUnk_0x18 + 0x4F8) == 0 && pThis->field_0x50 == 0);

    if (*(u8*)((u8*)pThis->pUnk_0x18 + 0x4F9) != 0) {
        u8* pAudio9 = (u8*)pThis->pUnk_0x04;
        *(u8*)(pAudio9 + 0x6) = 0;
        *(u8*)(pAudio9 + 0x22) = 0;
    } else {
        pThis->field_0x5C++;
        u8 anm = fn_80322114((u8*)pThis->pUnk_0x18);
        *(u8*)((u8*)pThis->pUnk_0x04 + 0x2F) = anm;

        if ((s32)fn_80347A80(pThis->pUnk_0x24) == 0) {
            if (*(u8*)((u8*)pThis->pUnk_0x18 + 0x50C) != 0) {
                pThis->field_0x5C = 0;
            }

            if (pThis->field_0x5C > 0x28 && *(u8*)((u8*)pThis->pUnk_0x18 + 0x4F8) == 0 &&
                pThis->field_0x50 == 0) {
                u8* pAudio10 = (u8*)pThis->pUnk_0x04;
                *(u8*)(pAudio10 + 0x6) = 1;
                *(u8*)(pAudio10 + 0x22) = 0;
            } else {
                u8* pAudio11 = (u8*)pThis->pUnk_0x04;
                *(u8*)(pAudio11 + 0x6) = 0;
                *(u8*)(pAudio11 + 0x22) = 0;
            }
        } else if (*(u8*)((u8*)pThis->pUnk_0x04 + 0x6) == 0) {
            void* pUnk24 = pThis->pUnk_0x24;
            bool flag =
                fn_80347A80(pUnk24) > 250.0f ||
                fn_803479A8(pUnk24) != 0 ||
                fn_80347898(pUnk24) != 0 ||
                fn_80347808(pUnk24) != 0 ||
                fn_803477C0(pUnk24) != 0 ||
                fn_80347778(pUnk24) != 0 ||
                fn_803478E0(pUnk24) != 0 ||
                fn_80347A38(pUnk24) != 0;

            if (flag) {
                pThis->field_0x5C = 0;
            }

            if (pThis->field_0x5C == 0x12C) {
                u8* pAudio12 = (u8*)pThis->pUnk_0x04;
                *(u8*)(pAudio12 + 0x6) = 1;
                *(u8*)(pAudio12 + 0x22) = 0;
            }
        } else if (pThis->field_0x5C > 0x186) {
            void* pUnk24 = pThis->pUnk_0x24;
            bool flag =
                fn_80347A80(pUnk24) > 250.0f ||
                fn_803479A8(pUnk24) != 0 ||
                fn_80347898(pUnk24) != 0 ||
                fn_80347808(pUnk24) != 0 ||
                fn_803477C0(pUnk24) != 0 ||
                fn_80347778(pUnk24) != 0 ||
                fn_803478E0(pUnk24) != 0 ||
                fn_80347A38(pUnk24) != 0;

            if (flag) {
                u8* pAudio13 = (u8*)pThis->pUnk_0x04;
                *(u8*)(pAudio13 + 0x6) = 0;
                *(u8*)(pAudio13 + 0x22) = 0;
                pThis->field_0x5C = 0;
            }
        }
    }

    s32 flag2 = 0;
    if (*(u8*)((u8*)pThis->pUnk_0x1C + 0x1FF0) != 0) {
        flag2 = 1;
        fn_801EE518(pThis->pUnk_0x28, 1);
    }

    if (pThis->field_0x30 == 0 &&
        (*(u8*)((u8*)pThis->pUnk_0x1C + 0x1FF1) != 0 || *(u8*)((u8*)pThis->pUnk_0x1C + 0x1FA1) != 0 ||
         *(s32*)((u8*)pThis->pUnk_0x1C + 0x1FFC) != 0)) {
        RPSndAudioMgr::instance()->getStreamHandle()->Stop(5);
        pThis->field_0x30 = 1;
    }

    if (fn_80324B10((u8*)pThis->pUnk_0x1C) != 0 ||
        *(u8*)((u8*)pThis->pUnk_0x1C + 0x2950) != 0 || flag2 != 0) {
        fn_801EE518(pThis->pUnk_0x28, 1);

        if (pThis->field_0x30 == 0) {
            RPSndAudioMgr::instance()->getStreamHandle()->Stop(5);
        }

        u8* pAudio14 = (u8*)pThis->pUnk_0x04;
        *(u8*)(pAudio14 + 0xD) = 0;
        *(u8*)(pAudio14 + 0x22) = 0;

        Bowling::PinStatus pins;
        Bowling::PinStatus status;
        fn_80324994(&status, (u8*)pThis->pUnk_0x1C);

        u8* pLane14 = (u8*)pThis->pUnk_0x14;
        s32 idx = *(s32*)(pLane14 + 0x8);
        u8* pEntry = pLane14 + idx * 0xE0;

        // TODO(fork): retail keeps a second copy of the status next to the
        // computed one, so the rack record is written from the copy.
        pins = status;

        if (*(u8*)(pLane14 + 0x3CA) != 0) {
            pins.pinBits[3] = 0;
            pins.pinBits[2] = 0;
            pins.pinBits[1] = 0;
            pins.pinBits[0] = 0;
        }

        u8* pArray = pEntry + 0xC;
        s32 n = *(s32*)pArray;

        u8* pDst = pArray + n * 0x14;
        *(u32*)(pDst + 4) = pins.pinBits[0];
        *(u32*)(pDst + 8) = pins.pinBits[1];
        *(u32*)(pDst + 0xC) = pins.pinBits[2];
        *(u32*)(pDst + 0x10) = pins.pinBits[3];
        *(u32*)(pDst + 0x14) = pins.pinCount;
        *(s32*)pArray = n + 1;

        *(u32*)(pLane14 + 0x3A0) = pins.pinBits[0];
        *(u32*)(pLane14 + 0x3A4) = pins.pinBits[1];
        *(u32*)(pLane14 + 0x3A8) = pins.pinBits[2];
        *(u32*)(pLane14 + 0x3AC) = pins.pinBits[3];
        *(u32*)(pLane14 + 0x3B0) = pins.pinCount;
        *(u32*)(pLane14 + 0x38C) = pins.pinBits[0];
        *(u32*)(pLane14 + 0x390) = pins.pinBits[1];
        *(u32*)(pLane14 + 0x394) = pins.pinBits[2];
        *(u32*)(pLane14 + 0x398) = pins.pinBits[3];
        *(u32*)(pLane14 + 0x39C) = pins.pinCount;
        *(u8*)(pLane14 + 0x3D0) = 0;
        *(u8*)(pLane14 + 0x3D1) = 0;

        if (pins.GetStandingPinCount() == 0) {
            *(u8*)(pLane14 + 0x3D0) = 1;
        }

        s32 fallen = pins.pinCount - pins.GetStandingPinCount();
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
        fn_80324994(&status2, (u8*)pThis->pUnk_0x1C);
        ((Bowling::LaneContext*)pThis->pUnk_0x1C)->pinFlags = status2;

        s32 flag3 = 0;
        if (*(u8*)((u8*)pThis->pUnk_0x1C + 0x2950) == 0) {
            flag3 = 1;
        } else if (((IRPBowLane*)pThis->pUnk_0x14)->VF_0x18() == 0) {
            flag3 = flag2 != 0;
        }

        pThis->field_0x61 = flag3;
        pThis->field_0x34 = 4;
        pThis->field_0x38 = -1;
        pThis->field_0x51 = 0;

        if (((IRPBowLane*)pThis->pUnk_0x14)->VF_0x10() != 0) {
            pThis->field_0x61 = 0;
            pThis->field_0x51 = 1;
        }

        if (pThis->field_0x51 != 0) {
            fn_801F5524(*(void**)((u8*)pThis->pUnk_0x28 + 0x6C), 1, 1);
        }

        pThis->field_0x58 = 0.0f;
        pThis->field_0x54 = 0.0f;
    }

    if (*(s32*)((u8*)pThis->pUnk_0x1C + 0x1FFC) != 0 && *(s32*)((u8*)pThis->pUnk_0x10 + 0x234) == 0) {
        *(s32*)((u8*)pThis->pUnk_0x10 + 0x234) = 1;
    }
}

/**
 * @brief Animation state object reached from Unk80335DB0::p10
 */
struct Unk80335DB0State {
    char unk00[0x234];         // at 0x00
    s32 field_234;            // at 0x234
    char unk238[0x328 - 0x238]; // at 0x238
    s32 field_328;            // at 0x328
    s32 field_32C;            // at 0x32C
    char unk330[0x334 - 0x330]; // at 0x330
    u8 field_334;             // at 0x334
};

/**
 * @brief Selection object reached from Unk80335DB0::p14
 */
struct Unk80335DB0Sel {
    virtual void VF_0x08() = 0; // at 0x08
    virtual void VF_0x0C() = 0; // at 0x0C
    virtual void VF_0x10() = 0; // at 0x10
    virtual void VF_0x14() = 0; // at 0x14
    virtual s32 VF_0x18() = 0;  // at 0x18

    u8 pad_04[0x3A0 - 0x04];    // at 0x04
    Bowling::PinStatus pinStatus; // at 0x3A0
    u8 pad_3B4[0x3C8 - 0x3B4];  // at 0x3B4
    u8 field_3C8;              // at 0x3C8
    u8 field_3C9;              // at 0x3C9
};

/**
 * @brief Object fn_80335DB0 updates
 *
 * The same object the scene state machine in RPBow_803433E4.cpp drives; only
 * the members this function touches are modeled here.
 */
struct Unk80335DB0 {
    u8 pad_00[0x4];            // at 0x00
    void* p04;                // at 0x04
    u8 pad_08[0x10 - 0x08];    // at 0x08
    Unk80335DB0State* p10;     // at 0x10
    Unk80335DB0Sel* p14;       // at 0x14
    u8 pad_18[0x1C - 0x18];    // at 0x18
    Bowling::LaneContext* p1C; // at 0x1C
    u8 pad_20[0x24 - 0x20];    // at 0x20
    void* p24;                // at 0x24
    u8 pad_28[0x34 - 0x28];    // at 0x28
    s32 state;                // at 0x34
    s32 timer;                // at 0x38
    u8 field_0x3C;            // at 0x3C
    u8 pad_3D[0x48 - 0x3D];    // at 0x3D
    s32 field_0x48;           // at 0x48
    u8 pad_4C[0x50 - 0x4C];    // at 0x4C
    u8 field_0x50;            // at 0x50
    u8 field_0x51;            // at 0x51
    u8 pad_52[0x60 - 0x52];    // at 0x52
    u8 field_0x60;            // at 0x60
    u8 field_0x61;            // at 0x61
    u8 pad_62[0x68 - 0x62];    // at 0x62
    s32 field_0x68;           // at 0x68
};

// Declarations of functions defined in other units

namespace Bowling {
s32 fn_80324B10(LaneContext* pLane);
void ResetPinSetterState(LaneContext* pLane, u8 arg);
} // namespace Bowling

/**
 * @brief Updates the lane's pin state machine and sound flags
 *
 * @param p Object the scene state machine drives
 */
// TODO(fork): 99.85% registers: the pin-count loop rotates r7-r9; everything
// else is instruction for instruction.
extern "C" void fn_80335DB0(Unk80335DB0* p) {
    u8* q;

    if (p->timer == 0) {
        p->p1C->field_0x29D8 = 0;

        if (p->field_0x61 == 0) {
            Bowling::LaneContext* pLane = p->p1C;
            pLane->throwContext.flag_0xAC = 1;
            pLane->throwContext.flag_0x58 = 0;
            pLane->throwContext.field_0x104 = 0;
        }

        q = (u8*)p->p04;
        q[7] = 1;
        q[0x22] = 0;
        p->field_0x60 = 0;

        if (p->p14->VF_0x18() == 0) {
            q = (u8*)p->p04;
            q[0x20] = 1;
            q[0x22] = 0;
            p->field_0x60 = 1;
        }

        Bowling::LaneContext* pLane = p->p1C;
        pLane->field_0x2951 = 0;
        pLane->field_0x2950 = 0;
        p->field_0x68 = 0;
    }

    Bowling::LaneContext* pLane = p->p1C;
    if ((pLane->throwContext.flag_0xF9 != 0 && p->timer != 0 &&
         p->field_0x60 == 0) ||
        pLane->throwContext.field_0x104 > 0x5A) {
        q = (u8*)p->p04;
        q[0x20] = 1;
        q[0x22] = 0;
        if (p->field_0x51 != 0) {
            q = (u8*)p->p04;
            q[0x1E] = 1;
            q[0x22] = 0;
        }
    }

    Bowling::ResetPinSetterState(p->p1C, 0);
    s32 flag = 0;

    if (p->field_0x61 != 0) {
        if (p->timer == 0) {
            q = (u8*)p->p04;
            q[0x1A] = 1;
            q[0x22] = 0;
            Unk80335DB0State* pState = p->p10;
            if (pState->field_328 != 6) {
                pState->field_328 = 6;
                pState->field_32C = -1;
                pState->field_334 = 0;
            }
        }
        if (p->timer > 0xB4) {
            p->field_0x68 = 0xB4;
        }
    } else if (p->p14->pinStatus.GetStandingPinCount() == 0) {
        if (p->timer == 0) {
            Unk80335DB0State* pState = p->p10;
            if (pState->field_328 != 0xE) {
                pState->field_328 = 0xE;
                pState->field_32C = -1;
                pState->field_334 = 0;
            }
            Bowling::ThrowContext& rThrow = p->p1C->throwContext;
            rThrow.flag_0xAC = 1;
            rThrow.flag_0x58 = 0;
            rThrow.field_0x104 = 0;
            Bowling::LaneContext* pLane = p->p1C;
            pLane->field_0x2951 = 0;
            pLane->field_0x2950 = 0;
            p->p10->field_234 = 0;
        }
        if (p->timer == 0x78) {
            Bowling::ThrowContext& rThrow = p->p1C->throwContext;
            rThrow.flag_0xAC = 1;
            rThrow.flag_0x58 = 0;
            rThrow.field_0x104 = 0;
            Bowling::LaneContext* pLane = p->p1C;
            pLane->field_0x2951 = 0;
            pLane->field_0x2950 = 0;
            Unk80335DB0State* pState = p->p10;
            if (pState->field_328 != 0xF) {
                pState->field_328 = 0xF;
                pState->field_32C = -1;
                pState->field_334 = 0;
            }
            p->p10->field_234 = 0;
        }
        if (p->timer == 0xF0) {
            Bowling::ThrowContext& rThrow = p->p1C->throwContext;
            rThrow.flag_0xAC = 1;
            rThrow.flag_0x58 = 0;
            rThrow.field_0x104 = 0;
            Bowling::LaneContext* pLane = p->p1C;
            pLane->field_0x2951 = 0;
            pLane->field_0x2950 = 0;
            Unk80335DB0State* pState = p->p10;
            if (pState->field_328 != 0xD) {
                pState->field_328 = 0xD;
                pState->field_32C = -1;
                pState->field_334 = 0;
            }
            p->p10->field_234 = 0;
        }
        if (p->timer > 0x168 && Bowling::fn_80324B10(p->p1C) != 0 &&
            p->field_0x68 == 0) {
            p->field_0x68 = 1;
        }
    } else {
        if (p->timer == 0) {
            Unk80335DB0State* pState = p->p10;
            if (pState->field_328 != 0xD) {
                pState->field_328 = 0xD;
                pState->field_32C = -1;
                pState->field_334 = 0;
            }
            Bowling::ThrowContext& rThrow = p->p1C->throwContext;
            rThrow.flag_0xAC = 1;
            rThrow.flag_0x58 = 0;
            rThrow.field_0x104 = 0;
            Bowling::LaneContext* pLane = p->p1C;
            pLane->field_0x2951 = 0;
            pLane->field_0x2950 = 0;
        }
        if (p->timer > 0x78 && Bowling::fn_80324B10(p->p1C) != 0 &&
            p->field_0x68 == 0) {
            p->field_0x68 = 1;
        }
    }

    if (p->field_0x68 != 0) {
        p->field_0x68++;
        if (p->field_0x68 > 0x78) {
            flag = 1;
        }
        p->p1C->throwContext.flag_0xFB = 1;
    }

    if (p->field_0x3C != 0) {
        flag = 0;
    }

    if (p->timer > 5 && fn_80347AC4(p->p24) != 0) {
        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            "SE_TR_Common_Sports_DemoSkipButton", fn_80347B0C(p->p24));
        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            "SE_TR_Common_Sports_DemoSkipButton_TVSP", fn_80347B0C(p->p24));
        flag = 1;
    }

    if (flag != 0) {
        if (p->p14->field_3C8 != 0) {
            p->state = 5;
            p->timer = -1;
        } else if (p->p14->field_3C9 != 0) {
            p->state = 1;
            p->timer = -1;
        } else {
            p->state = 2;
            p->timer = -1;
        }
        p->field_0x48++;

        q = (u8*)p->p04;
        q[7] = 0;
        q[0x22] = 0;
        q = (u8*)p->p04;
        q[0x1E] = 0;
        q[0x22] = 0;
        q = (u8*)p->p04;
        q[0x17] = 0;
        q[0x22] = 0;
        q = (u8*)p->p04;
        q[0x20] = 0;
        q[0x22] = 0;
        q = (u8*)p->p04;
        q[0x1A] = 0;
        q[0x22] = 0;
    }

    if (p->p1C->throwContext.field_0x104 != 0 && p->p10->field_234 == 0) {
        p->p10->field_234 = 1;
    }
}
