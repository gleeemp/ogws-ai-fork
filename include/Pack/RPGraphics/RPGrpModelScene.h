#ifndef RP_GRAPHICS_MODEL_SCENE_H
#define RP_GRAPHICS_MODEL_SCENE_H
#include <Pack/types_pack.h>

#include <egg/gfxe.h>

//! @addtogroup rp_graphics
//! @{

// Forward declarations
class RPGrpCamera;
class RPGrpDrawPathManager;
class RPGrpFogManager;
class RPGrpLightManager;
class RPGrpModel;
class RPGrpProjectionObject;
class RPGrpScreen;

/**
 * @brief Model rendering scene
 */
class RPGrpModelScene {
public:
    //! Maximum number of projection objects, one per camera
    static const int MAX_PROJ = 32;

    /**
     * @brief Models queued for one draw list
     */
    struct ModelList {
        RPGrpModel* mpHead; // at 0x0
        RPGrpModel* mpTail; // at 0x4
    };

    // fabricated: the state bits this unit sets and tests
    enum {
        cFlag_DrawListBuilt = 1 << 0, //!< The draw list was built
        cFlag_RenderDither = 1 << 2,  //!< Draw with dithering
        cFlag_Teardown = 1 << 4,      //!< The scene is being torn down
    };

// TODO(fork): the scene's own helpers are free functions in its unit (the model
// manager calls them out of line), so the members they touch are public.
public:
    //! Number of draw lists (allocated by the constructor)
    u8 mNumLists; // at 0x0
    u8 unk1;      // at 0x1
    //! Camera the scene is drawing with
    u8 mCameraID; // at 0x2
    //! Scene state flags
    u8 mFlags; // at 0x3
    //! Base draw priority of the Opa pass, per draw group
    u8* mpPriorityOpa; // at 0x4
    //! Base draw priority of the Xlu pass, per draw group
    u8* mpPriorityXlu; // at 0x8
    RPGrpLightManager* mpLightManager; // at 0xC
    RPGrpFogManager* mpFogManager;     // at 0x10
    //! Draw paths of this scene (RPGrpModelManager::GetDrawPathManager reads it)
    RPGrpDrawPathManager* mpDrawPathManager; // at 0x14
    //! Projection objects, indexed by camera
    RPGrpProjectionObject* mpProjObjs[MAX_PROJ]; // at 0x18
    //! Scene root the scene's objects are gathered into
    nw4r::g3d::ScnRoot* mpScnRoot; // at 0x98
    //! Renderer the scene is drawn with
    EGG::ScnRenderer* mpScnRenderer; // at 0x9C
    //! Models queued for each draw list
    ModelList* mpLists; // at 0xA0

public:
    RPGrpModelScene(u32 createFlags, u8 viewNum,
                    RPGrpLightManager* pLightManager,
                    RPGrpFogManager* pFogManager);

    virtual ~RPGrpModelScene();                      // at 0x8
    virtual void CalcView();                         // at 0xC
    virtual void CalcDrawList();                     // at 0x10
    virtual void Draw();                             // at 0x14
    virtual void DrawFinish();                       // at 0x18
    virtual void PreConditionForRenderingGX() const; // at 0x1C
    // fabricated: the name of the priority step the draw list applies
    virtual void SetPriorityDraw(RPGrpModel* pModel); // at 0x20

    void DrawPrepare(const RPGrpCamera* pCamera, const RPGrpScreen* pScreen);
};

//! @}

#endif
