#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPSports/RPBowScene/RPBowSceneObjects.h>
#include <Pack/RPSports/RPBowScene/RPBowSound.h>
#include <Pack/RPKernel.h>
#include <string.h>

// Declarations of functions defined in other units
extern "C" void fn_8031641C(void* pObj, u32 arg);
extern "C" void fn_803165D8(void* pObj);
extern "C" void fn_8031B3C0(void* pObj);
extern "C" void fn_80320EF8(void* pObj);
extern "C" void fn_80320EFC(void* pObj);
extern "C" void fn_8032F514(void* pObj);

/**
 * @brief Forwards a state change to the parts of the scene it affects
 *
 * @param pObj Unknown object
 * @param state New state
 * @param event Event that triggered the transition
 */
extern "C" void fn_8032EA58(Bowling::Unk8032EA58* pObj, u32 state, s32 event) {
    if (event == 2) {
        fn_8031B3C0(pObj->view_0x00.pUnk_0x10);
        fn_8031641C(pObj->view_0x00.pUnk_0x08, state);
    }

    if (state == 1 && event == 6) {
        fn_803165D8(pObj->view_0x00.pUnk_0x08);
        pObj->view_0x00.pLaneManager->TickNpcLanes();

        if (pObj->view_0x34.field_0x3C == 2) {
            fn_80320EF8(pObj->view_0x00.pUnk_0x18);
        }
    }

    if (state == 4 && event == 3) {
        fn_8032F514(pObj->view_0x00.pUnk_0x04);
        fn_80320EFC(pObj->view_0x00.pUnk_0x18);
        pObj->view_0x00.pContext->DebugPrintStates();
    }
}

// Declarations for fn_8032EB10
extern "C" u32 fn_80347B0C(void* pObj);
extern "C" s32 fn_801F54FC(void* pObj);
extern "C" s32 fn_801F54B8(void* pObj);
extern "C" void fn_801F5524(void* pObj, int arg1, int arg2);
extern "C" void* fn_801F9390(void* pLayout, int index);
extern "C" void fn_801F813C(void* pPad, int flag);
extern "C" void fn_8032E71C(void* pObj);
extern "C" void fn_8032E528(void* pObj);
extern "C" void fn_8032C39C(void* pObj);
extern "C" void fn_8032C144(void* pObj);
extern "C" void fn_8032BA7C(void* pObj);
extern "C" void fn_8032B6B4(void* pObj);
extern "C" void fn_8032B3D8(void* pObj);
extern "C" void fn_8032B558(void* pObj, int arg);
extern "C" void fn_80315990(u8 value);
extern "C" void fn_8031B3C0(void* pObj);
extern "C" void fn_8031F28C(void* pObj, s32 arg);
extern "C" void fn_8031FCB4(nw4r::math::VEC3* pOut, void* pObj);
extern "C" void fn_8031B3F4(void* pObj);
extern "C" f32 fn_8031B388(void* pObj);
extern "C" void fn_8031663C(void* pObj, void* pFrustum, void* pArg);
extern "C" void fn_8032F6F8(Bowling::Unk8032EA58* pObj);
extern u8 lbl_804BF9E0;
extern u8 lbl_804BF9D9;
extern u8 lbl_804BF9F8;
extern void* lbl_804BF740;

/**
 * @brief Advances the bowling scene state machine and updates its parts
 *
 * @param pObj Unknown object
 * @return Whether the scene is in state 8
 */
