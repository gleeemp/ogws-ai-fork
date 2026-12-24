#include <types.h>

#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytAnmObj.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysMessage.h>
#include <Pack/RPSystem/RPSysPlayerMgr.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPSportsCommon/RPSports_801E7EB4.h>

#include <egg/math/eggVector.h>

// Declarations of functions in this unit
extern "C" void fn_801E7F88(Unk801E7EB4Layout* p);
extern "C" void* fn_801E7F5C(Unk801E7EB4Layout* p, s32 index);
extern "C" void fn_801E9428(RPSportsLogoModelCallback* p, s32 value);
extern "C" s32 fn_801E95E8(RPSportsLogoModelCallback* p, s32 value);
extern "C" s32 fn_801E961C(RPSportsLogoModelCallback* p, s32 value);
extern "C" Unk801E7EB4Layout* fn_801E90E4(Unk801E7EB4Layout* p);
extern "C" RPSndAudioMgr* spInstance__13RPSndAudioMgr;
extern "C" void fn_801E8320(Unk801E7EB4Layout* p);
extern "C" void fn_801E80F8(Unk801E7EB4Layout* p);

// Data of this unit
extern "C" char lbl_80387168[];
static Unk801E7EB4Obj* lbl_804BF710;

// 0x801E7F5C
extern "C" void* fn_801E7F5C(Unk801E7EB4Layout* p, s32 index) {
    if (index < lbl_804BF710->mUnk08) {
        return p->mpEntries[index]->mpUnk30;
    }
    return NULL;
}

// 0x801E7F88
extern "C" void fn_801E7F88(Unk801E7EB4Layout* p) {
    if (fn_801E95E8(p->mpUnk08, 4) != 0) {
        return;
    }
    switch (fn_801E961C(p->mpUnk08, 5)) {
    case 0:
        fn_801E9428(p->mpUnk08, 4);
        break;
    }
}

// 0x801E85A0
extern "C" void fn_801E85A0(Unk801E7EB4Layout* p) {
    if ((p->mpUnk2C[1][p->mUnk18]->mFrameCtrl.mFlags & 1) == 0) {
        return;
    }
    fn_801E9428(p->mpStates[p->mUnk18], 5);
}

// TODO(fork): 99.38% registers: retail keeps the sound manager in r27 and the
// name in r30; ours permutes r28-r30 in the four inlined sound calls.
// 0x801E85CC
extern "C" void fn_801E85CC(Unk801E7EB4Layout* p) {
    p->mpUnk3C[p->mUnk18]->UnbindAllAnimation(true);
    RPSysLayout::forceBindAnmObjToPane(p->mpUnk2C[1][p->mUnk18], p->mpUnk3C[p->mUnk18], true);
    p->mpUnk2C[1][p->mUnk18]->restart();

    if (p->mUnk1C == 0) {
        spInstance__13RPSndAudioMgr->startSystemSeWithRemote(
            (const char*)((u32)lbl_80387168 + 0x107), (u32)p->mUnk6C);
        spInstance__13RPSndAudioMgr->startSystemSeWithRemote(
            (const char*)((u32)lbl_80387168 + 0x125), (u32)p->mUnk6C);
    } else {
        spInstance__13RPSndAudioMgr->startSystemSeWithRemote(
            (const char*)((u32)lbl_80387168 + 0x143), (u32)p->mUnk6C);
        spInstance__13RPSndAudioMgr->startSystemSeWithRemote(
            (const char*)((u32)lbl_80387168 + 0x15E), (u32)p->mUnk6C);
    }
}

// 0x801E8890
extern "C" void fn_801E8890(Unk801E7EB4Layout* p) {
    if ((p->mpUnk2C[0][p->mUnk18]->mFrameCtrl.mFlags & 1) == 0) {
        return;
    }
    fn_801E9428(p->mpStates[p->mUnk18], 2);
}

