// Behaviour-equivalent tier: constructs a 16-byte array entry, clearing its
// type and copying its three words from the global table; written from the
// disassembly and certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>

//! Global table copied into new array entries
extern "C" u32 lbl_804A89CC[3];

/**
 * @brief Constructs a 16-byte array entry
 *
 * @param pEntry Entry
 */
extern "C" void fn_8029AD94(RPGolArrayEntry10* pEntry) {
    pEntry->mUnk0 = 0;
    pEntry->mUnk4 = lbl_804A89CC[0];
    pEntry->mUnk8 = lbl_804A89CC[1];
    pEntry->mUnkC = lbl_804A89CC[2];
}