// TODO(fork): 99.94% scheduling: the five stores of the lane vector and of the
// model fields still come out in another order than retail's.
extern "C" bool fn_8032EB10(Bowling::Unk8032EA58* pObj) {
    bool isReady;
    s32 i;
    u8* pUnk;

    *(f32*)((u8*)pObj->view_0x00.pUnk_0x0C + 0x44) =
        Bowling::gBowlingPhysicsData.field_1C;
    *(f32*)((u8*)pObj->view_0x00.pUnk_0x18 + 0x4E8) =
        Bowling::gBowlingPhysicsData.field_1C;

    pObj->view_0x00.pLaneManager->SetLaneUnknownState(
        fn_80347B0C(pObj->view_0x00.pUnk_0x28));
    *(u32*)((u8*)pObj->view_0x00.pUnk_0x04 + 0x7C) =
        fn_80347B0C(pObj->view_0x00.pUnk_0x28);

    lbl_804BF9E0 = 1;
    lbl_804BF9D9 = 1;
    lbl_804BF9F8 = 0;

    isReady = fn_801F54FC(*(void**)((u8*)pObj->view_0x00.pUnk_0x2C + 0x6C)) != 0 ||
              fn_801F54B8(*(void**)((u8*)pObj->view_0x00.pUnk_0x2C + 0x6C)) != 0;

    if (isReady) {
        switch (pObj->view_0x34.field_0x3C) {
        case 0:
            fn_8032E71C(pObj);
            break;
        case 1:
            fn_8032E528(pObj);
            break;
        case 2:
            fn_8032C39C(pObj);
            break;
        case 3:
            fn_8032C144(pObj);
            break;
        case 4:
            fn_8032BA7C(pObj);
            break;
        case 5:
            fn_8032B6B4(pObj);
            break;
        case 6:
            if (pObj->view_0x34.field_0x40 == 0) {
                u8* pAudio = (u8*)pObj->view_0x00.pUnk_0x04;
                pAudio[0x19] = 1;
                pAudio[0x22] = 0;
            }
            if (pObj->view_0x34.field_0x40 == 0xB4) {
                u8* pAudio = (u8*)pObj->view_0x00.pUnk_0x04;
                pAudio[0x19] = 0;
                pAudio[0x22] = 0;
            }
            if (pObj->view_0x34.field_0x40 == 0xF0) {
                pUnk = (u8*)pObj->view_0x00.pUnk_0x14;
                if (*(s32*)(pUnk + 0x8) > *(s32*)(pUnk + 0x18)) {
                    pObj->view_0x34.field_0x3C = 9;
                    pObj->view_0x34.field_0x40 = -1;
                } else {
                    pObj->view_0x34.field_0x3C = 1;
                    pObj->view_0x34.field_0x40 = -1;
                    fn_801F5524(*(void**)((u8*)pObj->view_0x00.pUnk_0x2C + 0x6C), 1, 0);
                }
            }
            break;
        case 7:
            if (pObj->view_0x34.field_0x40 == 0) {
                void* pLayout = lbl_804BF740;
                for (i = 0; i < (s32)pObj->view_0x00.pLaneState->VF_0x08(); i++) {
                    fn_801F813C(fn_801F9390(pLayout, i), 1);
                }
                u8* pAudio = (u8*)pObj->view_0x00.pUnk_0x04;
                pAudio[0xA] = 1;
                pAudio[0x22] = 0;
            }
            lbl_804BF9E0 = 0;
            lbl_804BF9D9 = 0;
            lbl_804BF9F8 = 1;
            break;
        case 8:
            break;
        case 9:
            fn_8032B3D8(pObj);
            break;
        }
        pObj->view_0x34.field_0x40++;
    } else {
        fn_8031B3C0(pObj->view_0x00.pUnk_0x10);
        fn_8031F28C(pObj->view_0x00.pUnk_0x0C, 0);
    }

    if (pObj->view_0x34.field_0x3C < 4) {
        if (pObj->bytes_0x70.field_0x72 != 0 || pObj->view_0x34.field_0x3C == 0) {
            pObj->view_0x00.pSoundActor->holdSound((unsigned int)0x39);
        } else {
            pObj->view_0x00.pSoundActor->holdSound((unsigned int)0x3D);
        }
        pObj->view_0x00.pContext->SetNpcStateFlags(0);
    } else {
        pObj->view_0x00.pContext->SetNpcStateFlags(1);
    }

    if (pObj->view_0x34.field_0x3C == 5 || pObj->view_0x34.field_0x3C == 7) {
        fn_80315990(1);
    } else {
        fn_80315990(0);
    }

    pObj->view_0x00.pContext->UpdateNpcs();
    pObj->view_0x00.pLaneManager->UpdateBallsPhysics();
    pObj->view_0x00.pLaneManager->UpdateBallsMdl(
        (Bowling::SceneObjectManager*)pObj->view_0x00.pUnk_0x08);

    nw4r::math::VEC3 vec;
    nw4r::math::VEC3 laneVec;
    fn_8031FCB4(&vec, pObj->view_0x00.pUnk_0x0C);
    u8* pModel = (u8*)pObj->view_0x00.pUnk_0x10;
    *(f32*)(pModel + 0x17C) = vec.x;
    *(f32*)(pModel + 0x180) = vec.y;
    *(f32*)(pModel + 0x184) = vec.z;

    u8* pLane = *(u8**)((u8*)pObj->view_0x00.pLaneManager + 0x4);
    u8* pModel2 = (u8*)pObj->view_0x00.pUnk_0x10;
    laneVec.z = *(f32*)(pLane + 0x1F28);
    laneVec.y = *(f32*)(pLane + 0x1F18);
    laneVec.x = *(f32*)(pLane + 0x1F08);
    *(f32*)(pModel2 + 0x188) = laneVec.x;
    *(f32*)(pModel2 + 0x18C) = laneVec.y;
    *(f32*)(pModel2 + 0x190) = laneVec.z;
    fn_8031B3F4((u8*)pObj->view_0x00.pUnk_0x10);

    s32 state = *(s32*)((u8*)pObj->view_0x00.pUnk_0x10 + 0x328);
    bool isPlayerTurn;
    if (state >= 3 && state <= 6) {
        isPlayerTurn = true;
    } else if (state >= 10 && state <= 17) {
        isPlayerTurn = true;
    } else {
        isPlayerTurn = false;
    }
    *(s32*)(*(u8**)((u8*)pObj->view_0x00.pUnk_0x08 + 0x4) + 0x48) =
        isPlayerTurn ? 0 : -1;

    if (pObj->view_0x34.field_0x3C == 5) {
        fn_8032B558(pObj, *(u8*)((u8*)pObj->view_0x00.pUnk_0x10 + 0x254) != 0 || pObj->view_0x34.field_0x40 < 0x1E);
    }
    if (pObj->view_0x34.field_0x3C == 7) {
        fn_8032B558(pObj, *(u8*)((u8*)pObj->view_0x00.pUnk_0x10 + 0x254));
    }
    if (pObj->view_0x34.field_0x3C == 3) {
        fn_8032B558(pObj,
                    *(u8*)((u8*)pObj->view_0x00.pUnk_0x10 + 0x254) != 0 || pObj->bytes_0x70.unk70 != 0);
    }

    u8* pTarget = *(u8**)((u8*)pObj->view_0x00.pUnk_0x08 + 0x30);
    *(f32*)(pTarget + 0x7C) = fn_8031B388((u8*)pObj->view_0x00.pUnk_0x10);

    state = *(s32*)((u8*)pObj->view_0x00.pUnk_0x10 + 0x328);
    if (state >= 3 && state <= 6) {
        isPlayerTurn = true;
    } else if (state >= 10 && state <= 17) {
        isPlayerTurn = true;
    } else {
        isPlayerTurn = false;
    }
    pObj->view_0x00.pLaneManager->UpdateLaneItems(
        (int)(u8*)pObj->view_0x00.pUnk_0x10, *(void**)((u8*)pObj->view_0x00.pUnk_0x10 + 0x178),
        (Bowling::SomeUnkManager0*)pObj->view_0x00.pUnk_0x08, isPlayerTurn);

    fn_8031663C(pObj->view_0x00.pUnk_0x08, *(void**)((u8*)pObj->view_0x00.pUnk_0x10 + 0x178),
                pObj->view_0x00.pUnk_0x10);
    fn_8032F6F8(pObj->view_0x00.pSceneState);

    return pObj->view_0x34.field_0x3C == 8;
}

/**
 * @brief Unused stub
 */
extern "C" void fn_8032EFF8() {}

