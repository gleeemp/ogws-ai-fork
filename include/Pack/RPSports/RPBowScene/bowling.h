#ifndef RP_SPORTS_BOW_BOWLING_H
#define RP_SPORTS_BOW_BOWLING_H
#include <egg/math/eggMatrix.h>
#include <egg/math/eggVector.h>
#include <types.h>
#include <nw4r/math/math_types.h>
#include <Pack/RPGraphics/IRPGrpModelCallback.h>
#include <Pack/RPKernel/IRPSysHostIOSocket.h>
#include <Pack/RPKernel/RP_DEBUG_STUB_1.h>

// Forward declarations
template <int N1, int N2> class TRPSndObject;

class RPGrpModel;
class RPGrpShadowTexture;
class RPSysKokeshi;
class RPSysEffect;
class RPBowBallSndObject;
struct Unk803547A4;
class Unk801FE230Expression;

/**
 * @brief Base of the objects the bowling scene keeps in its object list
 *
 * vtable lbl_803CA3C4: the destructor at 0x8 and six more virtuals.
 */
class ISceneSubObject : public RP_DEBUG_STUB_1 {
public:
    virtual ~ISceneSubObject() {}     // at 0x8
    virtual void VF_0x0C();             // at 0xC
    virtual void VF_0x10(void* pArg);   // at 0x10
    virtual void VF_0x14();             // at 0x14
    virtual void VF_0x18();             // at 0x18
    virtual void VF_0x1C(u32 arg);      // at 0x1C
    virtual void VF_0x20(u32 arg);      // at 0x20
};

/**
 * @brief Model holder the Bowling scene keeps as a member of one of its managers
 *
 * 0x50 bytes, vtable lbl_803CA430. fn_80316C7C (RPBow_8031641C.cpp) allocates it with
 * `__nw__FUl(0x50)`, runs `__ct__15RP_DEBUG_STUB_1Fv` and stores lbl_803CA430 at 0x0, so
 * RP_DEBUG_STUB_1 is its base. The vtable has seven slots: fn_8031EF84 (the deleting destructor)
 * at 0x8, then fn_8031EF2C, fn_8031ECB4 and fn_8031ECB0 at 0xC-0x14 (the first two are matched
 * as free functions in RPBow_8031C388.cpp), and VF_0x18, VF_0x1C, VF_0x20 at 0x18-0x20,
 * the same functions ISceneSubObject's vtable lbl_803CA3C4 holds. fn_8031ECB4 positions and
 * submits the models, fn_8031EF48 and fn_8031EF5C fill the arrays, fn_8031EF2C resets the flags.
 */
class Unk803CA430 : public RP_DEBUG_STUB_1 {
public:
    //! Slots 0xC-0x14, matched as free functions in RPBow_8031C388.cpp
    virtual void VF_0x0C();      // at 0xC
    virtual void VF_0x10(void*); // at 0x10
    virtual void VF_0x14();      // at 0x14
    virtual void VF_0x18();      // at 0x18
    virtual void VF_0x1C(u32);   // at 0x1C
    virtual void VF_0x20(u32);   // at 0x20

    //! [0] real and [1] reflected models, one row of four each; modelIndex picks the row
    RPGrpModel* pModels[2][4]; // at 0x4
    //! Set by fn_8031EF5C and drawn when drawFlags has bit 0
    RPGrpModel* pLaneModels[4]; // at 0x24
    //! Set by fn_8031EF5C and drawn in pairs when drawFlags has bit 1
    RPGrpModel* pPairModels[4]; // at 0x34

    u32 drawFlags;   // at 0x44: bit 0 draws pLaneModels, bit 1 draws pPairModels
    u32 modelIndex;  // at 0x48: row of pModels fn_8031ECB4 draws
    f32 pairOffset;  // at 0x4C: x offset of the pair models, mirrored for the odd one
};

/**
 * @brief Joint of a bowling ball path: one matrix per path
 */
struct RPBowJoint {
    nw4r::math::MTX34 mMtxs[2]; // at 0x0, size 0x60
};

/**
 * @brief Object holding the two models and the joint matrices of a ball path
 *
 * 0x2230 bytes, vtable lbl_803CA7C0: the constructor at 0x80318360 in RPBow_8031641C allocates
 * 0x2230, runs __ct__15RP_DEBUG_STUB_1Fv and stores lbl_803CA7C0 at 0x0 and lbl_803CA7C0 + 0x24
 * at 0x4, so the primary base is ISceneSubObject and the second one IRPGrpModelCallback. Its
 * primary vtable continues with ISceneSubObject's slots (VF_0x18, VF_0x1C, VF_0x20)
 * after the three overrides, and the second vtable holds IRPGrpModelCallback's slots with
 * fn_803402F4 at EditWorldMtx and a new virtual at 0x1C. RPBow_8033FD0C.cpp fills and reads the
 * joints, and fn_80340220 of that unit registers the callback on both models.
 */
class Unk803CA7C0 : public ISceneSubObject, public IRPGrpModelCallback {
public:
    virtual ~Unk803CA7C0(); // at 0x8

    //! ISceneSubObject overrides
    virtual void VF_0x0C();      // at 0xC
    virtual void VF_0x10(void*); // at 0x10
    virtual void VF_0x14();      // at 0x14

    //! IRPGrpModelCallback override at its vtable offset 0x14
    virtual void EditWorldMtx(RPGrpModel* pModel);

    //! New slot at IRPGrpModelCallback's vtable offset 0x1C
    virtual void VF_0x1C_Model(RPGrpModel* pModel);

    RPGrpModel* mpModels[2];  // at 0x8
    RPBowJoint mJoints[0x5B]; // at 0x10
};

/**
 * @brief Unnamed base level between Unk803CA8E8 and RP_DEBUG_STUB_1
 *
 * Unk803CA8E8's deleting destructor (0x803480FC) tests `this` before it destroys
 * the RP_DEBUG_STUB_1 base, and MWCC only emits that test when a base with an
 * inlined destructor sits between the class and RP_DEBUG_STUB_1. The binary has
 * no symbol or vtable for it (an abstract base would emit neither), so the name
 * is a placeholder (R7).
 * // fabricated
 */
class Unk803CA8E8Base : public RP_DEBUG_STUB_1 {
public:
    virtual ~Unk803CA8E8Base() {}  // at 0x8
};

/**
 * @brief Bowling scene sub-object holding two models, a transform and a keyframe cursor
 *
 * vtable lbl_803CA8E8: the deleting destructor (0x803480FC), the reset (0x80348034), the
 * update (0x80347D0C), the empty fn_80347D08 at 0x14, then three shared empty stubs at
 * 0x18..0x20. Seven instances are allocated at 0x4C bytes and stored in the scene object
 * list by fn_80318EB0; their constructor runs RP_DEBUG_STUB_1's.
 */
class Unk803CA8E8 : public Unk803CA8E8Base {
public:
    virtual ~Unk803CA8E8();  // at 0x8
    virtual void VF_0x0C();  // at 0xC
    virtual void VF_0x10();  // at 0x10
    virtual void VF_0x14();  // at 0x14
    virtual void VF_0x18();  // at 0x18
    virtual void VF_0x1C();  // at 0x1C
    virtual void VF_0x20();  // at 0x20

    RPGrpModel* mpModels[2];  // at 0x4
    nw4r::math::MTX34 mMtx;    // at 0xC
    s32 mUnk3C;               // at 0x3C
    s32 mUnk40;               // at 0x40
    f32 mUnk44;               // at 0x44
    f32 mUnk48;               // at 0x48
};

// Forward declarations
class RPBowSoundActor;
class Unk803CA200;
class Unk803CA274;

namespace Bowling {

struct Unk8032EA58;

struct RPGrpModelPair {
    // total size: 0x8
    RPGrpModel* pRealModel;        // offset 0x0, size 0x4
    RPGrpModel* pReflectionModel;  // offset 0x4, size 0x4
};

class RPBowActiveBall {
public:
    // total size: 0x88
    virtual ~RPBowActiveBall();          // offset 0x0, size 0x4

    RPGrpModelPair models[8];            // offset 0x4, size 0x40
    nw4r::math::MTX34 mtx;               // offset 0x44, size 0x30
    f32 field_0x74;                      // offset 0x74, size 0x4
    u32 index;                           // offset 0x78, size 0x4
    f32 alpha;                           // offset 0x7C, size 0x4
    RPGrpShadowTexture* pShadowTexture;  // offset 0x80, size 0x4
    BOOL disableShadow;                  // offset 0x84, size 0x4

    void ResetRenderState();
    void RenderModelSet();
};

struct PhysicsBody {
    // total size: 0xFC

    // Named after the vtable byte offset they occupy: MWCC puts the first slot at 0x08, so
    // the n-th declared virtual is at 0x08 + 4n. RPBowPinSetter reads the body's state flag
    // through slot 0x0C, which is why the list starts there.
    virtual void VF_0x08();  // vtable offset 0x08, first slot
    virtual void VF_0x0C();  // vtable offset 0x0C, read by RPBowPinSetter
    virtual void VF_0x10();  // vtable offset 0x10
    virtual void VF_0x14();  // vtable offset 0x14

    struct {
        nw4r::math::VEC3 position;            // offset 0x04, size 0x4
        nw4r::math::VEC3 linearVelocity;      // offset 0x10, size 0x4
        nw4r::math::VEC3 previousPosition;    // offset 0x1C, size 0x4

        nw4r::math::VEC3 minPositionDelta;    // offset 0x28, size 0x4
        nw4r::math::VEC3 maxPositionDelta;    // offset 0x34, size 0x4

        nw4r::math::VEC3 minVelocityDelta;    // offset 0x40, size 0x4
        nw4r::math::VEC3 maxVelocityDelta;    // offset 0x4C, size 0x4

        f32 linearDamping;                    // offset 0x58, size 0x4

        nw4r::math::VEC3 basisX;              // offset 0x5C, size 0x4
        nw4r::math::VEC3 basisY;              // offset 0x68, size 0x4
        nw4r::math::VEC3 basisZ;              // offset 0x74, size 0x4

        nw4r::math::VEC3 angularVelXY;        // offset 0x80, size 0x4
        nw4r::math::VEC3 angularVelYZ;        // offset 0x8C, size 0x4
        nw4r::math::VEC3 angularVelZX;        // offset 0x98, size 0x4

        nw4r::math::VEC3 minAngularDeltaXY;   // offset 0xA4, size 0x4
        nw4r::math::VEC3 maxAngularDeltaXY;   // offset 0xB0, size 0x4

        nw4r::math::VEC3 minAngularDeltaYZ;   // offset 0xBC, size 0x4
        nw4r::math::VEC3 maxAngularDeltaYZ;   // offset 0xC8, size 0x4

        nw4r::math::VEC3 minAngularDeltaZX;   // offset 0xD4, size 0x4
        nw4r::math::VEC3 maxAngularDeltaZX;   // offset 0xE0, size 0x4

        f32 angularDamping;                   // offset 0xEC, size 0x4
        f32 angularResponseScale;             // offset 0xF0, size 0x4
        f32 interactionRadius;                // offset 0xF4, size 0x4
    };

