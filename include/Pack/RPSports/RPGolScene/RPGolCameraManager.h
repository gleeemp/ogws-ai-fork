#ifndef RP_GOL_CAMERA_MANAGER_H
#define RP_GOL_CAMERA_MANAGER_H

#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>
#include <Pack/RPSports/RPGolScene/RPGolCamera.h>

#include <nw4r/math.h>

// fabricated: the classes of the camera manager unit are unnamed in the
// binary. Each one derives from RP_DEBUG_STUB_1 (every deleting destructor of
// the unit calls __dt__15RP_DEBUG_STUB_1Fv), so its own virtuals start at
// 0xC, after the base's two stub slots and its destructor. The layouts below
// are the ones this unit's functions read and write; the members are named by
// their offset, with the evidence for each in the comment.

// Forward declarations
class RPGolCameraStub;

/**
 * @brief Static camera object
 * @details The object the manager keeps at +0x18 (RPGolCameraStatic.cpp).
 */
class RPGolCameraStatic : public RPGolCamera {
public:
    /**
     * @brief Constructor
     */
    RPGolCameraStatic();

    /**
     * @brief Destructor
     */
    virtual ~RPGolCameraStatic(); // at 0x8

    //! at 0x14: turns the camera to the mark and starts it
    virtual void unk14();
    //! at 0x18: runs unk14, whatever the source is
    virtual void unk18(const RPGolCamera* pSrc);
    //! at 0x1C: updates the camera for this frame
    virtual void unk1C();

    nw4r::math::VEC2 mUnk48; // at 0x48 (direction the camera looks in)
    f32 m50;                 // at 0x50
    bool m54;                // at 0x54 (flag fn_8029C180 toggles)
    bool m55;                // at 0x55 (flag fn_8029C178 returns)
};

/**
 * @brief Camera that plays a camera animation
 * @details The object the manager keeps at +0x2C (RPGol_802B697C.cpp).
 */
class RPGolCameraAnim : public RPGolCamera {
public:
    /**
     * @brief Constructor
     */
    RPGolCameraAnim();

    /**
     * @brief Destructor
     */
    virtual ~RPGolCameraAnim(); // at 0x8

    //! at 0x14: rewinds the animation
    virtual void unk14();
    //! at 0x18: runs unk14, whatever the source is
    virtual void unk18(const RPGolCamera* pSrc);
    //! at 0x1C: loads the next frame of the animation
    virtual void unk1C();

    nw4r::g3d::ResAnmScn mAnmScn; // at 0x48
    s32 m4C;                      // at 0x4C (current frame)
    s32 m50;                      // at 0x50 (last frame)
};

/**
 * @brief Camera manager
 * @details The 0x3C-byte singleton at lbl_804BF860, created by fn_8028F96C
 * and deleted by fn_8028F928.
 */
class RPGolCameraManager : public RPGolStubHead {
public:
    RPGolCameraManager();
    virtual ~RPGolCameraManager(); // at 0x8

    //! Makes pObj the object in use and restarts the change timer
    void SetObject(RPGolCamera* pObj);

    RPGolCameraStub* mp04;   // at 0x4 (stub object)
    RPGolCamera* mp08; // at 0x8 (object given to the next update)
    RPGolCamera* mp0C; // at 0xC (object in use)
    char unk10[0x14 - 0x10];  // at 0x10
    s32 m14;                 // at 0x14 (frames since the last change)
    RPGolCameraStatic* mp18; // at 0x18
    RPGolCamera* mp1C; // at 0x1C
    RPGolCamera* mp20; // at 0x20
    RPGolCamera* mp24; // at 0x24
    RPGolCamera* mp28; // at 0x28
    RPGolCameraAnim* mp2C;   // at 0x2C
    RPGolCamera* mp30; // at 0x30
    RPGolCamera* mp34; // at 0x34
    RPGolCamera* mp38; // at 0x38
};

/**
 * @brief Stub object the manager keeps at +0x4
 * @details The four-byte object at lbl_804BF860+0x4:
 * the manager's constructor allocates it.
 */
class RPGolCameraStub : public RPGolStubHead {
public:
    virtual ~RPGolCameraStub() {} // at 0x8
};

#endif