// 0x801E8984
extern "C" void fn_801E8984(Unk801E7EB4Layout* p) {
    if ((p->mpUnk2C[0][p->mUnk18]->mFrameCtrl.mFlags & 1) == 0) {
        return;
    }
    fn_801E9428(p->mpStates[p->mUnk18], 0);
}

// 0x801E8A78
extern "C" void fn_801E8A78(Unk801E7EB4Layout* p) {
    if ((p->mpUnk24[1]->mFrameCtrl.mFlags & 1) == 0) {
        return;
    }
    fn_801E9428(p->mpUnk08, 5);
}

// 0x801E8B24
extern "C" void fn_801E8B24(Unk801E7EB4Layout* p) {
    if (p->mpStates[p->mUnk1C]->m0 != 5) {
        return;
    }
    fn_801E9428(p->mpUnk08, 2);
}

// 0x801E8B5C
extern "C" void fn_801E8B5C(Unk801E7EB4Layout* p) {
    if ((p->mpUnk24[0]->mFrameCtrl.mFlags & 1) == 0) {
        return;
    }
    fn_801E9428(p->mpUnk08, 2);
}

// 0x801E897C
extern "C" void fn_801E897C() {}

// 0x801E8980
extern "C" void fn_801E8980() {}

// 0x801E8A70
extern "C" void fn_801E8A70() {}

// 0x801E8A74
extern "C" void fn_801E8A74() {}

// 0x801E8B50
extern "C" void fn_801E8B50() {}

// 0x801E8B54
extern "C" void fn_801E8B54() {}

// 0x801E8B58
extern "C" void fn_801E8B58() {}
extern Callback __ptmf_null;

// 0x801E851C
extern "C" void fn_801E851C(Unk801E7EB4Layout* p) {
    if (p->mpUnk08->m0 != 0 && p->mpUnk08->m0 != 5) {
        p->mpLayout->draw();
        for (s32 i = 0; i < lbl_804BF710->mUnk08; i++) {
            p->mpEntries[i]->draw();
        }
    }
}

// 0x801E8B7C
extern "C" void fn_801E8B7C(Unk801E7EB4Layout* p) {
    p->mpLayout->unbindAllAnmObj();
    p->mpLayout->bindAnmObj(p->mpUnk24[0]);
    RPSysLytAnmObj* pAnm = p->mpUnk24[0];
    pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
    pAnm->mFrameCtrl.mFlags = 0;
    pAnm->mFrameCtrl.mIsEnabled = 1;
}

/**
 * @brief Selects and binds an entry of an object
 *
 * @param pObj Object
 * @param index Selected entry
 * @param value Value stored on selection
 * @return Whether an entry was selected
 */
extern "C" s32 fn_801E7FE8(Unk801E7EB4Layout* pObj, s32 index, s32 value) {
    if (fn_801E95E8(pObj->mpUnk08, 2) == 0) {
        return 0;
    }
    // TODO(fork): R4 kept: `pObj->mpStates[i]` reads the same two entries but MWCC gives the walking
    // base and the counter the opposite callee-saved registers (register-only residue), so the loop
    // keeps the byte walk over the array at 0xC.
    s32 i;
    u8* p = (u8*)pObj;
    for (i = 0; i < 2; i++, p += 4) {
        if (i == index) {
            continue;
        }
        if (fn_801E95E8(pObj->mpUnk08, 2) == 0) {
            continue;
        }
        if (fn_801E961C(*(RPSportsLogoModelCallback**)(p + 0xC), 2) != 0) {
            continue;
        }
        if (fn_801E961C(*(RPSportsLogoModelCallback**)(p + 0xC), 3) != 0) {
            continue;
        }
        fn_801E9428(*(RPSportsLogoModelCallback**)(p + 0xC), 3);
    }
    if (fn_801E961C(pObj->mpUnk08, 3) != 0 || fn_801E961C(pObj->mpUnk08, 5) != 0) {
        return 1;
    }
    pObj->mUnk1C = index;
    pObj->mUnk6C = value;
    fn_801E9428(pObj->mpUnk08, 3);
    fn_801E9428(pObj->mpStates[index], 4);
    return 1;
}

