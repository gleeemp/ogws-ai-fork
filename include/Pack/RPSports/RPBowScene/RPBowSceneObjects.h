#ifndef RP_SPORTS_BOW_SCENE_OBJECTS_H
#define RP_SPORTS_BOW_SCENE_OBJECTS_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>
#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <nw4r/math.h>

// Forward declarations
namespace Bowling {
struct LaneContext;
struct NpcLaneDataHolder;
struct SceneObjectManager;
} // namespace Bowling

namespace EGG {
class Archive;
} // namespace EGG

class RPGrpCamera;

//! @addtogroup rp_bow
//! @{

// The objects the Bowling scene allocates in its ctor (RPBow_80313028.cpp, 0x803144E0) and keeps in
// its pointer members. No unit names their classes yet, so each one is named after the vtable the
// ctor stores in it: the class of lbl_803CA1C8 is Unk803CA1C8. Their sizes are the `li r3, <size>`
// operands of the `__nw__FUl` calls next to those stores, and every one of them is built by
// `__ct__18IRPSysHostIOSocketFv` followed by the vtable store, so IRPSysHostIOSocket is their base.
// Their deleting destructors (0x803155D4, 0x8031557C, 0x8031562C, 0x80315684, 0x80315738,
// 0x803157D0) destroy that base and free the object, and the ctor's second store writes the same
// vtable at 0, which is the single-inheritance shape.

/**
 * @brief Object at RPBowScene::unkPtr_0xEC, vtable lbl_803CA2C0
 *
 * 0x34C bytes; RPGrpCamera base plus trailing scene camera state.
 */
class Unk803CA2C0 : public RPGrpCamera {
public:
    virtual ~Unk803CA2C0();

    char unk_178[0x34C - 0x178]; // at 0x178
};

/**
 * @brief Object at RPBowScene::unkPtr_0xF0
 *
 * 0x17D4 bytes, vtable lbl_803CA1C8. Built in the ctor and handed to fn_80348810.
 */
class Unk803CA1C8 : public IRPSysHostIOSocket {
public:
    virtual ~Unk803CA1C8(); // at 0x8

    //! Transform fn_8034C230 copies into the scene camera
    nw4r::math::VEC3 mPosition; // at 0x4
    nw4r::math::VEC3 mTarget;   // at 0x10
    nw4r::math::VEC3 mUp;       // at 0x1C
    f32 mAngle;                 // at 0x28
    s32 mMode;                  // at 0x2C

private:
    char unk30[0x17D4 - 0x30];
};

/**
 * @brief Object at RPBowScene::unkPtr_0xB0
 *
 * 0x24 bytes, vtable lbl_803CA21C.
 */
class Unk803CA21C : public IRPSysHostIOSocket {
public:
    virtual ~Unk803CA21C(); // at 0x8

private:
    char unk04[0x24 - 0x4];
};

/**
 * @brief Object at RPBowScene::mpLanes
 *
 * 0x24 bytes, vtable lbl_803CA230. Set up by fn_80330EBC.
 */
class Unk803CA230 : public IRPSysHostIOSocket {
public:
    virtual ~Unk803CA230(); // at 0x8

private:
    char unk04[0x24 - 0x4];
};

/**
 * @brief Object at RPBowScene::unkPtr_0xA0
 *
 * 0x538 bytes, vtable lbl_803CA260. Set up by fn_80323228.
 */
class Unk803CA260 : public IRPSysHostIOSocket {
public:
    virtual ~Unk803CA260(); // at 0x8

private:
    char unk04[0x538 - 0x4];
};

/**
 * @brief Object at RPBowScene::unkPtr_0xF4
 *
 * 0x218 bytes, vtable lbl_803CA2A8. Set up by fn_80318EB0 and read by fn_80316A7C.
 */
class Unk803CA2A8 : public IRPSysHostIOSocket {
public:
    virtual ~Unk803CA2A8(); // at 0x8

private:
    char unk04[0x218 - 0x4];
};

/**
 * @brief Object at RPBowScene::unkPtr_0xE4
 *
 * 0x14C bytes, vtable lbl_803CA2D0. Set up by fn_8031EBC8.
 */
class Unk803CA2D0 : public IRPSysHostIOSocket {
public:
    virtual ~Unk803CA2D0(); // at 0x8

private:
    char unk04[0x14C - 0x4];
};

/**
 * @brief Primary base of the object at RPBowScene::unkPtr_0xC4
 *
 * Named after its construction vtable lbl_803CA398 (all-zero slots): the ctor in
 * RPBow_80313028 stores it at 0x0 before constructing the IRPSysHostIOSocket
 * subobject at 0x4. The derived vtable lbl_803CA910 overrides its four slots with
 * fn_8034C6B0, fn_8034C230, fn_8034C1AC and fn_8034C6AC.
 */
