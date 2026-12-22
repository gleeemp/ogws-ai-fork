// Behaviour-equivalent tier: converts a position in the scene to a screen cell.
#include <Pack/types_pack.h>

#include <nw4r/math/math_arithmetic.h>

#include <Pack/RPSports/RPTnsScene/RPTns_8023A7D4.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>

// Declarations of data defined in other units
extern "C" f32 lbl_804C2BA8;
extern "C" f32 lbl_804C2BAC;

/**
 * @brief Converts a position in the scene to a screen cell
 *
 * @param x Scene position on the X axis
 * @param y Scene position on the Y axis
 * @param pCellX Cell on the X axis
 * @param pCellY Cell on the Y axis
 */
extern "C" void fn_8023964C(void*, f32 x, f32 y, s32* pCellX, s32* pCellY) {
    s32 cellX = (s32)((x + lbl_804C2BA8) * lbl_804C2BAC);

    if (cellX < 0) {
        cellX = 0;
    } else if (cellX >= 0x50) {
        cellX = 0x4F;
    }

    s32 cellY = (s32)(y * lbl_804C2BAC);

    if (cellY < 0) {
        cellY = 0;
    } else if (cellY >= 0x10) {
        cellY = 0xF;
    }

    *pCellX = cellX;
    *pCellY = cellY;
}
