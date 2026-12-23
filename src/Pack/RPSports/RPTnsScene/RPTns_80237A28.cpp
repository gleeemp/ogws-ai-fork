#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPTnsSndObject.h>
#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <Pack/RPSports/RPTnsScene/RPTnsScene.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80214F44.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232118.h>
#include <Pack/RPSystem/RPSysScene.h>
#include <types.h>

// Data left in the retail binary, not yet reproduced from source
struct Unk804BF730;

extern Unk804BF730* lbl_804BF730; // Sports Pack system
extern Unk803C38C8* lbl_804BF770;

// Declarations of functions defined in other units
extern "C" void fn_8022A740(void* pObject, s32 id);
extern "C" bool fn_802341BC(void* pObject, s32 id);
extern "C" bool fn_80234160(void* pObject, s32 id);
extern "C" void fn_80234130(void* pObject, s32 id);
extern "C" void fn_80234128(void* pObject, s32 id);
extern "C" void fn_802287E4(void* pObject, s32 value, s32 flag);
extern "C" void fn_802318E0(void* pObject);
extern "C" s32 fn_801FBE98(void* pObject);
extern "C" void fn_801FBEB4(void* pObject);
extern "C" int fn_80234204(void* pObject, s32 id, s32 value);
extern "C" void fn_802318A4(void* pObject);
extern "C" void fn_801F5634(void* pObject, int a, int b, void* pColor);
extern "C" void fn_80220C08(void* pObject, s32 id, s32 value);
extern "C" void fn_802445D8(void* pObject, s32 id, s32 a, s32 b);
extern "C" void fn_802441A8(void* pObject);
extern "C" void fn_8024B27C(void* pObject, s32 value);
extern "C" bool fn_802340D4(void* pObject);
extern "C" s32 fn_802209C4(void* pObject, s32 id);
extern "C" void fn_802437CC(void* pObject, s32 id, s32 value, void* pContext);
extern "C" void fn_8022AC7C(void* pObject, f32 value);
extern "C" u8* spInstance__13RPSndAudioMgr;
extern "C" void fn_802321A0(void* pObject, s32 value);
extern "C" void fn_80244198(void* pObject);
extern "C" void fn_80228798(void* pObject);
extern "C" void fn_80231E30(void* pObject, s32 value);
extern "C" void fn_802209F4(void* pObject, s32 value);
extern u8 lbl_804C2B50;
extern u8 lbl_804C2B51;
extern u8 lbl_804C2B52;
extern u8 lbl_804C2B53;
extern f32 lbl_804C2B54;
extern f32 lbl_804C2B58;
extern f32 lbl_804C2B60;
extern f32 lbl_804C2B64;
extern u8 lbl_804C2B5C;
extern u8 lbl_804C2B5D;
extern u8 lbl_804C2B5E;
extern u8 lbl_804C2B5F;
extern s32 sTVMode__Q23EGG6Screen;

/**
 * @brief Sports Pack system, as seen by this unit
 */
struct Unk804BF730 {
    u8 pad_00[0x6C]; // offset 0x0, size 0x6C
    u8* field_0x6C;  // offset 0x6C, size 0x4
    u8 pad_70[0x4];  // offset 0x70, size 0x4
    u8* field_0x74;  // offset 0x74, size 0x4
};

// fabricated: the pending sound entries the result pass builds on the stack
struct Unk80237F34Entry {
    s32 mUnk0;
    s32 mUnk4;
};

// TODO(fork): 96.41% registers: the outer item walker's induction pointer is
// pre-offset by four where retail keeps it at the base, so the loop setup differs by
// one instruction; everything else matches slot for slot.
/**
 * @brief Ends the tennis scene
 */