class Unk803CA398 {
public:
    virtual void VF_0x08(u32 arg0, u32 arg1, u8* pArg2, u32 arg3, s32 arg4);
    virtual s32 VF_0x0C();
    virtual void VF_0x10(u32 arg0, s32 arg1);
    virtual void VF_0x14();
};

/**
 * @brief Object at RPBowScene::unkPtr_0xC4
 *
 * 0x24 bytes, vtable lbl_803CA910: the primary Unk803CA398 subobject at 0x0 and
 * the IRPSysHostIOSocket subobject at 0x4 (the ctor stores lbl_803CA910 + 0x18
 * at 0x4), with the data members after them.
 */
class Unk803CA910 : public Unk803CA398, public IRPSysHostIOSocket {
public:
    virtual ~Unk803CA910();

    virtual void VF_0x08(u32 arg0, u32 arg1, u8* pArg2, u32 arg3, s32 arg4);
    virtual s32 VF_0x0C();
    virtual void VF_0x10(u32 arg0, s32 arg1);
    virtual void VF_0x14();

    Bowling::SceneObjectManager* mpSceneObjectManager; // at 0x8
    Unk803CA1C8* mpTrack;                              // at 0xC
    RPGrpScreen* mpScreen;                             // at 0x10
    RPGrpCamera* mpCamera;                             // at 0x14
    Bowling::NpcLaneDataHolder* unkPtr_0x18;           // at 0x18
    Bowling::LaneContext* unkPtr_0x1C;                 // at 0x1C
    s32 field_0x20;                                    // at 0x20
};

/**
 * @brief Resource holder at lbl_804BF9A8
 *
 * 0x10 bytes, vtable lbl_803CA570. IRPSysHostIOSocket is its only base: the
 * deleting destructor destroys it and frees the object, and the vtable's
 * other two slots are the base's stubs. fn_80320E00 loads the bowling
 * archives and the BowExcelGlobal.bin table into it, and the trajectory
 * units read that table as floats.
 */
class Unk803CA570 : public IRPSysHostIOSocket {
public:
    /**
     * @brief Constructor
     */
    Unk803CA570() : mpTable(NULL) {}

    /**
     * @brief Destructor
     */
    virtual ~Unk803CA570(); // at 0x8

    f32* mpTable;                  // at 0x4 (BowExcelGlobal.bin data)
    EGG::Archive* mpCommonArchive; // at 0x8
    EGG::Archive* mpLocalArchive;  // at 0xC
};

/**
 * @brief Pin status with its constructor defaults
 */
struct RPBowPinDefault {
    u32 pinBits[4]; // at 0x0
    s32 pinCount;   // at 0x10

    RPBowPinDefault() {
        pinBits[0] = pinBits[1] = pinBits[2] = pinBits[3] = -1;
        pinCount = 10;
    }
};

/**
 * @brief One entry of the array in Unk803CA274, 0x4C bytes
 */
struct Unk803CA274Entry {
    RPBowPinDefault mPins[3]; // at 0x00
    char unk3C[0x10];         // at 0x3C
};

/**
 * @brief Primary base of the object at RPBowScene::unkPtr_0xFC
 */
class Unk803CA378 {
public:
    virtual u32 VF_0x08();
    virtual s32 VF_0x0C();
    virtual u8 VF_0x10();
    virtual void VF_0x14();
    virtual s32 VF_0x18();
};

/**
 * @brief Object at RPBowScene::unkPtr_0xFC, vtable lbl_803CA274
 *
 * 0xD84 bytes.
 */
class Unk803CA274 : public Unk803CA378, public IRPSysHostIOSocket {
public:
    virtual ~Unk803CA274();

    char unk_08[0x38 - 0x08];         // at 0x08
    RPBowPinDefault field_0x38;       // at 0x38
    RPBowPinDefault field_0x4C;       // at 0x4C
    char unk_60[0x74 - 0x60];         // at 0x60
    Unk803CA274Entry mEntries[44];    // at 0x74
};

/**
 * @brief One block of the object at RPBowScene::unkPtr_0x100, 0xE0 bytes
 */
struct Unk803CA200Block {
    u32 unk_00;                    // at 0x00
    RPBowPinDefault mPins[10];     // at 0x04
    char unk_CC[0x14];             // at 0xCC
};

/**
 * @brief Object at RPBowScene::unkPtr_0x100, vtable lbl_803CA200
 *
 * 0x3E4 bytes.
 */