// --- retry functions ---

// 0x801E80F8
extern "C" void fn_801E80F8(Unk801E7EB4Layout* pObj) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (fn_801E95E8(pObj->mpUnk08, 2) == 0) {
            continue;
        }
        if (fn_801E961C(pObj->mpStates[i], 2) != 0) {
            continue;
        }
        if (fn_801E961C(pObj->mpStates[i], 3) != 0) {
            continue;
        }
        fn_801E9428(pObj->mpStates[i], 3);
    }
}

// 0x801E8190
extern "C" s32 fn_801E8190(Unk801E7EB4Layout* pObj, s32 index) {
    // TODO(fork): R4 kept: `pObj->mpStates[i]` reads the same two entries but MWCC gives the walking
    // base and the counter the opposite callee-saved registers (register-only residue), so the loop
    // keeps the byte walk over the array at 0xC.
    s32 i;
    u8* p = (u8*)pObj;
    for (i = 0; i < 2; i++, p += 4) {
        if (i == index) {
            continue;
        }
        if (fn_801E95E8(pObj->mpUnk08, 2) == 0) {
            continue;
        }
        if (fn_801E961C(*(RPSportsLogoModelCallback**)(p + 0xC), 2) != 0) {
            continue;
        }
        if (fn_801E961C(*(RPSportsLogoModelCallback**)(p + 0xC), 3) != 0) {
            continue;
        }
        fn_801E9428(*(RPSportsLogoModelCallback**)(p + 0xC), 3);
    }
    if (fn_801E95E8(pObj->mpUnk08, 2) == 0) {
        return 0;
    }
    if (fn_801E961C(pObj->mpStates[index], 0) == 0) {
        if (fn_801E961C(pObj->mpStates[index], 1) == 0) {
            fn_801E9428(pObj->mpStates[index], 1);
        }
    }
    return 1;
}

// 0x801E8298
extern "C" s32 fn_801E8298(Unk801E7EB4Layout* pObj, const void* pVec) {
    s32 i;
    for (i = 0; i < 2; i++) {
        RPSysLytBounding* pBounding = RPSysLayout::castToBounding(pObj->mpPanes[i]);
        if (pObj->mpLayout->isInsideBounding(pBounding, *(const EGG::Vector2f*)pVec)) {
            return i;
        }
    }
    return -1;
}

// 0x801E88BC
extern "C" void fn_801E88BC(Unk801E7EB4Layout* p) {
    p->mpUnk3C[p->mUnk18]->UnbindAllAnimation(true);
    RPSysLayout::forceBindAnmObjToPane(p->mpUnk2C[0][p->mUnk18], p->mpUnk3C[p->mUnk18], true);
    p->mpUnk2C[0][p->mUnk18]->play((s16)p->mpUnk2C[0][p->mUnk18]->mFrameCtrl.mFrame);
    f32 value = -1.0f;
    p->mpUnk2C[0][p->mUnk18]->mFrameCtrl.mPlayMode = RPSysFrameCtrl::EPlayMode_Reset;
    p->mpUnk2C[0][p->mUnk18]->mFrameCtrl.mUpdateRate = value;
}

// 0x801E89B0
extern "C" void fn_801E89B0(Unk801E7EB4Layout* p) {
    p->mpUnk3C[p->mUnk18]->UnbindAllAnimation(true);
    RPSysLayout::forceBindAnmObjToPane(p->mpUnk2C[0][p->mUnk18], p->mpUnk3C[p->mUnk18], true);
    p->mpUnk2C[0][p->mUnk18]->play((s16)p->mpUnk2C[0][p->mUnk18]->mFrameCtrl.mFrame);
    f32 value = 1.0f;
    p->mpUnk2C[0][p->mUnk18]->mFrameCtrl.mPlayMode = RPSysFrameCtrl::EPlayMode_OneTime;
    p->mpUnk2C[0][p->mUnk18]->mFrameCtrl.mUpdateRate = value;
}

