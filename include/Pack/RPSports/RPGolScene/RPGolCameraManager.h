#ifndef RP_GOL_CAMERA_MANAGER_H
#define RP_GOL_CAMERA_MANAGER_H

#include <Pack/types_pack.h>

#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

#include <nw4r/math.h>

// fabricated: the classes of the camera manager unit are unnamed in the
// binary. Each one derives from RP_DEBUG_STUB_1 (every deleting destructor of
// the unit calls __dt__15RP_DEBUG_STUB_1Fv), so its own virtuals start at
// 0xC, after the base's two stub slots and its destructor. The layouts below
// are the ones this unit's functions read and write; the members are named by
// their offset, with the evidence for each in the comment.

/**
 * @brief Camera object driven by the camera manager
 * @details Base of the nine objects the manager owns. Every object's vtable
 * has the two stub slots and the deleting destructor at 0x8, then the camera
 * virtuals at 0xC..0x1C (the highest one this unit calls is slot 0x1C).
 */
class RPGolCameraObject : public RP_DEBUG_STUB_1 {
public:
    virtual ~RPGolCameraObject() {} // at 0x8
    //! at 0xC: the object's depth for the given simulation object (fn_8029A2D0)
    virtual f32 unk0C(void* pObj);
    virtual void unk10();           // at 0x10 called on every object by the reset
    virtual void unk14();           // at 0x14 called when no object is pending
    virtual void unk18(void* pArg);  // at 0x18 called with the pending object
    virtual void unk1C();           // at 0x1C

    s32 mState; // at 0x4 (state the manager tests: 1, 2 or 5)
};

/**
 * @brief Static camera object
 * @details The object the manager keeps at +0x18, built by fn_8029C998
 * (RPGolCameraStatic.cpp, its Unk8029C8BC): that unit reads the float at
 * +0x50 and the two flags at +0x54/+0x55. Its constructor calls the
 * RPGolCamera constructor, so the head at +0x8..+0x48 has RPGolCamera's
 * layout (matrix, field of view at +0x38, row and position pointers at
 * +0x3C/+0x40, camera at +0x44); the manager's object base stays the type
 * the other cameras of the unit share.
 */
class RPGolCameraStatic : public RPGolCameraObject {
public:
    char unk08[0x38 - 0x8];   // at 0x8
    f32 mFovY;               // at 0x38 (field of view in degrees)
    nw4r::math::VEC3* mpRow;  // at 0x3C (matrix row)
    nw4r::math::VEC3* mpUnk40; // at 0x40 (position fn_802B020C subtracts from)
    char unk44[0x48 - 0x44];  // at 0x44
    f32 m48;                 // at 0x48
    f32 m4C;                 // at 0x4C
    f32 m50;                 // at 0x50
    bool m54;                // at 0x54 (flag fn_8029C180 toggles)
    bool m55;                // at 0x55 (flag fn_8029C178 returns)
};

/**
 * @brief Camera animation object
 * @details The object the manager keeps at +0x2C, built by fn_802B6B20
 * (RPGol_802B697C.cpp, its Unk802B697C): that unit keeps the animation frame
 * at +0x4C and its end at +0x50, both integers.
 */
class RPGolCameraAnim : public RPGolCameraObject {
public:
    char unk08[0x4C - 0x8]; // at 0x8
    s32 m4C;               // at 0x4C
    s32 m50;               // at 0x50
};

/**
 * @brief Stub object the manager keeps at +0x4
 * @details The four-byte object at lbl_804BF860+0x4 (vtable lbl_803C77D0):
 * fn_8028F7D8 allocates it and fn_8028F9A0 is its deleting destructor.
 */
class RPGolCameraStub : public RP_DEBUG_STUB_1 {
public:
    virtual ~RPGolCameraStub() {} // at 0x8
};

/**
 * @brief Camera manager
 * @details The 0x3C-byte singleton at lbl_804BF860, built by fn_8028F7D8
 * (vtable lbl_803C77DC) and deleted by fn_8028F928.
 */
class RPGolCameraManager : public RP_DEBUG_STUB_1 {
public:
    virtual ~RPGolCameraManager() {} // at 0x8

    //! Makes pObj the object in use and restarts the change timer
    void SetObject(RPGolCameraObject* pObj);

    RPGolCameraStub* mp04;   // at 0x4 (stub object, vtable lbl_803C77D0)
    RPGolCameraObject* mp08; // at 0x8 (object given to the next update)
    RPGolCameraObject* mp0C; // at 0xC (object in use)
    char unk10[0x14 - 0x10];  // at 0x10
    u32 m14;                 // at 0x14 (frames since the last change)
    RPGolCameraStatic* mp18; // at 0x18
    RPGolCameraObject* mp1C; // at 0x1C
    RPGolCameraObject* mp20; // at 0x20
    RPGolCameraObject* mp24; // at 0x24
    RPGolCameraObject* mp28; // at 0x28
    RPGolCameraAnim* mp2C;   // at 0x2C
    RPGolCameraObject* mp30; // at 0x30
    RPGolCameraObject* mp34; // at 0x34
    RPGolCameraObject* mp38; // at 0x38
};

#endif
