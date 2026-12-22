// Behaviour-equivalent tier: the golf main scene's mode update, written from the
// disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

// The mode object the golf main scene keeps (only the field this body reaches)
struct UnkGolMainMode {
    u8 pad_0x00[0x94];  // offset 0x0, size 0x94
    s32 field_0x94;     // offset 0x94, size 0x4
};

// Declarations of functions and data used by fn_8028E2EC
extern "C" void fn_802937C8(void* pObj);
extern "C" void fn_802A30F8(void* pObj, u32 arg);
extern "C" void fn_8029B7F0(void* pObj);
extern "C" void fn_8028EED0(void* pObj, u32 arg);
extern "C" void fn_802936A0(void* pObj, u32 arg);
extern "C" void fn_802A993C(void* pObj);
extern "C" UnkGolMainMode* lbl_804BF8C4;
extern void* lbl_804BF860;
extern void* lbl_804BF868;
extern void* lbl_804BF890;
extern void* lbl_804BF8D0;
extern void* lbl_804BF900;

/**
 * @brief Updates the mode of the golf main scene
 *
 * The camera is only put into its aiming state for modes 3, 4, 6 and 7.
 */
extern "C" void fn_8028E2EC(void*, u32 mode) {
    s32 sceneMode = lbl_804BF8C4->field_0x94;

    if (sceneMode == 3 || sceneMode == 4 || sceneMode == 6 || sceneMode == 7) {
        fn_802937C8(lbl_804BF868);
    }

    fn_802A30F8(lbl_804BF8D0, mode);
    fn_8029B7F0(lbl_804BF890);
    fn_8028EED0(lbl_804BF860, mode);
    fn_802936A0(lbl_804BF868, mode);
    fn_802A993C(lbl_804BF900);
}