    u8 flags;                             // offset 0xF8, size 0x1

    // fabricated
    void SetPosition(nw4r::math::VEC3 pos) {
        position = pos;
    }

    // fabricated
    void ResetBasis() {
        basisX = nw4r::math::VEC3(1.0f, 0.0f, 0.0f);
        basisY = nw4r::math::VEC3(0.0f, 1.0f, 0.0f);
        basisZ = nw4r::math::VEC3(0.0f, 0.0f, 1.0f);
    }
};

struct PinHitState {
    // total size: 0x8
    f32 hitTimer;  // offset 0x0, size 0x4
    f32 unk_04;    // offset 0x4, size 0x4
};

struct PinSubVecs {
    // total size: 0x1C
    nw4r::math::VEC3 vec1;  // offset 0x0, size 0xC
    nw4r::math::VEC3 vec2;  // offset 0xC, size 0xC
    float field_0x18;       // offset 0x18, size 0x4
};

/**
 * @brief One contact of a pin slice with the lane
 */
struct LaneContact {
    // total size: 0x20
    nw4r::math::VEC3 normal;  // offset 0x0, size 0xC
    f32 depth;                // offset 0xC, size 0x4
    s32 type;                 // offset 0x10, size 0x4
    nw4r::math::VEC3 point;   // offset 0x14, size 0xC
};

struct PinPhysicsBody : public PhysicsBody {
    // total size: 0x2B4
    PinPhysicsBody();
    // PhysicsBody                  // offset 0x0, size 0xFC
    nw4r::math::VEC3 field_0xFC;    // offset 0xFC, size 0xC
    nw4r::math::MTX34 unkMtx_0x108; // offset 0x108, size 0x30
    nw4r::math::MTX34 unkMtx_0x138; // offset 0x138, size 0x30
    float field_0x168;              // offset 0x168, size 0x4
    float field_0x16C;              // offset 0x16C, size 0x4
    PinSubVecs pinVecs[8];          // offset 0x170, size 0xE0
    u8 unkFlag_0x250;               // offset 0x250, size 0x1
    u8 isActive;                    // offset 0x251, size 0x1
    f32* unkPtr_0x254;              // offset 0x254: radius of each of the 11 height slices
    void* unkPtr_0x258;             // offset 0x258, size 0x4
    void* unkPtr_0x25C;             // offset 0x25C, size 0x4
    void* unkPtr_0x260;             // offset 0x260, size 0x4
    int field_0x264;                // offset 0x264, size 0x4
    u8 flag_0x268;                  // offset 0x268, size 0x1
    u8 flag_0x269;                  // offset 0x269, size 0x1
    u8 flag_0x26A;                  // offset 0x26A, size 0x1
    u32 hitPinBits[4];              // offset 0x26C: one bit per pin hit, 30 a word
    f32 field_0x27C;                // offset 0x27C, size 0x4
    f32 field_0x280;                // offset 0x280, size 0x4
    f32 field_0x284;                // offset 0x284, size 0x4
    f32 field_0x288;                // offset 0x288, size 0x4
    int mode_0x28C;                 // offset 0x28C, size 0x4
    u8 flag_0x290;                  // offset 0x290, size 0x1
    f32 field_0x294;                // offset 0x294, size 0x4
    TRPSndObject<RP_MAX_CONTROLLERS, RP_MAX_CONTROLLERS>* unkPtr_0x298; // offset 0x298, size 0x4
    u8 flag_0x29C;                  // offset 0x29C, size 0x1
    RPSysEffect* pShadow;           // offset 0x2A0, size 0x4
    int unkCounter_0x2A4;           // offset 0x2A4, size 0x4
    u8 field_0x2A8;                 // offset 0x2A8, size 0x1
    int unkCounter_0x2AC;           // offset 0x2AC, size 0x4
    int field_0x2B0;                // offset 0x2B0, size 0x4

    // fabricated
    bool IsRecentlyHit() const {
        if (unkCounter_0x2AC == 0) {
            return false;
        }
        return unkCounter_0x2AC < 20;
    }
};

// Rack index order for PinManager's pPinBodies
//  [6] [7] [8] [9]
//    [3] [4] [5]
//      [1] [2]
//        [0]

struct PinManager {
    PinPhysicsBody* pPinBodies[10];  // offset 0x0, size 0x28
};

/**
 * @brief One prism of the lane collision data: a base point, a face normal, three
 * edge normals and the distance from the base point to the third edge
 */
struct BvhPrism {
    f32 height;         // at 0x0
    u16 positionIndex;  // at 0x4
    u16 faceIndex;      // at 0x6
    u16 edgeIndex1;     // at 0x8
    u16 edgeIndex2;     // at 0xA
    u16 edgeIndex3;     // at 0xC
    u16 attribute;      // at 0xE
};

/**
 * @brief Header of the lane collision data: an octree of prisms
 */
struct BvhData {
    // total size: 0x3C
    nw4r::math::VEC3* pPositions;  // at 0x0
    nw4r::math::VEC3* pNormals;    // at 0x4
    BvhPrism* pPrisms;             // at 0x8
    s32* pBlocks;                  // at 0xC
    f32 field_0x10;                // at 0x10, prism thickness of the current query
    nw4r::math::_VEC3 areaMin;     // at 0x14
    s32 areaMaskX;                 // at 0x20
    s32 areaMaskY;                 // at 0x24
    s32 areaMaskZ;                 // at 0x28
    u32 blockShift;                // at 0x2C
    u32 xShift;                    // at 0x30
    u32 xyShift;                   // at 0x34
    f32 field_0x38;                // at 0x38
};

/**
 * @brief Lane collision object: the data header it queries and its own copy of it
 */
struct BvhEntryHeader {
    // total size: 0x40
    BvhData* pEntry;  // at 0x0
    BvhData data;     // at 0x4

    BvhEntryHeader() {
        pEntry = 0;
    }

};

/**
 * @brief Contact of a sphere with the lane collision data
 */
struct BvhContact {
    // total size: 0x24
    nw4r::math::VEC3 point;   // at 0x0
    nw4r::math::VEC3 normal;  // at 0xC
    f32 distance;             // at 0x18
    u16 attribute;            // at 0x1C
    BvhPrism* pPrism;         // at 0x20
};

struct LaneBvhData {
    // total size: 0x20
    float field_0x0;        // offset 0x0, size 0x4
    float field_0x4;        // offset 0x4, size 0x4
    float field_0x8;        // offset 0x8, size 0x4
    float field_0xC;        // offset 0xC, size 0x4
    float field_0x10;       // offset 0x10, size 0x4
    float field_0x14;       // offset 0x14, size 0x4
    BvhEntryHeader* pObj1;  // offset 0x18, size 0x4
    BvhEntryHeader* pObj2;  // offset 0x1C, size 0x4
};

struct PinSetter {
    // total size: 0x4C
    void* vtable;       // offset 0x0, size 0x4
    void* field_04;     // offset 0x4, size 0x4
    void* field_08;     // offset 0x8, size 0x4
    float field_0C;     // offset 0xC, size 0x4
    u8 pad_10[0x8];     // offset 0x10, size 0x8
    float positionX;    // offset 0x18, size 0x4
    u8 pad_1c[0x4];     // offset 0x1C, size 0x4
    float field_20;     // offset 0x20, size 0x4
    u8 pad_24[0x10];    // offset 0x24, size 0x10
    float field_34;     // offset 0x34, size 0x4
    float positionZ;    // offset 0x38, size 0x4
    int primaryState;   // offset 0x3C, size 0x4
    int sequencePhase;  // offset 0x40, size 0x4
    float field_44;     // offset 0x44, size 0x4
    float frameTimer;   // offset 0x48, size 0x4
};

struct BowlingPhysicsData;

struct BallHook {
    // total size: 0x20
    // The lane contact list stores this word as a float (fn_8033B88C)
    union {
        int field_0x00;         // offset 0x0, size 0x4
        f32 asFloat_0x00;
    };
    float field_0x04;           // offset 0x4, size 0x4
    float field_0x08;           // offset 0x8, size 0x4
    EGG::Vector3f field_0x0C;   // offset 0xC, size 0xC
    float field_0x18;           // offset 0x18, size 0x4
    float field_0x1C;           // offset 0x1C, size 0x4
};

struct BallMotion {
    // total size: 0x20
    void* unkPtr_0x00;          // offset 0x0, size 0x4
    float field_0x04;           // offset 0x4, size 0x4
    float field_0x08;           // offset 0x8, size 0x4
    float field_0x0C;           // offset 0xC, size 0x4
    float field_0x10;           // offset 0x10, size 0x4
    float field_0x14;           // offset 0x14, size 0x4
    float field_0x18;           // offset 0x18, size 0x4
    float field_0x1C;           // offset 0x1C, size 0x4
};

/**
 * @brief Rolling body of the bowling ball (LaneContext::pBall)
 *
 * The layout comes from the two functions that save and restore it, fn_80327054 and
 * fn_80326970; slots nothing here identifies keep their vtable offset as a name.
 */
class BallBody {
public:
    virtual void VF_0x08();
    virtual void VF_0x0C();
    virtual void VF_0x10();
    virtual void VF_0x14();
    virtual void VF_0x18();
    virtual void VF_0x1C();
    virtual void VF_0x20();
    virtual void VF_0x24();
    virtual void VF_0x28();
    virtual void VF_0x2C();
    virtual void VF_0x30();
    virtual const EGG::Vector3f* GetPosition();              // vtable offset 0x34
    virtual void SetPosition(const EGG::Vector3f& rPos);     // vtable offset 0x38
    virtual const EGG::Vector3f* GetVelocity();              // vtable offset 0x3C
    virtual void SetVelocity(const EGG::Vector3f& rVel);     // vtable offset 0x40
    virtual void VF_0x44();
    virtual void VF_0x48();
    virtual const EGG::Vector3f* GetAxisZ();                 // vtable offset 0x4C
    virtual void SetAxisZ(const EGG::Vector3f& rAxis);       // vtable offset 0x50
    virtual const EGG::Vector3f* GetAxisY();                 // vtable offset 0x54
    virtual void SetAxisY(const EGG::Vector3f& rAxis);       // vtable offset 0x58
    virtual const EGG::Vector3f* GetAxisX();                 // vtable offset 0x5C
    virtual void SetAxisX(const EGG::Vector3f& rAxis);       // vtable offset 0x60

