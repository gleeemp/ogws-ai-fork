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

// Declarations of functions in other units
extern "C" s32 fn_801D1948(void* p);
extern "C" void fn_801D19DC(void* p, s32 value);
extern "C" RPSysPlayerMgr* spInstance__14RPSysPlayerMgr;
extern "C" RPSysCursorDrawMgr* spInstance__18RPSysCursorDrawMgr;
extern "C" RPSysResourceManager* spInstance__20RPSysResourceManager;
extern "C" RPSndAudioMgr* spInstance__13RPSndAudioMgr;
extern "C" void fn_801EA554(RPSportsLogoModelCallback* pThis, const Callback& rA, const Callback& rB, u32 index);
extern "C" RPSportsLogoModelCallback* fn_801EA598(RPSportsLogoModelCallback* pThis, RPSportsLogoModelCallback* pTarget, u32 count);
extern "C" void* fn_801EB388(void* pObj);
extern "C" void* fn_801C9C8C(void* pObj);
extern "C" void fn_801EA51C(RPSportsLogoModelCallback* p, s32 value);
extern "C" void fn_801E8320(Unk801E7EB4Layout* p);
extern "C" void fn_801E80F8(Unk801E7EB4Layout* p);
extern "C" s32 fn_801D71E0(void* p);
extern "C" void fn_801D7210(void* p, s32 value);
extern "C" void fn_801C9778(void* p, s32 value);
extern "C" s32 fn_801D1950(void* p, s32 value);
extern "C" void fn_801D1AA8(void* p);
extern "C" void fn_801EAC58(void* p, s32 value, s32 flag);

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

// 0x801E9804
extern "C" void fn_801E9804() {}

/**
 * @brief Stores a pair of callbacks at the given index
 */
extern "C" void fn_801E93C0(RPSportsLogoModelCallback* p, const Callback& rA,
                            const Callback& rB, u32 index) {
    p->m18[index] = rA;
    p->m1C[index] = rB;
}

// 0x801E9404
extern "C" void fn_801E9404(RPSportsLogoModelCallback* p, s32 value) {
    p->m4 = value;
    p->m0 = value;
    p->m8 = value;
    p->m10 = 1;
    p->m11 = 0;
    p->mC = 0;
}

// 0x801E9428
extern "C" void fn_801E9428(RPSportsLogoModelCallback* p, s32 value) {
    p->m8 = value;
    p->m10 = 1;
    p->m11 = 1;
}

// 0x801E95E8
extern "C" s32 fn_801E95E8(RPSportsLogoModelCallback* p, s32 value) {
    s32 result = 0;
    if (value == p->m0) {
        if (value == p->m8 || p->m10 == 0) {
            result = 1;
        }
    }
    return result;
}

// 0x801E961C
extern "C" s32 fn_801E961C(RPSportsLogoModelCallback* p, s32 value) {
    s32 result = 0;
    if (value == p->m0 || (value == p->m8 && p->m10 != 0)) {
        result = 1;
    }
    return result;
}

// 0x801E9650
extern "C" void fn_801E9650(Unk801E7EB4Obj* p, s32 index) {
    fn_801E7F5C(p->mpUnk60, index);
}

// 0x801E9854
extern "C" void fn_801E9854(Unk801E7EB4Obj* p) {
    fn_801E7F88(p->mpUnk60);
}

// 0x801E97C4
extern "C" void fn_801E97C4(Unk801E7EB4Obj* p) {
    s32 value = p->mpUnk34->m0;
    if (value == 0 || (value == 8 && p->mUnk38 != 0)) {
        return;
    }
    p->mpUnk60->draw();
}

// 0x801E9784
extern "C" void fn_801E9784(Unk801E7EB4Obj* p) {
    s32 value = p->mpUnk34->m0;
    if (value == 0 || (value == 8 && p->mUnk38 != 0)) {
        return;
    }
    p->mpUnk6C->draw();
}

// 0x801E98A0
extern "C" void fn_801E98A0(Unk801E7EB4Obj* p) {
    p->mpUnk70->mUnk78 = p->mUnk0C;
    p->mpUnk70->mUnkC4 = p->mUnk10;
    p->mpUnk70->mUnk110 = p->mUnk14;
    p->mpUnk70->mUnk15C = p->mUnk18;
    fn_801D19DC(p->mpUnk70, -1);
}

