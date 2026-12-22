#ifndef RP_SPORTS_COMMON_RP_SPORTS_MENU_BG_MODEL_H
#define RP_SPORTS_COMMON_RP_SPORTS_MENU_BG_MODEL_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

#include <egg/math/eggVector.h>

// Forward declarations
class RPGrpCamera;
class RPGrpModel;

//! @addtogroup rp_sports
//! @{

/**
 * @brief Background model the menu scenes of one sport are drawn over
 *
 * 0x28 bytes, allocated by RPSportsMenuBgModel.cpp's callers with
 * `::operator new(0x28)` and viewed by them as RP_DEBUG_STUB_1. Its only
 * vtable slot is its deleting destructor, so it adds no virtual of its own to
 * RP_DEBUG_STUB_1; it draws one model on a camera of its own into the render
 * view and model scene it was built for.
 *
 * TODO(fork): placeholder name; symbols.txt does not name the class.
 */
class RPSportsMenuBgModel : public RP_DEBUG_STUB_1 {
public:
    RPSportsMenuBgModel(u8 viewNo, u8 scene, u8 unk6);
    virtual ~RPSportsMenuBgModel(); // at 0x8

    u8 mViewNo;             // at 0x4 (render view the background draws to)
    u8 mScene;              // at 0x5 (model scene of the view and the model)
    u8 mUnk6;               // at 0x6 (frame from which the color animation starts)
    RPGrpModel* mpModel;    // at 0x8
    RPGrpCamera* mpCamera;  // at 0xC
    EGG::Vector3f mOffset;  // at 0x10 (model position, relative to the camera)
    EGG::Vector3f mScale;   // at 0x1C (model scale)
};

//! @}

#endif
