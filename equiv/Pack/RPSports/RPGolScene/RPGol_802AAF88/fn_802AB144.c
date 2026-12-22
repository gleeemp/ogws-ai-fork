// Behaviour-equivalent tier: sets a 2D vector on a state object, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

// Colour bytes the unit writes into the vector, at their retail addresses
extern "C" u8 lbl_804C44B8;
extern "C" u8 lbl_804C44B9;
extern "C" u8 lbl_804C44BA;
extern "C" u8 lbl_804C44BB;

// The state object global: a pointer to the object holding the state slot
struct Unk802AB144State {
    u8 pad_00[0x6C];   // at 0x0
    u8* mpState;       // at 0x6C
};
extern "C" Unk802AB144State* lbl_804BF730;

// The state object's own helper that takes the colour
extern "C" void fn_801F5634(void* pObj, int arg1, int arg2, void* pColor);

/**
 * @brief Sets a 2D vector on a state object
 */
extern "C" void fn_802AB144() {
    u8 vec[4];

    vec[0] = lbl_804C44B8;
    vec[1] = lbl_804C44B9;
    vec[2] = lbl_804C44BA;
    vec[3] = lbl_804C44BB;
    fn_801F5634(lbl_804BF730->mpState, 2, 0, vec);
}
