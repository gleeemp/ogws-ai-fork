#include <Pack/RPGraphics.h>
#include <Pack/types_pack.h>

// Declarations of functions defined in other units
extern "C" void fn_8022880C(void* pObj);
extern "C" void fn_80228A9C(void* pObj);
extern "C" void fn_80228B30(void* pObj);

/**
 * @brief Draw path, as seen by this unit
 * @details The vptr of the draw path classes sits after their two data members.
 */
class IDrawPathView {
public:
    void* mpRenderer;     // at 0x0
    void* mpDrawPathBase; // at 0x4

    virtual void VF_0x08(); // at 0x8
    virtual void VF_0x0C(); // at 0xC
    virtual void VF_0x10(); // at 0x10
};

/**
 * @brief Draw path manager, as seen by this unit
 */
struct RPGrpDrawPathManagerView {
    u8 pad_00[0x30];            // at 0x0
    IDrawPathView* pDepthOfField; // at 0x30
};

/**
 * @brief Updates the first pair of objects of the unit
 *
 * @param pObj Object
 */
extern "C" void fn_80232050(u8* pObj) {
    fn_8022880C(*(void**)(pObj + 0x18));
    fn_8022880C(*(void**)(pObj + 0x1C));
}

/**
 * @brief Updates the second pair of objects of the unit
 *
 * @param pObj Object
 */
extern "C" void fn_80232088(u8* pObj) {
    fn_80228A9C(*(void**)(pObj + 0x18));
    fn_80228A9C(*(void**)(pObj + 0x1C));
}

/**
 * @brief Turns the depth of field of the scene off
 *
 * @param pObj Object
 */
extern "C" void fn_802320C0(u8* pObj) {
    fn_80228B30(*(void**)(pObj + 0x18));
    fn_80228B30(*(void**)(pObj + 0x1C));

    IDrawPathView* pDepthOfField =
        ((RPGrpDrawPathManagerView*)RPGrpModelManager::GetCurrent()
             ->GetDrawPathManager(0))
            ->pDepthOfField;

    pDepthOfField->VF_0x10();
}