// Declarations for fn_8032EFFC
extern "C" void fn_80347BA8(void* pObj);
extern "C" void fn_803231A4(void* p1, void* p2, void* p3, void* p4, void* p5,
                            u8 flag, f32 scale);
extern "C" void fn_8031C078(void* pObj);
extern "C" void fn_80316B08(void* pObj, s32 index, u8 value);
extern "C" void fn_80316C04(void* pObj, s32 value);
extern "C" void fn_803472EC(void* pObj);
extern "C" void fn_8032F6C0(Bowling::Unk8032EA58* pObj, u32 value, u32 next)
    __attribute__((never_inline));
// The retail unit keeps this call out of line although the callee is in this
// translation unit; the attribute reproduces that codegen choice.
extern "C" void fn_803305D8(Bowling::Unk8032EA58* pObj) __attribute__((never_inline));
extern "C" u8 lbl_804BF9E8;
extern "C" u8 lbl_804BF9E9;

/**
 * @brief Element of the entry array of the context below
 */
struct Unk8032EFFCEntry {
    u8 field_0x00;   // at 0x0
    u8 field_0x01;   // at 0x1
    u8 field_0x02;   // at 0x2
    u8 unk03[0x5];   // at 0x3
    u8 field_0x08;   // at 0x8
    u8 unk09[0x43];  // at 0x9
};

/**
 * @brief Context reset by fn_8032EFFC
 */
struct Unk8032EFFCSub {
    u8 unk00[0x8];                 // at 0x00
    u32 field_0x08;                // at 0x08
    u32 field_0x0C;                // at 0x0C
    u32 field_0x10;                // at 0x10
    u32 field_0x14;                // at 0x14
    s32 field_0x18;                // at 0x18
    u8 field_0x1C;                 // at 0x1C
    u8 field_0x1D;                 // at 0x1D
    u8 unk1E[0x2];                 // at 0x1E
    u32 field_0x20;                // at 0x20
    u8 field_0x24;                 // at 0x24
    u8 unk25[0x3];                 // at 0x25
    u32 field_0x28;                // at 0x28
    u8 unk2C[0x8];                 // at 0x2C
    u32 field_0x34;                // at 0x34
    s32 field_0x38;                // at 0x38
    s32 field_0x3C;                // at 0x3C
    s32 field_0x40;                // at 0x40
    s32 field_0x44;                // at 0x44
    s32 field_0x48;                // at 0x48
    u8 unk4C[0x64];                // at 0x4C
    Unk8032EFFCEntry entries[44];  // at 0xB0
};

/**
 * @brief Initialises the bowling scene context
 *
 * @param pObj Unknown object
 * @param count Number of byte entries
 * @param value Value stored in the scene byte
 * @param pFlags Flags array
 * @param flag Flag stored in the context
 * @param unused Unused
 * @param state Initial state
 */
extern "C" void fn_8032EFFC(Bowling::Unk8032EA58* pObj, s32 count, void* value,
                            u8* pFlags, void* flag, void* unused, s32 state) {
    Unk8032EFFCSub* pSub;
    s32 i;
    s32 j;
    u8* pBase;

    (void)unused;

    fn_80347BA8(pObj->view_0x00.pUnk_0x28);

    pSub = (Unk8032EFFCSub*)pObj->view_0x00.pUnk_0x14;
    pObj->view_0x34.field_0x3C = 0;
    pObj->view_0x34.field_0x40 = 0;
    pSub->field_0x28 = (u32)pFlags;
    pSub->field_0x08 = 0;
    pSub->field_0x0C = 0;
    pSub->field_0x10 = 0;
    pSub->field_0x14 = 0;
    pSub->field_0x44 = -1;
    pSub->field_0x40 = -1;
    pSub->field_0x3C = -1;
    pSub->field_0x38 = -1;
    pSub->field_0x48 = 10;
    pSub->field_0x18 = state >= 0 ? state : 9;
    pSub->field_0x1C = 0;
    pSub->field_0x1D = 0;
    pSub->field_0x20 = 0;
    pSub->field_0x34 = (u32)count;
    pSub->field_0x24 = (u8)(u32)flag;

    pBase = (u8*)pSub;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 11; j++) {
            u8* pEntry = pBase + j * 0x4C;
            pEntry[0xB0] = pEntry[0xB1] = pEntry[0xB2] = pEntry[0xB8] = 0;
        }
        pBase += 0x344;
    }

    pObj->view_0x00.pLaneManager->ResetLanePinsAndAnimations();
    fn_803305D8((Bowling::Unk8032EA58*)pObj->view_0x00.pUnk_0x04);
    fn_8032F6C0((Bowling::Unk8032EA58*)pObj->view_0x00.pUnk_0x04,
                (u32)pObj->view_0x00.pUnk_0x2C,
                (u32)pObj->view_0x00.pUnk_0x14);
    fn_803231A4(pObj->view_0x00.pUnk_0x18, pObj->view_0x00.pUnk_0x28,
                pObj->view_0x00.pUnk_0x20,
                pObj->view_0x00.pLaneManager->pLanes[0],
                pObj->view_0x00.pUnk_0x0C, pFlags[0], 0.0f);
    pObj->view_0x00.pContext->LinkNpcLanes(
        pObj->view_0x00.pLaneManager,
        (Bowling::SceneObjectManager*)pObj->view_0x00.pUnk_0x08);
    fn_8031C078(pObj->view_0x00.pUnk_0x10);

    pObj->view_0x34.field_0x4C = (u8)(u32)value;
    for (i = 0; i < count; i++) {
        fn_80316B08(pObj->view_0x00.pUnk_0x08, i, pFlags[i]);
    }
    pObj->view_0x34.pUnk_0x50 = pFlags;

    for (s32 i = 0; i < 4; i++) {
        fn_803472EC(*(void**)((u8*)pObj->view_0x00.pUnk_0x08 + 0x94 + i * 4));
    }
    for (s32 i = 0; i < 4; i++) {
        ((Bowling::RPBowBackgroundNpcManager*)(*(void**)((u8*)pObj->view_0x00.pUnk_0x08 + 0x1D0 + i * 4)))
            ->Reset();
    }

    *(u8*)((u8*)pObj->view_0x00.pUnk_0x08 + 0x1F2) = 1;
    *(u8*)((u8*)pObj->view_0x00.pUnk_0x08 + 0x1F1) = 1;
    fn_80316C04(pObj->view_0x00.pUnk_0x08, 0);

    pObj->view_0x34.field_0x54 = 0;
    pObj->bytes_0x70.field_0x71 = 0;
    pObj->bytes_0x70.field_0x72 = 1;
    pObj->view_0x34.field_0x5C = 0.0f;
    pObj->view_0x34.field_0x58 = 0.0f;
    *(u32*)(*(u8**)((u8*)pObj->view_0x00.pUnk_0x08 + 0x30) + 0x78) =
        *(u32*)((u8*)pObj->view_0x00.pUnk_0x28 + 0x0C);
    lbl_804BF9E9 = 0;
    lbl_804BF9E8 = 0;
}

