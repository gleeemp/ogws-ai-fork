#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPAudio/RPTnsSndObject.h>
#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/RPSports/RPTnsScene/RPTnsScene.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80214F44.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802281FC.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80232118.h>
#include <Pack/RPSystem/RPSysScene.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80234488.h>
#include <Pack/RPSports/RPTnsScene/RPTns_8023F968.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802434B0.h>
#include <types.h>

// Data left in the retail binary, not yet reproduced from source
extern Unk803C38C8* lbl_804BF770;

// Declarations of functions defined in other units
extern "C" void fn_8022A740(void* pObject, s32 id);
extern "C" bool fn_802341BC(void* pObject, s32 id);
extern "C" bool fn_80234160(void* pObject, s32 id);
extern "C" void fn_80234130(void* pObject, s32 id, s32 value);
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
extern u8 lbl_804C2B5C;
extern u8 lbl_804C2B5D;
extern u8 lbl_804C2B5E;
extern u8 lbl_804C2B5F;
extern s32 sTVMode__Q23EGG6Screen;

// fabricated: inline getter hypothesis for the sound-object table; retail reads
// the table through a call in every function of this unit, and only the call form
// gives the state functions their callee-saved registers
static inline RPTnsSndObject** GetSoundObjects(Unk803C3870* pObj) {
    return pObj->mppSndObject;
}

// fabricated: the pending sound entries the result pass builds on the stack
struct Unk80237F34Entry {
    s32 mUnk0;
    s32 mUnk4;
};

// TODO(fork): 97.62% registers: 50 of 288 words differ and all but two only in the
// callee-saved identity. Retail keeps the context in r26 where ours gives it r30, the item
// walker in r27 against r26, the sound-object table in r30 against r27, and the scan-loop
// offset and entry address exchange r20/r25. The other pair is the walk's tail, where the
// counter decrement comes before the pointer step in retail and after it here.
/**
 * @brief Ends the tennis scene
 */
void Unk803C4878::unk0C() {
    Unk803C3870* pContext = lbl_804BF768;
    u8* pField = (u8*)pContext->mpUnk28;
    u8* pSystem = (u8*)pContext->mpUnk30;
    u8* pScene = *(u8**)(pSystem + 0x18);
    u8* pPanel = *(u8**)(pField + 0x2C);
    u8* pRoot = (u8*)GetSoundObjects(pContext);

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

        Unk80237F34Entry entries[4];
        f32 max = 0.0f;
        u8* pCur = pRoot;
        u32 offset = 0;
        s32 count = 0;
        s32 chain = 0;

        *(s32*)(*(u8**)((u8*)pContext->mpInfoHolder + 0x178) + 0xAC) = mode;
        *(s32*)(*(u8**)((u8*)pContext->mpUnk30 + 0x10) + 0x10) = mode;

        for (s32 i = 0; i < 4; i++, pCur += 4) {
            u8* pEntry = *(u8**)(pCur + 4);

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
                    u8* p = (u8*)pOut;
                    s32 j = count;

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
                        u8* p = (u8*)pOut;
                        s32 j = count;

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
                fn_8022AC7C(pPanel, 1.0f);
            }
        } else {
            *(s32*)(*(u8**)((u8*)pContext->mpUnk30 + 0x28) + 0x1C) = 1;

            if (pPanel != NULL) {
                if (fn_802340D4(pContext->mpInfoHolder) != 0) {
                    fn_8022AC7C(pPanel, 1.0f);
                } else {
                    fn_8022AC7C(pPanel, max / 1000.0f);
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
            s32 id = fn_802209C4(lbl_804BF768->mppSndObject, n);
            fn_802437CC(*(u8**)((u8*)lbl_804BF768->mpUnk30 + 0x14), n, id,
                        lbl_804BF768);
        } while (--n >= 0);
    }

    if (fn_80234204(lbl_804BF768->mpInfoHolder, 0x16E, 0x78) == 0) {
        fn_80234128(lbl_804BF768->mpInfoHolder, 2);
    }
}

/**
 * @brief Updates the tennis scene
 */
