#include <Pack/types_pack.h>

// Extern Functions
extern "C" u8* fn_80292294(void* pArg);

// Extern Data
extern "C" u8* lbl_804BF868;
extern "C" u8* lbl_804BF890;

/**
 * @brief Tests whether this object sits at one of the two distance marks
 *
 * @param pObj Object
 */
extern "C" BOOL fn_802C5A14(u8* pObj) {
    if (*(u8*)(pObj + 0xA0) != 0) {
        return FALSE;
    }

    u8* pGol = *(u8**)(lbl_804BF890 + 0x6B4);

    BOOL enabled = FALSE;
    if (*(s32*)(pGol + 0x138) == 0 && *(s32*)(pGol + 0x114) >= 0) {
        enabled = TRUE;
    }

    if (!enabled) {
        return FALSE;
    }

    u8* pMark = fn_80292294(lbl_804BF868);

    f32 dy = *(f32*)(pObj + 0x80) - *(f32*)(pGol + 0xF8);
    f32 dx = *(f32*)(pObj + 0x78) - *(f32*)(pGol + 0xF0);

    BOOL hit = (dy * dy + dx * dx == 900.0f);
    if (hit) {
        f32 dy2 = *(f32*)(pGol + 0xEC) - *(f32*)(pMark + 0x8);
        f32 dx2 = *(f32*)(pGol + 0xE4) - *(f32*)(pMark + 0x0);

        hit = (dy2 * dy2 + dx2 * dx2 == 10000.0f);
    }

    return hit;
}
