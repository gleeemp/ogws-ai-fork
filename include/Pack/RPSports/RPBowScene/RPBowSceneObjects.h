#ifndef RP_SPORTS_BOW_SCENE_OBJECTS_H
#define RP_SPORTS_BOW_SCENE_OBJECTS_H
#include <Pack/types_pack.h>

#include <Pack/RPKernel.h>

// Forward declarations
namespace Bowling {
struct LaneContext;
struct NpcLaneDataHolder;
} // namespace Bowling

namespace EGG {
class Archive;
} // namespace EGG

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
 * @brief Object at RPBowScene::unkPtr_0xF0
 *
 * 0x17D4 bytes, vtable lbl_803CA1C8. Built in the ctor and handed to fn_80348810.
 */
class Unk803CA1C8 : public IRPSysHostIOSocket {
public:
    virtual ~Unk803CA1C8(); // at 0x8

private:
    char unk04[0x17D4 - 0x4];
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
    virtual void VF_0x0C();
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
    virtual void VF_0x10(u32 arg0, s32 arg1);
    virtual void VF_0x14();

    void* unkPtr_0x08;                         // at 0x8
    void* unkPtr_0x0C;                         // at 0xC
    u32 field_0x10;                            // at 0x10
    u32 field_0x14;                            // at 0x14
    Bowling::NpcLaneDataHolder* unkPtr_0x18;   // at 0x18
    Bowling::LaneContext* unkPtr_0x1C;         // at 0x1C
    u32 field_0x20;                            // at 0x20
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

//! @}

#endif
