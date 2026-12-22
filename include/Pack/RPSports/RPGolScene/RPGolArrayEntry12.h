#ifndef RP_GOL_ARRAY_ENTRY_12_H
#define RP_GOL_ARRAY_ENTRY_12_H
#include <Pack/types_pack.h>

#include <nw4r/math.h>

//! @addtogroup rp_gol
//! @{

/**
 * @brief Element of the position ring buffer lbl_804BF880
 *
 * fabricated name: its constructor (0x8029AF9C) is empty and its destructor
 * (0x8029047C) only frees the element. The buffer stores VEC3 positions
 * (fn_802974B0), which is the whole 0xC-byte element.
 */
class RPGolArrayEntry12 {
public:
    RPGolArrayEntry12();
    RPGolArrayEntry12(f32 x, f32 y, f32 z) : mPos(x, y, z) {}
    ~RPGolArrayEntry12();

    nw4r::math::VEC3 mPos; // at 0x0
};

//! @}

#endif
