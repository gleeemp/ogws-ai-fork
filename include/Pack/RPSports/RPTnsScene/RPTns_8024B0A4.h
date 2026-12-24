#ifndef RP_SPORTS_TNS_8024B0A4_H
#define RP_SPORTS_TNS_8024B0A4_H
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPTnsScene/RPTns_80232118.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232118_inline.h>

//! @addtogroup rp_tns_scene
//! @{

// Forward declarations
struct Unk8024B084Child;

/**
 * @brief Swing tilt object, vtable lbl_803C4EC8
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * constructor fn_8024B334 runs the Unk803C4668 constructor and stores the
 * vtable at 0x0; the slots at 0xC and 0x1C are fn_8024B314 (resets the tilt
 * angles) and fn_8024B2B8 (releases the four children), and the deleting
 * destructor at 0x8 is the class's own destructor, defined in
 * RPTns_8024B0A4.
 */
class Unk8024B084 : public Unk803C4668 {
public:
    /**
     * @brief Constructor
     */
    Unk8024B084();

    virtual ~Unk8024B084(); // at 0x8
    virtual void unk0C();   // at 0xC, resets the tilt angles
    virtual void unk1C();   // at 0x1C, releases the children

public:
    Unk8024B084Child* mChildren[4]; // at 0x8
    u32 mFlags;                     // at 0x18
    f32 mAngle1C;                   // at 0x1C
    f32 mAngle20;                   // at 0x20
    f32 mInput1C;                   // at 0x24
    f32 mInput20;                   // at 0x28
};

/**
 * @brief One child of Unk8024B084, 8 bytes
 *
 * TODO(fork): placeholder name; nothing in the binary names it. The
 * constructor fn_8024B334 allocates it with `operator new(8)` and stores the
 * loop index and the object that owns it.
 */
struct Unk8024B084Child {
    Unk8024B084Child(s32 index, Unk8024B084* pOwner)
        : mIndex(index), mpOwner(pOwner) {}

    s32 mIndex;            // at 0x0
    Unk8024B084* mpOwner;  // at 0x4
};

//! @}

#endif