extern "C" void fn_80237F34(void) {
    Unk803C3870* pContext = lbl_804BF768;
    u8* pSystem = (u8*)pContext->mpUnk30;
    u8* pField = (u8*)pContext->mpUnk28;
    u8* pRoot = (u8*)pContext->mppSndObject;
    u8* pPanel = *(u8**)(pField + 0x2C);
    u8* pScene = *(u8**)(pSystem + 0x18);

    if (fn_802341BC(pContext->mpInfoHolder, 0x16B)) {
        s32 mode = *(s32*)(pScene + 0x2D4);
        switch (mode) {
        case 4:
            mode = 1;
            break;
        case 5:
            mode = 2;
            break;
        case 6:
            mode = 3;
            break;
        }

        f32 max = lbl_804C2B54;
        Unk80237F34Entry entries[4];
        s32 count = 0;
        s32 chain = 0;
        u32 offset = 0;

        *(s32*)(*(u8**)((u8*)pContext->mpInfoHolder + 0x178) + 0xAC) = mode;
        *(s32*)(*(u8**)((u8*)pContext->mpUnk30 + 0x10) + 0x10) = mode;

        for (s32 i = 0; i < 4; i++) {
            u8* pEntry = *(u8**)(pRoot + 4 + i * 4);

            if (*(s32*)(pEntry + 0x2C) == 0) {
                s32 twin = i ^ 1;
                u8* pTwin = *(u8**)(pRoot + 4 + twin * 4);

                if (*(s32*)(pTwin + 0x30) == 1) {
                    u8* pWork = *(u8**)(pTwin + 0x38);
                    s32 idx = *(s32*)(pWork + 8);
                    // @bug retail probes p + 4 with p one past the last pushed entry, so the
                    // first probe of each walk reads the slot after the array
                    s32 value = *(s32*)(*(u8**)(pRoot + 0x2AC + idx * 4) + 0x2C);
                    Unk80237F34Entry* pOut =
                        (Unk80237F34Entry*)((u8*)entries + offset);
                    s32 j = count;
                    u8* p = (u8*)pOut;

                    while (--j >= 0) {
                        if (value == *(s32*)(p + 4)) {
                            s32 found = entries[j].mUnk0;

                            if (found >= 4) {
                                idx = found - 4;
                            } else {
                                idx = found + 4;
                            }
                            break;
                        }

                        p -= 8;
                    }

                    fn_80220C08(pRoot, i, idx + 5);
                    count++;
                    offset += 8;
                    pOut->mUnk4 = *(s32*)(*(u8**)(pRoot + 0x2AC + idx * 4) + 0x2C);
                    pOut->mUnk0 = idx;
                } else {
                    u8* pTwin = *(u8**)(pRoot + 4 + (twin ^ 2) * 4);

                    if (*(s32*)(pTwin + 0x30) == 1) {
                        u8* pWork = *(u8**)(pTwin + 0x38);
                        s32 idx = *(s32*)(pWork + 8) + 4;
                        s32 value =
                            *(s32*)(*(u8**)(pRoot + 0x2AC + idx * 4) + 0x2C);
                        Unk80237F34Entry* pOut =
                            (Unk80237F34Entry*)((u8*)entries + offset);
                        s32 j = count;
                        u8* p = (u8*)pOut;

                        while (--j >= 0) {
                            if (value == *(s32*)(p + 4)) {
                                s32 found = entries[j].mUnk0;

                                if (found >= 4) {
                                    idx = found - 4;
                                } else {
                                    idx = found + 4;
                                }
                                break;
                            }

                            p -= 8;
                        }

                        fn_80220C08(pRoot, i, idx + 5);
                        count++;
                        offset += 8;
                        pOut->mUnk4 =
                            *(s32*)(*(u8**)(pRoot + 0x2AC + idx * 4) + 0x2C);
                        pOut->mUnk0 = idx;
                    } else if (*(s32*)(*(u8**)(pRoot + 4 + (i ^ 2) * 4) + 0x30) == 1) {
                        fn_80220C08(pRoot, i, 0x11);
                    } else {
                        fn_80220C08(pRoot, i, i + 0xD);
                    }
                }

                fn_802445D8(pScene, i, -1, 0);
                chain++;
            } else {
                f32 f = *(f32*)(*(u8**)(pEntry + 0x38) + 0x18);

                if (f >= max) {
                    max = f;
                }
            }
        }

        fn_802441A8(pScene);

        if (chain == 4) {
            fn_8024B27C(*(u8**)((u8*)pContext->mpUnk28 + 0x48), 1);
            *(s32*)(*(u8**)((u8*)pContext->mpUnk30 + 0x28) + 0x1C) = 0;
            ((RPSysScene*)lbl_804BF730)->setDimming(false);

            if (pPanel != NULL) {
                fn_8022AC7C(pPanel, lbl_804C2B60);
            }
        } else {
            *(s32*)(*(u8**)((u8*)pContext->mpUnk30 + 0x28) + 0x1C) = 1;

            if (pPanel != NULL) {
                if (fn_802340D4(pContext->mpInfoHolder) != 0) {
                    fn_8022AC7C(pPanel, lbl_804C2B60);
                } else {
                    fn_8022AC7C(pPanel, max / lbl_804C2B64);
                }
            }
        }

        s32 player = lbl_804BF770->mNumPlayers - 1;
        do {
            RPSysCursorDrawMgr::instance()->setPlayerCursorOutOfScreen(
                (RPSysCursorDrawMgr::EPlayer)player);
        } while (--player >= 0);

        RPSysCursorDrawMgr::instance()->finishDpdCheck();

        u8* pHandle = *(u8**)((u8*)spInstance__13RPSndAudioMgr + 0x924);
        if (pHandle != NULL) {
            if (pHandle != NULL) {
                ((RPSndAudioMgrVt*)pHandle)->V04(5);
            }
        }

        u8* pSnd = spInstance__13RPSndAudioMgr;
        if (*(u8*)(pSnd + 0x970) != 0) {
            nw4r::snd::SoundArchive* pArchive =
                *(nw4r::snd::SoundArchive**)(pSnd + 0x100);
            const char* pName = pArchive->GetSoundLabelString(0x47);
            if (pName[0] == 'B' && pName[1] == 'g' && pName[2] == 'm') {
                goto players;
            }
        }

        ((RPSndAudioMgrVt*)pSnd)->V44(pSnd + 0x92C, 0x47);

    players:
        s32 n = 3;
        do {
            fn_802437CC(*(u8**)((u8*)lbl_804BF768->mpUnk30 + 0x14), n,
                        fn_802209C4(lbl_804BF768->mppSndObject, n), lbl_804BF768);
        } while (--n >= 0);
    }

    if (fn_80234204(lbl_804BF768->mpInfoHolder, 0x16E, 0x78) == 0) {
        fn_80234128(lbl_804BF768->mpInfoHolder, 2);
    }
}

