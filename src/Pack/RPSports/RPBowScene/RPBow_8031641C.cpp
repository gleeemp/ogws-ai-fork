#include <Pack/RPGraphics.h>
#include <Pack/RPSports/RPBowScene/bowling.h>

// Declarations of functions defined in other units
extern "C" void __dt__15RP_DEBUG_STUB_1Fv(void* pObj, int freeFlag);
extern "C" void __dt__18IRPSysHostIOSocketFv(void* pObj, int freeFlag);
extern "C" void __dl__FPv(void* pBlock);
extern "C" void fn_801B1A94(void* pSlots, void* pObj);
extern "C" void fn_801B1AAC(void* pSlots, void* pObj);
extern "C" void fn_801C3574(void* pObj);

// Declarations of data defined in this unit
extern f32 lbl_804C5B48;
extern f32 lbl_804C5B4C;

/**
 * @brief Scene object held by the scene object manager, as seen by this unit
 */
class ISceneSubObject {
public:
    virtual void VF_0x08();             // at 0x8
    virtual void VF_0x0C();             // at 0xC
    virtual void VF_0x10(void* pArg);   // at 0x10
    virtual void VF_0x14();             // at 0x14
    virtual void VF_0x18();             // at 0x18
    virtual void VF_0x1C(u32 arg);      // at 0x1C
    virtual void VF_0x20(u32 arg);      // at 0x20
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
    void* unkPtr_0x1F8;               // at 0x1F8
    void* unkPtr_0x1FC;               // at 0x1FC
};

/**
 * @brief Draw path, as seen by this unit
 * @details The vptr of the draw path classes sits after their two data members.
 */
class RPGrpDrawPathView {
public:
    void* mpRenderer;      // at 0x0
    void* mpDrawPathBase;  // at 0x4

    virtual void VF_0x08();  // at 0x8
    virtual void VF_0x0C();  // at 0xC
    virtual void VF_0x10();  // at 0x10
};

/**
 * @brief Translucent snapshot draw path, as seen by this unit
 */
struct RPGrpDrawPathXluSnapView {
    u8 pad_00[0xC];    // at 0x0
    void* mpXluSnap;   // at 0xC
};

/**
 * @brief Draw path manager, as seen by this unit
 */
struct RPGrpDrawPathManagerView {
    u8 pad_00[0x20];                           // at 0x0
    RPGrpDrawPathView* pXluSnapPath;           // at 0x20
};

/**
 * @brief Translucent snapshot renderer, as seen by this unit
 */
struct DrawPathXluSnapView {
    u8 pad_00[0x7C];  // at 0x0
    u8 field_0x7C;    // at 0x7C
    u8 field_0x7D;    // at 0x7D
};

/**
 * @brief Model manager, as seen by this unit
 */
struct RPGrpModelManagerView {
    void* unkPtr_0x0;  // at 0x0
};

/**
 * @brief Unused stub
 */
extern "C" void fn_803165D0() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_803165D4() {}

/**
 * @brief Unused stub
 */
extern "C" void fn_80316638() {}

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
        if (value < lbl_804C5B48) {
            pMgr->pObjects[1]->VF_0x20(1);
            pMgr->pObjects[11]->VF_0x20(1);
        }
    }

    RPGrpDrawPathManager* pPathMgr =
        RPGrpModelManager::GetCurrent()->GetDrawPathManager(0);
    RPGrpDrawPathView* pPath = ((RPGrpDrawPathManagerView*)pPathMgr)->pXluSnapPath;

    if (state == 1 && value < lbl_804C5B48) {
        pPath->VF_0x0C();

        ((DrawPathXluSnapView*)((RPGrpDrawPathXluSnapView*)pPath)->mpXluSnap)
            ->field_0x7D = (u8)(s32)(lbl_804C5B4C * value);
        ((DrawPathXluSnapView*)((RPGrpDrawPathXluSnapView*)pPath)->mpXluSnap)
            ->field_0x7C |= 4;
    } else {
        pPath->VF_0x10();

        ((DrawPathXluSnapView*)((RPGrpDrawPathXluSnapView*)pPath)->mpXluSnap)
            ->field_0x7D = 0;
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
    Bowling::NpcLaneDataHolder* pLaneData =
        (Bowling::NpcLaneDataHolder*)pMgr->pObjects[1];
    Bowling::ModelGroupPair* pPair = &pLaneData->groups[index];

    Bowling::NpcModelGroup* pGroupA = pPair->groupA;
    Bowling::NpcModelGroup* pGroupB = pPair->groupB;

    if (flag == 0) {
        pGroupA->mModelA8->SetReverseCulling(true);
        pGroupB->mModelA8->SetReverseCulling(true);
        pGroupB->mModelA4->SetReverseCulling(true);
    } else {
        pGroupA->mModelA8->SetReverseCulling(false);
        pGroupB->mModelA8->SetReverseCulling(false);
        pGroupB->mModelA4->SetReverseCulling(true);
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
        fn_801B1A94(
            ((RPGrpModelManagerView*)RPGrpModelManager::GetCurrent())
                ->unkPtr_0x0,
            pMgr->unkPtr_0x1F8);
        fn_801B1AAC(
            ((RPGrpModelManagerView*)RPGrpModelManager::GetCurrent())
                ->unkPtr_0x0,
            pMgr->unkPtr_0x1FC);
    } else {
        fn_801B1A94(
            ((RPGrpModelManagerView*)RPGrpModelManager::GetCurrent())
                ->unkPtr_0x0,
            pMgr->unkPtr_0x1FC);
        fn_801B1AAC(
            ((RPGrpModelManagerView*)RPGrpModelManager::GetCurrent())
                ->unkPtr_0x0,
            pMgr->unkPtr_0x1F8);
    }
}

/**
 * @brief Destructor of the scene object manager
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_80318E58(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        __dt__15RP_DEBUG_STUB_1Fv(pObj, 0);

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

/**
 * @brief Destructor of the scene object manager of the host IO socket
 *
 * @param pObj Object
 * @param freeFlag Whether to free the object
 */
extern "C" void* fn_80319C40(void* pObj, int freeFlag) {
    if (pObj != NULL) {
        __dt__18IRPSysHostIOSocketFv(pObj, 0);

        if (freeFlag > 0) {
            __dl__FPv(pObj);
        }
    }

    return pObj;
}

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
