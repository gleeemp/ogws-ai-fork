#ifndef RP_GRAPHICS_RENDERER_H
#define RP_GRAPHICS_RENDERER_H
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/IRPGrpDrawObject.h>

#include <egg/core.h>

//! @addtogroup rp_graphics
//! @{

// Forward declarations
class IRPGrpDrawObject;
class RPGrpModelManager;
class RPGrpScreen;
class RPGrpView;

/**
 * @brief Rendering engine
 */
class RPGrpRenderer {
public:
    //! Maximum number of renderer views
    static const int MAX_VIEW = 32;

public:
    /**
     * @brief Gets the currently active manager instance
     */
    static RPGrpRenderer* GetCurrent() {
        return spCurrent;
    }

    /**
     * @brief Gets the view currently being rendered to
     */
    static RPGrpView* GetCurrentView() {
        return spCurrentView;
    }

    RPGrpView* GetView(int idx) const {
        return mpDrawViews[idx];
    }

    /**
     * @brief Stores a render view at the given index
     *
     * TODO(fork): the setter is fabricated: the retail build stores the view
     * from free functions of this unit (RPGrpRenderer.cpp), which an accessor
     * is the only way to write as source.
     *
     * @param idx View index
     * @param pView Render view
     */
    void SetView(int idx, RPGrpView* pView) {
        mpDrawViews[idx] = pView;
    }

    /**
     * @brief Gets the head of the draw object list
     *
     * TODO(fork): the getter is fabricated: the retail build walks the list
     * from free functions of this unit (RPGrpRenderer.cpp), which an accessor
     * is the only way to write as source.
     */
    IRPGrpDrawObject* GetDrawList() const {
        return mpDrawList;
    }

    /**
     * @brief Gets the model manager
     *
     * TODO(fork): the getter is fabricated: the retail build reads the
     * manager from free functions of this unit (RPGrpRenderer.cpp), which an
     * accessor is the only way to write as source.
     */
    RPGrpModelManager* GetModelManager() const {
        return mpModelManager;
    }

    /**
     * @brief Sets the head of the view draw list
     *
     * TODO(fork): the setter is fabricated: the retail build rebuilds the
     * list from a free function of this unit (RPGrpRenderer.cpp), which an
     * accessor is the only way to write as source.
     *
     * @param pView First view
     */
    void SetViewList(RPGrpView* pView) {
        mpViewList = pView;
    }

    /**
     * @brief ORs flags into the renderer state word at 0x2
     *
     * TODO(fork): the accessor is fabricated: the retail build sets the bit
     * from a free function of this unit (RPGrpRenderer.cpp), which an
     * accessor is the only way to write as source.
     *
     * @param flags Flags to add
     */
    void OrUnk2(u16 flags) {
        unk2 |= flags;
    }

    /**
     * @brief Gets the screen currently being rendered to
     */
    static RPGrpScreen* GetCurrentScreen() {
        return spCurrentScreen;
    }

    static void Begin();
    static void End();

    static void StartDebugDraw();

    static RPGrpRenderer* Construct(EGG::Allocator* pAllocator, u16 id);

    void Rendering();
    void Destruct();
    void BecomeCurrent();

    void AppendDrawObject(IRPGrpDrawObject* pObject);
    void AppendDrawObject(IRPGrpDrawObject& rObject) {
        AppendDrawObject(&rObject);
    }

    void PreCalculate();
    void PostCalculate();
    void CalculateInPause();

private:
    //! Lets every object in the draw list render itself
    void UserDrawObjects() { // fabricated
        for (IRPGrpDrawObject* pObject = mpDrawList; pObject != NULL;
             pObject = pObject->GetNext()) {
            pObject->UserDraw();
        }
    }

private:
    //! Allocator used for model-related allocations
    static RPGrpRenderer* spCurrent;

    //! View currently being rendered to
    static RPGrpView* spCurrentView;
    //! Screen currently being rendered to
    static RPGrpScreen* spCurrentScreen;

    //! Renderer ID
    u16 mId; // at 0x0
    //! Renderer state (bit 0 set when the view list is rebuilt)
    u16 unk2; // at 0x2
    //! Renderer flags
    u16 mFlags; // at 0x4
    u8 unk6;    // at 0x6
    u8 unk7;    // at 0x7
    u8 unk8;    // at 0x8
    u8 unk9;    // at 0x9
    char unkA[0xC - 0xA]; // at 0xA
    IRPGrpDrawObject* mpDrawList; // at 0xC
    IRPGrpDrawObject* mpDrawTail; // at 0x10
    RPGrpView* mpDrawViews[MAX_VIEW]; // at 0x14

    RPGrpView* mpViewList; // at 0x94
    RPGrpModelManager* mpModelManager; // at 0x98
    u8* unk9C; // at 0x9C
};

//! @}

#endif
