#ifndef RP_SPORTS_GOL_CAMERA_TILT_H
#define RP_SPORTS_GOL_CAMERA_TILT_H

#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolCamera.h>

#include <nw4r/math.h>

/**
 * @brief Camera parameters the tilt is applied to
 * @details Argument of the camera's virtual at 0xC. It holds two points and a
 * flag whose sign picks the one to measure, and the camera manager passes it to
 * whichever camera is in use.
 */
struct RPGolCameraTiltParam {
    char unk00[0xCC];        // at 0x0
    nw4r::math::VEC3 mUnkCC; // at 0xCC (point measured while mFlags is negative)
    nw4r::math::VEC3 mUnkD8; // at 0xD8 (point measured while mFlags is not)
    char unkE4[0x10C - 0xE4];
    s32 mFlags; // at 0x10C (sign picks the point at 0xCC or 0xD8)
};

/**
 * @brief Camera that tilts the view towards the ball
 * @details The camera the manager keeps at +0x1C of itself: the manager's constructor
 * (RPGolCameraManager.cpp) allocates 0x68 bytes for it and fn_802A7930
 * constructs them, so the class is RPGolCamera (0x54 bytes) plus the three
 * members below. Its vtable is lbl_803C7DF0: the deleting destructor at 0x8,
 * fn_802A7444 at 0xC, the base's own 0x10 and 0x14, fn_802A7868 at 0x18 and
 * fn_802A7460 at 0x1C.
 *
 * A deleting destructor has one null check per level of the hierarchy it
 * inlines, and the tilt's (__dt__15RPGolCameraTiltFv) has three where
 * RPGolCamera's own (__dt__11RPGolCameraFv) has two: the tilt sits one class
 * above the camera, whose head RPGolStubHead is.
 *
 * fabricated name: the class has no symbol of its own (only its vtable and its
 * functions are named), so it is named after its unit and its first function.
 */
class RPGolCameraTilt : public RPGolCamera {
public:
    /**
     * @brief Constructor
     */
    RPGolCameraTilt();

    /**
     * @brief Destructor
     */
    virtual ~RPGolCameraTilt(); // at 0x8 (the deleting destructor fn_802A798C)

    //! at 0xC: the depth of the point the parameters select
    virtual f32 unk0C(void* pObj);

    //! at 0x18: copies the camera to update, then resets the tilt to the ball
    virtual void unk18(const RPGolCamera* pSrc);

    //! at 0x1C: steps the tilt towards the ball and applies it to the view
    virtual void unk1C();

    //! Direction the camera looks along, negated (unk18 stores it, unk1C steps it)
    nw4r::math::VEC3 mUnk48; // at 0x48
    //! Step the tilt moves by, raised and lowered around lbl_804C433C (0x54)
    f32 mUnk54;
    //! Ball position the view is tilted towards (0x58)
    nw4r::math::VEC3 mBallPos;
    //! Object of RPGol_802B614C.cpp that turns a point into the view offset
    void* mpUnk64;
};

#endif