// Declarations for fn_8032F514
extern "C" int sprintf(char* pBuf, const char* pFormat, ...);
extern "C" void fn_801C38B8(char* pStr, int arg, f32 x, f32 y, f32 scale,
                            int flags);
extern "C" char lbl_80392BA8[];

/**
 * @brief Object whose debug text fn_8032F514 draws
 */
struct Unk8032F514Sub {
    u8 unk00[0xD8];           // at 0x00
    s32 field_0xD8;           // at 0xD8
    u8 unkDC[0x3E0 - 0xDC];    // at 0xDC
    f32 field_0x3E0;          // at 0x3E0
};

/**
 * @brief Pin state table of the object fn_8032F514 draws
 */
struct Unk8032F514States {
    u8 unk00[0x10];    // at 0x00
    s32 count;         // at 0x10
    u8 flags[0xC8];    // at 0x14
    f32 field_0xDC;    // at 0xDC
};

/**
 * @brief Object whose debug text fn_8032F514 draws
 */
struct Unk8032F514Obj {
    u8 unk00[0x0E];      // at 0x00
    u8 field_0x0E;       // at 0x0E
    u8 unk0F[0x4];       // at 0x0F
    u8 field_0x13;       // at 0x13
    u8 unk14[0x1];       // at 0x14
    u8 field_0x15;       // at 0x15
    u8 unk16[0x2];       // at 0x16
    u8 field_0x18;       // at 0x18
    u8 unk19[0x53];      // at 0x19
    Unk8032F514Sub* pSub;     // at 0x6C
    Unk8032F514States* pStates;  // at 0x70
};

/**
 * @brief Draws the debug text of the lookup table and the pin states
 *
 * @param pUnk Unknown object
 */
extern "C" void fn_8032F514(void* pUnk) {
    Unk8032F514Obj* pObj = (Unk8032F514Obj*)pUnk;
    char buf[0x100];

    if (pObj->field_0x18 != 0) {
        fn_801C38B8(lbl_80392BA8 + 0x26, -0x80, 400.0f, 100.0f, 2.0f, 1);
    }

    if (pObj->field_0x0E != 0) {
        sprintf(buf, lbl_80392BA8 + 0x35, pObj->pSub->field_0xD8);
        fn_801C38B8(buf, -1, 300.0f, 260.0f, 2.0f, 1);

        sprintf(buf, lbl_80392BA8 + 0x3C, pObj->pSub->field_0x3E0);
        fn_801C38B8(buf, -1, 300.0f, 300.0f, 1.8f, 1);
    }

    if (pObj->field_0x13 != 0) {
        // the text rows this switch showed are gone; their row position stays
        f32 y = 260.0f;
        y += 2.0f;
    }

    if (pObj->field_0x15 != 0) {
        s32 count = 0;

        for (s32 i = 0; i < pObj->pStates->count; i++) {
            if (pObj->pStates->flags[i] != 0) {
                count++;
            }
        }

        sprintf(buf, lbl_80392BA8 + 0x51, count);
        fn_801C38B8(buf, -1, 300.0f, 260.0f, 2.0f, 1);

        sprintf(buf, lbl_80392BA8 + 0x3C, pObj->pStates->field_0xDC);
        fn_801C38B8(buf, -1, 300.0f, 300.0f, 1.8f, 1);
    }
}


void* operator new(u32 size);

/**
 * @brief Builds the scene's sound objects and stores them on this object
 *
 * @param pObj Unknown object
 * @param arg1 Stored at 0x2C
 * @param arg2 Stored at 0x28
 * @param arg3 Stored at 0x08
 * @param arg4 Stored at 0x04
 * @param arg5 Stored at 0x0C
 * @param arg6 Stored at 0x10
 * @param arg7 Stored at 0x14
 * @param arg8 Stored at 0x18
 * @param arg9 Stored at 0x1C
 * @param arg10 Stored at 0x20
 * @param arg11 Stored at 0x24
 */
extern "C" void fn_8032F2B8(Bowling::Unk8032EA58* pObj, void* arg1, void* arg2,
                            void* arg3, void* arg4, void* arg5, void* arg6,
                            void* arg7, void* arg8, void* arg9, void* arg10,
                            void* arg11) {
    pObj->view_0x00.pUnk_0x08 = arg3;
    pObj->view_0x00.pUnk_0x04 = arg4;
    pObj->view_0x00.pUnk_0x0C = arg5;
    pObj->view_0x00.pUnk_0x10 = arg6;
    pObj->view_0x00.pUnk_0x14 = arg7;
    pObj->view_0x00.pUnk_0x18 = arg8;
    pObj->view_0x00.pLaneManager = (Bowling::RPBowGlobalLaneManager*)arg9;
    pObj->view_0x00.pUnk_0x20 = arg10;
    pObj->view_0x00.pContext = (Bowling::RPBowManagerContext*)arg11;
    pObj->view_0x00.pUnk_0x28 = arg2;
    pObj->view_0x00.pUnk_0x2C = arg1;

    pObj->view_0x00.field_0x30 = (u32)new RPBowSoundActor;
    pObj->view_0x34.pUnk_0x34 = new RPBowBallSndObject;
}