    u8 pad_0x04[0x10 - 0x4];      // offset 0x4, size 0xC
    EGG::Vector3f position;       // offset 0x10, size 0xC
    EGG::Vector3f velocity;       // offset 0x1C, size 0xC
    EGG::Vector3f field_0x28;     // offset 0x28, size 0xC
    EGG::Vector3f axisZ;          // offset 0x34, size 0xC
    EGG::Vector3f axisY;          // offset 0x40, size 0xC
    EGG::Vector3f axisX;          // offset 0x4C, size 0xC
    f32 field_0x58;               // offset 0x58, size 0x4
    u8 pad_0x5C[0x60 - 0x5C];     // offset 0x5C, size 0x4
    BallMotion motion;            // offset 0x60, size 0x20
    EGG::Matrix34f field_0x80;    // offset 0x80, size 0x30
    EGG::Matrix34f field_0xB0;    // offset 0xB0, size 0x30
    EGG::Vector3f spin;           // offset 0xE0, size 0xC
    f32 field_0xEC;               // offset 0xEC, size 0x4
    EGG::Vector3f field_0xF0;     // offset 0xF0, size 0xC
    u8 pad_0xFC[0x108 - 0xFC];    // offset 0xFC, size 0xC
};

/**
 * @brief Saved state of a BallBody, one entry of LaneContext::unk20
 */
struct BallState {
    // total size: 0xE8
    BallMotion motion;            // offset 0x0, size 0x20
    EGG::Matrix34f field_0x20;    // offset 0x20, size 0x30
    EGG::Matrix34f field_0x50;    // offset 0x50, size 0x30
    EGG::Vector3f spin;           // offset 0x80, size 0xC
    f32 field_0x8C;               // offset 0x8C, size 0x4
    EGG::Vector3f field_0x90;     // offset 0x90, size 0xC
    EGG::Vector3f position;       // offset 0x9C, size 0xC
    EGG::Vector3f velocity;       // offset 0xA8, size 0xC
    EGG::Vector3f field_0xB4;     // offset 0xB4, size 0xC
    EGG::Vector3f axisZ;          // offset 0xC0, size 0xC
    EGG::Vector3f axisY;          // offset 0xCC, size 0xC
    EGG::Vector3f axisX;          // offset 0xD8, size 0xC
    f32 field_0xE4;               // offset 0xE4, size 0x4
};

struct ThrowContext {
    // total size: 0x108
    int throwState;             // offset 0x0, size 0x4
    nw4r::math::MTX34 ballMtx;  // offset 0x4, size 0x30
    nw4r::math::VEC3 velocity;  // offset 0x34, size 0xC
    nw4r::math::VEC3 field_0x40; // offset 0x40, size 0xC
    nw4r::math::VEC3 field_0x4C; // offset 0x4C, size 0xC
    u8 flag_0x58;               // offset 0x58, size 0x1
    int field_0x5C;             // offset 0x5C, size 0x4
    BallHook hook;              // offset 0x60, size 0x20
    BallMotion motion;          // offset 0x80, size 0x20
    u8 flag_0xA0;               // offset 0xA0, size 0x1
    float field_0xA4;           // offset 0xA4, size 0x4
    u8 flag_0xA8;               // offset 0xA8, size 0x1
    u8 flag_0xA9;               // offset 0xA9, size 0x1
    u8 isGutterBall;            // offset 0xAA, size 0x1
    u8 flag_0xAB;               // offset 0xAB, size 0x1
    u8 flag_0xAC;               // offset 0xAC, size 0x1
    int field_0xB0;             // offset 0xB0, size 0x4
    u8 flag_0xB4;               // offset 0xB4, size 0x1
    int field_0xB8;             // offset 0xB8, size 0x4
    int field_0xBC;             // offset 0xBC, size 0x4
    int animationMode;          // offset 0xC0, size 0x4
    int field_0xC4;             // offset 0xC4, size 0x4
    u8 flag_0xC8;               // offset 0xC8, size 0x1
    int field_0xCC;             // offset 0xCC, size 0x4
    u8 flag_0xD0;               // offset 0xD0, size 0x1
    u8 flag_0xD1;               // offset 0xD1, size 0x1
    nw4r::math::VEC3 direction; // offset 0xD4, size 0xC
    float field_0xE0;           // offset 0xE0, size 0x4
    int field_0xE4;             // offset 0xE4, size 0x4
    float field_0xE8;           // offset 0xE8, size 0x4
    float field_0xEC;           // offset 0xEC, size 0x4
    float field_0xF0;           // offset 0xF0, size 0x4
    float field_0xF4;           // offset 0xF4, size 0x4
    u8 flag_0xF8;               // offset 0xF8, size 0x1
    u8 flag_0xF9;               // offset 0xF9, size 0x1
    u8 flag_0xFA;               // offset 0xFA, size 0x1
    u8 flag_0xFB;               // offset 0xFB, size 0x1
    int field_0xFC;             // offset 0xFC, size 0x4
    u8 flag_0x100;              // offset 0x100, size 0x1
    int field_0x104;            // offset 0x104, size 0x4
};

struct PinStatus {
    // total size: 0x14
    u32 pinBits[4];  // 0x0, Bitmask where each bit represents a pin (0=down, 1=standing)
    s32 pinCount;    // 0x10

    int GetStandingPinCount() const {
        int count = 0;
        for (int i = 0; i < pinCount; ++i) {
            if (pinBits[i / 30] & (1 << (i % 30))) {
                count++;
            }
        }
        return count;
    }
};

struct PinSetterAnimation {
    // total size: 0x10
    int sequenceFrameCount;  // offset 0x0, size 0x4
    float animOffsetZ;       // offset 0x4, size 0x4
    float animRotationY;     // offset 0x8, size 0x4
    u8 isNewRack;            // offset 0xC, size 0x1
    u8 pad_2025;             // offset 0xD, size 0x1
    u8 pad_2026;             // offset 0xE, size 0x1
    u8 pad_2027;             // offset 0xF, size 0x1
};


/**
 * @brief Element of the array at LaneContext + 0x20, 0xE8 bytes
 *
 * Named after its destructor (0x80315520): nothing else in the binary identifies the type.
 */
struct Unk80315520 {
    // total size: 0xE8
    char unk00[0xE8];  // at 0x00
};

struct CollisionTriangleState {
    // total size: 0x58
    nw4r::math::VEC3 vec0;    // offset 0x0, size 0xC
    nw4r::math::VEC3 vec1;    // offset 0xC, size 0xC
    nw4r::math::VEC3 vec2;    // offset 0x18, size 0xC

    nw4r::math::VEC3 cross0;  // offset 0x24, size 0xC
    nw4r::math::VEC3 cross1;  // offset 0x30, size 0xC
    nw4r::math::VEC3 cross2;  // offset 0x3C, size 0xC
    nw4r::math::VEC3 cross3;  // offset 0x48, size 0xC

    f32 edgeBias;            // offset 0x54, size 0x4
};

/**
 * @brief Object whose pointer array a lane fills, one entry per transform
 *
 * Reached through Unk803CA770::ppItems; fn_8033A564 reads the two floats of its first entry
 * (0x168, 0x16C) as a length and an origin, and hands the rest to fn_8032A7E4. Nothing else in
 * the binary identifies the type, so the unit declares it.
 */
struct Unk8032A7E4Item;

/**
 * @brief Object at RPBowScene::unkLaneCtx_0xA8
 *
 * 0x29DC bytes, vtable lbl_803CA770 (RPBow_80313028.cpp's data). The constructor at 0x80314CB0
 * allocates that size, runs the constructor of a 0x2080-byte base class whose vtable is
 * lbl_803CA5F0 (fn_80330EBC allocates the same 0x2080 bytes for the seven lanes it hands out),
 * stores lbl_803CA770 over it and then calls fn_8033AC68. The members below 0x2080 are that
 * base's and are declared here in the order the two constructors write them; the derived class
 * adds the shot configuration from 0x2080.
 *
 * Every virtual up to 0x4C is a slot of lbl_803CA770: the deleting destructor (fn_8033B5D8),
 * fn_8033A564 at 0x1C, the empty fn_8033B668 at 0x2C and fn_8033B66C at 0x4C are this unit's.
 */
class RPBowBase : public IRPSysHostIOSocket {
public:
    RPBowBase();
    virtual ~RPBowBase();
};

class Unk803CA770 : public RPBowBase {
public:
    Unk803CA770();
    virtual ~Unk803CA770();  // at 0x8
    virtual void VF_0x14();  // at 0x14
    virtual void VF_0x18();  // at 0x18
    virtual void VF_0x1C();  // at 0x1C
    virtual void VF_0x20();  // at 0x20
    virtual void VF_0x24();  // at 0x24
    virtual void VF_0x28();  // at 0x28
    virtual void VF_0x2C();  // at 0x2C
    virtual void VF_0x30();  // at 0x30
    virtual void VF_0x34();  // at 0x34
    virtual void VF_0x38();  // at 0x38
    virtual void VF_0x3C();  // at 0x3C
    virtual void VF_0x40();  // at 0x40
    virtual void VF_0x44();  // at 0x44
    virtual void VF_0x48();  // at 0x48
    virtual u8* VF_0x4C();   // at 0x4C

    //! Entries fn_8033A564 builds its transforms for, one per lane item
    Unk8032A7E4Item** ppItems;  // at 0x4
    //! Six floats fn_8033A564 copies out of the global work block
    f32* pFloats;               // at 0x8
    char unk_0C[0x14 - 0xC];    // at 0xC
    //! Number of transforms fn_8033A564 built
    int field_0x14;             // at 0x14
    char unk_18[0x20 - 0x18];   // at 0x18

    //! Items handed to the lane; their own destructors (0x80315520, 0x803154C4) free them
    Unk80315520 unk20[15];   // at 0x20
    ThrowContext unkDB8[15];  // at 0xDB8

    char unk_1D30[0x1F88 - 0x1D30];  // at 0x1D30
    f32 field_1F88;                   // at 0x1F88
    f32 field_1F8C;                   // at 0x1F8C
    f32 field_1F90;                   // at 0x1F90
    f32 field_1F94;                   // at 0x1F94
    char unk_1F98[0x2000 - 0x1F98];  // at 0x1F98
    s32 field_2000;                   // at 0x2000
    s32 field_2004;                   // at 0x2004
    s32 field_2008;                   // at 0x2008
    s32 field_200C;                   // at 0x200C
    s32 field_2010;                   // at 0x2010
    char unk_2014[0x2080 - 0x2014];  // at 0x2014

    //! Shot configuration fn_8033AC68 writes
    f32 field_0x2080;  // at 0x2080
    f32 field_0x2084;  // at 0x2084
    int field_0x2088;  // at 0x2088
    f32 field_0x208C;  // at 0x208C
    f32 field_0x2090;  // at 0x2090
    f32 field_0x2094;  // at 0x2094
    f32 field_0x2098;  // at 0x2098
    f32 field_0x209C;  // at 0x209C
    f32 field_0x20A0;  // at 0x20A0
    f32 field_0x20A4;  // at 0x20A4
    u8 field_0x20A8;   // at 0x20A8
    char unk_20A9[0x20AC - 0x20A9];  // at 0x20A9
    f32 field_0x20AC;  // at 0x20AC
    f32 field_0x20B0;  // at 0x20B0
    f32 field_0x20B4;  // at 0x20B4
    f32 field_0x20B8;  // at 0x20B8
    f32 field_0x20BC;  // at 0x20BC
    f32 field_0x20C0;  // at 0x20C0
    f32 field_0x20C4;  // at 0x20C4
    f32 field_0x20C8;  // at 0x20C8
    f32 field_0x20CC;  // at 0x20CC
    f32 field_0x20D0;  // at 0x20D0
    f32 field_0x20D4;  // at 0x20D4
    f32 field_0x20D8;  // at 0x20D8
    //! Objects fn_8033B66C returns 0xC8 bytes into, chosen by field_0x29D8
    void* pUnk_0x20DC;  // at 0x20DC
    void* pUnk_0x20E0;  // at 0x20E0
    f32 field_0x20E4;   // at 0x20E4
    f32 field_0x20E8;   // at 0x20E8
    f32 field_0x20EC;   // at 0x20EC
    f32 field_0x20F0;   // at 0x20F0
    u8 field_0x20F4;    // at 0x20F4
    u8 field_0x20F5;    // at 0x20F5
    u8 field_0x20F6;    // at 0x20F6
    u8 field_0x20F7;    // at 0x20F7

