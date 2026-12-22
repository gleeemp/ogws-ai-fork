// Behaviour-equivalent tier: RPGolFukidasi's balloon face offset, written from
// the disassembly; certified by equiv_test, not by bytes.
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPSports/RPGolScene/RPGolPlayerManager.h>
#include <Pack/RPSports/RPGolScene/RPGolResourceManager.h>
#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>
#include <Pack/types_pack.h>

// Extern Data
extern "C" u8 lbl_804C3F76;
extern "C" u8 lbl_804C3F7D;

/**
 * @brief Applies the vertical offset of the balloon's face
 *
 * @param pItem Item
 * @param offset Offset to add to the face indices
 */
extern "C" void fn_802B0394(RPGolSimulateManagerItem* pItem, s32 offset) {
    pItem->mpModel->unk3 = lbl_804C3F76 + offset;
    pItem->mpModel->unk4 = lbl_804C3F7D + offset;
}