// 0x801E8A98
extern "C" void fn_801E8A98(Unk801E7EB4Layout* p) {
    p->mpLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(p->mpUnk24[1],
                                  p->mpLayout->findPane(lbl_80387168 + 0x179), false);
    RPSysLytAnmObj* pAnm = p->mpUnk24[1];
    pAnm->mFrameCtrl.mFrame = (f32)pAnm->mFrameCtrl.mStartFrame;
    pAnm->mFrameCtrl.mFlags = 0;
    pAnm->mFrameCtrl.mIsEnabled = 1;
}

extern "C" void fn_801E74FC(void* p, s32 value);

struct UnkNameTable {
    char* names[16];
};

extern "C" UnkNameTable lbl_80387128;

// 0x801E8320
extern "C" void fn_801E8320(Unk801E7EB4Layout* p) {
    if (fn_801E95E8(p->mpUnk08, 0) == 0 && fn_801E961C(p->mpUnk08, 5) == 0) {
        return;
    }

    UnkNameTable names = lbl_80387128;

    p->mUnk14 = lbl_804BF710->mUnk08;

    for (s32 i = 0; i < 4; i++) {
        char** ppNames = &names.names[p->mUnk14 * 4 - 4];
        char* name = ppNames[i];
        if (name != NULL) {
            p->mpPanes[2 + i] = p->mpLayout->findPane(name);
        } else {
            p->mpPanes[2 + i] = NULL;
        }
    }

    fn_801E9428(p->mpUnk08, 1);

    for (s32 i = 0; i < 4; i++) {
        if (i < p->mUnk14) {
            fn_801E74FC(p->mpEntries[i], 1);
        } else {
            fn_801E74FC(p->mpEntries[i], 0);
        }
    }

    p->mUnk1C = -1;

    RPSysMessage* pMessage = lbl_804BF710->mpUnk74;
    if (p->mUnk14 == 1) {
        p->mpLayout->findTextBox(lbl_80387168 + 0xF8)->setMessage(pMessage, 0x26C, 0, 0);
    } else {
        p->mpLayout->findTextBox(lbl_80387168 + 0xF8)->setMessage(pMessage, 0x26C, 1, 0);
    }
}

extern "C" void fn_801E943C(RPSportsLogoModelCallback* pThis);

// 0x801E8BF0
extern "C" void fn_801E8BF0(Unk801E7EB4Layout* p) {
    fn_801E943C(p->mpUnk08);
    for (s32 i = 0; i < 2; i++) {
        p->mUnk18 = i;
        fn_801E943C(p->mpStates[i]);
    }
    if (p->mpUnk08->m0 != 0 && p->mpUnk08->m0 != 5) {
        p->mpLayout->calc();
        s32 i = 0;
        while (i < lbl_804BF710->mUnk08) {
            nw4r::lyt::Pane* pPane = p->mpPanes[2 + i];
            Unk801E7EB4Entry* pEntry = p->mpEntries[i];
            EGG::Vector2f pos;
            pos.y = pPane->mGlbMtx._13;
            pos.x = pPane->mGlbMtx._03;
            pEntry->mUnk0C = pos.x;
            pEntry->mUnk10 = pos.y;
            p->mpEntries[i]->calc();
            i++;
        }
    }
}

extern "C" u16 sTVModeWidths__Q23EGG6Screen[2];
extern "C" u16 sTVModeHeights__Q23EGG6Screen[2];
extern "C" s32 sTVMode__Q23EGG6Screen;

