#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolClub.h>

// Extern Functions
extern "C" void fn_802A7B80(RPGolClubItem* pObj, int arg1);
extern "C" void fn_802AA6B0();

// Extern Data
extern "C" u8 lbl_803C7FE8[];

extern "C" f32 lbl_804A8D68[0x12];
extern "C" f32 lbl_804C4560;
extern "C" f32 lbl_804C457C;

/**
 * @brief Constructor
 *
 * @param pObj Object
 */
extern "C" RPGolClubItem* fn_802AFCE8(RPGolClubItem* pObj) {
    fn_802A7B80(pObj, 2);

    *(u8**)pObj = lbl_803C7FE8;

    lbl_804A8D68[0] = lbl_804C4560;
    lbl_804A8D68[1] = lbl_804C4560;
    lbl_804A8D68[2] = lbl_804C457C;
    lbl_804A8D68[3] = lbl_804C457C;
    lbl_804A8D68[4] = lbl_804C4560;
    lbl_804A8D68[5] = lbl_804C4560;
    lbl_804A8D68[6] = lbl_804C4560;
    lbl_804A8D68[7] = lbl_804C4560;
    lbl_804A8D68[8] = lbl_804C4560;
    lbl_804A8D68[9] = lbl_804C4560;
    lbl_804A8D68[10] = lbl_804C4560;
    lbl_804A8D68[11] = lbl_804C4560;
    lbl_804A8D68[12] = lbl_804C4560;
    lbl_804A8D68[13] = lbl_804C4560;
    lbl_804A8D68[14] = lbl_804C4560;
    lbl_804A8D68[15] = lbl_804C4560;
    lbl_804A8D68[16] = lbl_804C4560;

    fn_802AA6B0();

    return pObj;
}