// 0x801E985C
extern "C" void fn_801E985C(Unk801E7EB4Obj* p) {
    if (fn_801D1948(p->mpUnk70) != 0) {
        fn_801EA51C(p->mpUnk34, 8);
    }
}

// 0x801E9E7C
extern "C" void fn_801E9E7C(Unk801E7EB4Obj* p) {
    p->mUnk4C = -1;
}

// 0x801E9ED4
extern "C" void fn_801E9ED4(Unk801E7EB4Obj* p) {
    fn_801E8320(p->mpUnk60);
    s32 value = p->mUnk3C;
    p->mUnk50 = 1;
    p->mUnk48 = value;
}

// 0x801EA378
extern "C" void fn_801EA378() {
    delete lbl_804BF710;
    lbl_804BF710 = NULL;
}

// Handler table copied by the constructor: nine pairs of callbacks.
struct Unk801E7EB4HandlerTable {
    Callback entries[18];
};

extern Unk801E7EB4HandlerTable lbl_80387348;
extern Callback __ptmf_null;

// 0x801EA1C4
Unk801E7EB4Obj::Unk801E7EB4Obj(s32 arg) : IRPSysHostIOSocket() {
    mUnk08 = 0;
    mUnk0C = 0;
    mUnk1C = -1;
    mUnk10 = 0;
    mUnk20 = -1;
    mUnk14 = 0;
    mUnk24 = -1;
    mUnk18 = 0;
    mUnk28 = -1;
    mUnk2C = -1;
    mUnk30 = 0;
    mUnk04 = arg;

    RPSportsLogoModelCallback* pCallback =
        (RPSportsLogoModelCallback*)::operator new(0x28);
    if (pCallback != NULL) {
        pCallback = fn_801EA598(pCallback, (RPSportsLogoModelCallback*)this, 9);
    }
    mpUnk34 = pCallback;

    Unk801E7EB4HandlerTable handlers = lbl_80387348;
    Callback null = __ptmf_null;
    handlers.entries[0] = null;
    handlers.entries[1] = null;
    handlers.entries[17] = null;

    Callback* pEntry = handlers.entries;
    for (s32 i = 0; i < 9; i++) {
        fn_801EA554(mpUnk34, pEntry[0], pEntry[1], i);
        pEntry += 2;
    }

    Unk801E7EB4Layout* pLayout = (Unk801E7EB4Layout*)::operator new(0x70);
    if (pLayout != NULL) {
        pLayout = fn_801E90E4(pLayout);
    }
    mpUnk60 = pLayout;

    Unk801E7EB4Advice* pAdvice = (Unk801E7EB4Advice*)::operator new(0x28);
    if (pAdvice != NULL) {
        pAdvice = (Unk801E7EB4Advice*)fn_801EB388(pAdvice);
    }
    mpUnk64 = pAdvice;
    mpUnk68 = NULL;

    Unk801E7EB4Node* pNode = (Unk801E7EB4Node*)::operator new(0x258);
    if (pNode != NULL) {
        pNode = (Unk801E7EB4Node*)fn_801C9C8C(pNode);
    }
    mpUnk6C = pNode;

    if (mUnk04 == 0) {
        mpUnk70 = (Unk801E7EB4Press*)::operator new(0x160);
    } else {
        mpUnk70 = NULL;
    }
}

// 0x801EA414
extern "C" void fn_801EA414(void* p) {
    lbl_804BF710 = new Unk801E7EB4Obj((s32)p);
}

// 0x801E94C8
extern "C" void fn_801E94C8(RPSportsLogoModelCallback* p) {
    if (p->m20[p->m0] != NULL) {
        (p->m14->*p->m20[p->m0])();
    }
}

// 0x801E9528
extern "C" void fn_801E9528(RPSportsLogoModelCallback* p) {
    if (p->m1C[p->m0] != NULL) {
        (p->m14->*p->m1C[p->m0])();
    }
}

// 0x801E9588
extern "C" void fn_801E9588(RPSportsLogoModelCallback* p) {
    if (p->m18[p->m0] != NULL) {
        (p->m14->*p->m18[p->m0])();
    }
}

// 0x801E9808
extern "C" void fn_801E9808(Unk801E7EB4Obj* p) {
    if (fn_801E95E8(p->mpUnk60->mpUnk08, 5) != 0) {
        fn_801EA51C(p->mpUnk34, 8);
    }
}