/**
 * @brief Updates the tennis scene
 */
// TODO(fork): 95.98% registers: the context lands in r31 where retail keeps it in
// r30 and pScene takes r30 where retail has r31; the 0x195 loop also
// strength-reduces to a base at the last element where retail keeps 0x1E8.
extern "C" void fn_80237CB0(void) {
    Unk803C3870* pContext = lbl_804BF768;
    u8* pSystem = (u8*)pContext->mpUnk30;
    u8* p18 = *(u8**)(pSystem + 0x18);
    u8* p24 = (u8*)pContext->mpInfoHolder;
    u8* pScene = (u8*)pContext->mppSndObject;

    if (fn_802341BC(lbl_804BF768->mpInfoHolder, 0x187)) {
        u8 color[4];

        color[0] = lbl_804C2B5C;
        color[1] = lbl_804C2B5D;
        color[2] = lbl_804C2B5E;
        color[3] = lbl_804C2B5F;
        fn_801F5634(lbl_804BF730->field_0x6C, 7, 1, color);
    }

    if (fn_80234204(lbl_804BF768->mpInfoHolder, 0x188, 1) != 0) {
        return;
    }

    if (fn_802341BC(lbl_804BF768->mpInfoHolder, 0x195)) {
        fn_802321A0(pContext->mpUnk14, 0);

        s32 i = 3;
        do {
            *(s32*)(*(u8**)(pScene + 0x1E8 + i * 4) + 0x64) = 1;
        } while (--i >= 0);
    }

    if (fn_80234204(lbl_804BF768->mpInfoHolder, 0x197, 0x1E) != 0) {
        return;
    }

    if (fn_802341BC(lbl_804BF768->mpInfoHolder, 0x1A8)) {
        fn_80244198(p18);

        s32 p = fn_802340D4(lbl_804BF768->mpInfoHolder);
        if (p != 0) {
            fn_80228798(*(void**)((u8*)pContext->mpUnk14 + 0x18));
            fn_80228798(*(void**)((u8*)pContext->mpUnk14 + 0x1C));
        }
        fn_80231E30(pContext->mpUnk14, p);
    }

    if (*(s32*)((u8*)pContext->mpUnk14 + 0x20) != 0) {
        if (fn_80234204(lbl_804BF768->mpInfoHolder, 0x1AB, 0) != 0) {
            return;
        }
    }

    if (fn_802341BC(lbl_804BF768->mpInfoHolder, 0x1C0)) {
        RPSndAudioMgr::instance()->startSystemSe((unsigned int)0x30);

        fn_802287E4(*(void**)((u8*)pContext->mpUnk14 + 0x18), 0, 1);
        fn_802287E4(*(void**)((u8*)pContext->mpUnk14 + 0x1C), 0, 1);

        u8* pWork = *(u8**)((u8*)pContext->mpUnk14 + 0x18);
        pWork = *(u8**)(pWork + 0x50);
        *(u32*)(pWork + 0x74) |= 2;

        pWork = *(u8**)((u8*)pContext->mpUnk14 + 0x1C);
        pWork = *(u8**)(pWork + 0x50);
        *(u32*)(pWork + 0x74) |= 2;

        fn_802209F4(pScene, 4);
        fn_80234128(lbl_804BF768->mpInfoHolder, 6);
    }
}