    //! The two blocks of twelve lane triangles fn_8033A564 builds
    CollisionTriangleState field_0x20F8[24];  // at 0x20F8

    PinStatus pinStatus;              // at 0x2938
    //! Lane segments, one more than the count fn_8033A564 clamps
    int field_0x294C;                // at 0x294C
    char unk_2950[0x2954 - 0x2950];  // at 0x2950
    //! Origins of the eleven segments fn_8033A564 places
    nw4r::math::VEC3 field_0x2954[11];  // at 0x2954
    //! Chooses between pUnk_0x20DC and pUnk_0x20E0 in fn_8033B66C
    u8 field_0x29D8;                 // at 0x29D8
    char unk_29D9[0x29DC - 0x29D9];  // at 0x29D9
};

// Forces applied to the ball when the throw's frame count reaches theirs
struct BallEvents {
    // total size: 0x30
    nw4r::math::VEC3 offset;     // offset 0x0, size 0xC
    nw4r::math::VEC3 impulse;    // offset 0xC, size 0xC
    int impulseFrame;            // offset 0x18, size 0x4
    int turnFrame;               // offset 0x1C, size 0x4
    nw4r::math::VEC3 spin;       // offset 0x20, size 0xC
    int spinFrame;               // offset 0x2C, size 0x4
};

struct LaneContext : public RPBowBase {
    // total size: 0x29DC (the 0xA8 lane object of RPBowScene; members past
    // 0x2104 were not modeled yet)
    LaneContext();

    // Named after the vtable byte offset they occupy: MWCC puts the first slot at 0x08, so
    // the n-th declared virtual is at 0x08 + 4n. RPBowGlobalLaneManager::UpdateLaneItems
    // drives the lane through slot 0x14, which is the fourth one. The vtable is 0x50 bytes
    // (lbl_803CA808, now __vt__Q27Bowling11LaneContext), so there are 18 slots in all: the
    // destructor at 0x08 over IRPSysHostIOSocket's two stubs at 0x0C and 0x10, then the fifteen
    // below. The destructor is fn_80342E0C in RPBow_80340C34.cpp, which spells it as a free
    // function (see its TODO(fork)): nothing here may destroy a LaneContext until that is solved.
    virtual ~LaneContext();  // vtable offset 0x08
    virtual void VF_0x14(); // vtable offset 0x14, called by RPBowGlobalLaneManager
    virtual void VF_0x18(); // vtable offset 0x18
    virtual void VF_0x1C(); // vtable offset 0x1C
    virtual void VF_0x20(PinPhysicsBody* pPin, BowlingPhysicsData* pData, ThrowContext* pThrow,
                         nw4r::math::MTX34* pMtx, nw4r::math::MTX34* pPrevMtx, nw4r::math::MTX34* pInvMtx); // vtable offset 0x20
    virtual void VF_0x24(PinPhysicsBody* pPin, BowlingPhysicsData* pData, ThrowContext* pThrow,
                         nw4r::math::MTX34* pMtx, nw4r::math::MTX34* pPrevMtx, nw4r::math::MTX34* pInvMtx, bool arg6); // vtable offset 0x24
    virtual void VF_0x28(PinPhysicsBody* pPin, BowlingPhysicsData* pData, ThrowContext* pThrow,
                         nw4r::math::MTX34* pMtx, nw4r::math::MTX34* pPrevMtx, nw4r::math::MTX34* pInvMtx, f32 arg6); // vtable offset 0x28
    virtual void VF_0x2C(PinPhysicsBody* pPin, BowlingPhysicsData* pData, ThrowContext* pThrow,
                         nw4r::math::MTX34* pMtx, nw4r::math::MTX34* pPrevMtx, nw4r::math::MTX34* pInvMtx); // vtable offset 0x2C
    virtual void VF_0x30(PinPhysicsBody* pPin, nw4r::math::MTX34* pMtx); // vtable offset 0x30
    virtual void VF_0x34(PinPhysicsBody* pPin, BowlingPhysicsData* pData); // vtable offset 0x34
    virtual void VF_0x38(BowlingPhysicsData* pData, ThrowContext* pThrow); // vtable offset 0x38
    virtual void VF_0x3C(BowlingPhysicsData* pData, ThrowContext* pThrow, bool arg2); // vtable offset 0x3C
    virtual bool VF_0x40(PinPhysicsBody* pPin, BowlingPhysicsData* pData,
                         const nw4r::math::MTX34& rMtx); // vtable offset 0x40
    virtual void VF_0x44(); // vtable offset 0x44
    virtual void VF_0x48(); // vtable offset 0x48
    virtual int VF_0x4C(); // vtable offset 0x4C

    //! Returns the world matrix of a pin, or identity past the lane's pins
    nw4r::math::MTX34 GetPinWorldMatrix(int pinIndex) {
        if (pinIndex >= pinCount) {
            nw4r::math::MTX34 matrix;
            nw4r::math::MTX34Identity(&matrix);
            return matrix;
        } else {
            PinPhysicsBody* pinData = pPinManager->pPinBodies[pinIndex];
            return nw4r::math::MTX34(
                pinData->basisX.x, pinData->basisY.x, pinData->basisZ.x, pinData->position.x,
                pinData->basisX.y, pinData->basisY.y, pinData->basisZ.y, pinData->position.y,
                pinData->basisX.z, pinData->basisY.z, pinData->basisZ.z, pinData->position.z);
        }
    }

