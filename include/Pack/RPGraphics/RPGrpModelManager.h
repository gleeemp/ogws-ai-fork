#ifndef RP_GRAPHICS_MODEL_MANAGER_H
#define RP_GRAPHICS_MODEL_MANAGER_H
#include <Pack/types_pack.h>

//! @addtogroup rp_graphics
//! @{

// Forward declarations
class RPGrpDrawPathManager;
class RPGrpModelMisc;
class RPGrpModelResManager;
class RPGrpModelScene;
namespace EGG {
class Allocator;
}

/**
 * @brief Model manager
 */
class RPGrpModelManager {
public:
    //! Maximum number of model scenes
    static const int MAX_SCENE = 8;

public:
    /**
     * @brief Gets the currently active manager instance
     */
    static RPGrpModelManager* GetCurrent() {
        return spCurrent;
    }

    RPGrpDrawPathManager* GetDrawPathManager(u8 drawScene) const;

    RPGrpModelScene* GetModelScene(int i) {
        return mpModelScenes[i];
    }

    RPGrpModelMisc* GetModelMisc() {
        return mpModelMisc;
    }

    /**
     * @brief Toggles whether to prevent updating models
     *
     * @param pause Pause status
     */
    void SetPause(bool pause) {
        mIsPause = pause;
    }

// TODO(fork): the manager's helpers are free functions in its unit (like the
// scene's), so the members they touch are public. They are laid out as the
// retail object is.
public:
    //! Model scenes
    RPGrpModelScene* mpModelScenes[MAX_SCENE]; // at 0x0
    //! Model resource manager
    RPGrpModelResManager* mpModelResManager; // at 0x20
    //! Allocator used for model-related allocations
    EGG::Allocator* mpModelAllocator; // at 0x24
    //! Allocator used for scene-related allocations
    EGG::Allocator* mpSceneAllocator; // at 0x28
    //! Whether to prevent updating model scenes
    bool mIsPause;          // at 0x2C
    char unk2D[0x30 - 0x2D]; // at 0x2D
    void* unk30;            // at 0x30
    //! Model material miscellaneous settings
    RPGrpModelMisc* mpModelMisc; // at 0x34

private:
    //! Currently active manager instance
    static RPGrpModelManager* spCurrent;
};

//! @}

#endif