// 0x801E7EB4
extern "C" void fn_801E7EB4(Unk801E7EB4Layout* pObj, s32 index) {
    nw4r::lyt::Pane* pPane = pObj->mpPanes[index];
    EGG::Vector2f pos(pPane->mGlbMtx._03, pPane->mGlbMtx._13);
    pos.x /= (f32)(u16)((u32)sTVModeWidths__Q23EGG6Screen[sTVMode__Q23EGG6Screen] >> 1);
    pos.y /= (f32)(u16)((u32)sTVModeHeights__Q23EGG6Screen[sTVMode__Q23EGG6Screen] >> 1);

    spInstance__13RPSndAudioMgr->startPointCursorSe(
        (const char*)(lbl_80387168 + 0xDD), pos, 0.5f, 0);
}

extern "C" void fn_801C4034(void* pArchive, const char* pName,
                            RPSysLytResAccessor* pAccessor);

// fabricated
static inline void SetButtonMessages(Unk801E7EB4Layout* pObj) {
    RPSysMessage* pMessage = lbl_804BF710->mpUnk74;
    pObj->mpLayout->findTextBox(lbl_80387168 + 0x1C7)
        ->setMessage(pMessage, 0x28A, 0, 0);
    pObj->mpLayout->findTextBox(lbl_80387168 + 0x1D3)
        ->setMessage(pMessage, 0x28B, 0, 0);
}

// 0x801E8ED0
extern "C" void fn_801E8ED0(Unk801E7EB4Layout* pObj, EGG::Archive* pArchive) {
    fn_801C4034(pArchive, lbl_80387168 + 0x184, pObj->mpUnk04);

    pObj->mpLayout =
        RPSysLayout::create(NULL, pObj->mpUnk04, lbl_80387168 + 0x195);

    const char* inOut[2] = {lbl_80387168, lbl_80387168 + 0x21};
    const char* activePush[2] = {lbl_80387168 + 0x43, lbl_80387168 + 0x69};

    for (s32 i = 0; i < 2; i++) {
        pObj->mpUnk24[i] =
            pObj->mpLayout->createAnmObj(NULL, pObj->mpUnk04, inOut[i]);
    }

    for (s32 i = 0; i < 2; i++) {
        for (s32 j = 0; j < 2; j++) {
            pObj->mpUnk2C[i][j] =
                pObj->mpLayout->createAnmObj(NULL, pObj->mpUnk04, activePush[i]);
        }
    }

    char buf[0x20];
    for (s32 i = 0; i < 2; i++) {
        snprintf(buf, sizeof(buf), lbl_80387168 + 0x1AB, i);
        pObj->mpUnk3C[i] = pObj->mpLayout->findPane(buf);
    }

    for (s32 i = 0; i < 2; i++) {
        snprintf(buf, sizeof(buf), lbl_80387168 + 0x1B9, i);
        pObj->mpPanes[i] = pObj->mpLayout->findPane(buf);
    }

    SetButtonMessages(pObj);

    for (s32 i = 0; i < 4; i++) {
        pObj->mpEntries[i]->unk08(pArchive);
    }
}

extern "C" void fn_801E9404(RPSportsLogoModelCallback* p, s32 value);

