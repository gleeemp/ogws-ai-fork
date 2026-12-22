// Behaviour-equivalent tier: passes a vector built from a float of the object's data to fn_8032889C.
// The vector is (c, data->field_0x70, c) with c the unit's zero-like constant.
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>

// Declarations of functions defined in other units
extern "C" void fn_8032889C(void* pObj, f32* pVec);

// Declarations of data defined in this unit
extern f32 lbl_804C62BC;

/**
 * @brief Object operated on by fn_80338724
 */
struct Unk80338724 {
    // total size: 0x74
    u8 pad_00[0x70];  // offset 0x0, size 0x70
    f32 field_0x70;   // offset 0x70, size 0x4
};

extern "C" void fn_80338724(void* /* unused */, void* pObj, Unk80338724* pData) {
    f32 vec[3];

    vec[1] = pData->field_0x70;
    vec[0] = lbl_804C62BC;
    vec[2] = lbl_804C62BC;
    fn_8032889C(pObj, vec);
}
