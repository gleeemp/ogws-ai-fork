// Behaviour-equivalent tier: tests the scene object's sound object for two states, written from the
// disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsb_80260314.h>

extern "C" int fn_80288AC4(Unk80288E90* pObj);
extern "C" int fn_80288ACC(Unk80288E90* pObj);

/**
 * @brief Tests whether the sound object is in a playing state
 *
 * @param pObj Object
 */
extern "C" int fn_802628DC(Unk80260314Obj* pObj) {
    if (fn_80288ACC(pObj->mpUnk230)) {
        return 1;
    } else if (fn_80288AC4(pObj->mpUnk230)) {
        return 1;
    }

    return 0;
}