// 0x801E8CC8
extern "C" void fn_801E8CC8(Unk801E7EB4Layout* p) {
    fn_801E9404(p->mpUnk08, 0);
    for (s32 i = 0; i < 2; i++) {
        fn_801E9404(p->mpStates[i], 2);
    }

    p->mpUnk24[0]->mFrameCtrl.reset();
    p->mpUnk24[0]->mFrameCtrl.stop();
    p->mpUnk24[0]->mFrameCtrl.setFrame(0.0f);
    p->mpUnk24[1]->mFrameCtrl.reset();
    p->mpUnk24[1]->mFrameCtrl.stop();
    p->mpUnk24[1]->mFrameCtrl.setFrame(0.0f);
    p->mpUnk2C[0][0]->mFrameCtrl.reset();
    p->mpUnk2C[0][0]->mFrameCtrl.stop();
    p->mpUnk2C[0][0]->mFrameCtrl.setFrame(0.0f);
    p->mpUnk2C[0][1]->mFrameCtrl.reset();
    p->mpUnk2C[0][1]->mFrameCtrl.stop();
    p->mpUnk2C[0][1]->mFrameCtrl.setFrame(0.0f);
    p->mpUnk2C[1][0]->mFrameCtrl.reset();
    p->mpUnk2C[1][0]->mFrameCtrl.stop();
    p->mpUnk2C[1][0]->mFrameCtrl.setFrame(0.0f);
    p->mpUnk2C[1][1]->mFrameCtrl.reset();
    p->mpUnk2C[1][1]->mFrameCtrl.stop();
    p->mpUnk2C[1][1]->mFrameCtrl.setFrame(0.0f);

    p->mpLayout->unbindAllAnmObj();
    for (s32 i = 0; i < 2; i++) {
        p->mpUnk3C[i]->UnbindAllAnimation(true);
    }

    p->mUnk1C = -1;
    for (s32 i = 0; i < 4; i++) {
        p->mpEntries[i]->unk0C();
    }
}

extern "C" void fn_801C4074(void* p);
extern "C" u8 lbl_803C2618[];
extern "C" Unk801E7EB4Entry* fn_801E7A58(Unk801E7EB4Entry* p, s32 index);

struct Unk801E7EB4CallbackTable {
    Callback entries[12];
};

extern Unk801E7EB4CallbackTable lbl_80387008;
extern Unk801E7EB4CallbackTable lbl_80387098;

extern "C" RPSportsLogoModelCallback* fn_801E92E0(RPSportsLogoModelCallback* pThis, RPSportsLogoModelCallback* pTarget, u32 count);

extern "C" void fn_801E93C0(RPSportsLogoModelCallback* p, const Callback& rA, const Callback& rB, u32 index);

// 0x801E90E4
extern "C" Unk801E7EB4Layout* fn_801E90E4(Unk801E7EB4Layout* p) {
    fn_801C4074(p);
    *(void**)p = lbl_803C2618;

    RPSportsLogoModelCallback* pCallback =
        (RPSportsLogoModelCallback*)::operator new(0x28);
    if (pCallback != NULL) {
        pCallback = fn_801E92E0(pCallback, (RPSportsLogoModelCallback*)p, 6);
    }
    p->mpUnk08 = pCallback;

    Unk801E7EB4CallbackTable handlers = lbl_80387008;
    Callback null = __ptmf_null;
    handlers.entries[0] = null;
    handlers.entries[1] = null;
    handlers.entries[10] = null;
    handlers.entries[11] = null;
    Callback* pEntry = handlers.entries;
    for (s32 i = 0; i < 6; i++, pEntry += 2) {
        fn_801E93C0(p->mpUnk08, pEntry[0], pEntry[1], i);
    }

    for (s32 i = 0; i < 2; i++) {
        pCallback = (RPSportsLogoModelCallback*)::operator new(0x28);
        if (pCallback != NULL) {
            pCallback = fn_801E92E0(pCallback, (RPSportsLogoModelCallback*)p, 6);
        }
        p->mpStates[i] = pCallback;

        Unk801E7EB4CallbackTable stateHandlers = lbl_80387098;
        Callback nullState = __ptmf_null;
        stateHandlers.entries[10] = nullState;
        stateHandlers.entries[11] = nullState;
        pEntry = stateHandlers.entries;
        for (s32 j = 0; j < 6; j++, pEntry += 2) {
            fn_801E93C0(p->mpStates[i], pEntry[0], pEntry[1], j);
        }
    }

    for (s32 i = 0; i < 4; i++) {
        Unk801E7EB4Entry* pEntry = (Unk801E7EB4Entry*)::operator new(0x34);
        if (pEntry != NULL) {
            pEntry = fn_801E7A58(pEntry, i);
        }
        p->mpEntries[i] = pEntry;
    }

    return p;
}