    PinManager* pPinManager;         // offset 0x4, size 0x4
    LaneBvhData* pLaneBvhData;       // offset 0x8, size 0x4
    PinSetter* pPinSetter;           // offset 0xC, size 0x4
    Unk803547A4* pRecorder;          // offset 0x10, size 0x4
    int pinCount;                    // offset 0x14, size 0x4
    BallBody* pBall;                 // offset 0x18, size 0x4
    RPBowBallSndObject* pBallSound;  // offset 0x1C, size 0x4
    Unk80315520 unk20[15];           // offset 0x20, size 0xD98
    ThrowContext unkDB8[15];         // offset 0xDB8, size 0xF78
    PinPhysicsBody* pPinHistory[10]; // offset 0x1D30, size 0x28
    u8 pad_0x1D58[0x1EC0 - 0x1D58];  // offset 0x1D58, size 0x168
    int field_1EC0;                  // offset 0x1EC0, size 0x4
    int field_1EC4;                  // offset 0x1EC4, size 0x4
    BallEvents ballEvents;           // offset 0x1EC8, size 0x30
    ThrowContext throwContext;       // offset 0x1EF8, size 0x108
    PinStatus pinStatus;             // offset 0x2000, size 0x4
    float laneXOffset;               // offset 0x2014, size 0x4
    PinSetterAnimation setterAnm;    // offset 0x2018, size 0x10
    s32 field_0x2028;                // offset 0x2028, size 0x4
    void* unkPtr_0x202C;             // offset 0x202C, size 0x4
    RPSysEffect* pHitEffects[16];    // offset 0x2030, size 0x40
    bool flag_0x2070;                // offset 0x2070, size 0x1
    bool flag_0x2071;                // offset 0x2071, size 0x1
    u8 pad_0x2072[0x2];              // offset 0x2072, size 0x2
    float field_0x2074;              // offset 0x2074, size 0x4
    bool flag_0x2078;                // offset 0x2078, size 0x1
    u8 pad_0x2079[0x3];              // offset 0x2079, size 0x3
    int laneStateTarget;             // offset 0x207C, size 0x4
    float field_0x2080;              // offset 0x2080, size 0x4
    float field_0x2084;              // offset 0x2084, size 0x4
    float field_0x2088;              // offset 0x2088, size 0x4
    float field_0x208C;              // offset 0x208C, size 0x4
    float field_0x2090;              // offset 0x2090, size 0x4
    float field_0x2094;              // offset 0x2094, size 0x4
    float field_0x2098;              // offset 0x2098, size 0x4
    float field_0x209C;              // offset 0x209C, size 0x4
    float field_0x20A0;              // offset 0x20A0, size 0x4
    float field_0x20A4;              // offset 0x20A4, size 0x4
    float field_0x20A8;              // offset 0x20A8, size 0x4
    float field_0x20AC;              // offset 0x20AC, size 0x4
    float field_0x20B0;              // offset 0x20B0, size 0x4
    float field_0x20B4;              // offset 0x20B4, size 0x4
    float field_0x20B8;              // offset 0x20B8, size 0x4
    float field_0x20BC;              // offset 0x20BC, size 0x4
    float field_0x20C0;              // offset 0x20C0, size 0x4
    float field_0x20C4;              // offset 0x20C4, size 0x4
    void* unkPtr_0x20C8;             // offset 0x20C8, size 0x4
    s32 field_0x20CC;                // offset 0x20CC, size 0x4
    bool flag_0x20D0;                // offset 0x20D0, size 0x1
    u8 obstacleHitFlags[0x30];       // offset 0x20D1, size 0x30
    u8 pad_0x2101[0x2938 - 0x2101];  // offset 0x2101, size 0x837
    PinStatus pinFlags;             // offset 0x2938: one bit per pin, 30 per word
    int field_0x294C;                // offset 0x294C, size 0x4
    u8 field_0x2950;                 // offset 0x2950, size 0x1
    u8 field_0x2951;                 // offset 0x2951, size 0x1
    u8 pad_0x2952[0x2];                // offset 0x2952, size 0x2
    nw4r::math::VEC3 field_0x2954[11]; // offset 0x2954: origins of the lane segments
    u8 field_0x29D8;                  // offset 0x29D8, size 0x1
    u8 pad_0x29D9[0x29DC - 0x29D9];  // offset 0x29D9, size 0x3
};

struct SomeUnkManager0 {
    // total size: 0x30
    void* vtable;       // offset 0x0, size 0x4
    void* unkPtr_0x4;   // offset 0x4, size 0x4
    void* unkPtr_0x8;   // offset 0x8, size 0x4
    void* unkPtr_0xC;   // offset 0xC, size 0x4
    void* unkPtr_0x10;  // offset 0x10, size 0x4
    void* arr[7];       // offset 0x14, size 0x1C
};

struct SubNpcLaneData {
    // total size: 0x5C
    u32 field_0x0;      // offset 0x0, size 0x4
    int counter_0x4;    // offset 0x4, size 0x4
    float field_0x8;    // offset 0x8, size 0x4
    u8 flag_0xC;        // offset 0xC, size 0x1
    u8 flag_0xD;        // offset 0xD, size 0x1
    u8 pad_0xE[0x2];     // offset 0xE, size 0x2
    float field_0x10;   // offset 0x10, size 0x4
    float field_0x14;   // offset 0x14, size 0x4
    float field_0x18;   // offset 0x18, size 0x4
    float field_0x1C;   // offset 0x1C, size 0x4
    nw4r::math::MTX34 mtx; // offset 0x20, size 0x30
    u8 pad_0x50[0x4];    // offset 0x50, size 0x4
    u8 flag_0x54;       // offset 0x54, size 0x1
    u8 flag_0x55;       // offset 0x55, size 0x1
    u8 flag_0x56;       // offset 0x56, size 0x1
    u8 flag_0x57;       // offset 0x57, size 0x1
    int field_0x58;     // offset 0x58, size 0x4
};

/**
 * @brief Animation state of one NPC of a lane: the animation index and its frame
 */
struct NpcAnmPair {
    // total size: 0xC
    u16 anmIdx[0x2]; // at 0x0
    f32 frame[0x2];  // at 0x4
};

struct NpcModelGroup {
    // total size: 0xB4
    void* vtable;          // offset 0x0, size 0x4
    u8 pad_00[0xA0];       // offset 0x4, size 0xA0
    RPGrpModel* mModelA4;  // offset 0xA4, size 0x4
    RPGrpModel* mModelA8;  // offset 0xA8, size 0x4
    RPGrpModel* mModelAC;  // offset 0xAC, size 0x4
    RPGrpModel* mModelB0;  // offset 0xB0, size 0x4
};

/**
 * @brief Lane data holder: the object at SceneObjectManager::pObjects[1]
 *
 * Its primary base is ISceneSubObject (vtable group 0x803CA538) and its second
 * base is IRPSysHostIOSocket at 0x4 (group 0x803CA55C), so its deleting
 * destructor destroys the socket first and then the debug stub.
 */
class NpcLaneDataHolder : public ISceneSubObject,
                          public IRPSysHostIOSocket {
public:
    virtual ~NpcLaneDataHolder(); // at 0x8

    // total size: 0x130
    u32 field_0x08;              // offset 0x8, size 0x4
    nw4r::math::VEC3 vec_0x0C;   // offset 0xC, size 0xC
    float field_0x18;            // offset 0x18, size 0x4
    float field_0x1C;            // offset 0x1C, size 0x4
    float field_0x20;            // offset 0x20, size 0x4
    float field_0x24;            // offset 0x24, size 0x4
    float field_0x28;            // offset 0x28, size 0x4
    float field_0x2C;            // offset 0x2C, size 0x4
    SubNpcLaneData subData;     // offset 0x30, size 0x5C
    //! [0] and [1] of one lane's bowler
    RPSysKokeshi* mpKokeshi[4][2]; // offset 0x8C, size 0x20
    NpcAnmPair anmPairs[2];     // offset 0xAC, size 0x18
    f32 blendTimer[0x2];        // offset 0xC4, size 0x8
    float field_0xCC;            // offset 0xCC, size 0x4
    float field_0xD0;            // offset 0xD0, size 0x4
    u16 field_0xD4;              // offset 0xD4, size 0x2
    u16 field_0xD6;              // offset 0xD6, size 0x2
    u16 field_0xD8;              // offset 0xD8, size 0x2
    u8 pad_0xDA[0x2];            // offset 0xDA, size 0x2
    nw4r::math::VEC3 vec_0xDC;   // offset 0xDC, size 0xC
    float field_0xE8;            // offset 0xE8, size 0x4
    float field_0xEC;            // offset 0xEC, size 0x4
    u8 flags[0x4];               // offset 0xF0, size 0x4
    RPBowBallSndObject* unkPtr_0xF4; // offset 0xF4, size 0x4
    f32 soundFrame[0x4];        // offset 0xF8, size 0x10
    f32 soundVolume[0x4];       // offset 0x108, size 0x10
    RPGrpModel* unkModel_0x118;  // offset 0x118, size 0x4
    float field_0x11C;           // offset 0x11C, size 0x4
    Unk801FE230Expression* mpExpressions[0x4]; // offset 0x120, size 0x10
};

class RPBowTrajectoryGuide : public RP_DEBUG_STUB_1 {
public:
    // total size: 0x6C
    virtual ~RPBowTrajectoryGuide();  // offset 0x0, size 0x4
    RPGrpModel* mpMainModel;          // offset 0x4, size 0x4
    RPGrpModel* mpUnkModel;           // offset 0x8, size 0x4
    RPGrpModel* mpDotModels[16];      // offset 0xC, size 0x40
    u32 mActiveModelIndex;            // offset 0x4C, size 0x4
    u8 mIsVisible;                    // offset 0x50, size 0x1
    u8 pad51[3];                      // offset 0x51, size 0x3
    f32 mStartX;                      // offset 0x54, size 0x4
    f32 mAngle;                       // offset 0x58, size 0x4
    u8 unk_0x5C;                      // offset 0x5C, size 0x1
    u8 pad_0x5D[0x60 - 0x5D];         // offset 0x5D, size 0x3
    u32 unk_0x60;                     // offset 0x60, size 0x4
    f32 mLimitCenter;                 // offset 0x64, size 0x4
    f32 mLimitWidth;                  // offset 0x68, size 0x4

    void SetMainModels(RPGrpModel* pMainModel, RPGrpModel* pUnkModel);
    void SetDotModel(u32 index, RPGrpModel* pDotModel);

    //! Where the dots start, which way they run and how far they may stray
    void SetGuide(f32 startX, f32 angle, u32 modelIndex, u8 arg, f32 limitCenter,
                  f32 limitWidth) { // fabricated
        mStartX = startX;
        mAngle = angle;
        mActiveModelIndex = modelIndex;
        unk_0x5C = arg;
        mLimitCenter = limitCenter;
        mLimitWidth = limitWidth;
    }

    void Initialize();
    void Reset();
    void Draw();
};

struct NpcIdleStateSub {
    // total size: 0x3C
    int idleState;           // offset 0x0, size 0x4
    int frameCounter;        // offset 0x4, size 0x4
    int unk_0x8;             // offset 0x8, size 0x4
    float targetRotation;    // offset 0xC, size 0x4
    float rotationSpeed;     // offset 0x10, size 0x4
    nw4r::math::VEC3 pos;    // offset 0x14, size 0xC
    s32 bouncesRemaining;    // offset 0x20, size 0x4
    float bounceVelocity;    // offset 0x24, size 0x4
    s32 unk_countdown_0x28;  // offset 0x28, size 0x4
    u8 field_0x2C;           // offset 0x2C, size 0x1
    u8 pad_0x2D[3];          // offset 0x2D, size 0x3
    float field_0x30;        // offset 0x30, size 0x4
    float field_0x34;        // offset 0x34, size 0x4
    u8 field_0x38;           // offset 0x38, size 0x1
    u8 pad_0x39[3];          // offset 0x39, size 0x3
};

class NpcIdleState : public IRPSysHostIOSocket {
public:
    // total size: 0x48
    int unk_0x04;         // offset 0x4, size 0x4
    int unk_0x08;         // offset 0x8, size 0x4
    NpcIdleStateSub sub;  // offset 0xC, size 0x3C
};

enum NpcStates {
    NPC_STATE_IDLE = 0,                   // Idle state
    NPC_STATE_WALK_TO_APPROACH_AREA = 1,  // Walking to approach area
    NPC_STATE_UNUSED_2 = 2,               // Unused
    NPC_STATE_BOWL = 3,                   // Bowling action
    NPC_STATE_WALK_TO_BALL_RETURN = 4,    // Walking to ball return
    NPC_STATE_WALK_BACK_TO_SEAT = 5,      // Walking back to seat
};

class NpcMovementState : public IRPSysHostIOSocket {
public:
    // total size: 0x1C
    virtual ~NpcMovementState();  // at 0x8

    s32 laneIdx;                      // offset 0x4, size 0x4
    s32 npcIdx;                       // offset 0x8, size 0x4
    u8 isMovementComplete;            // offset 0xC, size 0x1
    u8 pad0D[3];                      // offset 0xD, size 0x3
    nw4r::math::VEC3 returnStartPos;  // offset 0x10, size 0xC
};

/**
 * @brief Unnamed base level between the Bowling NPC classes and RP_DEBUG_STUB_1
 *
 * The deleting destructors of NpcContext (0x8033457C), RPBowPlayerLaneNpc
 * (0x803474F4) and RPBowBackgroundNpcManager (0x8034E8EC) test `this` before
 * they destroy the RP_DEBUG_STUB_1 base, and MWCC only emits that test when a
 * base with an inlined destructor sits between the class and RP_DEBUG_STUB_1.
 * The binary has no symbol or vtable for it (an abstract base would emit
 * neither), so the name is a placeholder (R7).
 * // fabricated
 */
class NpcContextBase : public RP_DEBUG_STUB_1 {
public:
    virtual ~NpcContextBase() {}  // at 0x8
};

struct NpcContext : public NpcContextBase {
    // total size: 0xA8
    virtual ~NpcContext();            // at 0x8

