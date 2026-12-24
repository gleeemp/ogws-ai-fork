#include <Pack/RPGraphics.h>
#include <Pack/RPGraphics/RPGrpDrawPathShadowTexture.h>
#include <Pack/RPGraphics/RPGrpShadowTexture.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPSports/RPBowScene/RPBowScene.h>
#include <Pack/RPKernel.h>
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPKernel/RPSysKokeshiManager.h>
#include <Pack/RPKernel/RPSysMiddleDB.h>
#include <Pack/RPKernel/RPSysMiddleDBGenInfo.h>
#include <Pack/RPUtility/RPUtlLytBase.h>
#include <Pack/RPUtility/RPUtlRandom.h>
#include <string.h>

// Declarations of functions defined in other units
extern "C" void fn_801B1A94(RPGrpModelScene* pScene,
                            RPGrpProjectionObject* pObj);
extern "C" void fn_801B1AAC(RPGrpModelScene* pScene,
                            RPGrpProjectionObject* pObj);
extern "C" void fn_801C3574(void* pObj);

/**
 * @brief Host I/O socket of the bowling scene
 * @details Its vtable at lbl_803CA3B0 has the socket's three slots only.
 */
class Unk803CA3B0 : public IRPSysHostIOSocket {
public:
    virtual ~Unk803CA3B0();  // at 0x8
};

/**
 * @brief Scene object manager, as seen by this unit
 * @details The manager holds the whole scene object list as one flat run of
 * 0x78 pointers, which the loops of this unit walk in full.
 */
struct SceneObjectManagerView {
    u8 pad_00[0x4];                   // at 0x0
    ISceneSubObject* pObjects[0x78];  // at 0x4, size 0x1E0
    u8 pad_1E4[0x8];                  // at 0x1E4
    void* unkPtr_0x1EC;               // at 0x1EC
    u8 field_0x1F0;                   // at 0x1F0
    u8 field_0x1F1;                   // at 0x1F1
    u8 field_0x1F2;                   // at 0x1F2
    u8 field_0x1F3;                   // at 0x1F3
    u8 field_0x1F4;                   // at 0x1F4
    u8 pad_1F5[0x3];                  // at 0x1F5
    RPGrpProjectionObject* unkPtr_0x1F8;  // at 0x1F8
    RPGrpProjectionObject* unkPtr_0x1FC;  // at 0x1FC
};

/**
 * @brief Does nothing unless a subclass overrides it
 */
void ISceneSubObject::VF_0x18() {}

/**
 * @brief Does nothing unless a subclass overrides it
 */
void ISceneSubObject::VF_0x20(u32) {}

/**
 * @brief Does nothing unless a subclass overrides it
 */
