// Behaviour-equivalent tier: steps the training menu cursor on a 3 x 5 grid from the held
// cursor buttons. Once a button has been pressed the cursor follows the buttons; until
// then the menu keeps its default index.
#include <Pack/types_pack.h>
#include <Pack/RPSystem.h>
#include <Pack/RPKernel.h>
#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801FE230.h>

// Extern Data
extern "C" RPSysCoreController* spActiveController__19RPSysCoreController;

/**
 * @brief Moves the training menu cursor with the held buttons
 *
 * @param pThis Training menu object
 * @param arg Index returned while no cursor button has been pressed
 * @return The cursor index after this frame
 */
extern "C" s32 fn_801FF0CC(Unk801FE230* pThis, s32 arg) {
    u32 held = spActiveController__19RPSysCoreController->mCursorHold;

    if (pThis->mUnk99 == 1) {
        s32 index = (s32)pThis->mUnk90;
        s32 row = index / 3;
        s32 col = index % 3;

        if (held & 0x10008) {
            col--;
        }
        if (held & 0x40001) {
            row--;
        }
        if (held & 0x80002) {
            row++;
        }
        if (held & 0x20004) {
            col++;
        }

        index = ((row + 5) % 5) * 3 + ((col + 3) % 3);
        pThis->mUnk90 = (u32)index;
        return index;
    }

    if ((held & 0x10008) || (held & 0x20004) || (held & 0x40001) ||
        (held & 0x80002)) {
        pThis->mUnk99 = 1;
        pThis->mUnk90 = pThis->mUnk88;
        return (s32)pThis->mUnk88;
    }

    return arg;
}
