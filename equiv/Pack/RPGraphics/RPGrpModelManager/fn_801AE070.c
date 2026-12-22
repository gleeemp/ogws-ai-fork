// Behaviour-equivalent tier: the model manager's culling update, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

// This function is not linked and not a match. Its body is C++ in the unit's dialect so that the
// scene calls go through the scene's own virtual functions, as retail's do.

// TODO(fork): retail's RPGrpModelManager::MAX_SCENE, RPGrpModelScene and RPGrpModel are a later
// revision than this checkout's headers: retail EnterWorlds/CalcWorlds a scene through the
// RPGrpModelScene slots now at 0x8/0xC (the headers' scene has CalcView/CalcDrawList there), and
// reads an entry's draw scene from the model's own mDrawScene byte at +0x1. The manager's own
// members, the globals and the calls agree with retail; those two classes are restated below
// until the unit's own reach that revision.

/**
 * @brief Model scene, as the manager's calls see it
 */
class RPGrpModelScene {
public:
    virtual void VF_0x8();  // at 0x8
    virtual void VF_0xC();  // at 0xC
    virtual void VF_0x10(); // at 0x10
};

/**
 * @brief Model as retail's entry list holds it
 */
class RPGrpModel {
public:
    char unk00[0x1];         // at 0x0
    u8 mDrawScene;           // at 0x1
    char unk02[0x14 - 0x2];  // at 0x2
    RPGrpModel* mpEntryNext; // at 0x14
};

//! Unmatched unit helper: binds the entry's model to the given scene
extern "C" void fn_801B19F0(RPGrpModelScene* pScene, RPGrpModel* pEntry);

//! First model of RPGrpModel's draw list
extern RPGrpModel* spEntryHead__10RPGrpModel;
//! Last model of RPGrpModel's draw list
extern RPGrpModel* spEntryTail__10RPGrpModel;

//! Model scenes of a manager, as the unit lays them out
class RPGrpModelManagerScenes {
public:
    RPGrpModelScene* mpModelScenes[8]; // at 0x0
    char unk20[0x2C - 0x20];           // at 0x20
    bool mIsPause;                     // at 0x2C
};

/**
 * @brief Rebinds every draw entry to its scene, then CalcWorlds every model scene
 *
 * Does nothing while the manager is paused.
 */
extern "C" void fn_801AE070(RPGrpModelManagerScenes* pManager) {
    if (pManager->mIsPause) {
        return;
    }

    for (int i = 0; i < 8; i++) {
        RPGrpModelScene* pScene = pManager->mpModelScenes[i];
        if (pScene != NULL) {
            pScene->VF_0x8();
        }
    }

    if (spEntryTail__10RPGrpModel != NULL) {
        spEntryTail__10RPGrpModel->mpEntryNext = NULL;

        for (RPGrpModel* pEntry = spEntryHead__10RPGrpModel; pEntry != NULL; ) {
            fn_801B19F0(pManager->mpModelScenes[pEntry->mDrawScene], pEntry);
            pEntry = pEntry->mpEntryNext;
        }

        spEntryTail__10RPGrpModel = NULL;
        spEntryHead__10RPGrpModel = NULL;
    }

    for (int i = 0; i < 8; i++) {
        RPGrpModelScene* pScene = pManager->mpModelScenes[i];
        if (pScene != NULL) {
            pScene->VF_0xC();
        }
    }
}
