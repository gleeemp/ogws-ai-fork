#ifndef RP_BOX_GLOVE_H
#define RP_BOX_GLOVE_H
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpCamera.h>

#include <nw4r/math.h>

//! @addtogroup rp_box
//! @{

// Forward declarations
class RPGrpScreen;

/**
 * @brief Seven-word block that the glove camera saves its poses in
 */
struct UnkBlock1C {
    u32 unk00; // at 0x0
    u32 unk04; // at 0x4
    u32 unk08; // at 0x8
    u32 unk0C; // at 0xC
    u32 unk10; // at 0x10
    u32 unk14; // at 0x14
    f32 unk18; // at 0x18
};

/**
 * @brief Camera of the boxing glove scene
 *
 * TODO(fork): placeholder name; the class is not named in symbols.txt yet. Its
 * vtable (lbl_803C9360) holds the deleting destructor fn_802E9650, the
 * inherited RPGrpCamera::CopyFromAnother and two virtuals of its own
 * (fn_802E958C at 0x10 and fn_802E9494 at 0x14), which are still written as
 * free functions here because their bodies live in this unit only.
 */
class Unk802E9604Cam : public RPGrpCamera {
public:
    u32 mUnk178;               // at 0x178
    u32 mUnk17C;               // at 0x17C
    u32 mUnk180;               // at 0x180
    nw4r::math::MTX33 mUnk184; // at 0x184
    UnkBlock1C mUnk1A8;        // at 0x1A8
    u32 mUnk1C4;               // at 0x1C4
    nw4r::math::MTX33 mUnk1C8; // at 0x1C8
    UnkBlock1C mUnk1EC;        // at 0x1EC
    f32 mUnk208;               // at 0x208
    f32 mUnk20C;               // at 0x20C
    u16 mUnk210;               // at 0x210
    char unk212[0x214 - 0x212]; // at 0x212
    RPGrpScreen* mpUnk214;      // at 0x214
    bool mUnk218;               // at 0x218
    char unk219[0x21C - 0x219]; // at 0x219
    f32 mUnk21C;                // at 0x21C
};

//! @}

#endif
