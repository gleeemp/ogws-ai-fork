// Behaviour-equivalent tier: the bowling scene's per-frame update (fn_8032EB10),
// written from the disassembly; certified by equiv_test, not by bytes.
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPSports/RPBowScene/RPBowSceneObjects.h>
#include <Pack/RPSports/RPBowScene/RPBowSound.h>

// Callees of this unit and of other units, as RPBow_8032EA58.cpp declares them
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

// Globals of the units beside this one
extern "C" u8 lbl_804BF9E0;
extern "C" u8 lbl_804BF9D9;
extern "C" u8 lbl_804BF9F8;
extern "C" void* lbl_804BF740;

/**
 * @brief Flat view of the header of the lane table fn_8032EB10 compares
 *
 * // fabricated: Unk803CA274 covers the pin statuses and the entry array behind
 * its first 0x38 bytes as one unnamed run
 */
struct Unk803CA274Header {
    u8 pad_00[0x8];  // at 0x00
    s32 field_0x08;  // at 0x08
    u8 pad_0C[0xC];  // at 0x0C
    s32 field_0x18;  // at 0x18
};

/**
 * @brief Camera object at unkPtr_0x10, of which this function drives a few members
 *
 * // fabricated: Unk80319C98 is declared inside RPBow_80319C98.cpp; the names
 * here say what fn_8032EB10 does with the offsets the disassembly gives
 */
struct Unk80319C98View {
    u8 pad_000[0x178];          // at 0x000
    void* pScreen;             // at 0x178
    nw4r::math::VEC3 vec_0x17C; // at 0x17C
    nw4r::math::VEC3 vec_0x188; // at 0x188
    u8 pad_194[0x254 - 0x194];  // at 0x194
    u8 field_0x254;            // at 0x254
    u8 pad_255[0x328 - 0x255];  // at 0x255
    s32 field_0x328;           // at 0x328
};

/**
 * @brief Bytes of the saved state that fn_8032EB10 sets
 *
 * // fabricated: Unk8032EA58 keeps them inside its unions' padding, which no
 * member names
 */
struct Unk8032EA58Flags {
    u8 unk_00[0xA];          // at 0x00
    u8 field_0x0A;          // at 0x0A
    u8 unk_0B[0x19 - 0xB];   // at 0x0B
    u8 field_0x19;          // at 0x19
    u8 unk_1A[0x22 - 0x1A];  // at 0x1A
    u8 field_0x22;          // at 0x22
};

/**
 * @brief Advances the bowling scene state machine and updates its parts
 *
 * The setup file beside this body seeds the jump table of the state dispatch:
 * the retail object keeps jumptable_803CA688 as an undefined global, so the
 * harness cannot place it from the object.
 *
 * @param pObj Scene object
 * @return Whether the scene is in state 8
 */
