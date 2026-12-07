#ifndef RP_GOL_SIMULATE_MANAGER_H
#define RP_GOL_SIMULATE_MANAGER_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolMapObjBase.h>

#include <nw4r/math.h>

//! @addtogroup rp_gol
//! @{

class RPSysEffect;

/**
 * @brief Element of the 4-entry array at RPGolSimulateManagerObj::0xA0
 *
 * fabricated name: its constructor fn_8029AD94 and destructor fn_8029855C are
 * separate functions in RPGolMapObjBall.cpp, and the constructor writes the
 * u16 at 0 and the three words copied from lbl_804A89CC.
 */
class RPGolArrayEntry10 {
public:
    RPGolArrayEntry10();
    ~RPGolArrayEntry10();

    u16 mUnk0;    // at 0x0
    char unk2[2]; // at 0x2
    u32 mUnk4;    // at 0x4
    u32 mUnk8;    // at 0x8
    u32 mUnkC;    // at 0xC
};

/**
 * @brief Element of the position ring buffer lbl_804BF880
 *
 * fabricated name: its constructor fn_8029AF9C is empty and its destructor
 * fn_8029047C only frees the element. The buffer stores VEC3 positions
 * (fn_802974B0), which is the whole 0xC-byte element.
 */
class RPGolArrayEntry12 {
public:
    RPGolArrayEntry12();
    ~RPGolArrayEntry12();

    nw4r::math::VEC3 mPos; // at 0x0
};

/**
 * @brief Small heap array with a count and a read cursor
 *
 * fabricated name: the binary has no class name for it. The four functions
 * fn_8029AEAC..fn_8029AFF8 in RPGolMapObjBall.cpp are its constructor
 * instantiations for four element types, and the 4-entry array at
 * RPGolSimulateManagerObj::0xA0 plus the globals lbl_804BF880/884/888 are its
 * instances.
 */
template <typename T>
class RPGolArray {
public:
    void Init(s32 count) {
        if (count > 0) {
            mpData = new T[count];
        }
        mCount = count;
        mIndex = 0;
    }

    T* mpData;  // at 0x0
    s32 mCount; // at 0x4
    s32 mIndex; // at 0x8
};

/**
 * @brief One simulation object (the ball state) of the golf simulation manager
 *
 * The type is named after the unit that owns its array; its layout is the one
 * the units that touch it prove: RPGolSimulateManager.cpp constructs four of
 * them 0x1AC bytes apart and RPGolMapObjBall.cpp's constructor fn_8029AB78
 * runs the RPGolMapObjBase constructor, stores the vtable lbl_803C7A44 and
 * fills the members below. The deleting destructor is fn_8029B050.
 */
class RPGolSimulateManagerObj : public RPGolMapObjBase {
public:
    virtual ~RPGolSimulateManagerObj() {} // at 0x8

    u8 field_50;                    // at 0x50
    char unk51[0x54 - 0x51];
    s32 field_54;                   // at 0x54
    s32 field_58;                   // at 0x58
    u8 field_5C;                    // at 0x5C
    u8 field_5D;                    // at 0x5D
    char unk5E[0x78 - 0x5E];
    nw4r::math::VEC3 field_78;       // at 0x78
    f32 field_84;                   // at 0x84
    f32 field_88;                   // at 0x88
    f32 field_8C;                   // at 0x8C
    u16 field_90;                   // at 0x90
    char unk92[0x98 - 0x92];
    s32 field_98;                   // at 0x98
    s32 field_9C;                   // at 0x9C
    char unkA0[0xAC - 0xA0];
    nw4r::math::VEC3 field_AC;       // at 0xAC
    u8 field_B8;                    // at 0xB8
    char unkB9[0xBC - 0xB9];
    s32 field_BC;                   // at 0xBC
    nw4r::math::VEC3 field_C0;       // at 0xC0
    char unkCC[0xE8 - 0xCC];
    f32 field_E8;                   // at 0xE8
    char unkEC[0x108 - 0xEC];
    u8* field_108;                  // at 0x108
    char unk10C[0x114 - 0x10C];
    s32 field_114;                  // at 0x114
    char unk118[0x120 - 0x118];
    u16 field_120;                  // at 0x120
    char unk122[0x129 - 0x122];
    u8 field_129;                   // at 0x129
    char unk12A[0x138 - 0x12A];
    u32 field_138;                  // at 0x138
    RPSysEffect* field_13C;          // at 0x13C
    RPSysEffect* field_140;          // at 0x140
    void* field_144;                // at 0x144
    char unk148;                    // at 0x148
    u8 field_149;                   // at 0x149
    u8 field_14A;                   // at 0x14A
    u8 field_14B;                   // at 0x14B
    char unk14C[0x150 - 0x14C];
    RPGolMapObjBase field_150;      // at 0x150
    nw4r::math::VEC3 field_1A0;      // at 0x1A0
};

/**
 * @brief Item of the four-element array owned by the manager
 */
struct RPGolSimulateManagerItem {
    // total size: 0x60
    u8 pad_00[0x60]; // at 0x0
};

/**
 * @brief Golf simulation manager
 */
struct RPGolSimulateManager {
    // total size: 0x6BC
    u8 pad_00[0x4];                     // at 0x0
    RPGolSimulateManagerObj objects[4]; // at 0x4
    RPGolSimulateManagerObj* pCurrent;  // at 0x6B4
    RPGolSimulateManagerItem* pItems;    // at 0x6B8
};

/**
 * @brief Object whose destructor is called through its vtable
 */
class RPGolSimulateManagerBase {
public:
    /**
     * @brief Destructor
     */
    virtual ~RPGolSimulateManagerBase();
};

//! Instance of the golf simulation manager
extern "C" RPGolSimulateManagerBase* lbl_804BF890;

//! Vtable of the golf simulation manager
extern "C" u8 lbl_803C7A50[];

//! @}

#endif
