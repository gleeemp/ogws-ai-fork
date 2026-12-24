#ifndef RP_TNS_SCENE_802281FC_H
#define RP_TNS_SCENE_802281FC_H
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>
#include <Pack/types_pack.h>

#include <nw4r/math.h>

//! @addtogroup rp_tns_scene
//! @{

// Forward declarations
class RPGrpCamera;
class Unk803C42D0;
class Unk803C4368;
class Unk803C4AC0;
class Unk803C4B78;
class Unk803C4CD8;
class Unk803C4F58;
class Unk80248050;
class Unk8024AB30;
struct UnkViewClipper;

/**
 * @brief One row of a rotation matrix, moved as three words
 */
union UnkRow {
    struct {
        f32 x, y, z;
    };
    f32 m[3];
    u32 w[3];
};

/**
 * @brief Tennis scene actor, vtable lbl_803C42A8
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * vtable gives the slots (destructor at 0x8, then fn_8022853C, fn_80228694,
 * fn_80228698, fn_8022869C, fn_80228528 and fn_802286A0), its constructor
 * fn_80228540 gives the layout (position at 0x8, rotation matrix at 0x14,
 * scale defaults from 0x38) and the neighbouring units build every other
 * tennis scene actor on that constructor.
 */
class Unk803C42A8 : public RP_DEBUG_STUB_2 {
public:
    //! Gets the value at mUnk38
    f32 GetUnk38() const {
        return mUnk38;
    }

    Unk803C42A8();
    virtual ~Unk803C42A8() {} // at 0x8
    virtual void unk0C();     // at 0xC
    virtual void unk10() {}   // at 0x10
    virtual void unk14() {}   // at 0x14
    virtual void unk18() {}   // at 0x18
    virtual void unk1C();     // at 0x1C

    //! Fills the caller's position, rotation matrix and angle
    virtual void unk20(nw4r::math::VEC3* pPos, nw4r::math::MTX33* pMtx,
                       f32* pAngle) { // at 0x20
        pPos->x = mPos.x;
        pPos->y = mPos.y;
        pPos->z = mPos.z;

        *(UnkRow*)&pMtx->m[0][0] = *(UnkRow*)&mRot.m[0][0];
        *(UnkRow*)&pMtx->m[1][0] = *(UnkRow*)&mRot.m[1][0];
        *(UnkRow*)&pMtx->m[2][0] = *(UnkRow*)&mRot.m[2][0];

        *pAngle = mUnk38;
    }

public:
    Unk803C42D0* mpOwner;            // at 0x4
    nw4r::math::VEC3 mPos;           // at 0x8
    nw4r::math::MTX33 mRot;          // at 0x14
    f32 mUnk38;                      // at 0x38
    f32 mUnk3C;                      // at 0x3C
    const nw4r::math::VEC3* mpUnk40; // at 0x40
    nw4r::math::VEC3 mUnk44;         // at 0x44
    nw4r::math::VEC3 mUnk50;         // at 0x50
    f32 mUnk5C;                      // at 0x5C
};

/**
 * @brief Tennis scene actor that carries its own clip test, vtable lbl_803C42E0
 *
 * TODO(fork): placeholder name. lbl_803C42D0's constructor allocates 0x94 bytes
 * for it and calls fn_8022A0C4, which is this class's constructor: it runs
 * fn_80228540 first and then allocates the clip test at 0x60. The vtable gives
 * the destructor fn_8022A120 and the overrides at 0xC (fn_80229FF8), 0x10
 * (fn_80229EAC), 0x14 (fn_80229EB0), 0x1C (fn_80229D38) and 0x20 (fn_802293C4);
 * the slot at 0x18 stays the base one.
 */
class Unk803C42E0 : public Unk803C42A8 {
public:
    Unk803C42E0();
    virtual ~Unk803C42E0(); // at 0x8
    virtual void unk0C();   // at 0xC
    virtual void unk10();   // at 0x10
    virtual void unk14();   // at 0x14
    virtual void unk1C();   // at 0x1C
    virtual void unk20(nw4r::math::VEC3* pPos, nw4r::math::MTX33* pMtx, f32* pAngle); // at 0x20

public:
    UnkViewClipper* mpClipper; // at 0x60
    f32 mUnk64;                // at 0x64
    f32 mUnk68;                // at 0x68
    f32 mUnk6C;                // at 0x6C
    s32 mUnk70;                // at 0x70
    s32 mUnk74;                // at 0x74
    f32 mUnk78;                // at 0x78
    nw4r::math::VEC3 mUnk7C;   // at 0x7C
    f32 mUnk88;                // at 0x88
    f32 mUnk8C;                // at 0x8C
    f32 mUnk90;                // at 0x90
};

