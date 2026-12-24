#ifndef RP_SPORTS_GOL_CAMERA_H
#define RP_SPORTS_GOL_CAMERA_H

#include <Pack/types_pack.h>

#include <Pack/RPGraphics.h>
#include <Pack/RPSports/RPGolScene/RPGol_802AD660.h>
#include <Pack/RPSingleton.h>

#include <nw4r/math.h>

/**
 * @brief Camera used by the golf scene
 * @details The base of the cameras the camera manager drives. The vtable below
 * is __vt__11RPGolCamera (0x803C7A60), which this class's constructor emits; the slots are its
 * entries, in order, and each names the function the vtable holds.
 *
 * It sits on RPGolStubHead, not on RP_DEBUG_STUB_1 directly: its deleting
 * destructor has two null checks before it reaches the base, so an empty
 * destructor is inlined in between, and RPGolStubHead is that class (reused
 * rather than declared again). The tilt and the RPGol_802C445C camera, one
 * level further down, have three.
 *
 * The class's own data ends at 0x48; every derived camera adds its own
 * members from there (RPGolCameraTilt's tilt values at 0x48, RPGolCameraC445C's
 * view offset at 0x48, RPGolCameraB4F2C's counter and sound actor).
 */
class RPGolCamera : public RPGolStubHead {
public:
    //! Field of view a camera starts with, in degrees
    static const f32 scDefaultFovY;

    /**
     * @brief Constructor
     */
    RPGolCamera();

    /**
     * @brief Destructor
     */
    virtual ~RPGolCamera() {} // at 0x8 (the deleting destructor __dt__11RPGolCameraFv)

    //! at 0xC: the value the base implementation takes from fn_80297924
    virtual f32 unk0C(void* pObj);

    //! at 0x10: reinitializes the matrix and the field of view
    virtual void Reset();

    //! at 0x14: resets the matrix and tells the camera root
    virtual void unk14();

    //! at 0x18: copies another camera's matrix
    virtual void unk18(const RPGolCamera* pSrc);

    //! at 0x1C
    virtual void unk1C() {}

    //! Gets the field of view in degrees
    f32 GetFovY() const {
        return mFovY;
    }

    s32 mState; // at 0x4 (state the camera manager tests: 1, 2 or 5)
    //! View matrix by column: mMtx[0] to mMtx[2] are its x, y and z axes,
    //! and mMtx[3] the position (mpPos points at it)
    nw4r::math::VEC3 mMtx[4]; // at 0x8
    //! Field of view in degrees, what the view's screen is set from
    f32 mFovY;                // at 0x38
    nw4r::math::VEC3* mpRow;  // at 0x3C (matrix row the collision code reads)
    nw4r::math::VEC3* mpPos;  // at 0x40 (position, mMtx[3])
    RPGrpCamera* mpCamera;    // at 0x44
};

/**
 * @brief Camera of the RPGol_802C445C unit
 * @details The object the camera manager keeps at +0x24 of itself: it allocates
 * 0x80 bytes and constructs them. Its vtable holds this class's destructor at 0x8 and the four slots below it at 0xC,
 * 0x14, 0x18 and 0x1C; the slot at 0x10 is the base's.
 *
 * fabricated name: the class is unnamed in the binary. It is named after its
 * unit and the address of its first function, and every member and slot below
 * is the one its functions read and write.
 */
class RPGolCameraC445C : public RPGolCamera {
public:
    /**
     * @brief Constructor
     */
    RPGolCameraC445C();

    /**
     * @brief Destructor
     */
    virtual ~RPGolCameraC445C(); // at 0x8

    //! at 0xC: the larger of the object's and this camera's own depth
    virtual f32 unk0C(void* pObj);

    //! at 0x14
    virtual void unk14();

    //! at 0x18: ignores its argument and runs the update of 0x14
    virtual void unk18(const RPGolCamera* pSrc);

    //! at 0x1C
    virtual void unk1C();

    //! Direction the camera looks along, negated (unk0C measures it)
    nw4r::math::VEC3 mUnk48; // at 0x48
    //! Point the camera is moved towards (unk14 interpolates it)
    nw4r::math::VEC3 mUnk54; // at 0x54
    //! Offset of the point the field of view is measured with
    nw4r::math::VEC3 mUnk60; // at 0x60
    //! Near limit of the vertical field of view
    f32 mUnk6C; // at 0x6C
    //! Far limit of the vertical field of view
    f32 mUnk70; // at 0x70
    //! Frames the camera has been interpolating
    s32 mUnk74; // at 0x74
    //! Optional point the view is interpolated to (none while NULL)
    nw4r::math::VEC3* mpUnk78; // at 0x78
    //! Progress of the interpolation towards mpUnk78
    f32 mUnk7C; // at 0x7C (size the manager allocates)
};

/**
 * @brief Context of the camera manager singleton
 * @details lbl_804BF8D0 keeps it at +0x334. RPGolCameraTilt.cpp reads the u16
 * at +0x6C of it and this unit the position at +0x54.
 */
struct Unk8029C180Ctx {
    // total size: 0x88
    char unk00[0x40];        // at 0x0
    f32 field_0x40;          // at 0x40 (camera position x, read by RPGolCameraStatic.cpp)
    f32 field_0x44;          // at 0x44 (camera position y)
    char unk48[0x54 - 0x48]; // at 0x48
    nw4r::math::VEC3 mPos;   // at 0x54 (camera position)
    char unk60[0x6C - 0x60]; // at 0x60
    u16 mUnk6C;              // at 0x6C (game mode: 6, 10 and 11 tilt the view)
    char unk6E[0x80 - 0x6E]; // at 0x6E
    u8 field_0x80;          // at 0x80 (nonzero mirrors the view)
    char unk81[0x84 - 0x81]; // at 0x81
    u32 field_0x84;          // at 0x84
};

/**
 * @brief Root of the camera manager
 */
struct Unk8029C180Root {
    // total size: 0x338
    char unk00[0x334];         // at 0x0
    Unk8029C180Ctx* pContext;  // at 0x334
};

#endif
