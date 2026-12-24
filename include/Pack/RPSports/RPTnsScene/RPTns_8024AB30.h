#ifndef RP_SPORTS_TNS_8024AB30_H
#define RP_SPORTS_TNS_8024AB30_H
#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>
#include <Pack/types_pack.h>

//! @addtogroup rp_tns_scene
//! @{

/**
 * @brief 12-byte block copied by word
 * @ fabricated
 */
union U12 {
    struct {
        f32 x, y, z;
    };
    f32 m[3];
    u32 w[3];
};

/**
 * @brief Tennis actor RPTns_8024AB30 builds, vtable lbl_803C4EA0
 *
 * TODO(fork): placeholder name; nothing in the binary names the class. Its
 * constructor fn_8024AFEC runs fn_80228540, the Unk803C42A8 constructor, and
 * Unk803C42D0 keeps it in its actor list as an Unk803C42A8*, so it extends
 * that class. The vtable at lbl_803C4EA0 overrides the destructor at 0x8 and
 * the slots at 0xC (fn_8024AEDC), 0x14 (fn_8024AEA4) and 0x1C (fn_8024A5CC).
 * the scene constructor allocates 0xBC bytes for it at Unk803C42D0 + 0x68.
 */
class Unk8024AB30 : public Unk803C42A8 {
public:
    //! Gets the value at field_0x64
    f32 GetField64() const {
        return field_0x64;
    }

    //! Gets the value at field_0x60
    f32 GetField60() const {
        return field_0x60;
    }

    Unk8024AB30();
    virtual ~Unk8024AB30(); // at 0x8
    virtual void unk0C();   // at 0xC
    virtual void unk14();   // at 0x14
    virtual void unk1C();   // at 0x1C

public:
    f32 field_0x60;            // at 0x60
    f32 field_0x64;            // at 0x64
    nw4r::math::MTX33 block68; // at 0x68
    f32 field_0x8C;            // at 0x8C
    f32 field_0x90;            // at 0x90
    f32 field_0x94;            // at 0x94
    f32 field_0x98;            // at 0x98
    s32 field_0x9C;            // at 0x9C
    nw4r::math::VEC3 vecA0;    // at 0xA0
    nw4r::math::VEC3 vecAC;    // at 0xAC
    f32 field_0xB8;            // at 0xB8
};

//! @}

#endif