extern "C" bool fn_8032EB10(Bowling::Unk8032EA58* pObj) {
    bool isReady;
    s32 i;
    s32 state;

    ((Bowling::NpcLaneDataHolder*)pObj->view_0x00.pUnk_0x0C)
        ->subData.field_0x14 = Bowling::gBowlingPhysicsData.field_1C;
    *(f32*)((u8*)pObj->view_0x00.pUnk_0x18 + 0x4E8) =
        Bowling::gBowlingPhysicsData.field_1C;

    pObj->view_0x00.pLaneManager->SetLaneUnknownState(
        fn_80347B0C(pObj->view_0x00.pUnk_0x28));
    pObj->view_0x00.pSceneState->field_0x7C =
        fn_80347B0C(pObj->view_0x00.pUnk_0x28);

    lbl_804BF9E0 = 1;
    lbl_804BF9D9 = 1;
    lbl_804BF9F8 = 0;

    isReady = fn_801F54FC(*(void**)((u8*)pObj->view_0x00.pUnk_0x2C + 0x6C)) != 0 ||
              fn_801F54B8(*(void**)((u8*)pObj->view_0x00.pUnk_0x2C + 0x6C)) != 0;

    if (isReady) {
        state = pObj->view_0x34.field_0x3C;
        if (state == 0) {
            fn_8032E71C(pObj);
        } else if (state == 1) {
            fn_8032E528(pObj);
        } else if (state == 2) {
            fn_8032C39C(pObj);
        } else if (state == 3) {
            fn_8032C144(pObj);
        } else if (state == 4) {
            fn_8032BA7C(pObj);
        } else if (state == 5) {
            fn_8032B6B4(pObj);
        } else if (state == 6) {
            if (pObj->view_0x34.field_0x40 == 0) {
                Unk8032EA58Flags* pFlags =
                    (Unk8032EA58Flags*)pObj->view_0x00.pSceneState;
                pFlags->field_0x19 = 1;
                pFlags->field_0x22 = 0;
            }
            if (pObj->view_0x34.field_0x40 == 0xB4) {
                Unk8032EA58Flags* pFlags =
                    (Unk8032EA58Flags*)pObj->view_0x00.pSceneState;
                pFlags->field_0x19 = 0;
                pFlags->field_0x22 = 0;
            }
            if (pObj->view_0x34.field_0x40 == 0xF0) {
                Unk803CA274Header* pLaneHeader =
                    (Unk803CA274Header*)pObj->view_0x00.pLaneState;
                if (pLaneHeader->field_0x08 > pLaneHeader->field_0x18) {
                    pObj->view_0x34.field_0x3C = 9;
                    pObj->view_0x34.field_0x40 = -1;
                } else {
                    pObj->view_0x34.field_0x3C = 1;
                    pObj->view_0x34.field_0x40 = -1;
                    fn_801F5524(*(void**)((u8*)pObj->view_0x00.pUnk_0x2C + 0x6C), 1, 0);
                }
            }
        } else if (state == 7) {
            if (pObj->view_0x34.field_0x40 == 0) {
                void* pLayout = lbl_804BF740;
                for (i = 0; i < (s32)pObj->view_0x00.pLaneState->VF_0x08(); i++) {
                    fn_801F813C(fn_801F9390(pLayout, i), 1);
                }
                Unk8032EA58Flags* pFlags =
                    (Unk8032EA58Flags*)pObj->view_0x00.pSceneState;
                pFlags->field_0x0A = 1;
                pFlags->field_0x22 = 0;
            }
            lbl_804BF9E0 = 0;
            lbl_804BF9D9 = 0;
            lbl_804BF9F8 = 1;
        } else if (state == 9) {
            fn_8032B3D8(pObj);
        }
        pObj->view_0x34.field_0x40++;
    } else {
        fn_8031B3C0(pObj->view_0x00.pUnk_0x10);
        fn_8031F28C(pObj->view_0x00.pUnk_0x0C, 0);
    }

    state = pObj->view_0x34.field_0x3C;
    if (state < 4) {
        if (pObj->bytes_0x70.field_0x72 != 0 || state == 0) {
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
    fn_8031FCB4(&vec, pObj->view_0x00.pUnk_0x0C);
    ((Unk80319C98View*)pObj->view_0x00.pUnk_0x10)->vec_0x17C.x = vec.x;
    ((Unk80319C98View*)pObj->view_0x00.pUnk_0x10)->vec_0x17C.y = vec.y;
    ((Unk80319C98View*)pObj->view_0x00.pUnk_0x10)->vec_0x17C.z = vec.z;

    Bowling::LaneContext* pLane = pObj->view_0x00.pLaneManager->pLanes[0];
    ((Unk80319C98View*)pObj->view_0x00.pUnk_0x10)->vec_0x188.x =
        pLane->throwContext.ballMtx[0][3];
    ((Unk80319C98View*)pObj->view_0x00.pUnk_0x10)->vec_0x188.y =
        pLane->throwContext.ballMtx[1][3];
    ((Unk80319C98View*)pObj->view_0x00.pUnk_0x10)->vec_0x188.z =
        pLane->throwContext.ballMtx[2][3];
    fn_8031B3F4(pObj->view_0x00.pUnk_0x10);

    state = ((Unk80319C98View*)pObj->view_0x00.pUnk_0x10)->field_0x328;
    bool isPlayerTurn =
        (state >= 3 && state <= 6) || (state >= 10 && state <= 17);
    ((Bowling::SceneObjectManager*)pObj->view_0x00.pUnk_0x08)
        ->entities.unkPtr_0x04->field_0x48 = isPlayerTurn ? 0 : -1;

    if (pObj->view_0x34.field_0x3C == 5) {
        fn_8032B558(pObj,
                    ((Unk80319C98View*)pObj->view_0x00.pUnk_0x10)->field_0x254 != 0 ||
                        pObj->view_0x34.field_0x40 < 0x1E);
    }
    if (pObj->view_0x34.field_0x3C == 7) {
        fn_8032B558(
            pObj, ((Unk80319C98View*)pObj->view_0x00.pUnk_0x10)->field_0x254);
    }
    if (pObj->view_0x34.field_0x3C == 3) {
        fn_8032B558(pObj,
                    ((Unk80319C98View*)pObj->view_0x00.pUnk_0x10)->field_0x254 != 0 ||
                        pObj->bytes_0x70.unk70 != 0);
    }

    ((Bowling::SceneObjectManager*)pObj->view_0x00.pUnk_0x08)
        ->entities.balls[0]->alpha = fn_8031B388(pObj->view_0x00.pUnk_0x10);

    state = ((Unk80319C98View*)pObj->view_0x00.pUnk_0x10)->field_0x328;
    isPlayerTurn = (state >= 3 && state <= 6) || (state >= 10 && state <= 17);
    // the header types the first argument as int; retail passes the camera pointer in r4
    pObj->view_0x00.pLaneManager->UpdateLaneItems(
        (int)pObj->view_0x00.pUnk_0x10,
        ((Unk80319C98View*)pObj->view_0x00.pUnk_0x10)->pScreen,
        (Bowling::SomeUnkManager0*)pObj->view_0x00.pUnk_0x08, isPlayerTurn);

    fn_8031663C(pObj->view_0x00.pUnk_0x08,
                ((Unk80319C98View*)pObj->view_0x00.pUnk_0x10)->pScreen,
                pObj->view_0x00.pUnk_0x10);
    fn_8032F6F8(pObj->view_0x00.pSceneState);

    return pObj->view_0x34.field_0x3C == 8;
}