/**
 * @brief Sets the first of three slots of this object
 *
 * @param pObj Unknown object
 * @param value Value stored in the slot
 * @param next Value stored in the slot after the cleared one
 */
extern "C" void fn_8032F6A4(Bowling::Unk8032EA58* pObj, u32 value, u32 next) {
    pObj->field_0x70 = next;
    pObj->field_0x68 = 0;
    pObj->field_0x6C = 0;
    pObj->field_0x74 = next;
    pObj->field_0x78 = value;
}

/**
 * @brief Sets the second of three slots of this object
 *
 * @param pObj Unknown object
 * @param value Value stored in the slot
 * @param next Value stored in the slot after the cleared one
 */
extern "C" void fn_8032F6C0(Bowling::Unk8032EA58* pObj, u32 value, u32 next) {
    pObj->field_0x68 = next;
    pObj->field_0x6C = 0;
    pObj->field_0x70 = 0;
    pObj->field_0x74 = next;
    pObj->field_0x78 = value;
}

/**
 * @brief Sets the third of three slots of this object
 *
 * @param pObj Unknown object
 * @param value Value stored in the slot
 * @param next Value stored in the slot after the cleared one
 */
extern "C" void fn_8032F6DC(Bowling::Unk8032EA58* pObj, u32 value, u32 next) {
    pObj->field_0x6C = next;
    pObj->field_0x68 = 0;
    pObj->field_0x70 = 0;
    pObj->field_0x74 = next;
    pObj->field_0x78 = value;
}

// Declarations for fn_8032F6F8
extern "C" void fn_8034F6A0(void* pObj, u32 idx, u8 state);
extern "C" int fn_8034F53C(void* pObj);
extern "C" int fn_8034F570(void* pObj, s32 lane);
extern "C" void fn_80206B30(void* pObj);
extern "C" void fn_80206B24(void* pObj);
extern "C" void fn_801F5014(void* pObj, u32 a, u32 b, f32 c, f32 d, u32 e);
extern "C" void fn_801F4FF8(void* pObj, u32 value);
extern "C" int fn_801F4FA8(void* pObj, u32 value);
extern "C" void fn_801F4FDC(void* pObj, u32 value);
extern "C" void fn_801F8890(void* pObj, u32 value);
extern "C" int fn_801F8748(void* pObj);
extern "C" void fn_801F8750(void* pObj);
extern "C" void fn_801FBEB4(void* pObj);
extern "C" int fn_801FBE84(void* pObj);
extern "C" void fn_801EE840(void* pObj);

extern u8 lbl_804BC218[];
extern u8 lbl_804BF9D0;
extern u8* lbl_804BF730;
extern u8* lbl_804BFA00;

/**
 * @brief Tests whether the sound id names a BGM track
 *
 * @param pSnd Audio manager
 * @param id Sound id
 */
static inline void PlaySoundEffect(RPSndAudioMgr* pSnd, u32 id) {
    if (*(u8*)((u8*)pSnd + 0x970) != 0) {
        const char* pName =
            ((nw4r::snd::SoundArchive*)*(void**)((u8*)pSnd + 0x100))
                ->GetSoundLabelString(id);
        if (pName[7] == 'B' && pName[8] == 'G' && pName[9] == 'M') {
            return;
        }
    }

    ((RPSndAudioMgrVt*)pSnd)->V44((u8*)pSnd + 0x928, id);
}

/**
 * @brief Starts a sound effect and the fanfare that follows it
 *
 * @param pSnd Audio manager
 * @param id Sound id
 * @param fanfareId Fanfare id
 */
static inline void PlaySoundEffectAndFanfare(RPSndAudioMgr* pSnd, u32 id,
                                             u32 fanfareId) {
    PlaySoundEffect(pSnd, id);
    RPSndAudioMgr::instance()->startFanfare(fanfareId);
}

/**
 * @brief Updates the bowling scene from its state object and feeds the render
 * state
 *
 * @param pObj Unknown object
 */
