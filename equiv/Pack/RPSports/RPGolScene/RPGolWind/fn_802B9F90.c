// Behaviour-equivalent tier: a scripted wind step of the golf scene. It arms the entry's
// two program counters, and once the field's shot is due: selects the current wind entry,
// drops the sound state to idle, sums the ten entry winds into the sound's speed, maps each
// pair of entries to a sound state, sets the timers and flags and refreshes the field, the
// sound object and the player. It then advances the shot's second and third counters, stops
// the stream sound, plays the wind sound for the current entry, and on the next counter
// selects the field's state object.
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>

extern RPGolWindManager* lbl_804BF920;
extern RPGolWind948* lbl_804BF948;
extern RPGolWind868* lbl_804BF868;
extern RPGolWind8D0* lbl_804BF8D0;
extern RPGolWindCtxHolder* lbl_804BF890;
extern RPGolWindSndMgr* spInstance__13RPSndAudioMgr;

extern "C" void fn_802AB30C(void* pObj);
extern "C" s32 fn_802AB2D4(void* pObj);
extern "C" s32 fn_802AB2B8(void* pObj);
extern "C" s32 fn_802AB2F4(void* pObj);
extern "C" s32 fn_802AB198(void* pObj, u32 arg1, s32 arg2);
extern "C" s32 fn_802AB230(void* pObj, u32 arg1, s32 arg2);
extern "C" void fn_802AC0E4(s32 arg);
extern "C" void fn_80290F98(void* pObj, s32 arg1, s32 arg2);
extern "C" void fn_802BABE8(void* pObj, s32 arg1, s32 arg2);
extern "C" void* fn_8028ED90();
extern "C" void fn_802B51C4();
extern "C" void fn_8029E62C(void* pObj, s32 flag);
extern "C" void fn_802A2620(void* pObj);
extern "C" void fn_802ABD50();
extern "C" s32 fn_802ABD38();
extern "C" void fn_802B8FDC(RPGolWindField* pObj);
extern "C" void fn_802B936C(RPGolWindField* pObj);
extern "C" void fn_802AC2A0(void* pState);

//! Undefined marker the field keeps in an entry when no wind is set
#define WIND_NONE (-0x270F)

/**
 * @brief Maps an entry's wind value to the sound state it selects
 */
static u8 windStateFor(s32 value) {
    if (value == WIND_NONE) {
        return 0;
    }
    if (value == 0) {
        return 2;
    }
    if (value == 100) {
        return 4;
    }
    return 3;
}

/**
 * @brief Sums the ten entry winds, skipping the undefined ones
 */
static s32 sumWinds(const s32* pEntries) {
    s32 sum = 0;

    for (s32 i = 0; i < 10; i++) {
        if (pEntries[i] != WIND_NONE) {
            sum += pEntries[i];
        }
    }

    return sum;
}

/**
 * @brief Initializes the wind state and updates the shot
 *
 * @param pThis Object
 */
extern "C" void fn_802B9F90(void* pThis) {
    fn_802AB30C(pThis);

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        RPGolWindField* pField = lbl_804BF920->mpField;
        fn_802AC0E4(pField->mIndex == 0);
        fn_80290F98(lbl_804BF868, pField->mD8[pField->mIndex],
                    pField->m100[pField->mIndex]);
        pField->mD4 = 0;
        pField = lbl_804BF920->mpField;
        fn_802BABE8(lbl_804BF948, 2, 1);

        RPGolWindSound* pSound = lbl_804BF948->mpSound;
        pSound->m34 = 0;
        pSound->m38 = 0;
        pSound->m50 = (f32)sumWinds(pField->mEntries);

        s32 offset = 0;
        s32 entry = 0;
        for (s32 i = 0; i < 5; i++) {
            pSound->mStates[offset++] = windStateFor(pField->mEntries[entry]);
            pSound->mStates[offset++] = windStateFor(pField->mEntries[entry + 1]);
            entry += 2;
        }

        pSound->mBC = 0;
        pField->m128 = 0x6E;
        pField->m12C = 0;
        lbl_804BF868->m6C = 1;
        lbl_804BF868->m88 = 1;
        fn_8028ED90();
        fn_802B51C4();

        lbl_804BF8D0->m344 = 1;
        fn_8029E62C(lbl_804BF8D0->mp334, 0);
        lbl_804BF8D0->m33D = 1;
    }

    if (fn_802AB2F4(pThis) != 0) {
        fn_802A2620(lbl_804BF8D0);
        fn_802ABD50();
        fn_802B8FDC(lbl_804BF920->mpField);
    }

    RPGolWindCtx* pCtx = lbl_804BF890->mpCtx;
    s32 flag = 0;
    if (pCtx->m5C == 0 || fn_802ABD38() != 0) {
        flag = 1;
    }

    if (fn_802AB198(pThis, flag, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        fn_802AC0E4(0);

        nw4r::snd::detail::BasicSound* pSound = spInstance__13RPSndAudioMgr->mpStreamSound;
        if (pSound != NULL) {
            pSound->Stop(5);
        }
    }

    RPGolWindField* pField = lbl_804BF920->mpField;
    if (fn_802AB198(pThis, pField->mEntries[pField->mIndex] == WIND_NONE, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pThis) != 0 && fn_802AB2B8(pThis) != 0) {
        fn_802B936C(lbl_804BF920->mpField);
    }

    if (fn_802AB230(pThis, 0x2D, 0) != 0) {
        return;
    }

    fn_802AC2A0(lbl_804BF920->mpField->unk68);
}
