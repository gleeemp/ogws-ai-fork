// Behaviour-equivalent tier: the golf main scene's reset of its systems for the current mode,
// written from the disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>

// The unit's own object, as RPGolMain.cpp declares it (only the fields this body reaches)
struct UnkGolMain {
    u8 pad_0x00[0x10];  // offset 0x0, size 0x10
    u8 field_0x10;      // offset 0x10, size 0x1
    u8 pad_0x11[0x7];   // offset 0x11, size 0x7
};

// The object at lbl_804BF918: only the word the reset clears is named
struct UnkGolResetObj {
    u8 pad_0x000[0x604];  // offset 0x0, size 0x604
    u32 field_0x604;      // offset 0x604, size 0x4
};

// Block of data copied into the sound manager
struct UnkGolSndBlock {
    u32 unk[12];  // offset 0x0, size 0x30
};

// Declarations of functions defined in other units
extern "C" void fn_802BAD34(void* pObj);
extern "C" void fn_80292FA4(void* pObj);
extern "C" int fn_8028ED30(void* pObj);
extern "C" void fn_802A28DC(void* pObj);
extern "C" void fn_802AC238(void* pObj);
extern "C" void fn_8028F424(void* pObj);
extern "C" void fn_8029B554(void* pObj, int arg);
extern "C" void fn_8029B43C(void* pObj);
extern "C" void fn_8028F0E8(void* pObj);
extern "C" void fn_80292F18(void* pObj);
extern "C" void fn_80292C7C(void* pObj);
extern "C" void fn_802A2F14(void* pObj);
extern "C" void fn_802922F8(void* pObj);
extern "C" void fn_8029B57C(void* pObj);
extern "C" void fn_802A2CB4(void* pObj);
extern "C" void fn_80294A24(void* pObj);

extern UnkGolResetObj* lbl_804BF918;
extern void* lbl_804BF860;
extern void* lbl_804BF868;
extern void* lbl_804BF870;
extern void* lbl_804BF890;
extern void* lbl_804BF8D0;
extern void* lbl_804BF920;
extern void* lbl_804BF948;

/**
 * @brief Resets the golf systems for the current scene mode
 *
 * @param pObj Object
 */
extern "C" void fn_8028E158(UnkGolMain* pObj) {
    fn_802BAD34(lbl_804BF948);
    lbl_804BF918->field_0x604 = 0;
    fn_80292FA4(lbl_804BF868);

    if (pObj->field_0x10 == 0) {
        if (fn_8028ED30(lbl_804BF860) == 0) {
            fn_802A28DC(lbl_804BF8D0);
        }

        fn_802AC238(lbl_804BF920);
        fn_8028F424(lbl_804BF860);

        for (s32 i = 0; i < 4; i++) {
            fn_8029B554(lbl_804BF890, i == 3);
        }

        fn_8029B43C(lbl_804BF890);
        fn_8028F0E8(lbl_804BF860);

        RPSndAudioMgr* pSnd = RPSndAudioMgr::instance();
        u8* pMgr = (u8*)pSnd;
        u8* p = *(u8**)((u8*)lbl_804BF860 + 0xC);
        s32 count = *(s32*)(pMgr + 0x850);
        UnkGolSndBlock* pSrc = *(UnkGolSndBlock**)(p + 0x44);

        if (count > 0) {
            *(UnkGolSndBlock*)(pMgr + 0x758) = *pSrc;
        }

        fn_80292F18(lbl_804BF868);
        fn_80292C7C(lbl_804BF868);
        fn_802A2F14(lbl_804BF8D0);
    } else {
        fn_802AC238(lbl_804BF920);
    }

    fn_802922F8(lbl_804BF868);
    fn_8029B57C(lbl_804BF890);
    fn_802A2CB4(lbl_804BF8D0);
    fn_80294A24(lbl_804BF870);
}