class Unk803CA200 {
public:
    virtual void VF_0x08();
    virtual void VF_0x0C();
    virtual u8 VF_0x10();
    virtual void VF_0x14();
    virtual void VF_0x18();

    char unk_04[0x0C - 0x04];         // at 0x04
    Unk803CA200Block mBlocks[4];      // at 0x0C
    RPBowPinDefault field_0x38C;      // at 0x38C
    RPBowPinDefault field_0x3A0;      // at 0x3A0
    RPBowPinDefault field_0x3B4;      // at 0x3B4
    char unk_3C8[0x1C];               // at 0x3C8
};

/**
 * @brief Object at RPBowScene::unkPtr_0x104 and 0x108, vtable lbl_803CA1E0
 *
 * 0xE4 bytes.
 */
class Unk803CA1E0 {
public:
    Unk803CA1E0();

    void* vtable;                     // at 0x00
    char unk_04[0xBC - 0x04];         // at 0x04
    RPBowPinDefault mStatus;          // at 0xBC
    char unk_D0[0x14];                // at 0xD0
};

/**
 * @brief Object at RPBowScene::unkPtr_0xB4, vtable lbl_803CA6B0
 *
 * 0x78 bytes.
 */
class Unk803CA6B0 {
public:
    virtual void VF_0x08();
    virtual void VF_0x0C();
    virtual void VF_0x10();
    virtual void VF_0x14();

    char unk_04[0x78 - 0x04];         // at 0x04
};

/**
 * @brief Object at RPBowScene::unkPtr_0xB8, vtable lbl_803CA758
 *
 * 0x6C bytes.
 */
class Unk803CA758 {
public:
    virtual void VF_0x08();
    virtual void VF_0x0C();
    virtual void VF_0x10();
    virtual void VF_0x14();

    char unk_04[0x6C - 0x04];         // at 0x04
};

/**
 * @brief Lane element of the large objects at RPBowScene::unkPtr_0xBC and 0xC0
 *
 * 0xFC bytes, vtable lbl_803CA640.
 */
class Unk803CA640 {
public:
    virtual void VF_0x08();
    virtual void VF_0x0C();

    char unk_04[0xFC - 0x04];         // at 0x04
};

/**
 * @brief One 0xF30-byte block of the large lane objects
 */
struct Unk803C1C80CBlock {
    char unk_000[0x1E0];              // at 0x000
    Unk803CA640 mLanes[10];           // at 0x1E0
    char unk_BB8[0x378];              // at 0xBB8
};

/**
 * @brief Object at RPBowScene::unkPtr_0xC0, vtable lbl_803CA880
 *
 * 0x1C80C bytes; derived Unk803CA248 is stored at 0xBC.
 */
class Unk803CA880 {
public:
    virtual void VF_0x08();
    virtual void VF_0x0C();
    virtual void VF_0x10();
    virtual void VF_0x14();

    char unk_04[0x30 - 0x04];         // at 0x04
    Unk803C1C80CBlock mBlocks[30];    // at 0x30
    char unk_1C7D0[0x3C];             // at 0x1C7D0
};

/**
 * @brief Object at RPBowScene::unkPtr_0xBC, vtable lbl_803CA248
 *
 * 0x1C80C bytes.
 */
class Unk803CA248 : public Unk803CA880 {
public:
    virtual void VF_0x08();
};

namespace Bowling {

/**
 * @brief Header of the lane resource file
 *
 * The two words are added to the file's own address, so they are offsets
 * inside the file.
 */
struct Unk80341390Res {
    char unk00[0x28]; // at 0x00
    u32 unk28;        // at 0x28
    u32 unk2C;        // at 0x2C
    u32 entryCount;   // at 0x30
};

/**
 * @brief One entry of the two arrays kept by Unk80341390
 */
struct Unk80341504 {
    // total size: 0x524
    u8 pad_00[0x524]; // at 0x000
};

/**
 * @brief Lane resource table at RPBowScene::unkPtr_0xC8 and 0xCC
 *
 * total size: 0x18. RPBow_80340C34.cpp still carries a local copy of this
 * type and its helpers; the two must move here together.
 */
struct Unk80341390 {
    // total size: 0x18
    Unk80341504* pArr_0x0; // at 0x00
    Unk80341504* pArr_0x4; // at 0x04
    Unk80341390Res* pRes;  // at 0x08
    u8* pUnk_0xC;         // at 0x0C
    u8* pUnk_0x10;        // at 0x10
    bool flag_0x14;       // at 0x14
};

} // namespace Bowling

//! @}

#endif