// 0x801E9A1C
extern "C" void fn_801E9A1C(Unk801E7EB4Obj* p) {
    fn_801E80F8(p->mpUnk60);
    if (fn_801D71E0(p->mpUnk68) != 0) {
        fn_801EA51C(p->mpUnk34, 7);
    }
}

// 0x801E9A68
extern "C" void fn_801E9A68(Unk801E7EB4Obj* p) {
    s32 speaker = spInstance__14RPSysPlayerMgr->getSpeakerFlag(-1);
    fn_801D7210(p->mpUnk68, speaker);
    fn_801C9778(p->mpUnk6C, 0);
    p->mUnk38 = 2;
}

// 0x801E9E88
extern "C" void fn_801E9E88(Unk801E7EB4Obj* p) {
    if (fn_801E95E8(p->mpUnk60->mpUnk08, 2) != 0) {
        fn_801EA51C(p->mpUnk34, 2);
    }
}

// 0x801EA3BC
Unk801E7EB4Obj::~Unk801E7EB4Obj() {}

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

// 0x801E9710
extern "C" void fn_801E9710(Unk801E7EB4Obj* p) {
    s32 value = p->mpUnk34->m0;
    if (value == 0 || (value == 8 && p->mUnk38 != 0)) {
        return;
    }

    p->mpUnk64->draw();
    if (p->mpUnk70 != NULL) {
        fn_801D1AA8(p->mpUnk70);
    }
}