void ISceneSubObject::VF_0x1C(u32) {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80316638() {}

// fn_801C3574 is declared with one argument above, for fn_80316A48; its real
// signature (RPUtlLytBase.cpp) is a frustum and a camera after the object.
typedef void (*Fn801C3574)(void* pObj, void* pFrustum, void* pCamera);

/**
 * @brief Gets the position of the ball in the world
 *
 * @param pBall Ball
 */
// fabricated
static inline nw4r::math::VEC3 GetBallPosition(const Bowling::RPBowActiveBall* pBall) {
    return nw4r::math::VEC3(pBall->mtx._03, pBall->mtx._13, pBall->mtx._23);
}

/**
 * @brief Sets the light direction of the scene's shadow textures and updates
 * their shadow model lists
 *
 * @param pMgr Scene object manager
 * @param pFrustum View frustum the culling directions are built from
 * @param pCamera Camera the directions are transformed with
 */
extern "C" void fn_8031663C(Bowling::SceneObjectManager* pMgr, void* pFrustum,
                            void* pCamera) {
    if (pMgr->isComplete != 0) {
        Bowling::RPBowActiveBall* pBall = pMgr->entities.balls[0];
        f32 scale = GetBallPosition(pBall).x / pMgr->field_0x210;

        if (scale < -1.0f) {
            scale = -1.0f;
        }
        if (scale > 1.0f) {
            scale = 1.0f;
        }

        nw4r::math::VEC3 lightDir(scale * pMgr->field_0x214, -0.5f, 0.2f);
        ((RPGrpShadowTexture*)pMgr->obj208Data)->SetLightDir(lightDir);
    } else {
        nw4r::math::VEC3 lightDir(0.0f, -0.5f, 0.2f);
        ((RPGrpShadowTexture*)pMgr->obj208Data)->SetLightDir(lightDir);
    }

    ((RPGrpShadowTexture*)pMgr->obj208Data)->ResetList();
    ((RPGrpShadowTexture*)pMgr->field_0x20C)->ResetList();

    ((Fn801C3574)fn_801C3574)(pMgr->unkPtr_0x1EC, pFrustum, pCamera);

    ISceneSubObject* pObj;

    if (pMgr->entities.unkPtr_0x04 != NULL && pMgr->field_0x1E4 != 0) {
        ((ISceneSubObject*)pMgr->entities.unkPtr_0x04)
            ->VF_0x10(pMgr->unkPtr_0x1EC);
    }

    for (int i = 0; i < 7 && pMgr->field_0x1E7 != 0; i++) {
        pObj = (ISceneSubObject*)pMgr->entities.balls[i];

        if (pObj != NULL) {
            pObj->VF_0x10(pMgr->unkPtr_0x1EC);
        }
    }

    if (pMgr->field_0x1F2 != 0) {
        for (int i = 0; i < 0x12 && pMgr->field_0x1E6 != 0; i++) {
            pObj = (ISceneSubObject*)pMgr->entities.npcs[i];

            if (pObj != NULL) {
                pObj->VF_0x10(pMgr->unkPtr_0x1EC);
            }
        }

        for (int i = 0; i < 4 && pMgr->field_0x1E6 != 0; i++) {
            pObj = (ISceneSubObject*)pMgr->entities.playerLaneNpcs[i];

            if (pObj != NULL) {
                pObj->VF_0x10(pMgr->unkPtr_0x1EC);
            }
        }

        for (int i = 0; i < 4 && pMgr->field_0x1EB != 0; i++) {
            pObj = (ISceneSubObject*)pMgr->entities.ballReturns[i];

            if (pObj != NULL) {
                pObj->VF_0x10(pMgr->unkPtr_0x1EC);
            }
        }

        for (int i = 0; i < 4 && pMgr->field_0x1E6 != 0; i++) {
            pObj = (ISceneSubObject*)pMgr->entities.BackgroundNpcs[i];

            if (pObj != NULL) {
                pObj->VF_0x10(pMgr->unkPtr_0x1EC);
            }
        }
    }

    if (pMgr->field_0x1F4 != 0 && pMgr->field_0x1E8 != 0) {
        if (pMgr->isComplete != 0) {
            pObj = (ISceneSubObject*)pMgr->entities.unkPtr_0x10;

            if (pObj != NULL) {
                pObj->VF_0x10(pMgr->unkPtr_0x1EC);
            }
        } else if (pMgr->field_0x1F1 != 0 &&
                   pMgr->entities.unkPtrs_0x14[0] != NULL) {
            for (int i = 0; i < 7; i++) {
                ((ISceneSubObject*)pMgr->entities.unkPtrs_0x14[i])
                    ->VF_0x10(pMgr->unkPtr_0x1EC);
            }
        }
    }

    if (pMgr->field_0x1F3 != 0) {
        for (int i = 0; i < 7 && pMgr->field_0x1E9 != 0; i++) {
            pObj = (ISceneSubObject*)pMgr->entities.setters[i];

            if (pObj != NULL) {
                pObj->VF_0x10(pMgr->unkPtr_0x1EC);
            }
        }
    }

    if (pMgr->field_0x1EA != 0) {
        for (int i = 0; i < 0x40; i++) {
            pObj = (ISceneSubObject*)pMgr->entities.unkPtrs2[i];

            if (pObj != NULL) {
                pObj->VF_0x10(pMgr->unkPtr_0x1EC);
            }
        }
    }

    pObj = (ISceneSubObject*)pMgr->entities.trajectoryGuide;

    if (pObj != NULL) {
        pObj->VF_0x10(pMgr->unkPtr_0x1EC);
    }
}

/**
 * @brief Unused stub
 */
extern "C" void fn_80316A44() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80316B04() {}

/**
 * @brief Sets up the translucent snapshot of the first draw path and its blend
 * factor on every object of the scene
 *
 * @param pMgr Scene object manager
 * @param state Scene state, 1 for the loose path
 * @param value Blend input
 */
extern "C" void fn_8031641C(SceneObjectManagerView* pMgr, u32 state, f32 value) {
    RPGrpDrawPathManager* pPathMgr;
    RPGrpDrawPathXluSnap* pPath;

    if (state != 1) {
        for (int i = 0; i < 0x78; i++) {
            if (pMgr->pObjects[i] != NULL) {
                pMgr->pObjects[i]->VF_0x1C(0);
            }
        }

        return;
    }

    for (int i = 0; i < 0x78; i++) {
        if (pMgr->pObjects[i] != NULL) {
            pMgr->pObjects[i]->VF_0x1C(1);
            pMgr->pObjects[i]->VF_0x20(0);
        }
    }

    if (state == 1) {
        if (value < 0.95f) {
            pMgr->pObjects[1]->VF_0x20(1);
            pMgr->pObjects[11]->VF_0x20(1);
        }
    }

    pPathMgr = RPGrpModelManager::GetCurrent()->GetDrawPathManager(0);
    pPath = pPathMgr->GetDrawPathXluSnap();

    if (state == 1 && value < 0.95f) {
        pPath->On();

        pPath->GetXluSnap()->BYTE_0x7D = (u8)(s32)(255.0f * value);
        pPath->GetXluSnap()->BYTE_0x7C |= 4;
    } else {
        pPath->Off();

        pPath->GetXluSnap()->BYTE_0x7D = 0;
    }
}

/**
 * @brief Resets the snapshot of every object of the scene
 *
 * @param pMgr Scene object manager
 */
extern "C" void fn_803165D8(SceneObjectManagerView* pMgr) {
    for (int i = 0; i < 0x78; i++) {
        if (pMgr->pObjects[i] != NULL) {
            pMgr->pObjects[i]->VF_0x14();
        }
    }
}

/**
 * @brief Resets every object of the scene and flags the scene as being set up
 *
 * @param pMgr Scene object manager
 */
extern "C" void fn_80316A7C(SceneObjectManagerView* pMgr) {
    for (int i = 0; i < 0x78; i++) {
        if (pMgr->pObjects[i] != NULL) {
            pMgr->pObjects[i]->VF_0x0C();
        }
    }

    pMgr->field_0x1F0 = 0;
    pMgr->field_0x1F1 = 0;
    pMgr->field_0x1F2 = 0;
    pMgr->field_0x1F3 = 1;
    pMgr->field_0x1F4 = 1;
}

/**
 * @brief Sets the reverse culling of the mirrored model groups of one lane
 *
 * @param pMgr Scene object manager
 * @param index Lane index
 * @param flag Unknown flag
 */
extern "C" void fn_80316B08(SceneObjectManagerView* pMgr, int index, u8 flag) {
    RPSysKokeshi* pKokeshiB;
    Bowling::NpcLaneDataHolder* pLaneData =
        (Bowling::NpcLaneDataHolder*)pMgr->pObjects[1];
    RPSysKokeshi** ppKokeshi = pLaneData->mpKokeshi[index];

    RPSysKokeshi* pKokeshiA = ppKokeshi[0];
    pKokeshiB = ppKokeshi[1];

    if (flag == 0) {
        pKokeshiA->GetBodyModel()->SetReverseCulling(true);
        pKokeshiB->GetBodyModel()->SetReverseCulling(true);
        pKokeshiB->GetNigaoeModel()->SetReverseCulling(true);
    } else {
        pKokeshiA->GetBodyModel()->SetReverseCulling(false);
        pKokeshiB->GetBodyModel()->SetReverseCulling(false);
        pKokeshiB->GetNigaoeModel()->SetReverseCulling(true);
    }

    pLaneData->flags[index] = flag;
}

/**
 * @brief Flags the scene as complete and submits its two draw objects
 *
 * @param pMgr Scene object manager
 * @param flag Whether the scene is complete
 */
extern "C" void fn_80316C04(SceneObjectManagerView* pMgr, u32 flag) {
    pMgr->field_0x1F0 = flag;

    if ((u8)flag != 0) {
        fn_801B1A94(RPGrpModelManager::GetCurrent()->GetModelScene(0),
                    pMgr->unkPtr_0x1F8);
        fn_801B1AAC(RPGrpModelManager::GetCurrent()->GetModelScene(0),
                    pMgr->unkPtr_0x1FC);
    } else {
        fn_801B1A94(RPGrpModelManager::GetCurrent()->GetModelScene(0),
                    pMgr->unkPtr_0x1FC);
        fn_801B1AAC(RPGrpModelManager::GetCurrent()->GetModelScene(0),
                    pMgr->unkPtr_0x1F8);
    }
}

/**
 * @brief Destructor
 */
Unk803CA3B0::~Unk803CA3B0() {}

namespace Bowling {

/**
 * @brief Positions the layout of the scene object manager
 *
 * @param pSomeMgr Scene object manager
 * @return Target matrix of the layout
 */
nw4r::math::MTX34* fn_80316A48(SomeUnkManager0* pSomeMgr, void*, int) {
    SceneObjectManagerView* pMgr = (SceneObjectManagerView*)pSomeMgr;

    fn_801C3574(pMgr->unkPtr_0x1EC);

    return (nw4r::math::MTX34*)pMgr->unkPtr_0x1EC;
}

} // namespace Bowling

// Declarations of functions defined in other units
extern "C" s32 fn_801F8E04(void* pMgr);
extern "C" void fn_80320968(Bowling::NpcLaneDataHolder* pLaneData);
extern "C" void fn_80320944(Bowling::NpcLaneDataHolder* pLaneData, int index,
                            RPSysKokeshi* pKokeshi1, RPSysKokeshi* pKokeshi2);
extern "C" void fn_803344BC(Bowling::NpcContext* pNpc, RPSysKokeshi* pKokeshi1,
                            RPSysKokeshi* pKokeshi2);
extern "C" void fn_803474E4(Bowling::RPBowPlayerLaneNpc* pNpc,
                            RPSysKokeshi* pKokeshi1, RPSysKokeshi* pKokeshi2,
                            int index);
extern "C" void* lbl_804BF730;

/**
 * @brief Builds the scene object manager: its Mii databases, its objects and
 * its two shadow textures
 *
 * @param pMgr Scene object manager
 * @param pScene Bowling scene
 * @param flag Scene flag stored at 0x204
 * @param count Number of Kokeshi to place
 */
// TODO(fork): 97.37% registers: every instruction agrees once the callee-saved
// names are read past, so what is left is the allocator (pValidDB sits in r24
// where retail keeps it in r17, and the shuffle loop's RNG copies follow it),
// PinSetter's inlined constructor (the struct has no virtual base yet, so one
// base call is missing) and the socket base's secondary vtable, at 0xC here
// and 0x24 in retail (RPBowBackgroundNpcManager's own vtable count).
extern "C" void fn_80318EB0(Bowling::SceneObjectManager* pMgr,
                            RPBowScene* pScene, u8 flag, int count) {
    pMgr->field_0x204 = flag;
    pMgr->unkPtr_0x200 = pScene;
    memset(&pMgr->entities, 0, sizeof(pMgr->entities));

    int counts[3];
    RPSysMiddleDB* pValidDB;

    RPSysMiddleDB* pMiddleDB;
    {
        RPSysMiddleDBGenInfo genInfo;
        genInfo.SetType(RFLMiddleDBType_HiddenRandom);
        genInfo.SetSize(0x22);
        pMiddleDB = new RPSysMiddleDB(&genInfo);
        counts[1] = pMiddleDB->GetStoredNum();
    }

    u16 validNum = RPSysKokeshiManager::GetOfficialDBValidNum();
    counts[0] = validNum;

    if (validNum != 0) {
        RPSysMiddleDBGenInfo validInfo;
        validInfo.SetType(RFLMiddleDBType_Random);
        validInfo.SetSize(counts[0] + 4);
        pValidDB = new RPSysMiddleDB(&validInfo);
    } else {
        pValidDB = NULL;
    }

    void* pMiiMgr = *(void**)((u8*)lbl_804BF730 + 0x90);
    RPSysMiddleDB* pFriendDB = *(RPSysMiddleDB**)((u8*)pMiiMgr + 8);
    counts[2] = fn_801F8E04(pMiiMgr);
    u8* pOrder = new u8[counts[2]];

    for (int i = 0; i < counts[2]; i++) {
        pOrder[i] = i;
    }

    for (int i = 0; i < 100; i++) {
        int a = RPUtlRandom::getU32(counts[2]);
        int b = RPUtlRandom::getU32(counts[2]);

        if (a >= 0 && a < counts[2] && b >= 0 && b < counts[2]) {
            u8 tmp = pOrder[a];
            pOrder[a] = pOrder[b];
            pOrder[b] = tmp;
        }
    }

    RPSysKokeshiLocation locations[3];
    locations[0].SetDataSource(RFLDataSource_Official);
    locations[0].SetMiddleDB(pValidDB);
    locations[1].SetDataSource(RFLDataSource_Middle);
    locations[1].SetMiddleDB(pMiddleDB);
    locations[2].SetDataSource(RFLDataSource_Middle);
    locations[2].SetMiddleDB(pFriendDB);

    pMgr->unkPtr_0x1EC = new Unk801C3574;

    Bowling::NpcLaneDataHolder* pLaneData = new Bowling::NpcLaneDataHolder;
    pMgr->entities.npcLaneData = pLaneData;
    fn_80320968(pLaneData);

    for (int i = 0; i < 4; i++) {
        RPSysKokeshiGenInfo info;

        if (i < count) {
            info.SetGenType(RPSysKokeshiManager::GenType_Player);
            info.SetPlayerNo(i);
        } else {
            for (int j = 0; j < 3; j++) {
                if (counts[j] > 0) {
                    info.SetGenType(RPSysKokeshiManager::GenType_Friend);
                    info.SetLocation(locations[j]);

                    if (j == 2) {
                        pFriendDB->SetCurrentIndex(pOrder[counts[j] - 1]);
                    }

                    counts[j]--;
                    break;
                }
            }
        }

        info.SetBodyType(2);
        info.SetHandType(1);
        info.SetViewNo(1);
        info.SetBufferOption(0x10);
        info.SetExpressionFlag(0x21);

        RPSysKokeshi* pKokeshi = new RPSysKokeshi(&info);
        info = pKokeshi->GetGenInfo();
        info.SetGenType(RPSysKokeshiManager::GenType_Direct);
        info.SetExpressionFlag(1);
        RPSysKokeshi* pKokeshi2 = new RPSysKokeshi(&info);

        fn_80320944(pLaneData, i, pKokeshi, pKokeshi2);

        info.SetBodyType(0);
        info.SetExpressionFlag(1);
        info.SetResolution(RFLResolution_64);

        RPSysKokeshi* pKokeshiA = new RPSysKokeshi(&info);
        info = pKokeshiA->GetGenInfo();
        info.SetResolution(RFLResolution_64);
        info.SetExpressionFlag(1);
        RPSysKokeshi* pKokeshiB = new RPSysKokeshi(&info);

        Bowling::RPBowPlayerLaneNpc* pPlayerNpc =
            new Bowling::RPBowPlayerLaneNpc;
        fn_803474E4(pPlayerNpc, pKokeshiA, pKokeshiB, i);
        pMgr->entities.playerLaneNpcs[i] = pPlayerNpc;
    }

    if (pMgr->field_0x204 != 0) {
        for (int i = 0; i < 0x12; i++) {
            Bowling::NpcContext* pNpc = new Bowling::NpcContext;
            pMgr->entities.npcs[i] = pNpc;

            RPSysKokeshiGenInfo info;
            for (int j = 1; j < 3; j++) {
                if (counts[j] > 0) {
                    info.SetGenType(RPSysKokeshiManager::GenType_Friend);
                    info.SetLocation(locations[j]);

                    if (j == 2) {
                        pFriendDB->SetCurrentIndex(pOrder[counts[j] - 1]);
                    }

                    counts[j]--;
                    break;
                }
            }

            info.SetBodyType(0);
            info.SetHandType(1);
            info.SetViewNo(1);
            info.SetBufferOption(0x10);
            info.SetExpressionFlag(3);

            RPSysKokeshi* pKokeshi = new RPSysKokeshi(&info);
            info = pKokeshi->GetGenInfo();
            info.SetGenType(RPSysKokeshiManager::GenType_Direct);
            info.SetResolution(RFLResolution_64);
            info.SetExpressionFlag(1);
            RPSysKokeshi* pKokeshi2 = new RPSysKokeshi(&info);
            fn_803344BC(pNpc, pKokeshi, pKokeshi2);

            if (i == 5) {
                for (int j = 0; j < 4; j++) {
                    Bowling::RPBowBackgroundNpcManager* pBgNpc =
                        new Bowling::RPBowBackgroundNpcManager;
                    pMgr->entities.BackgroundNpcs[j] = pBgNpc;
                    pBgNpc->InitializeConfig(j);

                    for (int k = 0; k < 2; k++) {
                        RPSysKokeshiGenInfo bgInfo;
                        for (int m = 1; m < 3; m++) {
                            if (counts[m] > 0) {
                                bgInfo.SetGenType(
                                    RPSysKokeshiManager::GenType_Friend);
                                bgInfo.SetLocation(locations[m]);

                                if (m == 2) {
                                    pFriendDB->SetCurrentIndex(
                                        pOrder[counts[m] - 1]);
                                }

                                counts[m]--;
                                break;
                            }
                        }

                        bgInfo.SetBodyType(0);
                        bgInfo.SetHandType(1);
                        bgInfo.SetViewNo(1);
                        bgInfo.SetBufferOption(0x10);
                        bgInfo.SetResolution(RFLResolution_64);

                        RPSysKokeshi* pA = new RPSysKokeshi(&bgInfo);
                        bgInfo = pA->GetGenInfo();
                        bgInfo.SetGenType(RPSysKokeshiManager::GenType_Direct);
                        RPSysKokeshi* pB = new RPSysKokeshi(&bgInfo);

                        // TODO(fork): the four models of the kokeshi are the
                        // model group's in the original class hierarchy.
                        pBgNpc->SetModelGroups(
                            k, (Bowling::NpcModelGroup*)pA,
                            (Bowling::NpcModelGroup*)pB);
                    }
                }
            }
        }
    }

    for (int i = 0; i < 7; i++) {
        pMgr->entities.setters[i] = new Bowling::PinSetter;
    }

    pMgr->field_0x1E4 = 1;
    pMgr->field_0x1E5 = 1;
    pMgr->field_0x1E6 = 1;
    pMgr->field_0x1E7 = 1;
    pMgr->field_0x1E8 = 1;
    pMgr->field_0x1E9 = 1;
    pMgr->field_0x1EA = 1;
    pMgr->field_0x1EB = 1;

    pMgr->field_0x210 = 4.0f;
    pMgr->field_0x214 = 0.07f;

    pMgr->obj208Data = new RPGrpShadowTexture(0x100, 1, 1);
    pMgr->field_0x20C = new RPGrpShadowTexture(0x18E, 1, 1);

    ((RPGrpShadowTexture*)pMgr->obj208Data)->InitList();
    ((RPGrpShadowTexture*)pMgr->field_0x20C)->InitList();

    RPGrpModelManager::GetCurrent()
        ->GetDrawPathManager(0)
        ->GetDrawPathShadowTexture()
        ->SetTexture(0, (RPGrpShadowTexture*)pMgr->obj208Data);
    RPGrpModelManager::GetCurrent()
        ->GetDrawPathManager(0)
        ->GetDrawPathShadowTexture()
        ->SetTexture(1, (RPGrpShadowTexture*)pMgr->field_0x20C);
}