// TODO(fork): 99.81% registers: the inlined startSystemSe's audio pointer lands in r29
// where retail has it in r28; the scene pointer (r29) and the fn_802340D4 result (r28) are
// both dead by then, so the two registers are equally free and the choice is a tie.
void Unk803C4868::unk0C() {
    Unk803C3870* pContext = lbl_804BF768;
    void* p18 = pContext->mpUnk30->mUnk18;
    RPTnsSndInfoHolder* p24 = pContext->mpInfoHolder;
    RPTnsSndObject** ppSndObject = GetSoundObjects(pContext);

    if (fn_802341BC(p24, 0x187)) {
        void* pMgr = lbl_804BF730->mpUnk6C;
        u8 color[4] = {lbl_804C2B5C, lbl_804C2B5D, lbl_804C2B5E, lbl_804C2B5F};
        fn_801F5634(pMgr, 7, 1, color);
    }

    if (fn_80234204(lbl_804BF768->mpInfoHolder, 0x188, 1) != 0) {
        return;
    }

    if (fn_802341BC(lbl_804BF768->mpInfoHolder, 0x195)) {
        fn_802321A0(pContext->mpUnk14, 0);

        s32 i = 3;
        do {
            *(s32*)(((u8**)ppSndObject)[0x7A + i] + 0x64) = 1;
        } while (--i >= 0);
    }

    if (fn_80234204(lbl_804BF768->mpInfoHolder, 0x197, 0x1E) != 0) {
        return;
    }

    if (fn_802341BC(lbl_804BF768->mpInfoHolder, 0x1A8)) {
        fn_80244198(p18);

        s32 p = fn_802340D4(p24);
        if (p != 0) {
            fn_80228798(pContext->mpUnk14->mpUnk18);
            fn_80228798(pContext->mpUnk14->mpUnk1C);
        }
        fn_80231E30(pContext->mpUnk14, p);
    }

    if (pContext->mpUnk14->mUnk20 != 0) {
        if (fn_80234204(lbl_804BF768->mpInfoHolder, 0x1AB, 0) != 0) {
            return;
        }
    }

    if (fn_802341BC(lbl_804BF768->mpInfoHolder, 0x1C0)) {
        RPSndAudioMgr::instance()->startSystemSe((unsigned int)0x30);

        fn_802287E4(pContext->mpUnk14->mpUnk18, 0, 1);
        fn_802287E4(pContext->mpUnk14->mpUnk1C, 0, 1);

        pContext->mpUnk14->mpUnk18->mpActor->mUnk74 |= 2;
        pContext->mpUnk14->mpUnk1C->mpActor->mUnk74 |= 2;

        fn_802209F4(ppSndObject, 4);
        fn_80234128(lbl_804BF768->mpInfoHolder, 6);
    }
}

/**
 * @brief Starts the tennis scene
 */
void Unk803C4858::unk0C() {
    Unk803C3870* pContext = lbl_804BF768;
    RPTnsSndObject** ppSndObject = GetSoundObjects(pContext);

    fn_8022A740(pContext->mpUnk3C, 0x33);

    if (fn_802341BC(lbl_804BF768->mpInfoHolder, 0x1DF)) {
        // The follow camera of the scene node targets the first player
        pContext->mpUnk14->mpUnk18->mpUnk60->mpUnk60 =
            (Unk803C42A8*)ppSndObject[1];

        fn_802287E4(pContext->mpUnk14->mpUnk18, 4, 0);
        fn_801FBEB4(lbl_804BF730->mpUnk74);
        fn_802318E0(pContext->mpUnk14);
    }

    if (fn_80234160(lbl_804BF768->mpInfoHolder, 0x1E2)) {
        bool isFinished = fn_801FBE98(lbl_804BF730->mpUnk74) == 0;

        if (isFinished) {
            return;
        }

        fn_80234130(lbl_804BF768->mpInfoHolder, 0x1E2, isFinished);
    }

    fn_80234128(lbl_804BF768->mpInfoHolder, 4);
}

/**
 * @brief Updates the tennis scene
 */
void Unk803C4848::unk0C() {
    Unk803C3870* pContext = lbl_804BF768;

    if (fn_802341BC(pContext->mpInfoHolder, 0x1F8)) {
        void* pMgr = lbl_804BF730->mpUnk6C;
        u8 color[4] = {lbl_804C2B50, lbl_804C2B51, lbl_804C2B52, lbl_804C2B53};

        fn_801F5634(pMgr, 7, 1, color);
    }

    if (fn_80234204(lbl_804BF768->mpInfoHolder, 0x1F9, 1) == 0) {
        if (fn_802341BC(lbl_804BF768->mpInfoHolder, 0x216)) {
            fn_802287E4(pContext->mpUnk14->mpUnk18, 0, 0);
            f32 value = 0.0f;
            pContext->mpUnk14->mpUnk18->mpActor->mUnk70 = 0;

            RPTnsSndSub* p = GetSoundObjects(pContext)[1]->mpUnk38;

            if (p->mUnk14 != 0 && sTVMode__Q23EGG6Screen == 0 &&
                lbl_804BF770->mUnk08 == 2) {
                value = 30.0f;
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
