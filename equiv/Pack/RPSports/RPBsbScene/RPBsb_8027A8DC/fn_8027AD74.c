// Behaviour-equivalent tier: the scene object's setup step, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <revolution/MTX/vec.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_8027A8DC.h>

// Declarations of functions defined in other units
extern "C" void fn_801C2510(void* pObj);
extern "C" void* fn_801C26D0(void* pObj, s32 arg);

// Declarations of data defined in other units
extern "C" f32 lbl_804C3C50;
extern "C" f32 lbl_804C3C54;
extern "C" f32 lbl_804C3C58;

/**
 * @brief Sets up this unit's objects
 *
 * @param pObj Object to set up
 *
 * Both sub-objects reset, then the scene builds its 0x54-byte node in mode 2 and raises this
 * node's flag byte to 2. The final normalise runs on a direction no caller reads: its result is
 * thrown away, only the conversion is observable.
 */
extern "C" void fn_8027AD74(Unk8027A8DC* pObj) {
    pObj->mp8C->unk20();
    pObj->mp88->unk1C();

    Unk8027A8DCNode* pNode = (Unk8027A8DCNode*)::operator new(0x54);
    if (pNode != NULL) {
        pNode = (Unk8027A8DCNode*)fn_801C26D0(pNode, 2);
    }
    pObj->mp90 = pNode;
    fn_801C2510(pNode);

    *pObj->mp90->mp8 = 2;

    Vec dir;
    dir.x = lbl_804C3C50;
    dir.y = lbl_804C3C54;
    dir.z = lbl_804C3C58;

    Vec out;
    PSVECNormalize(&dir, &out);
}
