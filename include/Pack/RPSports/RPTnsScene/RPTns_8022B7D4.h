#ifndef RP_TNS_SCENE_8022B7D4_H
#define RP_TNS_SCENE_8022B7D4_H
#include <Pack/RPKernel/RPSysKokeshi.h>
#include <Pack/RPSports/RPTnsScene/RPTnsObjectPool.h>
#include <Pack/RPUtility/RP_DEBUG_STUB_2.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232118.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>
#include <Pack/types_pack.h>

#include <nw4r/math.h>

//! @addtogroup rp_tns_scene
//! @{

// Forward declarations
class Unk801BE444;
class RPTnsSndEntry;
class RPTnsSndObject;
class Unk803C4308;
class Unk803C4314;

/**
 * @brief One of the nodes the middle-database pool of RPTns_8022B438 hands
 * out, vtable lbl_803C4358
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * pool allocates 0x30 bytes for it (RPTns_8022B438), its constructor is
 * fn_8022BFBC and its destructor fn_8022C0B8. The Kokeshi avatar at 0x4 and
 * the two 0x44-byte objects at 0x8 and 0xC that fn_801BE444 builds belong to
 * it, and the flag at 0x1C picks where fn_8022B7D4 takes its position from.
 */
class Unk803C4358 : public RP_DEBUG_STUB_2 {
public:
    Unk803C4358();
    virtual ~Unk803C4358(); // at 0x8

public:
    RPSysKokeshi* mpKokeshi;   // at 0x4
    Unk801BE444* mpUnk08;      // at 0x8
    Unk801BE444* mpUnk0C;      // at 0xC
    f32 mUnk10;                // at 0x10
    f32 mUnk14;                // at 0x14
    u32 mUnk18;                // at 0x18
    u32 mUnk1C;                // at 0x1C
    nw4r::math::VEC3 mUnk20;   // at 0x20
    Unk803C4314* mpOwner; // at 0x2C
};

/**
 * @brief Object that owns the pool of nodes, vtable 803C4314
 *
 * TODO(fork): placeholder name; this unit only reaches the middle database
 * at 0xC and the pool at 0x8. Declared here once, for the units that model
 * the object.
 */
class Unk803C4314 : public Unk803C4668 {
public:
    /**
     * @brief Constructor
     */
    Unk803C4314();

    virtual ~Unk803C4314(); // at 0x8

public:
    Unk803C4308* mpPool;       // at 0x8
    RPSysMiddleDB* mpMiddleDB; // at 0xC
};

/**
 * @brief Pool of the middle-database nodes Unk803C4314 hands out, vtable
 * __vt__11Unk803C4308
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. It
 * derives straight from RP_DEBUG_STUB_2, allocates its node array and the two
 * node lists (fn_8022B438), and its constructor is inlined at its only use.
 */
class Unk803C4308 : public RP_DEBUG_STUB_2, public RPTnsObjectPoolBase<Unk803C4358> {
public:
    inline Unk803C4308(s32 count);
    virtual ~Unk803C4308(); // at 0x8
};

/**
 * @brief Value that ramps between two limits, as fn_8022C11C and its
 * neighbours use it
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. It has
 * no vtable: fn_8022C1B0 gives it its default values, fn_8022C19C sets all
 * four, fn_8022C148 advances it in one of two modes (0 clamps at the limit, 1
 * wraps back below it) and fn_8022C11C tests whether a clamping one has
 * arrived.
 */
class Unk8022C11C {
public:
    Unk8022C11C();

    void Set(f32 value, f32 limit, f32 rate, s32 mode);
    void Update();
    bool IsArrived() const;

public:
    f32 mValue; // at 0x0
    f32 mLimit; // at 0x4
    f32 mRate;  // at 0x8
    s32 mMode;  // at 0xC
};

