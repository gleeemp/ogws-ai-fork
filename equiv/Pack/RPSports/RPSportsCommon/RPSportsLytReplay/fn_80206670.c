// Behaviour-equivalent tier: compares two versioned records and copies the
// earlier one (or the second record's payload with the first's version) out.
#include <types.h>

#include <Pack/RPSports/RPSportsCommon/Unk80206A70.h>

/**
 * @brief Compares two records and writes the selected key out
 *
 * @param pA First record
 * @param pB Second record
 * @param pOut Record receiving the selected key
 *
 * @return 1 when pA's key sorts before pB's, 0 otherwise
 */
extern "C" s32 fn_80206670(Unk80206A70* pA, Unk80206A70* pB,
                           Unk80206A70* pOut) {
    Unk80206A70::Key tmp = pB->mKey;
    tmp.mUnk0 = pA->mKey.mUnk0;
    tmp.mUnk4 = pA->mKey.mUnk4;
    tmp.mUnk8 = pA->mKey.mUnk8;

    bool before = false;
    switch ((s32)pA->mKey.mUnk0) {
    case 1:
    case 3:
    case 4:
        if ((s32)pA->mKey.mUnkC[0] < (s32)tmp.mUnkC[0]) {
            before = true;
        }
        break;
    case 0:
        if ((s32)pA->mKey.mUnk4 == 0 && (s32)pA->mKey.mUnk8 == 0) {
            if ((s32)pA->mKey.mUnkC[0] < (s32)tmp.mUnkC[0]) {
                before = true;
            } else if ((s32)pA->mKey.mUnkC[0] == (s32)tmp.mUnkC[0] &&
                       (s32)pA->mKey.mUnkC[1] < (s32)tmp.mUnkC[1]) {
                before = true;
            }
        } else if ((s32)pA->mKey.mUnkC[0] < (s32)tmp.mUnkC[0]) {
            before = true;
        }
        break;
    case 2:
        if ((s32)pA->mKey.mUnk4 == 2 ||
            ((s32)pA->mKey.mUnk4 == 0 && (s32)pA->mKey.mUnk8 == 1)) {
            if ((s32)pA->mKey.mUnkC[0] > (s32)tmp.mUnkC[0]) {
                before = true;
            }
        } else if ((s32)pA->mKey.mUnk4 == 0 && (s32)pA->mKey.mUnk8 == 0) {
            if ((s32)pA->mKey.mUnkC[0] < (s32)tmp.mUnkC[0]) {
                before = true;
            } else if ((s32)pA->mKey.mUnkC[0] == (s32)tmp.mUnkC[0] &&
                       (s32)pA->mKey.mUnkC[1] < (s32)tmp.mUnkC[1]) {
                before = true;
            }
        } else if ((s32)pA->mKey.mUnkC[0] < (s32)tmp.mUnkC[0]) {
            before = true;
        }
        break;
    default:
        if ((s32)pA->mKey.mUnkC[0] < (s32)tmp.mUnkC[0]) {
            before = true;
        }
        break;
    }

    if (before) {
        pOut->mKey = tmp;
        return 1;
    }
    pOut->mKey = pA->mKey;
    return 0;
}
