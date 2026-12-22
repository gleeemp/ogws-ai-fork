#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/types_pack.h>

// Behaviour-equivalent tier: the per-frame update of the scene's sound and
// display state, run from the scene's state dispatch.
// Declarations as the unit RPTns_802356E4 declares them.

extern "C" bool fn_802341BC(void* pObj, s32 id);
extern "C" int fn_80234204(void* pObj, s32 id, s32 value);
extern "C" void fn_801F8750(void* pObj);
extern "C" void fn_802474E4(void* pObj);
extern "C" void fn_801E746C(void* pObj, u16 value);
extern "C" void fn_801E7440(void* pObj);

extern "C" Unk80244BF768* lbl_804BF768;
extern Unk804BF730* lbl_804BF730;
extern "C" u8* lbl_804BF708;
extern "C" f32 lbl_804C2AF0;
extern "C" f32 lbl_804C2AF4;
extern "C" f32 lbl_804C2AF8;

extern "C" void fn_802356E4() {
    u8* pBase = (u8*)lbl_804BF768;
    u8* p24 = *(u8**)(pBase + 0x24);
    u8* p18 = *(u8**)(pBase + 0x18);
    u8* p184 = *(u8**)(p24 + 0x184);

    if (fn_802341BC(p24, 0x124)) {
        *(u32*)(*(u8**)(p18 + 8) + 0xC0) &= ~1;
    }

    if (fn_80234204(p24, 0x127, 0x3C) == 0) {
        if (fn_802341BC(p24, 0x131)) {
            fn_801F8750(*(void**)((u8*)lbl_804BF730 + 0x70));
            RPSndAudioMgr::instance()->stopStream(5);
        }

        if (fn_80234204(p24, 0x134, 0xB4) == 0) {
            if (fn_802341BC(p24, 0x13B)) {
                fn_802474E4(*(void**)(*(u8**)(pBase + 0x30) + 0x20));
            }

            f32 value = *(f32*)(p184 + 0x48) * lbl_804C2AF0;
            int rounded;

            if (value >= lbl_804C2AF8) {
                rounded = (int)(value + lbl_804C2AF4);
            } else {
                rounded = (int)(value - lbl_804C2AF4);
            }

            fn_801E746C(lbl_804BF708, (u16)rounded);
            fn_801E7440(lbl_804BF708);
        }
    }
}