    RPSysKokeshi* mpKokeshi[2];       // offset 0x4, size 0x8
    RPGrpModel* field_0xC;            // offset 0xC, size 0x4
    nw4r::math::VEC3 pos_0x10;        // offset 0x10, size 0xC
    nw4r::math::VEC3 rot_0x1C;        // offset 0x1C, size 0xC
    float field_0x28;                 // offset 0x28, size 0x4
    u8 pad_0x2C[0x4];                 // offset 0x2C, size 0x4
    NpcStates npcState;               // offset 0x30, size 0x4
    int stateFrameCounter;            // offset 0x34, size 0x4
    u8 triggerThrow;                  // offset 0x38, size 0x1
    u8 triggerTransition;             // offset 0x39, size 0x1
    u8 pad_0x3A[0x2];                 // offset 0x3A, size 0x2
    s32 field_0x3A;                   // offset 0x3C, size 0x4
    float targetZPos;                 // offset 0x40, size 0x4
    u8 field_0x44;                    // offset 0x44, size 0x1
    u8 pad_0x45[3];                   // offset 0x45, size 0x3
    NpcMovementState* movementState;  // offset 0x48, size 0x4
    int field_0x4C;                   // offset 0x4C, size 0x4, 0 = Walk to approach area, 1 = Idle at approach area, 2 = Bowl, 3 = Watch ball, 4 = Turn around, 5 = Walk to ball return or seat from approach area, 6 = Idle, 7 = Walk to ball return from seat
    u8 isHoldingBall;                 // offset 0x50, size 0x1
    u8 flag_51;                       // offset 0x51, size 0x1
    u8 flag_52;                       // offset 0x52, size 0x1
    u8 flag_53;                       // offset 0x53, size 0x1
    int laneIdx;                      // offset 0x54, size 0x4
    int npcIdx;                       // offset 0x58, size 0x4
    NpcIdleState subStruct;           // offset 0x5C, size 0x48
    u8 flag_A4;                       // offset 0xA4, size 0x1
    u8 flag_A5;                       // offset 0xA5, size 0x1
    u8 pad_0xA6[0x2];                 // offset 0xA6, size 0x2
};

class RPBowPlayerLaneNpc : public ISceneSubObject,
                           public IRPSysHostIOSocket {
public:
    // total size: 0x78
    virtual ~RPBowPlayerLaneNpc();  // at 0x8

    //! ISceneSubObject overrides
    virtual void VF_0x0C();            // at 0xC
    virtual void VF_0x10(void* pArg);  // at 0x10
    virtual void VF_0x14();            // at 0x14

    RPSysKokeshi* mKokeshis[2];     // offset 0x8, size 0x8
    u32 index;                      // offset 0x10, size 0x4
    nw4r::math::VEC3 pos;           // offset 0x14, size 0xC
    nw4r::math::VEC3 rot;           // offset 0x20, size 0xC
    u8 isVisible;                   // offset 0x2C, size 0x1
    u8 pad_0x2D[0x3];               // offset 0x2D, size 0x3
    NpcIdleState npcIdleState;      // offset 0x30, size 0x48

    void Init(RPSysKokeshi* kokeshi1, RPSysKokeshi* kokeshi2, int index);
    void HideActiveBowler();
};

struct BallReturnBall {
    // total size: 0x28
    nw4r::math::VEC3 mPos;        // offset 0x0, size 0xC
    nw4r::math::VEC3 unkVec_0xC;  // offset 0xC, size 0xC
    float mSpeed;                 // offset 0x18, size 0x4
    float mAngle;                 // offset 0x1C, size 0x4
    float mRepulsionForce;        // offset 0x20, size 0x4
    bool mClaimedByNPC;           // offset 0x24, size 0x1
    bool mIsOnRack;               // offset 0x25, size 0x1
    char pad_0x26[0x2];           // offset 0x26, size 0x2
};

class RPBowBallReturnRack {
public:
    // total size: 0xDC
    RPGrpModelPair mModels[4];    // offset 0x0, size 0x20
    void* unkPtr_0x20;            // offset 0x20, size 0x4
    void* unkPtr_0x24;            // offset 0x24, size 0x4
    s32 mSlotIndices[4];          // offset 0x28, size 0x10
    int mRackIndex;               // offset 0x38, size 0x4
    BallReturnBall mBalls[4];     // offset 0x3C, size 0xA0 (Order: Blue, Red, Green, Yellow)

    void InitBallReturnRack(s32 index);
    void InitBallSlotResources(s32 index, RPGrpModel* realModel, RPGrpModel* reflectionModel, s32 slotIndex);
    void ResetRackBallStates();
    int SelectBallForNPC();
    void RemoveBallFromRack(s32 index);
    u8 IsBallOnRack(s32 index);
    void SpawnBallOnRack(s32 index);
    void ReleaseBallFromNPC(s32 index);
    s32 GetBallSlotIndex(s32 index);
    void UpdateBallReturnRack(s32 index);
};

struct BackgroundNpcMovement {
    // total size: 0x30
    nw4r::math::VEC3 position;  // offset 0x0, size 0xC
    nw4r::math::VEC3 rotation;  // offset 0xC, size 0xC
    nw4r::math::VEC3 velocity;  // offset 0x18, size 0xC
    int behaviorState;          // offset 0x24, size 0x4
    int stateTimer;             // offset 0x28, size 0x4
    int animationState;         // offset 0x2C, size 0x4
};

class RPBowBackgroundNpcManager : public NpcContextBase,
                                   public IRPSysHostIOSocket {
public:
    // total size: 0x9C
    virtual ~RPBowBackgroundNpcManager();  // offset 0x0, size 0x4
    BackgroundNpcMovement mMovement;       // offset 0x8, size 0x30
    NpcModelGroup* mModelGroups[2][2];     // offset 0x38, size 0x10
    int mConfigIndex;                      // offset 0x48, size 0x4
    NpcIdleState mIdleState;               // offset 0x4C, size 0x48
    bool unk_0x94;                         // offset 0x94, size 0x1
    u8 pad_0x95[3];                        // offset 0x95, size 0x3
    s32 mModelGroupSet;                    // offset 0x98, size 0x4

    void fn_8034E96C();
    void InitializeConfig(int index);
    void SetModelGroups(int managerIndex, NpcModelGroup* modelGroup0, NpcModelGroup* modelGroup1);
    void fn_8034E83C();
    void Reset();
    void UpdateMovement(nw4r::math::VEC3* outPosition, bool* outStateFlag);
    void Render();
    void fn_8034DD14();
    void fn_8034DD0C();
    void fn_8034DD08();
};

/**
 * @brief View of the state sub-object at SceneEntities::unkPtr_0x04
 * // fabricated
 */
struct UnkBowSceneState {
    char unk_00[0x44];  // at 0x0
    s32 field_0x44;     // at 0x44
    s32 field_0x48;     // at 0x48
    f32 field_0x4C;     // at 0x4C
};

struct SceneEntities {
    // total size: 0x1E0
    UnkBowSceneState* unkPtr_0x04;                 // offset 0x0, size 0x4
    NpcLaneDataHolder* npcLaneData;                // offset 0x4, size 0x4
    RPBowTrajectoryGuide* trajectoryGuide;         // offset 0x8, size 0x4
    Unk803CA7C0* unkPtr_0x10;                      // offset 0xC, size 0x4
    //! Walked by fn_8031663C when field_0x1F1 is set (absolute 0x14)
    void* unkPtrs_0x14[7];                         // offset 0x10, size 0x1C
    RPBowActiveBall* balls[7];                     // offset 0x2C, size 0x1C
    NpcContext* npcs[18];                          // offset 0x48, size 0x48
    RPBowPlayerLaneNpc* playerLaneNpcs[4];         // offset 0x90, size 0x10
    PinSetter* setters[7];                         // offset 0xA0, size 0x1C
    void* unkPtrs2[64];                            // offset 0xBC, size 0x100
    RPBowBallReturnRack* ballReturns[4];           // offset 0x1BC, size 0x10
    RPBowBackgroundNpcManager* BackgroundNpcs[4];  // offset 0x1CC, size 0x10
    void* unkPtr_0x1E0;                            // offset 0x1DC, size 0x4
};

struct SceneObjectManager {
    // total size: 0x218
    void* vtable;            // offset 0x0, size 0x4
    SceneEntities entities;  // offset 0x4, size 0x1E0
    u8 field_0x1E4;          // offset 0x1E4, size 0x1
    u8 field_0x1E5;          // offset 0x1E5, size 0x1
    u8 field_0x1E6;          // offset 0x1E6, size 0x1
    u8 field_0x1E7;          // offset 0x1E7, size 0x1
    u8 field_0x1E8;          // offset 0x1E8, size 0x1
    u8 field_0x1E9;          // offset 0x1E9, size 0x1
    u8 field_0x1EA;          // offset 0x1EA, size 0x1
    u8 field_0x1EB;          // offset 0x1EB, size 0x1
    void* unkPtr_0x1EC;      // offset 0x1EC, size 0x4
    u8 isComplete;           // offset 0x1F0, size 0x1
    u8 field_0x1F1;          // offset 0x1F1, size 0x1
    u8 field_0x1F2;          // offset 0x1F2, size 0x1
    u8 field_0x1F3;          // offset 0x1F3, size 0x1
    u8 field_0x1F4;          // offset 0x1F4, size 0x1
    u8 pad_0x1F5[0x3];       // offset 0x1F5, size 0x3
    void* unkPtr_0x1F8;      // offset 0x1F8, size 0x4
    void* unkPtr_0x1FC;      // offset 0x1FC, size 0x4
    void* unkPtr_0x200;      // offset 0x200, size 0x4
    u8 field_0x204;          // offset 0x204, size 0x1
    u8 pad_0x205[0x3];       // offset 0x205, size 0x3
    void* obj208Data;        // offset 0x208, size 0x4
    void* field_0x20C;       // offset 0x20C, size 0x4
    float field_0x210;       // offset 0x210, size 0x4
    float field_0x214;       // offset 0x214, size 0x4
};

class RPBowGlobalLaneManager {
public:
    // total size: 0x24
    u8 pad_00[0x04];         // offset 0x0, size 0x4
    LaneContext* pLanes[7];  // offset 0x4, size 0x1C
    u8 isInitialized;        // offset 0x20, size 0x1
    u8 field_0x21;           // offset 0x21, size 0x1
    u8 pad_22[0x2];          // offset 0x22, size 0x2

    void InitializeBallManagerLanes();
    void SetupBallManagerLaneObjects(void* arg1, void* arg2);
    void ResetLanePinsAndAnimations();
    void SetLaneUnknownState(int value);
    void UpdateBallsPhysics();
    void TickNpcLanes();
    void UpdateLaneItems(int val, void* obj, SomeUnkManager0* someMgr, bool isPlayerTurn);
    void UpdateBallsMdl(SceneObjectManager* vballmgr);
};

class RPBowNpcManager: public IRPSysHostIOSocket {
public:
    // Total Size 0x58. See fn_80332B34
    // vtable                           // offset 0x0, size 0x4
    u32 pad_0x04;                       // offset 0x4, size 0x4
    int mStateId;                       // offset 0x8, size 0x4, 0 = Idle, 1 = Walk to approach area, 2 = Idle at approach area, 3 = Bowl, 4 = Watch ball, 5 = Walk to ball return or seat.
    int mStateTimer;                    // offset 0xC, size 0x4
    bool mHasReleasedBall;              // offset 0x10, size 0x1, Set to 1 the moment the first ball is thrown during a turn.
    bool mIsSecondThrow;                // offset 0x11, size 0x1, Set to 1 the moment the NPC walks up to the approach area on the second turn.
    bool mShouldReturnToSeat;           // offset 0x12, size 0x1, Set to 1 after the pins are knocked down and the NPC turns to walk back to their seat.
    u8 field_0x13;                      // offset 0x13, size 0x1
    LaneContext* mpLaneContext;         // offset 0x14, size 0x4
    NpcContext* mpNpcs[3];              // offset 0x18, size 0xC
    NpcContext* mpCurrentNpc;           // offset 0x24, size 0x4
    int mLaneIdx;                       // offset 0x28, size 0x4
    int mCurrentNpcIdx;                 // offset 0x2C, size 0x4
    PinStatus mPinStatus;               // offset 0x30, size 0x14
    RPBowBallSndObject* mpSoundAudioMgr; // offset 0x44, size 0x4
    bool mHasPlayedGutterSfx;           // offset 0x48, size 0x1
    u8 mDisableResultSfx;               // offset 0x49, size 0x1
    u8 field_0x4A;                      // offset 0x4A, size 0x1
    u8 field_0x4B;                      // offset 0x4B, size 0x1
    RPBowBallReturnRack* mpReturnRack;  // offset 0x4C, size 0x4
    s32 mActiveSubObjIdx;               // offset 0x50, size 0x4
    RPBowActiveBall* mpActiveBall;      // offset 0x54, size 0x4

    void InitAudioActors(int laneIdx);
    void Setup(LaneContext* pLaneContext, NpcContext* pNpc0, NpcContext* pNpc1, NpcContext* pNpc2, int laneIdx, RPBowBallReturnRack* pReturnRack, void* pAudioStruct);
    int IsLaneIdle();
    void SetStateFlag(u8 flag);
    void ActivateNpcTurn();
    void Update();
    void DebugPrintNpcState();