// TODO(fork): 97.77% registers: the three pin-status copies go through
// RPBowPinDefault already; what is left is the callee-saved registers of the
// lane copy loop (retail numbers its base r16 and its offset r14, ours r14/r18)
// and the frame (0xA0 against retail's 0xB0, a five-word copy the render block
// stages on the stack and never reads). The 0x70 object's RPBowPinDefault cast
// wants its class declared.
extern "C" void fn_8032F6F8(Bowling::Unk8032EA58* pObj) {
    u8* p = (u8*)pObj;

    if ((s8)lbl_804BF9D0 == 0) {
        u8* pEntry = lbl_804BC218 + 0x3C;
        do {
            *(s32*)(pEntry + 0x0C) = -1;
            *(s32*)(pEntry + 0x08) = -1;
            *(s32*)(pEntry + 0x04) = -1;
            *(s32*)(pEntry + 0x00) = -1;
            *(s32*)(pEntry + 0x10) = 10;

            for (u8* pSub = pEntry + 0x14; pSub < pEntry + 0x3C; pSub += 0x14) {
                *(s32*)(pSub + 0x0C) = -1;
                *(s32*)(pSub + 0x08) = -1;
                *(s32*)(pSub + 0x04) = -1;
                *(s32*)(pSub + 0x00) = -1;
                *(s32*)(pSub + 0x10) = 10;
            }
            pEntry += 0x4C;
        } while (pEntry < lbl_804BC218 + 0xC1C);

        *(s32*)(lbl_804BC218 + 0xC2C) = -1;
        *(s32*)(lbl_804BC218 + 0xC28) = -1;
        *(s32*)(lbl_804BC218 + 0xC24) = -1;
        *(s32*)(lbl_804BC218 + 0xC20) = -1;
        *(s32*)(lbl_804BC218 + 0xC30) = 10;
        lbl_804BF9D0 = 1;
    }

    s32 counter = *(s32*)(p + 0x30);
    *(s32*)(p + 0x30) = counter + 1;
    *(s32*)(lbl_804BC218 + 0x30) = counter + 1;

    *(s32*)(lbl_804BC218 + 0x04) = pObj->pLaneTable_0x74->VF_0x08();
    if (*(u8*)(p + 0x01) != 0) {
        *(u8*)(lbl_804BC218 + 0x34) = 1;
    } else {
        *(u8*)(lbl_804BC218 + 0x34) = 0;
    }
    *(s32*)(lbl_804BC218 + 0x00) = pObj->pLaneTable_0x74->VF_0x0C();

    s32 value;
    if (*(u8*)(p + 0x1A) != 0) {
        value = -1;
    } else {
        value = pObj->pLaneTable_0x74->VF_0x18();
    }
    *(s32*)(lbl_804BC218 + 0xC3C) = value;
    *(u8*)(lbl_804BC218 + 0xC54) = !*(u8*)(p + 0x25);
    *(u8*)(lbl_804BC218 + 0xC64) = *(u8*)(p + 0x2F);

    if (pObj->pLaneTable_0x68 != NULL) {
        s32 offset = 0;
        u8* pEntry = lbl_804BC218 + 0x3C;
        u8* pBase = lbl_804BC218;
        s32 index = 0;

        *(s32*)(pBase + 0x38) = *(s32*)((u8*)pObj->pLaneTable_0x68 + 0x08);
        do {
            s32 src = 0;
            u8* pDst = pEntry;
            s32 i = 0;

            do {
                memcpy(pDst, (u8*)pObj->pLaneTable_0x68 + offset + src + 0x74, 0x4C);
                i++;
                pDst += 0x4C;
                src += 0x4C;
            } while (i < 0xA);

            u8* pData = (u8*)pObj->pLaneTable_0x68;
            pEntry += 0x2F8;
            s32 row = offset;
            offset += 0x344;
            *(s32*)(pBase + 0x08) =
                *(s32*)(pData + *(s32*)(pData + 0x18) * 0x4C + row + 0xBC);
            pBase += 4;
            *(u8*)(lbl_804BC218 + index + 0x18) = *(u8*)(pData + index + 0x2C);
            index++;
        } while (index < 4);

        s32 laneIdx = pObj->pLaneTable_0x68->VF_0x0C();
        *(u8*)(lbl_804BC218 + 0xC1C) = *(u8*)(*(u8**)((u8*)pObj->pLaneTable_0x68 + 0x28) + laneIdx);
        *(RPBowPinDefault*)(lbl_804BC218 + 0xC20) = pObj->pLaneTable_0x68->field_0x38;
        *(u8*)(lbl_804BC218 + 0xC55) = 0;
        *(s32*)(lbl_804BC218 + 0xC58) = *(s32*)((u8*)pObj->pLaneTable_0x68 + 0x30);
    }

    if (pObj->pUnk_0x70 != NULL) {
        RPBowPinDefault pins = *(RPBowPinDefault*)(pObj->pUnk_0x70 + 0xBC);
        *(RPBowPinDefault*)(lbl_804BC218 + 0xC20) = pins;

        s32 v70 = *(s32*)(pObj->pUnk_0x70 + 0xB4);
        if (v70 < 0) {
            v70 = *(s32*)(pObj->pUnk_0x70 + *(s32*)(pObj->pUnk_0x70 + 0x08) * 0x28 + 0x30);
        }
        *(s32*)(lbl_804BC218 + 0xC38) = v70;
        *(s32*)(lbl_804BC218 + 0xC40) =
            *(s32*)(pObj->pUnk_0x70 + *(s32*)(pObj->pUnk_0x70 + 0x08) * 0x28 + 0x0C);
        *(u8*)(lbl_804BC218 + 0xC44) = 1;
        *(u8*)(lbl_804BC218 + 0xC55) = 0;
        *(s32*)(lbl_804BC218 + 0xC60) = *(s32*)(pObj->pUnk_0x70 + 0xE0);
    } else {
        *(u8*)(lbl_804BC218 + 0xC44) = 0;
    }

    if (pObj->pPinTable_0x6C != NULL) {
        *(RPBowPinDefault*)(lbl_804BC218 + 0xC20) = pObj->pPinTable_0x6C->field_0x38C;

        s32 v6C = *(s32*)((u8*)pObj->pPinTable_0x6C + 0x3CC);
        if (v6C < 0) {
            v6C = *(s32*)((u8*)pObj->pPinTable_0x6C + *(s32*)((u8*)pObj->pPinTable_0x6C + 0x08) * 0xE0 + 0xDC);
        }
        *(s32*)(lbl_804BC218 + 0xC38) = v6C;
        *(s32*)(lbl_804BC218 + 0xC40) =
            *(s32*)((u8*)pObj->pPinTable_0x6C + *(s32*)((u8*)pObj->pPinTable_0x6C + 0x08) * 0xE0 + 0x0C);

        for (s32 i = 0;
             i < *(s32*)((u8*)pObj->pPinTable_0x6C + *(s32*)((u8*)pObj->pPinTable_0x6C + 0x08) * 0xE0 + 0x0C); i++) {
            u8 sound = *(u8*)((u8*)pObj->pPinTable_0x6C + *(s32*)((u8*)pObj->pPinTable_0x6C + 0x08) * 0xE0 + i + 0xE0);
            if (i < 0xA) {
                *(u8*)(lbl_804BC218 + 0xC45 + i) = sound;
            }
        }

        *(s32*)(lbl_804BC218 + 0xC50) =
            *(s32*)((u8*)pObj->pPinTable_0x6C + *(s32*)((u8*)pObj->pPinTable_0x6C + 0x08) * 0xE0 + 0xD8);
        *(u8*)(lbl_804BC218 + 0xC55) = pObj->pPinTable_0x6C->VF_0x10();
        *(s32*)(lbl_804BC218 + 0xC60) = *(s32*)((u8*)pObj->pPinTable_0x6C + 0x3DC);
    }

    *(u8*)(lbl_804BC218 + 0xC34) = *(u8*)(p + 0x23);
    *(u8*)(lbl_804BC218 + 0xC5D) = *(u8*)(p + 0x2C);

    *(u32*)(lbl_804BFA00 + 0xF0) = (u32)lbl_804BC218;

    if (*(u8*)(p + 0x01) != 0) {
        *(u8*)(lbl_804BC218 + 0x34) = 1;
        fn_8034F6A0(lbl_804BFA00, 0, 1);
    } else if (*(u8*)(p + 0x02) != 0) {
        *(u8*)(lbl_804BC218 + 0x34) = 0;
        fn_8034F6A0(lbl_804BFA00, 0, 1);
    } else {
        fn_8034F6A0(lbl_804BFA00, 0, 0);
    }
    fn_8034F6A0(lbl_804BFA00, 1, *(u8*)(p + 0x03));
    fn_8034F6A0(lbl_804BFA00, 2, *(u8*)(p + 0x04));
    fn_8034F6A0(lbl_804BFA00, 3, *(u8*)(p + 0x00));
    fn_8034F6A0(lbl_804BFA00, 4, *(u8*)(p + 0x0D));
    fn_8034F6A0(lbl_804BFA00, 5, *(u8*)(p + 0x06));
    fn_8034F6A0(lbl_804BFA00, 6,
               *(u8*)(p + 0x20) != 0 || *(u8*)(p + 0x1A) != 0);
    fn_8034F6A0(lbl_804BFA00, 7, *(u8*)(p + 0x13));
    fn_8034F6A0(lbl_804BFA00, 8, *(u8*)(p + 0x0D));
    fn_8034F6A0(lbl_804BFA00, 9, *(u8*)(p + 0x21));
    fn_8034F6A0(lbl_804BFA00, 0xA, *(u8*)(p + 0x14));
    fn_8034F6A0(lbl_804BFA00, 0xB, *(u8*)(p + 0x11));
    fn_8034F6A0(lbl_804BFA00, 0xC, *(u8*)(p + 0x1B));
    fn_8034F6A0(lbl_804BFA00, 0xD, *(u8*)(p + 0x09));
    fn_8034F6A0(lbl_804BFA00, 0xE, *(u8*)(p + 0x0B));
    fn_8034F6A0(lbl_804BFA00, 0xF, *(u8*)(p + 0x26));
    fn_8034F6A0(lbl_804BFA00, 0x10, *(u8*)(p + 0x19));
    fn_8034F6A0(lbl_804BFA00, 0x11, *(u8*)(p + 0x08));

    *(u8*)(lbl_804BC218 + 0xC5C) = *(u8*)(p + 0x09);

    if (*(u8*)(p + 0x27) != 0) {
        fn_80206B30(*(void**)((u8*)pObj->field_0x78 + 0x88));
    } else {
        fn_80206B24(*(void**)((u8*)pObj->field_0x78 + 0x88));
    }

    *(u8*)(p + 0x24) = (u8)fn_8034F53C(lbl_804BFA00);
    *(u8*)(p + 0x22) = 0;
    if (fn_8034F570(lbl_804BFA00, -1) != 0) {
        *(u8*)(p + 0x22) = 1;
    }
    if (*(u8*)(p + 0x26) != 0 && *(u8*)(p + 0x22) != 0) {
        *(u8*)(p + 0x26) = 0;
    }

    if (*(u8*)(p + 0x1E) != 0 && *(u8*)(p + 0x52) == 0) {
        PlaySoundEffectAndFanfare(RPSndAudioMgr::instance(), 0x4B, 0x44);
    }

    if (*(u8*)(p + 0x1F) != 0 && *(u8*)(p + 0x53) == 0) {
        if (*(u8*)(p + 0x2D) != 0) {
            PlaySoundEffect(RPSndAudioMgr::instance(), 0x4D);
        } else {
            PlaySoundEffect(RPSndAudioMgr::instance(), 0x4C);
        }
        RPSndAudioMgr::instance()->startFanfare(0x45);
    }

    if (*(u8*)(p + 0x17) != 0 && *(u8*)(p + 0x4B) == 0) {
        PlaySoundEffect(RPSndAudioMgr::instance(), 0x4B);
    }

    if (*(u8*)(p + 0x19) != 0 && *(u8*)(p + 0x4D) == 0) {
        PlaySoundEffect(RPSndAudioMgr::instance(), 0x4E);
    }

    if (*(u8*)(p + 0x1B) != 0 && *(u8*)(p + 0x4F) == 0) {
        PlaySoundEffect(RPSndAudioMgr::instance(), 0x4F);
    }

    if (*(u8*)(p + 0x1A) != 0 && *(u8*)(p + 0x4E) == 0) {
        PlaySoundEffect(RPSndAudioMgr::instance(), 0x2B);
    }

    if (*(u8*)(p + 0x20) != 0 && *(u8*)(p + 0x54) == 0) {
        PlaySoundEffect(RPSndAudioMgr::instance(), 0x2E);
    }

    if (*(u8*)(p + 0x0A) != 0 && *(u8*)(p + 0x3E) == 0) {
        fn_801EE840(*(void**)(p + 0x78));
    }

    if (*(u8*)(p + 0x1C) != 0) {
        if (*(u8*)(p + 0x50) == 0) {
            *(s32*)(p + 0x28) = 0;
        }

        s32 timer = *(s32*)(p + 0x28);
        *(u8*)(p + 0x22) = 0;
        timer++;
        *(s32*)(p + 0x28) = timer;

        if (timer == 0x3C) {
            if (*(u8**)(p + 0x70) != NULL) {
                if (*(u8*)(*(u8**)(p + 0x70) + 0xD4) != 0) {
                    fn_801F8890(*(void**)((u8*)pObj->field_0x78 + 0x70), 0x41);
                } else {
                    fn_801F8890(*(void**)((u8*)pObj->field_0x78 + 0x70), 0x43);
                }
            } else {
                fn_801F8890(*(void**)((u8*)pObj->field_0x78 + 0x70), 0x42);
            }
        }

        if (*(s32*)(p + 0x28) > 0x3C) {
            if (fn_801F8748(*(void**)((u8*)pObj->field_0x78 + 0x70)) == 0) {
                *(u8*)(p + 0x22) = 1;
            }
        }
    } else {
        *(s32*)(p + 0x28) = 0;
    }

    if (*(u8*)(p + 0x1D) != 0) {
        if (*(u8*)(p + 0x51) == 0) {
            fn_801F8750(*(void**)((u8*)pObj->field_0x78 + 0x70));
        }

        *(u8*)(p + 0x22) =
            fn_801F8748(*(void**)((u8*)pObj->field_0x78 + 0x70)) == 0;
    }

    if (*(u8*)(p + 0x0C) != 0) {
        if (*(u8*)(p + 0x40) == 0) {
            fn_801FBEB4(*(void**)((u8*)pObj->field_0x78 + 0x74));
        }

        *(u8*)(p + 0x22) =
            fn_801FBE84(*(void**)((u8*)pObj->field_0x78 + 0x74));
    }

    if (*(u8*)(p + 0x12) != 0) {
        if (*(u8*)(p + 0x46) == 0) {
            fn_801FBEB4(*(void**)((u8*)pObj->field_0x78 + 0x74));
        }

        *(u8*)(p + 0x22) =
            fn_801FBE84(*(void**)((u8*)pObj->field_0x78 + 0x74));
    }

    s32 laneArg = 0x0F;
    if (*(u8*)(p + 0x2D) != 0) {
        laneArg = 0x10;
    }
    u8* pLanes = *(u8**)((u8*)lbl_804BF730 + 0x6C);

    if (*(u8*)(p + 0x1F) != 0 && *(u8*)(p + 0x53) == 0) {
        fn_801F5014(pLanes, 1, laneArg, 0.0f, 150.0f, 0);
    }
    if (*(u8*)(p + 0x1F) != 0) {
        fn_801F4FF8(pLanes, laneArg);
    } else if (fn_801F4FA8(pLanes, laneArg) == 0) {
        fn_801F4FDC(pLanes, laneArg);
    }

    if (*(u8*)(p + 0x17) != 0 && *(u8*)(p + 0x4B) == 0) {
        fn_801F5014(pLanes, 1, 0x11, 0.0f, 150.0f, 0);
    }
    if (*(u8*)(p + 0x17) != 0) {
        fn_801F4FF8(pLanes, 0x11);
    } else if (fn_801F4FA8(pLanes, 0x11) == 0) {
        fn_801F4FDC(pLanes, 0x11);
    }

    ((Bowling::Unk8032EA58*)p)->field_0x34 =
        ((Bowling::Unk8032EA58*)p)->field_0x00;
}

