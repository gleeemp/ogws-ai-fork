#include <Pack/RPSports/RPBowScene/bowling.h>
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
extern "C" void fn_8031663C(void* pObj, void* pArg);
extern "C" void fn_8032F6F8(void* pObj);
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

    isReady = false;
    if (fn_801F54FC(*(void**)((u8*)pObj->view_0x00.pUnk_0x2C + 0x6C)) != 0 ||
        fn_801F54B8(*(void**)((u8*)pObj->view_0x00.pUnk_0x2C + 0x6C)) != 0) {
        isReady = true;
    }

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
                for (i = 0;
                     i < (*(s32(**)(void*))(*(u8**)pObj->view_0x00.pUnk_0x14 + 0x8))(
                             pObj->view_0x00.pUnk_0x14);
                     i++) {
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
            (*(void (**)(void*, int))(*(u8**)pObj->view_0x00.field_0x30 + 0x4C))(
                (void*)pObj->view_0x00.field_0x30, 0x39);
        } else {
            (*(void (**)(void*, int))(*(u8**)pObj->view_0x00.field_0x30 + 0x4C))(
                (void*)pObj->view_0x00.field_0x30, 0x3D);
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
    fn_8031FCB4(&vec, pObj->view_0x00.pUnk_0x0C);
    u8* pModel = (u8*)pObj->view_0x00.pUnk_0x10;
    *(f32*)(pModel + 0x17C) = vec.x;
    *(f32*)(pModel + 0x180) = vec.y;
    *(f32*)(pModel + 0x184) = vec.z;

    u8* pLane = *(u8**)((u8*)pObj->view_0x00.pLaneManager + 0x4);
    u8* pModel2 = (u8*)pObj->view_0x00.pUnk_0x10;
    *(f32*)(pModel2 + 0x188) = *(f32*)(pLane + 0x1F08);
    *(f32*)(pModel2 + 0x18C) = *(f32*)(pLane + 0x1F18);
    *(f32*)(pModel2 + 0x190) = *(f32*)(pLane + 0x1F28);
    fn_8031B3F4((u8*)pObj->view_0x00.pUnk_0x10);

    s32 state = *(s32*)((u8*)pObj->view_0x00.pUnk_0x10 + 0x328);
    bool isPlayerTurn = (state >= 3 && state <= 6) || (state >= 10 && state <= 17);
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
    isPlayerTurn = (state >= 3 && state <= 6) || (state >= 10 && state <= 17);
    pObj->view_0x00.pLaneManager->UpdateLaneItems(
        (int)(u8*)pObj->view_0x00.pUnk_0x10, *(void**)((u8*)pObj->view_0x00.pUnk_0x10 + 0x178),
        (Bowling::SomeUnkManager0*)pObj->view_0x00.pUnk_0x08, isPlayerTurn);

    fn_8031663C(pObj->view_0x00.pUnk_0x08, *(void**)((u8*)pObj->view_0x00.pUnk_0x10 + 0x178));
    fn_8032F6F8(pObj->view_0x00.pUnk_0x04);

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
// TODO(fork): 99.29% registers: pObj lands in r28 instead of r29 and count in r29 instead of r30; every instruction otherwise matches.
extern "C" void fn_8032EFFC(Bowling::Unk8032EA58* pObj, s32 count, void* value,
                            u8* pFlags, void* flag, void* unused, s32 state) {
    Unk8032EFFCSub* pSub;
    s32 v;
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
    v = 9;
    if (state >= 0) {
        v = state;
    }
    pSub->field_0x18 = v;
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

    for (i = 0; i < 4; i++) {
        fn_803472EC(*(void**)((u8*)pObj->view_0x00.pUnk_0x08 + 0x94 + i * 4));
    }
    for (i = 0; i < 4; i++) {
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

/**
 * @brief Updates the bowling scene from its state object and feeds the render state
 *
 * @param pObj Unknown object
 */
// TODO(fork): 0% big: only the setup and the first two state blocks are ported; the rest of the update (sound cues, the per-object flags and the state copies) is not written yet.
extern "C" void fn_8032F6F8(void* pObj) {
    extern u8 lbl_804BC218[];
    extern u8 lbl_804BF9D0;
    u8* p = (u8*)pObj;

    if ((s8)lbl_804BF9D0 == 0) {
        u8* pEntry = lbl_804BC218 + 0x3C;
        while (pEntry < lbl_804BC218 + 0xC1C) {
            *(s32*)(pEntry + 0xC) = -1;
            *(s32*)(pEntry + 0x8) = -1;
            *(s32*)(pEntry + 0x4) = -1;
            *(s32*)(pEntry + 0x0) = -1;
            *(s32*)(pEntry + 0x10) = 10;
            for (u8* pSub = pEntry + 0x14; pSub < pEntry + 0x3C; pSub += 0x14) {
                *(s32*)(pSub + 0xC) = -1;
                *(s32*)(pSub + 0x8) = -1;
                *(s32*)(pSub + 0x4) = -1;
                *(s32*)(pSub + 0x0) = -1;
                *(s32*)(pSub + 0x10) = 10;
            }
            pEntry += 0x4C;
        }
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

    u8* p74 = *(u8**)(p + 0x74);
    *(s32*)(lbl_804BC218 + 0x4) =
        (*(s32(**)(void*, s32))(*(u8**)p74 + 0x8))(p74, counter);
    *(u8*)(lbl_804BC218 + 0x34) = (*(u8*)(p + 0x1) != 0) ? 1 : 0;
    *(s32*)(lbl_804BC218 + 0x0) = (*(s32(**)(void*))(*(u8**)p74 + 0xC))(p74);

    s32 value;
    if (*(u8*)(p + 0x1A) != 0) {
        value = -1;
    } else {
        value = (*(s32(**)(void*))(*(u8**)p74 + 0x18))(p74);
    }
    *(s32*)(lbl_804BC218 + 0xC3C) = value;
    *(u8*)(lbl_804BC218 + 0xC54) = (*(u8*)(p + 0x25) == 0);
    *(u8*)(lbl_804BC218 + 0xC64) = *(u8*)(p + 0x2F);

    u8* p68 = *(u8**)(p + 0x68);
    if (p68 != NULL) {
        u8* pBase = lbl_804BC218;
        u8* pEntry = lbl_804BC218 + 0x3C;
        s32 index = 0;
        s32 offset = 0;

        *(s32*)(pBase + 0x38) = *(s32*)(p68 + 0x8);
        do {
            u8* pDst = pEntry;
            s32 i = 0;
            s32 src = 0;
            do {
                memcpy(pDst, p68 + offset + src + 0x74, 0x4C);
                i++;
                pDst += 0x4C;
                src += 0x4C;
            } while (i < 0xA);

            u8* pData = *(u8**)(p + 0x68);
            pEntry += 0x2F8;
            s32 row = offset;
            offset += 0x344;
            *(s32*)(pBase + 0x8) =
                *(s32*)(pData + *(s32*)(pData + 0x18) * 0x4C + row + 0xBC);
            pBase += 4;
            *(u8*)(lbl_804BC218 + index + 0x18) = *(u8*)(pData + index + 0x2C);
            index++;
        } while (index < 4);

        p68 = *(u8**)(p + 0x68);
        s32 laneIdx = (*(s32(**)(void*))(*(u8**)p68 + 0xC))(p68);
        *(u8*)(lbl_804BC218 + 0xC1C) = *(u8*)(*(u8**)(p68 + 0x28) + laneIdx);
        *(s32*)(lbl_804BC218 + 0xC20) = *(s32*)(p68 + 0x38);
        *(s32*)(lbl_804BC218 + 0xC24) = *(s32*)(p68 + 0x3C);
        *(s32*)(lbl_804BC218 + 0xC28) = *(s32*)(p68 + 0x40);
        *(s32*)(lbl_804BC218 + 0xC2C) = *(s32*)(p68 + 0x44);
        *(s32*)(lbl_804BC218 + 0xC30) = *(s32*)(p68 + 0x48);
        *(u8*)(lbl_804BC218 + 0xC55) = 0;
        *(s32*)(lbl_804BC218 + 0xC58) = *(s32*)(p68 + 0x30);
    }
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