    inline RPBowNpcManager() {
        mPinStatus.pinBits[3] = -1;
        mPinStatus.pinBits[2] = -1;
        mPinStatus.pinBits[1] = -1;
        mPinStatus.pinBits[0] = -1;
        mPinStatus.pinCount = 10;
    }

    nw4r::math::MTX34 GetPinWorldMatrix(int pinIndex) {
        if (pinIndex >= mpLaneContext->pinCount) {
            nw4r::math::MTX34 matrix;
            nw4r::math::MTX34Identity(&matrix);
            return matrix;
        } else {
            PinPhysicsBody* pinData = mpLaneContext->pPinManager->pPinBodies[pinIndex];
            return nw4r::math::MTX34(
                pinData->basisX.x, pinData->basisY.x, pinData->basisZ.x, pinData->position.x,
                pinData->basisX.y, pinData->basisY.y, pinData->basisZ.y, pinData->position.y,
                pinData->basisX.z, pinData->basisY.z, pinData->basisZ.z, pinData->position.z
            );
        }
    }
};

class RPBowManagerContext {
public:
    // total size: 0x34
    void* vtable;                    // offset 0x0, size 0x4
    RPBowNpcManager* mpManagers[6];  // offset 0x4, size 0x18
    int field_0x1C;                  // offset 0x1C, size 0x4
    u8 mIsEnabled;                   // offset 0x20, size 0x1
    u8 pad_0x24[7];                  // offset 0x21, size 0x7
    int field_0x28;                  // offset 0x28, size 0x4
    void* field_0x2C;                // offset 0x2C, size 0x4
    void* field_0x30;                // offset 0x30, size 0x4

    void Initialize();
    void LinkNpcLanes(RPBowGlobalLaneManager* laneManager, SceneObjectManager* sceneObjectManager);
    void SetNpcStateFlags(u8 flag);
    void UpdateNpcs();
    void DebugPrintStates();
};


/**
 * @brief Saved state copied by fn_803305D8
 */
struct Unk8032EA58State {
    bool mFlags[0x28]; // offset 0x00, size 0x28
    u32 field_28;    // offset 0x28, size 0x4
    u8 field_2C[0x4]; // offset 0x2C, size 0x4
    u32 field_30;    // offset 0x30, size 0x4
};

/**
 * @brief Flat view of the saved-state region of Unk8032EA58
 */
struct Unk8032EA58SavedView {
    void* pUnk_0x34;   // offset 0x34, size 0x4
    u8 field_0x38;     // offset 0x38, size 0x1
    u8 pad_39[0x3];    // offset 0x39, size 0x3
    s32 field_0x3C;    // offset 0x3C, size 0x4
    s32 field_0x40;    // offset 0x40, size 0x4
    u8 unk44[0x8];     // offset 0x44, size 0x8
    u8 field_0x4C;     // offset 0x4C, size 0x1
    u8 unk4D[0x3];     // offset 0x4D, size 0x3
    void* pUnk_0x50;   // offset 0x50, size 0x4
    u8 field_0x54;     // offset 0x54, size 0x1
    u8 field_0x55;     // offset 0x55, size 0x1
    u8 field_0x56;     // offset 0x56, size 0x1
    u8 field_0x57;     // offset 0x57, size 0x1
    f32 field_0x58;    // offset 0x58, size 0x4
    f32 field_0x5C;    // offset 0x5C, size 0x4
    s32 field_0x60;    // offset 0x60, size 0x4
    u8 unk64[0x4];     // offset 0x64, size 0x4
};

/**
 * @brief Flat view of the current-state region of Unk8032EA58
 */
struct Unk8032EA58CurrentView {
    u8 pad_00[0x4];                                // offset 0x0, size 0x4
    union {
        void* pUnk_0x04;              // offset 0x4, size 0x4
        Unk8032EA58* pSceneState;     // at 0x4
    };
    void* pUnk_0x08;                               // offset 0x8, size 0x4
    void* pUnk_0x0C;                               // offset 0xC, size 0x4
    void* pUnk_0x10;                               // offset 0x10, size 0x4
    union {
        void* pUnk_0x14;              // offset 0x14, size 0x4
        Unk803CA274* pLaneState;      // at 0x14
    };
    void* pUnk_0x18;                               // offset 0x18, size 0x4
    Bowling::RPBowGlobalLaneManager* pLaneManager; // offset 0x1C, size 0x4
    void* pUnk_0x20;                               // offset 0x20, size 0x4
    Bowling::RPBowManagerContext* pContext;        // offset 0x24, size 0x4
    void* pUnk_0x28;                               // offset 0x28, size 0x4
    void* pUnk_0x2C;                               // offset 0x2C, size 0x4
    union {
        u32 field_0x30;         // offset 0x30, size 0x4
        RPBowSoundActor* pSoundActor; // at 0x30
    };
};

/**
 * @brief Object operated on by this unit
 */
struct Unk8032EA58 {
    // total size: 0x84
    union {
        Unk8032EA58State field_0x00;       // offset 0x0, size 0x34
        Unk8032EA58CurrentView view_0x00;  // offset 0x0, size 0x34
    };
    union {
        Unk8032EA58State field_0x34;       // offset 0x34, size 0x34
        Unk8032EA58SavedView view_0x34;    // offset 0x34, size 0x34
    };
    union {
        u32 field_0x68;                // offset 0x68, size 0x4
        Unk803CA274* pLaneTable_0x68;  // at 0x68
    };
    union {
        u32 field_0x6C;                // offset 0x6C, size 0x4
        Unk803CA200* pPinTable_0x6C;   // at 0x6C
    };
    union {
        u32 field_0x70;                            // offset 0x70, size 0x4
        u8* pUnk_0x70;                             // at 0x70
        struct {
            u8 unk70;                             // offset 0x70, size 0x1
            u8 field_0x71;                        // offset 0x71, size 0x1
            u8 field_0x72;                        // offset 0x72, size 0x1
            u8 unk73;                             // offset 0x73, size 0x1
        } bytes_0x70;
    };
    union {
        u32 field_0x74;                // offset 0x74, size 0x4
        Unk803CA274* pLaneTable_0x74;  // at 0x74
    };
    u32 field_0x78;                                // offset 0x78, size 0x4
    u32 field_0x7C;                               // offset 0x7C, size 0x4
    u32 field_0x80;                                // offset 0x80, size 0x4

    //! Writes a flag byte and clears the done flag at 0x22
    void SetFlag(s32 flag, bool value) { // fabricated
        field_0x00.mFlags[flag] = value;
        field_0x00.mFlags[0x22] = 0;
    }

    //! Writes the two bytes at 0x21 and 0x25 and clears the done flag once
    void SetAimFlags(bool show, bool arg) { // fabricated
        field_0x00.mFlags[0x21] = show;
        field_0x00.mFlags[0x25] = arg;
        field_0x00.mFlags[0x22] = 0;
    }
};

class RPBowMotionBlur : public RP_DEBUG_STUB_1 {
public:
    // total size: 0xB4
    virtual ~RPBowMotionBlur();     // offset 0x0, size 0x4
    RPGrpModelPair models[3];       // offset 0x4, size 0x18
    nw4r::math::MTX34 blurMtxs[3];  // offset 0x1C, size 0x90
    bool isActive;                  // offset 0xAC, size 0x1
    u8 pad1[3];                     // offset 0xAD, size 0x3
    f32 speed;                      // offset 0xB0, size 0x4