/**
 * @brief Tennis scene, vtable lbl_803C42D0
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * constructor takes the mode at 0x4, builds the camera at 0x8 and
 * the eight actors at 0xC..0x28 (each one also kept at 0x50..0x6C), and points
 * every actor's owner back at itself; fn_80228A9C switches the current actor,
 * fn_802287E4 queues the next one and fn_80228798 sizes the two soft extents.
 */
class Unk803C42D0 : public RP_DEBUG_STUB_2 {
public:
    //! @param mode Mode stored at 0x4
    explicit Unk803C42D0(s32 mode);
    virtual ~Unk803C42D0(); // at 0x8

public:
    s32 mMode;                // at 0x4
    RPGrpCamera* mpCamera;    // at 0x8
    Unk803C42A8* mpActors[8]; // at 0xC
    Unk803C42A8* mpCurrent;   // at 0x2C
    Unk803C42A8* mpPrevious;  // at 0x30
    s32 mCurrentIndex;        // at 0x34
    s32 mPendingIndex;        // at 0x38
    s32 mUnk3C;               // at 0x3C
    f32 mUnk40;               // at 0x40
    f32 mUnk44;               // at 0x44
    f32 mUnk48;               // at 0x48
    UnkViewClipper* mpClipper; // at 0x4C
    //! The actor at 0xC, built by fn_8022A0C4 (also kept at 0x50)
    Unk803C42E0* mpActor;    // at 0x50
    Unk803C4368* mpUnk54;         // at 0x54 (the object at 0x10)
    Unk803C4AC0* mpUnk58;    // at 0x58 (the object at 0x14)
    Unk803C4B78* mpUnk5C;         // at 0x5C (the object at 0x18)
    Unk803C4CD8* mpUnk60;         // at 0x60 (the object at 0x1C)
    Unk80248050* mpUnk64;         // at 0x64 (the object at 0x20)
    Unk8024AB30* mpUnk68;    // at 0x68 (the object at 0x24, 0xBC bytes)
    Unk803C4F58* mpUnk6C;         // at 0x6C (the object at 0x28)
};

/**
 * @brief Payload of a list node, whose position fn_8022A750 writes
 *
 * TODO(fork): placeholder name and layout; fn_8022A750 only reaches the vector
 * at 0x20 of what the list hands out.
 */
struct Unk8022A750Data {
    char unk00[0xC];        // at 0x0
    void* mpUnk0C;          // at 0xC
    char unk10[0xC];        // at 0x10
    u32 mUnk1C;             // at 0x1C
    nw4r::math::VEC3 mPos;   // at 0x20
};

/**
 * @brief Node of the list fn_8022A750 walks
 *
 * TODO(fork): placeholder name; the node keeps the payload behind one more
 * pointer at 0x0 (fn_8022A750 loads 0x0 twice) and the next node at 0x4.
 */
struct Unk8022A750Node {
    Unk8022A750Data** ppUnk0; // at 0x0
    Unk8022A750Node* mpNext;  // at 0x4
};

/**
 * @brief List that fn_8022A750 resets and then walks
 *
 * TODO(fork): placeholder name; 0xC is the first node, 0x20 and 0x24 are the
 * walk's previous and next node.
 */
struct Unk8022A750List {
    char unk00[0xC];          // at 0x0
    Unk8022A750Node* mpFirst; // at 0xC
    char unk10[0x10];         // at 0x10
    Unk8022A750Node* mpPrev;  // at 0x20
    Unk8022A750Node* mpNext;  // at 0x24
};

/**
 * @brief Holder of the list, reached through the object fn_8022A750 is given
 *
 * TODO(fork): placeholder name; fn_8022A750 reads 0xC of it and nothing else.
 */
struct Unk8022A750Owner {
    char unk00[0xC];         // at 0x0
    Unk8022A750List* mpList; // at 0xC
};

/**
 * @brief Object whose list fn_8022A750 writes a position into
 *
 * TODO(fork): placeholder name; nothing in the binary names it and no matched
 * function reaches another of its members. The caller loads it from 0x2C of a
 * context object, and its 0x8 points at the list's holder.
 */
struct Unk8022A750Obj {
    char unk00[0x8];             // at 0x0
    Unk8022A750Owner* mpUnk8;    // at 0x8
};

//! @}

#endif
