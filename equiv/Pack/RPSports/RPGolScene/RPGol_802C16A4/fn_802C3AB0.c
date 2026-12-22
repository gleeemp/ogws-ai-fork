#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolWind.h>
#include <Pack/RPSports/RPGolScene/RPGol_802C16A4.h>

extern "C" RPGolWindManager* lbl_804BF920;
extern "C" RPGolWind948* lbl_804BF948;
extern "C" RPGolWindCtxHolder* lbl_804BF890;
extern "C" RPGolWind868* lbl_804BF868;
extern "C" RPGolWind8D0* lbl_804BF8D0;

extern "C" void fn_802AB30C(void*);
extern "C" s32 fn_802AB198(void*, s32, s32);
extern "C" s32 fn_802AB230(void*, s32, s32);
extern "C" s32 fn_802AB2D4(void*);
extern "C" s32 fn_802AB2B8(void*);
extern "C" s32 fn_802AB2F4(void*);
extern "C" s32 fn_802ABD38(void);
extern "C" void fn_802ABD50(void);
extern "C" void fn_802AC0E4(s32);
extern "C" void fn_802AC2A0(void*);
extern "C" void fn_802A0128(s32);
extern "C" void fn_802A2250(void*);
extern "C" void fn_802A2620(void*);
extern "C" void fn_8028ED90(void*);
extern "C" void fn_8029B29C(void*, void*);
extern "C" void fn_8029E62C(void*, s32);
extern "C" void fn_8029F0A0(void*, s32, s32);
extern "C" void fn_8029FFD8(void*);
extern "C" void fn_802B51C4(void);
extern "C" s32 fn_802BAACC(RPGolWind948*, s32);
extern "C" void fn_802BABE8(RPGolWind948*, s32, s32);
extern "C" void fn_802C16A4(void*);
extern "C" void fn_802C1B30(void*);
extern "C" void fn_802C1FC0(void*);

/**
 * @brief Advances the golf wind scene one step from the message stream
 *
 * @param pStream Message stream
 */
extern "C" void fn_802C3AB0(RPGolBitStream* pStream) {
    fn_802AB30C(pStream);

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        RPGolWindGroup08* pGroup = lbl_804BF920->mpGroup08;
        fn_8029B29C(lbl_804BF890, lbl_804BF920);
        pGroup->mF0 = 0;
        pGroup->mF1 = 0;
        pGroup->mF2 = 0;
        pGroup->mF4 = 0;

        fn_802BABE8(lbl_804BF948, 2, 1);
        lbl_804BF948->mpSound->m38 = 0;
        lbl_804BF868->m6C = 1;
        lbl_804BF868->m88 = 1;
        fn_8028ED90(lbl_804BF868);
        fn_802B51C4();
        lbl_804BF8D0->m344 = 1;
        fn_802A2250(lbl_804BF8D0);
    }

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        RPGolWindGroup08* pGroup = lbl_804BF920->mpGroup08;
        if (lbl_804BF8D0->m4F0 != 0) {
            fn_802BABE8(lbl_804BF948, 0xD, 1);
            lbl_804BF948->mpSound->mC8 = 0;
            pGroup->mE0 = 1;
        } else {
            fn_802BABE8(lbl_804BF948, 0xD, 0);
            pGroup->mE0 = 0;
        }
    }

    if (fn_802AB2F4(pStream) != 0) {
        fn_802C16A4(lbl_804BF920->mpGroup08);
    }

    s32 flag = 0;
    if (lbl_804BF8D0->m4F0 != 0 || fn_802BAACC(lbl_804BF948, 0xD) == 0) {
        flag = 1;
    }
    if (fn_802AB198(pStream, flag, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        fn_8029E62C(lbl_804BF8D0->mp334, 0);
        lbl_804BF8D0->m33D = 1;
    }

    if (fn_802AB2F4(pStream) != 0) {
        fn_802A2620(lbl_804BF8D0);
        fn_802ABD50();
    }

    RPGolWindCtx* pCtx = lbl_804BF890->mpCtx;
    flag = 0;
    if (pCtx->m5C == 0 || fn_802ABD38() != 0) {
        flag = 1;
    }
    if (fn_802AB198(pStream, flag, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        fn_802AC0E4(0);
    }

    if (fn_802AB2F4(pStream) != 0) {
        fn_802C1B30(lbl_804BF920->mpGroup08);
    }

    flag = 0;
    if (pCtx->m5C != 0 && pCtx->m98 == 0) {
        flag = 1;
    }
    if (fn_802AB198(pStream, flag, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        fn_802C1FC0(lbl_804BF920->mpGroup08);
        fn_8029FFD8(lbl_804BF8D0->mp334);
    }

    if (fn_802AB230(pStream, 0x2D, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        fn_802BABE8(lbl_804BF948, 2, 0);
        fn_8029F0A0(lbl_804BF8D0->mp334, 0, 0);
        if (lbl_804BF8D0->mp334->m24 == 3) {
            fn_802A0128(4);
        }
    }

    if (lbl_804BF8D0->mp334->m24 == 2) {
        fn_802AC2A0(&lbl_804BF920->mpGroup08->mStates[4]);
    } else {
        fn_802AC2A0(&lbl_804BF920->mpGroup08->mStates[5]);
    }
}