/**
 * @brief Actor that reuses the transform of Unk803C42A8, vtable lbl_803C4368
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * vtable is Unk803C42A8's with the slots at 0xC, 0x10, 0x14 and 0x1C
 * replaced, and its constructor fn_8022C248 runs Unk803C42A8's constructor
 * fn_80228540 first, which is what makes it a subclass of it. It adds no
 * member of its own.
 */
class Unk803C4368 : public Unk803C42A8 {
public:
    Unk803C4368();
    virtual ~Unk803C4368(); // at 0x8
    virtual void unk0C();   // at 0xC
    virtual void unk10();   // at 0x10
    virtual void unk14();   // at 0x14
    virtual void unk1C();   // at 0x1C
};

/**
 * @brief One 12-byte row of the block at lbl_804A47AC, copied as words
 *
 * TODO(fork): placeholder name; the rows are copied as words from
 * lbl_804A47AC, and the first and last word of Unk803C4390's copy are then
 * overwritten as floats.
 */
struct UnkTnsRow {
    union {
        u32 words[3];
        f32 values[3];
    };
};

/**
 * @brief Actor base of Unk803C4390, vtable lbl_803C3950
 *
 * TODO(fork): placeholder name; nothing in the binary names the class, and
 * its own virtuals are still the C functions fn_80218Exx-fn_80218Fxx of
 * RPTns_802178E0. Its vtable (from the binary) gives the sixteen slots
 * 0x8..0x44, every one of them a separate function.
 */
class Unk803C3950 : public RP_DEBUG_STUB_2 {
public:
    virtual ~Unk803C3950(); // at 0x8
    virtual void unk0C();   // at 0xC
    virtual void unk10();   // at 0x10
    virtual void unk14();   // at 0x14
    virtual void unk18();   // at 0x18
    virtual void unk1C();   // at 0x1C
    virtual void unk20(RPTnsSndEntry* pEntry); // at 0x20
    virtual void unk24(void* pArg); // at 0x24
    virtual void unk28(RPTnsSndEntry* pEntry); // at 0x28
    virtual void unk2C();   // at 0x2C
    virtual void unk30();   // at 0x30
    virtual void unk34();   // at 0x34
    virtual void unk38(RPTnsSndEntry* pEntry); // at 0x38
    virtual void unk3C(RPTnsSndEntry* pEntry); // at 0x3C
    virtual void unk40();   // at 0x40
    virtual void unk44(int mode); // at 0x44

public:
    RPTnsSndObject* mpSound; // at 0x4
    nw4r::math::_VEC3 mPos;  // at 0x8
    nw4r::math::_VEC3 mPos2; // at 0x14
    union {
        struct {
            nw4r::math::_VEC3 mRow20; // at 0x20
            nw4r::math::_VEC3 mRow2C; // at 0x2C
            nw4r::math::_VEC3 mRow38; // at 0x38
        };
        nw4r::math::_MTX33 mMtx20; // at 0x20
        UnkTnsRow mRows[3];        // at 0x20
    };
    f32 mUnk44; // at 0x44
    f32 mUnk48; // at 0x48
};

/**
 * @brief The three-row block at lbl_804A47AC
 */
struct Unk804A47AC {
    UnkTnsRow rows[3];
};

/**
 * @brief Actor that keeps four saved copies of itself, vtable lbl_803C4390
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * constructor fn_8022C400 runs the constructor of Unk803C3950 and allocates
 * the 0x140 bytes at 0x4C, which the two copying virtuals fill and read one
 * 0x50-byte copy at a time.
 */
class Unk803C4390 : public Unk803C3950 {
public:
    virtual ~Unk803C4390(); // at 0x8
    virtual void unk0C();   // at 0xC
    virtual void unk1C();   // at 0x1C
    virtual void unk28(RPTnsSndEntry* pEntry); // at 0x28
    virtual void unk2C();   // at 0x2C
    virtual void unk30();   // at 0x30

public:
    u8* mpBuffer;                // at 0x4C
};

//! @}

#endif
