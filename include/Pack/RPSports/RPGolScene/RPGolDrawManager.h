#ifndef RP_SPORTS_GOL_DRAW_MANAGER_H
#define RP_SPORTS_GOL_DRAW_MANAGER_H

#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

/**
 * @brief Base class of the draw manager
 *
 * fabricated: unnamed in the binary. The draw manager's destructor tests its
 * object once more before it runs RP_DEBUG_STUB_1's destructor, which takes a
 * class with no destructor of its own between the two.
 */
class RPGolDrawManagerBase : public RP_DEBUG_STUB_1 {};

/**
 * @brief Draw manager of the golf scene
 *
 * The 0x24-byte object the scene keeps at lbl_804BF870: fn_80295184 allocates
 * it, and its constructor hands the renderer the screens of the views it
 * creates (fn_80294AE8), the shadow edge it fades (fn_80294A24) and
 * the flag that says the edge was taken over.
 *
 * TODO(fork): the class has no symbol of its own, so the name is the unit's
 * label. The screens are unnamed in the binary too, so they carry their offset; the comment on each one names the views that get
 * it from the renderer.
 */
class RPGolDrawManager : public RPGolDrawManagerBase {
public:
    /**
     * @brief Sets up the drawing passes and the screens
     */
    RPGolDrawManager();

    /**
     * @brief Destroys the draw manager
     */
    virtual ~RPGolDrawManager() {} // at 0x8

    RPGrpScreen* mpUnk04; // at 0x4 (screen of the 2D views 2, 3 and 6)
    RPGrpScreen* mpUnk08; // at 0x8 (screen of view 0; its 2D views 3 and 6 too)
    RPGrpScreen* mpUnk0C; // at 0xC (screen of view 5)
    RPGrpScreen* mpUnk10; // at 0x10 (screen of view 1)
    RPGrpScreen* mpUnk14; // at 0x14 (screen of view 4)

    //! Shadow edge in use, taken from mUnk1C on the first call
    s32 mUnk18; // at 0x18
    //! Shadow edge the draw path is drawn at (0xFF until the scene sets it)
    s32 mUnk1C; // at 0x1C
    //! Set once mUnk18 has been taken from mUnk1C
    u8 mUnk20; // at 0x20
};

#endif