// 0x801E99A0
extern "C" void fn_801E99A0(Unk801E7EB4Obj* p) {
    s32 flag = 0;
    if (p->mUnk30 != 0) {
        Unk801E7EB4Press* q = p->mpUnk70;
        if (q != NULL && fn_801D1950(q, -1) != 0) {
            flag = 1;
        }
    }
    fn_801EAC58(p->mpUnk64, p->mUnk2C, flag);
    fn_801C9778(p->mpUnk6C, 0);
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

// 0x801E92E0
extern "C" RPSportsLogoModelCallback* fn_801E92E0(RPSportsLogoModelCallback* pThis,
                                                    RPSportsLogoModelCallback* pTarget,
                                                    u32 count) {
    pThis->m24 = count;
    pThis->m14 = pTarget;
    pThis->m18 = new Callback[pThis->m24];
    pThis->m1C = new Callback[pThis->m24];
    pThis->m20 = new Callback[pThis->m24];

    for (s32 i = 0; i < pThis->m24; i++) {
        pThis->m18[i] = NULL;
        pThis->m1C[i] = NULL;
        pThis->m20[i] = NULL;
    }

    return pThis;
}

// 0x801E943C
extern "C" void fn_801E943C(RPSportsLogoModelCallback* pThis) DECOMP_DONT_INLINE {
    if (pThis->m10 != 0) {
        if (pThis->m11 != 0) {
            fn_801E94C8(pThis);
        }

        pThis->m4 = pThis->m0;
        pThis->m0 = pThis->m8;
        pThis->m10 = 0;
        pThis->mC = 0;
        fn_801E9588(pThis);
    }

    fn_801E9528(pThis);

    if (pThis->mC < 0x7FFFFFFF) {
        pThis->mC++;
    }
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

// TODO(fork): 95.38% registers: the first loop has no i*4 offset induction
// variable, so it recomputes the index and shifts the callee-saved registers.
// 0x801E8320
extern "C" void fn_801E8320(Unk801E7EB4Layout* p) {
    if (fn_801E95E8(p->mpUnk08, 0) == 0 && fn_801E961C(p->mpUnk08, 5) == 0) {
        return;
    }

    UnkNameTable names = lbl_80387128;

    p->mUnk14 = lbl_804BF710->mUnk08;

    for (s32 i = 0; i < 4; i++) {
        char* name = names.names[(p->mUnk14 * 4 - 4) + i];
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

extern "C" void fn_801EA530(RPSportsLogoModelCallback* p, s32 value);
extern "C" void fn_801C970C(void* p, s32 value);
extern "C" void fn_801D21A8(void* p);
extern "C" void fn_801E9FF8(Unk801E7EB4Obj* p, void* q) DECOMP_DONT_INLINE;

// 0x801E9658
extern "C" void fn_801E9658(Unk801E7EB4Obj* p, u8* src) {
    fn_801E9FF8(p, p->mpUnk68);
    s32 w0 = *(s32*)(src + 0x0);
    s32 w1 = *(s32*)(src + 0x4);
    s32 w2 = *(s32*)(src + 0x8);
    s32 w3 = *(s32*)(src + 0xC);
    s32 w4 = *(s32*)(src + 0x10);
    s32 w5 = *(s32*)(src + 0x14);
    s32 w6 = *(s32*)(src + 0x18);
    s32 w7 = *(s32*)(src + 0x1C);
    s32 w8 = *(s32*)(src + 0x20);
    s32 w9 = *(s32*)(src + 0x24);
    u8 b = *(u8*)(src + 0x28);
    p->mUnk2C = w9;
    p->mUnk28 = w8;
    p->mUnk24 = w7;
    p->mUnk20 = w6;
    p->mUnk1C = w5;
    p->mUnk18 = w4;
    p->mUnk14 = w3;
    p->mUnk10 = w2;
    p->mUnk0C = w1;
    p->mUnk08 = w0;
    p->mUnk30 = b;
    p->mUnk38 = -1;
    fn_801EA51C(p->mpUnk34, 1);
}

// 0x801E9FF8
extern "C" void fn_801E9FF8(Unk801E7EB4Obj* p, void* q) {
    fn_801EA530(p->mpUnk34, 0);
    p->mUnk38 = -1;
    p->mUnk3C = 1;
    p->mUnk40 = 1;
    p->mUnk54 = EGG::Vector2f::zero.x;
    p->mUnk58 = EGG::Vector2f::zero.y;
    p->mUnk48 = -1;
    p->mUnk4C = -1;
    p->mUnk5C = 0;
    p->mpUnk68 = (RPSysLytMenuFrame*)q;
    p->mpUnk60->unk0C();
    p->mpUnk64->unk0C();
    p->mpUnk6C->unk0C();
    fn_801C970C(p->mpUnk6C, 0);
    fn_801C9778(p->mpUnk6C, 0);
    if (p->mpUnk70 != NULL) {
        fn_801D21A8(p->mpUnk70);
    }
}

// TODO(fork): 93.69% registers: retail spills the two f32 locals (0x8/0xC of the
// frame) and reloads 0x5C for the call; we keep them in f1/f0 and reuse pEntry.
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
            f32 y = pPane->mGlbMtx._13;
            f32 x = pPane->mGlbMtx._03;
            pEntry->mUnk0C = x;
            pEntry->mUnk10 = y;
            pEntry->calc();
            i++;
        }
    }
}
extern "C" s32 fn_801EA678(RPSportsLogoModelCallback* p, s32 value);
extern "C" void fn_801EABF4(void* p, s32 value);
extern "C" RPSysCoreController* spActiveController__19RPSysCoreController;

// 0x801E98DC
extern "C" void fn_801E98DC(Unk801E7EB4Obj* p) {
    if (fn_801EA678(p->mpUnk64->mpUnk08, 3) != 0) {
        if ((spActiveController__19RPSysCoreController->mCoreStatus[0].trig & 0x800) != 0) {
            fn_801EABF4(p->mpUnk64,
                        spInstance__14RPSysPlayerMgr->getSpeakerFlag(-1));
        }
    }
    if (fn_801EA678(p->mpUnk64->mpUnk08, 6) != 0) {
        if (p->mUnk30 != 0 && p->mpUnk70 != NULL && fn_801D1950(p->mpUnk70, -1) != 0) {
            fn_801EA51C(p->mpUnk34, 6);
        } else {
            fn_801EA51C(p->mpUnk34, 8);
        }
    }
}

extern "C" void fn_801E9ABC(Unk801E7EB4Obj* p) {
    if (p->mUnk3C != -1) {
        fn_801E8190(p->mpUnk60, p->mUnk3C);
    } else {
        fn_801E80F8(p->mpUnk60);
    }
    s32 flag = 0;
    if (p->mpUnk60->mUnk1C != -1 && fn_801E95E8(p->mpUnk60->mpUnk08, 2) != 0) {
        flag = 1;
    }
    if (flag != 0) {
        if (p->mUnk3C == 1) {
            if (p->mUnk2C == -1) {
                fn_801EA51C(p->mpUnk34, 8);
            } else {
                fn_801EA51C(p->mpUnk34, 5);
            }
        } else {
            fn_801EA51C(p->mpUnk34, 7);
        }
    }
}

// 0x801E9B84
extern "C" void fn_801E9B84(Unk801E7EB4Obj* p) {
    s32 speaker = spInstance__14RPSysPlayerMgr->getSpeakerFlag(-1);
    fn_801E7FE8(p->mpUnk60, p->mUnk3C, speaker);
    p->mUnk50 = 0;
    fn_801C9778(p->mpUnk6C, 0);
    switch (p->mUnk3C) {
    case 1:
        p->mUnk38 = 0;
        break;
    case 0:
        p->mUnk38 = 1;
        break;
    case -1:
        break;
    }
}

extern "C" void fn_801EA490(RPSportsLogoModelCallback* p);
extern "C" void fn_801D1AC0(void* p);

// 0x801E9F14
extern "C" void fn_801E9F14(Unk801E7EB4Obj* p) {
    const EGG::Vector2f* pPos = &spInstance__18RPSysCursorDrawMgr->getActiveCursorPos();
    s32 value = p->mUnk48;
    p->mUnk54 = pPos->x;
    p->mUnk58 = pPos->y;
    p->mUnk4C = value;
    p->mUnk48 = fn_801E8298(p->mpUnk60, (const void*)&p->mUnk54);
    fn_801EA490(p->mpUnk34);
    s32 state = p->mpUnk34->m0;
    if (state == 0 || (state == 8 && p->mUnk38 != 0)) {
        return;
    }
    if (p->mUnk3C != -1) {
        p->mUnk40 = p->mUnk3C;
    }
    p->mpUnk60->calc();
    p->mpUnk64->calc();
    p->mpUnk6C->calc();
    if (p->mpUnk70 != NULL) {
        fn_801D1AC0(p->mpUnk70);
    }
}

extern "C" void fn_801D2204(void* p, void* q, void* r, s32 flag);
extern "C" char lbl_80387420[];

// 0x801EA0D8
extern "C" void fn_801EA0D8(Unk801E7EB4Obj* p) {
    EGG::Archive* pLocalArchive = spInstance__20RPSysResourceManager->mpStaticLocalArchive;
    EGG::Archive* pArchive = RPSysResourceManager::LoadGameLocalArchive(-1, NULL);
    void* pMsgRes = RPSysResourceManager::GetMessageResource(lbl_80387420);
    RPSysMessage* pMsg = new RPSysMessage(pMsgRes, NULL);
    p->mpUnk74 = pMsg;
    p->mpUnk60->unk08(pArchive);
    p->mpUnk64->unk08(pArchive);
    p->mpUnk6C->unk08(pLocalArchive);
    if (p->mpUnk70 != NULL) {
        fn_801D2204(p->mpUnk70, pLocalArchive, p->mpUnk74, 0);
    }
}

extern "C" u16 sTVModeWidths__Q23EGG6Screen[2];
extern "C" u16 sTVModeHeights__Q23EGG6Screen[2];
extern "C" s32 sTVMode__Q23EGG6Screen;

// 0x801E7EB4
extern "C" void fn_801E7EB4(Unk801E7EB4Layout* pObj, s32 index) {
    nw4r::lyt::Pane* pPane = pObj->mpPanes[index];
    f32 vec[2];

    vec[0] = pPane->mGlbMtx._03 / (f32)sTVModeWidths__Q23EGG6Screen[sTVMode__Q23EGG6Screen];
    vec[1] = pPane->mGlbMtx._13 / (f32)sTVModeHeights__Q23EGG6Screen[sTVMode__Q23EGG6Screen];

    spInstance__13RPSndAudioMgr->startPointCursorSe(
        (const char*)(lbl_80387168 + 0xDD), *(nw4r::math::VEC2*)vec, 0.5f, 0);
}

extern "C" int fn_801D7374(RPSysLytMenuFrame* pObj);
extern "C" int fn_801D7220(RPSysLytMenuFrame* pObj, u32 a, u32 b);
extern "C" int fn_801D72EC(RPSysLytMenuFrame* pObj,
                           const EGG::Vector2f* pPoint);
extern "C" void fn_801C8A08(void* pObj, void* pArg);

// 0x801E9C10
extern "C" void fn_801E9C10(Unk801E7EB4Obj* p) {
    s32 prev = p->mUnk3C;
    s32 cur = p->mUnk48;

    if (cur != -1) {
        p->mUnk3C = cur;
        p->mUnk50 = 0;
        if (fn_801D72EC(p->mpUnk68, (const EGG::Vector2f*)&p->mUnk54) == 0 &&
            (p->mUnk48 != p->mUnk4C || p->mUnk5C != 0)) {
            spActiveController__19RPSysCoreController->rumble(
                RPSysCoreController::ERumblePattern_Cursor);
            fn_801E7EB4(p->mpUnk60, p->mUnk3C);
        }
    } else if (p->mUnk50 == 0) {
        if ((spActiveController__19RPSysCoreController->mCoreStatus[0].trig &
             (EGG::cCORE_FSSTICK_BUTTONS | EGG::cCORE_BUTTON_UP |
              EGG::cCORE_BUTTON_DOWN | EGG::cCORE_BUTTON_LEFT |
              EGG::cCORE_BUTTON_RIGHT)) != 0) {
            p->mUnk50 = 1;
            p->mUnk3C = p->mUnk40;
            fn_801E7EB4(p->mpUnk60, p->mUnk3C);
        } else {
            p->mUnk3C = -1;
        }
    } else {
        u32 status = spActiveController__19RPSysCoreController->mCursorHold;
        if ((status & (EGG::cCORE_FSSTICK_LEFT | EGG::cCORE_BUTTON_LEFT)) !=
            0) {
            p->mUnk3C = 0;
        } else if ((status & (EGG::cCORE_FSSTICK_RIGHT |
                              EGG::cCORE_BUTTON_RIGHT)) != 0) {
            p->mUnk3C = 1;
        }
        if (p->mUnk3C != prev) {
            fn_801E7EB4(p->mpUnk60, p->mUnk3C);
        }
    }

    if (fn_801D72EC(p->mpUnk68, (const EGG::Vector2f*)&p->mUnk54) != 0) {
        fn_801D7220(p->mpUnk68, 1,
                    spActiveController__19RPSysCoreController->mPlayerNo);
        p->mUnk3C = -1;
        p->mUnk50 = 0;
        p->mUnk5C = 1;
    } else {
        fn_801D7220(p->mpUnk68, 0, -1);
        p->mUnk5C = 0;
    }

    if (p->mUnk3C != -1) {
        fn_801E8190(p->mpUnk60, p->mUnk3C);
    } else {
        fn_801E80F8(p->mpUnk60);
    }

    if (p->mUnk3C != -1 &&
        (spActiveController__19RPSysCoreController->mCoreStatus[0].trig &
         0x800) != 0) {
        fn_801EA51C(p->mpUnk34, 3);
    } else if (fn_801D7374(p->mpUnk68) != 0) {
        if ((spActiveController__19RPSysCoreController->mCoreStatus[0].trig &
             0x1400) != 0 ||
            (fn_801D72EC(p->mpUnk68, (const EGG::Vector2f*)&p->mUnk54) != 0 &&
             (spActiveController__19RPSysCoreController->mCoreStatus[0].trig &
              0x800) != 0)) {
            fn_801EA51C(p->mpUnk34, 4);
            p->mUnk3C = -1;
            p->mUnk50 = 0;
        }
    }

    if (p->mUnk50 != 0) {
        fn_801C9778(p->mpUnk6C, 1);
        fn_801C8A08(p->mpUnk6C, p->mpUnk60->mpPanes[p->mUnk3C]);
    } else {
        fn_801C9778(p->mpUnk6C, 0);
    }
}

extern "C" void fn_801C4034(void* pArchive, const char* pName,
                            RPSysLytResAccessor* pAccessor);

// TODO(fork): 99.89% registers: the message pointer lands in r25 where retail
// keeps it in r28; every other instruction matches (133 total).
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

    RPSysMessage* pMessage = lbl_804BF710->mpUnk74;
    pObj->mpLayout->findTextBox(lbl_80387168 + 0x1C7)
        ->setMessage(pMessage, 0x28A, 0, 0);
    pObj->mpLayout->findTextBox(lbl_80387168 + 0x1D3)
        ->setMessage(pMessage, 0x28B, 0, 0);

    for (s32 i = 0; i < 4; i++) {
        pObj->mpEntries[i]->unk08(pArchive);
    }
}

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