/**
 * @brief Stores a value in the last slot of this object
 *
 * @param pObj Unknown object
 * @param value Value to store
 */
extern "C" void fn_80330824(Bowling::Unk8032EA58* pObj, u32 value) {
    pObj->field_0x80 = value;
}

/**
 * @brief Unused stub
 */
extern "C" void fn_8033082C() {}

extern "C" void* memset(void* pDst, int value, u32 size);

/**
 * @brief Resets the state and saves the previous one
 *
 * @param pObj Unknown object
 */
extern "C" void fn_803305D8(Bowling::Unk8032EA58* pObj) {
    memset(pObj, 0, 0x34);
    pObj->field_0x34 = pObj->field_0x00;
    pObj->field_0x7C = 0;
    pObj->view_0x00.field_0x30 = 0x270f;
}

// Data definitions of this unit (retail .rodata / .bss / .sdata2).
// The .sdata2 float constants are pooled from the literals at their use
// sites in fn_8032F514 and fn_8032F6F8; they are not defined here.

//! Sound effect names read by RPBow_8032ADD8.cpp as lbl_80392B58 and +0x23
extern "C" char lbl_80392B58[80] =
    "SE_TR_Common_Sports_DemoSkipButton\0SE_TR_Common_Sports_DemoSkipButton_TVSP";

