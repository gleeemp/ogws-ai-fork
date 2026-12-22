// Behaviour-equivalent tier: the bowling scene's menu-input and audio-listener update, written from the disassembly;
// certified by equiv_test, not by bytes.
#include <egg/audio/eggAudioFxMgr.h>
#include <egg/prim/eggAssert.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPBowScene/RPBowScene.h>
#include <Pack/RPKernel.h>
#include <Pack/types_pack.h>

extern "C" void fn_80347B58(void* pPad);
extern "C" void* getNthController__Q23EGG17CoreControllerMgrFi(void* pMgr, int index);
extern "C" void* sInstance__Q23EGG17CoreControllerMgr;
extern "C" void fn_80313CCC(RPBowScene* pScene, int mode);
extern "C" void fn_8034F984(void* pObj);
extern void* lbl_804BFA00;

//! @brief Flags word of the first controller, read at each use as retail does
static inline u32 ButtonFlags() {
    return *(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 0) + 0x18);
}


class IUnk0x120V1 {
public:
    virtual void V0();
    virtual void V1();
};

struct Unk30Bytes {
    u32 unk_00[12];
};

static inline void SetAudioListenerMatrix(RPSndAudioMgr* pMgr, Unk30Bytes* pSrc) {
    if (*(s32*)((u8*)pMgr + 0x850) > 0) {
        EGG_ASSERT_LINE(107, *(s32*)((u8*)pMgr + 0x850) > 0);
        *(Unk30Bytes*)((u8*)pMgr + 0x758) = *pSrc;
    }
}

extern "C" void fn_803136E8(RPBowScene* pScene) {
    fn_80347B58(pScene->unkPtr_0x114);

    switch (pScene->unk_0x118) {
    case -1:
        if (ButtonFlags() & 0x8) {
            pScene->unk_0x11C--;
        }
        if (ButtonFlags() & 0x4) {
            pScene->unk_0x11C++;
        }
        if (pScene->unk_0x11C < 0) {
            pScene->unk_0x11C = 0x10;
        }
        if (pScene->unk_0x11C > 0x10) {
            pScene->unk_0x11C = 0;
        }
        if (pScene->unk_0x11C < 5 &&
            (ButtonFlags() & 0x800)) {
            fn_80313CCC(pScene, pScene->unk_0x11C);
        }
        if (pScene->unk_0x11C >= 0xC && pScene->unk_0x11C <= 0xF) {
            if ((ButtonFlags() & 0x800) ||
                (ButtonFlags() & 0x1) ||
                (ButtonFlags() & 0x2)) {
                bool v = (((u8*)pScene)[0x100 + pScene->unk_0x11C] == 0);
                ((u8*)pScene)[0x100 + pScene->unk_0x11C] = v;
            }
        }
        if (pScene->unk_0x11C == 8) {
            if ((ButtonFlags() & 0x800) ||
                (ButtonFlags() & 0x1) ||
                (ButtonFlags() & 0x2)) {
                bool v_unk_0x128 = (pScene->unk_0x128 == 0);
                pScene->unk_0x128 = v_unk_0x128;
            }
        }
        if (pScene->unk_0x11C == 9) {
            if ((ButtonFlags() & 0x800) ||
                (ButtonFlags() & 0x1) ||
                (ButtonFlags() & 0x2)) {
                bool v_unk_0x110 = (pScene->unk_0x110 == 0);
                pScene->unk_0x110 = v_unk_0x110;
            }
        }
        if (pScene->unk_0x11C == 0xB) {
            if ((ButtonFlags() & 0x800) ||
                (ButtonFlags() & 0x1) ||
                (ButtonFlags() & 0x2)) {
                bool v_unk_0x111 = (pScene->unk_0x111 == 0);
                pScene->unk_0x111 = v_unk_0x111;
            }
        }
        if (pScene->unk_0x11C == 7) {
            if ((ButtonFlags() & 0x800) ||
                (ButtonFlags() & 0x2)) {
                if (++pScene->unk_0x124 > 4) {
                    pScene->unk_0x124 = 1;
                }
            }
            if (ButtonFlags() & 0x1) {
                if (--pScene->unk_0x124 < 1) {
                    pScene->unk_0x124 = 4;
                }
            }
        }
        if (pScene->unk_0x11C == 5) {
            if ((ButtonFlags() & 0x800) ||
                (ButtonFlags() & 0x2)) {
                if (++pScene->unk_0x12C > 0x13) {
                    pScene->unk_0x12C = -1;
                }
            }
            if (ButtonFlags() & 0x1) {
                pScene->unk_0x12C--;
                if (pScene->unk_0x12C < -1) {
                    pScene->unk_0x12C = 0x13;
                }
            }
        }
        if (pScene->unk_0x11C == 0xA) {
            if ((ButtonFlags() & 0x800) ||
                (ButtonFlags() & 0x2)) {
                if (++pScene->unk_0x130 > 0x1D) {
                    pScene->unk_0x130 = -1;
                }
            }
            if (ButtonFlags() & 0x1) {
                pScene->unk_0x130--;
                if (pScene->unk_0x12C < -1) {
                    pScene->unk_0x130 = 0x13;
                }
            }
        }
        if (pScene->unk_0x11C == 6) {
            if ((ButtonFlags() & 0x800) ||
                (ButtonFlags() & 0x1) ||
                (ButtonFlags() & 0x2)) {
                bool v_unk_0x138 = (pScene->unk_0x138 == 0);
                pScene->unk_0x138 = v_unk_0x138;
            }
        }
        if (pScene->unk_0x11C == 0x10) {
            if ((ButtonFlags() & 0x800) ||
                (ButtonFlags() & 0x1) ||
                (ButtonFlags() & 0x2)) {
                bool v_unk_0x112 = (pScene->unk_0x112 == 0);
                pScene->unk_0x112 = v_unk_0x112;
            }
        }
        break;
    }

    if (pScene->unkPtr_0x120 != NULL) {
        for (int i = 0; i < pScene->unk_0x134; i++) {
            ((IUnk0x120V1*)pScene->unkPtr_0x120)->V1();
        }
    }

    *(u8*)((u8*)pScene->unkPtr_0xA0 + 0x499) = pScene->unk_0x111;

    getNthController__Q23EGG17CoreControllerMgrFi(sInstance__Q23EGG17CoreControllerMgr, 3);

    SetAudioListenerMatrix(RPSndAudioMgr::instance(), (Unk30Bytes*)pScene->unkPtr_0xEC);

    fn_8034F984(lbl_804BFA00);
}