    void SetBlurModels(RPGrpModel* pReal1, RPGrpModel* pReal2, RPGrpModel* pReal3, RPGrpModel* pRefl1, RPGrpModel* pRefl2, RPGrpModel* pRefl3);
    void DeactivateBlur();
    void UpdateBlurTransform(const nw4r::math::MTX34* pBaseMtx, f32 speed);
    void DrawBlur(void* pCullingCtx);
};

// Global Data:

struct BallReturnRackConstants {
    // total size: 0x3C
    nw4r::math::VEC3 mPositionOffsets[4];  // offset 0x0, size 0x30
    float mHeightLimit;                    // offset 0x30, size 0x4
    float mRepulsionThreshold;             // offset 0x34, size 0x4
    float mGravity;                        // offset 0x38, size 0x4
};

struct BowlingPhysicsData {
    // total size: 0x2D0
    u8 flag_00;          // offset 0x0, size 0x1
    u8 flag_01;          // offset 0x1, size 0x1
    u8 flag_02;          // offset 0x2, size 0x1
    u8 flag_03;          // offset 0x3, size 0x1
    u8 flag_04;          // offset 0x4, size 0x1
    u8 flag_05;          // offset 0x5, size 0x1
    u8 flag_06;          // offset 0x6, size 0x1
    f32 field_08;        // offset 0x8, size 0x4
    f32 field_0C;        // offset 0xC, size 0x4
    f32 field_10;        // offset 0x10, size 0x4
    f32 field_14;        // offset 0x14, size 0x4
    f32 field_18;        // offset 0x18, size 0x4
    f32 field_1C;        // offset 0x1C, size 0x4
    f32 field_20;        // offset 0x20, size 0x4
    f32 field_24;        // offset 0x24, size 0x4
    f32 field_28;        // offset 0x28, size 0x4
    f32 field_2C;        // offset 0x2C, size 0x4
    f32 field_30;        // offset 0x30, size 0x4
    f32 field_34;        // offset 0x34, size 0x4
    f32 field_38;        // offset 0x38, size 0x4
    f32 field_3C;        // offset 0x3C, size 0x4
    f32 field_40;        // offset 0x40, size 0x4
    f32 field_44;        // offset 0x44, size 0x4
    f32 field_48;        // offset 0x48, size 0x4
    f32 field_4C;        // offset 0x4C, size 0x4
    f32 field_50;        // offset 0x50, size 0x4
    f32 field_54;        // offset 0x54, size 0x4
    f32 field_58;        // offset 0x58, size 0x4
    f32 field_5C;        // offset 0x5C, size 0x4
    f32 field_60;        // offset 0x60, size 0x4
    f32 field_64;        // offset 0x64, size 0x4
    f32 field_68;        // offset 0x68, size 0x4
    f32 field_6C;        // offset 0x6C, size 0x4
    f32 field_70;        // offset 0x70, size 0x4
    f32 field_74;        // offset 0x74, size 0x4
    f32 field_78;        // offset 0x78, size 0x4
    f32 field_7C;        // offset 0x7C, size 0x4
    f32 field_80;        // offset 0x80, size 0x4
    f32 field_84;        // offset 0x84, size 0x4
    f32 field_88;        // offset 0x88, size 0x4
    f32 field_8C;        // offset 0x8C, size 0x4
    f32 field_90;        // offset 0x90, size 0x4
    f32 field_94;        // offset 0x94, size 0x4
    f32 field_98;        // offset 0x98, size 0x4
    f32 field_9C;        // offset 0x9C, size 0x4
    f32 field_A0;        // offset 0xA0, size 0x4
    f32 field_A4;        // offset 0xA4, size 0x4
    f32 field_A8;        // offset 0xA8, size 0x4
    f32 field_AC;        // offset 0xAC, size 0x4
    f32 field_B0;        // offset 0xB0, size 0x4
    f32 field_B4;        // offset 0xB4, size 0x4
    f32 field_B8;        // offset 0xB8, size 0x4
    f32 field_BC;        // offset 0xBC, size 0x4
    f32 field_C0;        // offset 0xC0, size 0x4
    f32 field_C4;        // offset 0xC4, size 0x4
    f32 field_C8;        // offset 0xC8, size 0x4
    f32 field_CC;        // offset 0xCC, size 0x4
    f32 field_D0;        // offset 0xD0, size 0x4
    f32 field_D4;        // offset 0xD4, size 0x4
    f32 field_D8;        // offset 0xD8, size 0x4
    f32 field_DC;        // offset 0xDC, size 0x4
    f32 field_E0;        // offset 0xE0, size 0x4
    f32 field_E4;        // offset 0xE4, size 0x4
    f32 field_E8;        // offset 0xE8, size 0x4
    f32 field_EC;        // offset 0xEC, size 0x4
    f32 field_F0;        // offset 0xF0, size 0x4
    f32 field_F4;        // offset 0xF4, size 0x4
    f32 field_F8;        // offset 0xF8, size 0x4
    f32 field_FC;        // offset 0xFC, size 0x4
    f32 field_100;       // offset 0x100, size 0x4
    f32 field_104;       // offset 0x104, size 0x4
    f32 field_108;       // offset 0x108, size 0x4
    f32 field_10C;       // offset 0x10C, size 0x4
    f32 field_110;       // offset 0x110, size 0x4
    f32 field_114;       // offset 0x114, size 0x4
    f32 field_118;       // offset 0x118, size 0x4
    f32 field_11C;       // offset 0x11C, size 0x4
    f32 field_120;       // offset 0x120, size 0x4
    f32 field_124;       // offset 0x124, size 0x4
    f32 field_128;       // offset 0x128, size 0x4
    f32 field_12C;       // offset 0x12C, size 0x4
    f32 field_130;       // offset 0x130, size 0x4
    f32 field_134;       // offset 0x134, size 0x4
    int field_138;       // offset 0x138, size 0x4
    f32 field_13C;       // offset 0x13C, size 0x4
    f32 field_140;       // offset 0x140, size 0x4
    f32 field_144;       // offset 0x144, size 0x4
    f32 field_148;       // offset 0x148, size 0x4
    f32 field_14C;       // offset 0x14C, size 0x4
    f32 field_150;       // offset 0x150, size 0x4
    f32 field_154;       // offset 0x154, size 0x4
    union {
        struct {
            f32 field_158; // offset 0x158, size 0x4
            f32 field_15C; // offset 0x15C, size 0x4
        };
        f32 field_158_table[2]; // fabricated: array view; offset 0x158, size 0x8
    };
    union {
        struct {
            f32 field_160; // offset 0x160, size 0x4
            f32 field_164; // offset 0x164, size 0x4
            f32 field_168; // offset 0x168, size 0x4
            f32 field_16C; // offset 0x16C, size 0x4
            f32 field_170; // offset 0x170, size 0x4
            f32 field_174; // offset 0x174, size 0x4
            f32 field_178; // offset 0x178, size 0x4
            f32 field_17C; // offset 0x17C, size 0x4
            f32 field_180; // offset 0x180, size 0x4
        };
        f32 field_160_table[9]; // fabricated: array view; offset 0x160, size 0x24
    };
    union {
        struct {
            f32 field_184; // offset 0x184, size 0x4
            f32 field_188; // offset 0x188, size 0x4
            f32 field_18C; // offset 0x18C, size 0x4
            f32 field_190; // offset 0x190, size 0x4
            f32 field_194; // offset 0x194, size 0x4
            f32 field_198; // offset 0x198, size 0x4
            f32 field_19C; // offset 0x19C, size 0x4
            f32 field_1A0; // offset 0x1A0, size 0x4
        };
        f32 field_184_table[8]; // fabricated: array view; offset 0x184, size 0x20
    };
    union {
        struct {
            f32 field_1A4; // offset 0x1A4, size 0x4
            f32 field_1A8; // offset 0x1A8, size 0x4
            f32 field_1AC; // offset 0x1AC, size 0x4
            f32 field_1B0; // offset 0x1B0, size 0x4
            f32 field_1B4; // offset 0x1B4, size 0x4
            f32 field_1B8; // offset 0x1B8, size 0x4
            f32 field_1BC; // offset 0x1BC, size 0x4
            f32 field_1C0; // offset 0x1C0, size 0x4
        };
        f32 field_1A4_table[8]; // fabricated: array view; offset 0x1A4, size 0x20
    };
    union {
        struct {
            f32 field_1C4; // offset 0x1C4, size 0x4
            f32 field_1C8; // offset 0x1C8, size 0x4
            f32 field_1CC; // offset 0x1CC, size 0x4
            f32 field_1D0; // offset 0x1D0, size 0x4
            f32 field_1D4; // offset 0x1D4, size 0x4
            f32 field_1D8; // offset 0x1D8, size 0x4
            f32 field_1DC; // offset 0x1DC, size 0x4
            f32 field_1E0; // offset 0x1E0, size 0x4
        };
        f32 field_1C4_table[8]; // fabricated: array view; offset 0x1C4, size 0x20
    };
    // Also indexed per pin slice by fn_8033F0DC
    union {
        struct {
            f32 field_1E4;   // offset 0x1E4, size 0x4
            f32 field_1E8;   // offset 0x1E8, size 0x4
            f32 field_1EC;   // offset 0x1EC, size 0x4
            f32 field_1F0;   // offset 0x1F0, size 0x4
            f32 field_1F4;   // offset 0x1F4, size 0x4
            f32 field_1F8;   // offset 0x1F8, size 0x4
            f32 field_1FC;   // offset 0x1FC, size 0x4
            f32 field_200;   // offset 0x200, size 0x4
        };
        f32 sliceFriction[8];  // offset 0x1E4, size 0x20
    };
    f32 field_204;       // offset 0x204, size 0x4
    f32 field_208;       // offset 0x208, size 0x4
    f32 field_20C;       // offset 0x20C, size 0x4
    f32 field_210;       // offset 0x210, size 0x4
    f32 field_214;       // offset 0x214, size 0x4
    f32 field_218;       // offset 0x218, size 0x4
    f32 field_21C;       // offset 0x21C, size 0x4
    f32 field_220;       // offset 0x220, size 0x4
    f32 field_224;       // offset 0x224, size 0x4
    f32 field_228;       // offset 0x228, size 0x4
    f32 field_22C;       // offset 0x22C, size 0x4
    f32 field_230;       // offset 0x230, size 0x4
    f32 field_234;       // offset 0x234, size 0x4
    f32 field_238;       // offset 0x238, size 0x4
    f32 field_23C;       // offset 0x23C, size 0x4
    int field_240;       // offset 0x240, size 0x4
    u8 field_244;        // offset 0x244, size 0x1
    u8 field_245;        // offset 0x245, size 0x1
    u8 field_246;        // offset 0x246, size 0x1
    u8 field_247;        // offset 0x247, size 0x1
    f32 field_248;       // offset 0x248, size 0x4
    f32 field_24C;       // offset 0x24C, size 0x4
    f32 field_250;       // offset 0x250, size 0x4
    f32 field_254;       // offset 0x254, size 0x4
    f32 field_258;       // offset 0x258, size 0x4
    f32 field_25C;       // offset 0x25C, size 0x4
    f32 field_260;       // offset 0x260, size 0x4
    f32 field_264;       // offset 0x264, size 0x4
    f32 field_268;       // offset 0x268, size 0x4
    f32 field_26C[10];   // offset 0x26C, size 0x28
    f32 field_294[10];   // offset 0x294, size 0x28
    f32 field_2BC;       // offset 0x2BC, size 0x4
    f32 field_2C0;       // offset 0x2C0, size 0x4
    f32 field_2C4;       // offset 0x2C4, size 0x4
    f32 field_2C8;       // offset 0x2C8, size 0x4
    f32 field_2CC;       // offset 0x2CC, size 0x4
};

struct BackgroundNpcConfig {
    // total size: 0x44
    float laneZPositions[4];         // offset 0x0, size 0x10
    float basePosY;                  // offset 0x10, size 0x4
    float seatedPosY;                // offset 0x14, size 0x4
    float mirroredModelZOffset;      // offset 0x18, size 0x4
    float patrolMinX;                // offset 0x1C, size 0x4
    float patrolMaxX;                // offset 0x20, size 0x4
    float minWalkSpeed;              // offset 0x24, size 0x4
    float maxWalkSpeed;              // offset 0x28, size 0x4
    u32 dormantToPatrolChanceDenom;  // offset 0x2C, size 0x4
    u32 patrolToIdleChanceDenom;     // offset 0x30, size 0x4
    u32 idleToPatrolChanceDenom;     // offset 0x34, size 0x4
    float turnLerpRate;              // offset 0x38, size 0x4
    float idleCenterZoneX;           // offset 0x3C, size 0x4
    u32 minStateDuration;            // offset 0x40, size 0x4
};

struct ObstacleDef {
    // total size: 0x10
    f32 scale;     // offset 0x0, size 0x4
    f32 unk_04;    // offset 0x4, size 0x4
    f32 offsetX;   // offset 0x8, size 0x4
    f32 offsetZ;   // offset 0xC, size 0x4
};

struct ObstacleSet {
    // total size: 0x150
    ObstacleDef obstacles[16];  // offset 0x0, size 0x100
    PinHitState pins[10];       // offset 0x100, size 0x50
};

struct ObstacleInstance {
    // total size: 0x524
    u8 active;                             // offset 0x0, size 0x1
    u8 pad_0x1[0x3];                        // offset 0x1, size 0x3
    CollisionTriangleState triangles[12];  // offset 0x4, size 0x420
    PhysicsBody body;                      // offset 0x424, size 0xFC
    f32 baseScale;                         // offset 0x520, size 0x4
};

class RPBowObstacleManager {
public:
    // total size: 0x18
    ObstacleInstance* obstacles;  // offset 0x0, size 0x4
    u8 unk_04[0xC];               // offset 0x4, size 0xC
    ObstacleSet* dataPtr;         // offset 0x10, size 0x4
    u8 field_14;                  // offset 0x14, size 0x1

    u32 CheckObstacleCollision(u32 obstacleSetIdx, nw4r::math::VEC3* pBall);
    u32 CheckObstaclePassed(u32 obstacleSetIdx, nw4r::math::VEC3* pBall);
    void ResetLaneObstacles(u32 obstacleSetIdx, u32 isRightSide, f32 spawnZ);
    void UpdateObstacleCollisionBounds();
};

void UpdatePinHitState(PinStatus* pPinStatus, RPBowObstacleManager* pMgr, u32 obstacleSetIdx,
                       u32 useDirectMapping);

extern BallReturnRackConstants gBallReturnRackConstants;
extern BowlingPhysicsData gBowlingPhysicsData;

} // namespace Bowling

#endif