/**
 * @brief Starts the tennis scene
 */
extern "C" void fn_80237BCC(void) {
    Unk803C3870* pContext = lbl_804BF768;
    u8* pScene = (u8*)lbl_804BF768->mppSndObject;

    fn_8022A740(pContext->mpUnk3C, 0x33);

    if (fn_802341BC(lbl_804BF768->mpInfoHolder, 0x1DF)) {
        u8* pObject = (u8*)pContext->mpUnk14;
        u8* pChild = *(u8**)(pObject + 0x18);
        u8* pState = *(u8**)(pChild + 0x60);

        *(s32*)(pState + 0x60) = *(s32*)(pScene + 0x4);

        fn_802287E4(*(u8**)((u8*)pContext->mpUnk14 + 0x18), 4, 0);
        fn_801FBEB4(lbl_804BF730->field_0x74);
        fn_802318E0(pContext->mpUnk14);
    }

    if (fn_80234160(lbl_804BF768->mpInfoHolder, 0x1E2)) {
        bool isFinished = fn_801FBE98(lbl_804BF730->field_0x74) == 0;

        if (isFinished) {
            return;
        }

        fn_80234130(lbl_804BF768->mpInfoHolder, 0x1E2);
    }

    fn_80234128(lbl_804BF768->mpInfoHolder, 4);
}

struct Unk80237A28Node {
    u8 pad_00[0x14];
    s32 mUnk14; // at 0x14
};
struct Unk80237A28Mid {
    u8 pad_00[0x38];
    Unk80237A28Node* mpUnk38; // at 0x38
};
struct Unk80237A28Owner {
    u8 pad_00[0x4];
    Unk80237A28Mid* mpUnk04; // at 0x4
};
struct Unk80237A28View {
    u8 pad_00[0x5C];
    f32 mUnk5C; // at 0x5C
    u8 pad_60[0x10];
    s32 mUnk70; // at 0x70
};
struct Unk80237A28Sub {
    u8 pad_00[0x50];
    Unk80237A28View* mpUnk50; // at 0x50
};
struct Unk80237A28Obj {
    u8 pad_00[0x18];
    Unk80237A28Sub* mpUnk18; // at 0x18
};
struct Unk80237A28Ctx {
    u8 pad_00[0x14];
    Unk80237A28Obj* mpUnk14;   // at 0x14
    Unk80237A28Owner* mpUnk18; // at 0x18
    u8 pad_1C[0x8];
    void* mpUnk24; // at 0x24
};
struct Unk80237A28Mode {
    u8 pad_00[0x8];
    s32 mUnk08; // at 0x8
};

/**
 * @brief Updates the tennis scene
 */
extern "C" void fn_80237A28(void) {
    Unk803C3870* pContext = lbl_804BF768;

    if (fn_802341BC(pContext->mpInfoHolder, 0x1F8)) {
        void* pMgr = lbl_804BF730->field_0x6C;
        u8 color[4] = {lbl_804C2B50, lbl_804C2B51, lbl_804C2B52, lbl_804C2B53};

        fn_801F5634(pMgr, 7, 1, color);
    }

    if (fn_80234204(lbl_804BF768->mpInfoHolder, 0x1F9, 1) == 0) {
        if (fn_802341BC(lbl_804BF768->mpInfoHolder, 0x216)) {
            fn_802287E4(pContext->mpUnk14->mpUnk18, 0, 0);
            f32 value = lbl_804C2B54;
            pContext->mpUnk14->mpUnk18->mpActor->mUnk70 = 0;

            RPTnsSndSub* p = pContext->mppSndObject[1]->mpUnk38;

            if (p->mUnk14 != 0 && sTVMode__Q23EGG6Screen == 0 &&
                lbl_804BF770->mUnk08 == 2) {
                value = lbl_804C2B58;
            }

            pContext->mpUnk14->mpUnk18->mpActor->mUnk5C = value;
            fn_802318A4(pContext->mpUnk14);
        }

        if (fn_80234204(lbl_804BF768->mpInfoHolder, 0x219, 0x1E) == 0) {
            switch (lbl_804BF770->mUnk08) {
            case 1:
                fn_80234128(lbl_804BF768->mpInfoHolder, 0xF);
                break;
            case 2:
                fn_80234128(lbl_804BF768->mpInfoHolder, 0x14);
                break;
            case 3:
                fn_80234128(lbl_804BF768->mpInfoHolder, 0x19);
                break;
            }
        }
    }
}
