#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPSndObject.h>
#include <Pack/RPSports/RPGolScene/RPGolWind.h>
#include <Pack/RPSports/RPGolScene/RPGol_802C16A4.h>

extern "C" RPGolWindManager* lbl_804BF920;
extern "C" RPGolWind948* lbl_804BF948;
extern "C" u8* lbl_804BF850;
extern "C" u8* lbl_804BF860;

extern "C" void fn_802AB30C(void*);
extern "C" s32 fn_802ABD08();
extern "C" s32 fn_802AB198(void*, s32, s32);
extern "C" s32 fn_802AB230(void*, s32, s32);
extern "C" s32 fn_802AB2D4(void*);
extern "C" s32 fn_802AB2B8(void*);
extern "C" s32 fn_802AB138(void*);
extern "C" void fn_802AB144(void*);
extern "C" s32 fn_802BAACC(RPGolWind948*, s32);
extern "C" void fn_802C2604(void*);
extern "C" void fn_802AC2A0(void*);
extern "C" void fn_8028EE18(u8*);
extern "C" void fn_8028E098(u8*);

//! fabricated: the object lbl_804BF850 points at is still unnamed (R7); the
//! golf scene code only reads and writes the flag byte at 0x11
//! (RPGolPlayerManager.cpp reads the same byte).
struct RPGolSceneFlags {
    u8 unk00[0x11]; // at 0x0
    u8 mFlag;       // at 0x11
};

/**
 * @brief Updates the golf scene's stream sound and shot state
 *
 * @param pStream Message stream
 */
extern "C" void fn_802C2E08(RPGolBitStream* pStream) {
    fn_802AB30C(pStream);

    if (fn_802AB198(pStream, fn_802ABD08() < 0x12A, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        RPSndObjMgr::stopAllActorSound(0x3C);
    }

    if (fn_802AB230(pStream, 0x14, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        fn_802AB144(pStream);
    }

    if (fn_802AB230(pStream, 1, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        ((RPGolSceneFlags*)lbl_804BF850)->mFlag = 1;
        fn_8028EE18(lbl_804BF860);
        fn_8028E098(lbl_804BF850);
        RPSndAudioMgr::instance()->startStream(0x69);
    }

    if (fn_802AB198(pStream, fn_802AB138(pStream) == 0, 0) != 0) {
        return;
    }

    if (fn_802AB230(pStream, 0x1E, 0) != 0) {
        return;
    }

    if (fn_802AB2D4(pStream) != 0 && fn_802AB2B8(pStream) != 0) {
        fn_802C2604(lbl_804BF920->mpGroup08);
    }

    s32 state = fn_802BAACC(lbl_804BF948, 0xB);
    if (fn_802AB198(pStream, state == 0, 0) != 0) {
        return;
    }

    if (fn_802AB230(pStream, 1, 0) != 0) {
        return;
    }

    fn_802AC2A0(&lbl_804BF920->mpGroup08->mStates[10]);
}