//! Japanese debug strings read by fn_8032F514 at offsets 0x26, 0x35, 0x3C, 0x51
extern "C" char lbl_80392BA8[96] = {
    (char)0x82, 'P', (char)0x82, 'o', (char)0x82, (char)0xB3, (char)0x82, (char)0xF1, 0, (char)0x82, 'Q', (char)0x82, 'o', (char)0x82, (char)0xB3, (char)0x82,
    (char)0xDC, 0, (char)0x82, 'R', (char)0x82, 'o', (char)0x82, (char)0xAD, (char)0x82, (char)0xF1, 0, (char)0x82, 'S', (char)0x82, 'o', (char)0x82,
    (char)0xBF, (char)0x82, (char)0xE1, (char)0x82, (char)0xF1, 0, (char)0x83, 'g', (char)0x83, (char)0x89, (char)0x83, 'C', (char)0x83, 'A', (char)0x83, 'Q',
    (char)0x83, 'C', (char)0x83, (char)0x93, 0, '%', 'd', (char)0x83, 's', (char)0x83, (char)0x93, 0, (char)0x91, (char)0xCC, (char)0x97, (char)0xCD,
    (char)0x91, (char)0xAA, (char)0x92, (char)0xE8, (char)0x97, 'p', (char)0x93, (char)0xBE, (char)0x93, '_', ' ', ':', ' ', '%', 'f', ' ',
    0, '%', 'd', ' ', (char)0x89, (char)0xF1, (char)0x90, (char)0xAC, (char)0x8C, (char)0xF7, 0, 0, 0, 0, 0, 0,
};

//! Work block filled by fn_8032F6F8 (0xC68 bytes)
u8 lbl_804BC218[0xC68];

//! Global bowling physics work block, 0x2D0 bytes
Bowling::BowlingPhysicsData lbl_804BCE80;

//! Lane path table of six Entry0x24 records (0xD8 bytes); the Entry0x24
//! type is declared in RPBow_8034656C.cpp, which this unit does not include
u8 lbl_804BD150[0xD8];

//! Lane target positions, six VEC3 (0x48 bytes)
nw4r::math::VEC3 lbl_804BD228[6];
