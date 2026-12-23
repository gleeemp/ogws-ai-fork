#include <Pack/types_pack.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysStringUtility.h>
#include <Pack/RPKernel/RPSysController.h>
#include <Pack/RPKernel/RPSysCursorDrawMgr.h>
#include <Pack/RPKernel/RPSysLytWindow.h>
#include <Pack/RPKernel/RPSysLytResAccessor.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <Pack/RPUtility/RPUtlGameResourceMgr.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>
#include <egg/core/eggController.h>

// Extern Functions
// TODO(fork): R13 kept in the four destructor thunks below, which call the base
// class's destructor by its mangled name: each is the compiler's deleting
// destructor for a class under RP_DEBUG_STUB_2, and `p->~T()` passes freeFlag -1
// where retail passes 0. Declaring the class's own `virtual ~T()` would emit a
// second vtable: the real ones are retail data, not source in this fork.
extern "C" void __dt__15RP_DEBUG_STUB_2Fv(void* pObj, s32 flag);
extern "C" void fn_802400A4(void* pObj);
extern "C" void unbindAllAnmObj__11RPSysLayoutFv(void* pObj);
extern "C" void bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(void* pObj, void* pAnm, bool flag);
extern "C" void startDynAnmOut__11RPSysLayoutFs(void* pObj, s16 arg);
extern "C" void* getNthController__Q23EGG17CoreControllerMgrFi(void* pMgr, s32 index);
extern "C" void getDpdPos__Q23EGG10CoreStatusCFv(void* pOut, void* pStatus);
extern "C" u32 fn_80248CE0(void* pObj);
extern "C" s32 fn_80248CE8(f32 value);
extern "C" void fn_8024002C(void* pObj);
extern "C" void fn_80240090(void* pObj);
extern "C" u16 sTVModeWidths__Q23EGG6Screen[2];
extern "C" u16 sTVModeHeights__Q23EGG6Screen[2];
extern "C" s32 sTVMode__Q23EGG6Screen;
extern "C" f32 lbl_804C2F00;
extern "C" void* lbl_804BF730;

// Extern Data
extern "C" u32 lbl_803C4D98[];
extern "C" u32 lbl_803C4D28[];
extern "C" u32 lbl_803C4D70[];
extern "C" u32 lbl_803C4D4C[];
extern "C" f32 lbl_804C2ED8;
extern "C" void* sInstance__Q23EGG17CoreControllerMgr;
union Unk804BF670Value {
    f32 f;
    u32 u;
};
extern "C" Unk804BF670Value lbl_804BF670[2];
extern "C" u32 lbl_804BF674;

extern "C" void fn_8023191C(void* pMgr, const EGG::Vector3f* pSrc,
                              EGG::Vector3f* pDst);
extern "C" void calc__11RPSysLayoutFv(void* pObj);
extern "C" Unk80244BF768* lbl_804BF768;

// fabricated
static inline RPSysMessage* GetSceneMessage() {
    return lbl_804BF768->mpMessage;
}

extern "C" void* create__19RPSysLytResAccessorFPQ23EGG4Heap(void* pHeap);
extern "C" void* GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(void* pMgr, const char* pName, u32* pSize);
extern "C" void mountArchive__19RPSysLytResAccessorFPvPCc(void* pAccessor, void* pFile, const char* pName);
extern "C" void* create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(void* pHeap, void* pAccessor, const char* pName);
extern "C" void* createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(void* pLayout, void* pHeap, void* pAccessor, const char* pName);
extern "C" void* findPane__11RPSysLayoutFPCc(void* pLayout, const char* pName);
extern "C" void fn_80240074(void* pObj);
extern "C" void* spInstance__20RPUtlGameResourceMgr;
extern "C" u8 lbl_8038C000[];
extern "C" char* lbl_804C2EA8;
extern "C" char* lbl_804C2EAC;
extern "C" char* lbl_804C2EB0;
extern "C" char* lbl_804C2EB4;
extern "C" void* lbl_804BF770;
extern "C" u8 lbl_804A6000[];
extern "C" u8* lbl_8038BF58[];
extern "C" u8* lbl_8038BF78[];

extern "C" f32 lbl_804C2EC0;

extern "C" char* lbl_804C2F08;
extern "C" char* lbl_804C2F0C;
extern "C" u8 lbl_8038C410[];

// Not reached before the batch's hard stop: signature stubs only.
extern "C" void fn_80244D94(u8* pObj) DECOMP_DONT_INLINE;
extern "C" void fn_802449E8(u8* pObj);
extern "C" void fn_8024471C(u8* pObj);

extern "C" void fn_8023198C(void* pMgr, s32 index, const EGG::Vector3f* pSrc,
                            EGG::Vector3f* pDst);

extern "C" void fn_80247504(Unk80244DC0* pObj) {
    s32 result = 0;
    u32 flags = pObj->mFlags;
    if (!(flags & 2)) {
        if (flags & 4) {
            result = 1;
        }
    }
    if (result != 0) {
        return;
    }
    pObj->mpLayout->draw();
}

extern "C" void fn_802474F4(Unk80244DC0* pObj) {
    pObj->mFlags |= 1;
}

extern "C" void fn_802474E4(Unk80244DC0* pObj) {
    pObj->mFlags &= ~1;
}

extern "C" void fn_80247450(Unk80244DC0* pObj, s32 arg) {
    if (pObj->mIndex != arg) {
        pObj->mpLayout->unbindAllAnmObj();
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm, pObj->mpPane, true);
        pObj->mpAnm->restart();
    }
    pObj->mIndex = arg;
}

// TODO(fork): R13 kept, the base destructor is called by its mangled name
// (see the note above the externs): this is the deleting destructor of Unk80244D98.
extern "C" void* fn_802473F4(Unk80244D98* pObj, s32 flag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }
        if (flag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

// TODO(fork): the constructors of this unit's widgets are unnamed functions of
// another unit (fn_802400A4), so the vptr they write cannot be the compiler's
// own: it is stored as the class's first member, in the order retail writes it.
extern "C" void* fn_802473B0(Unk80244D98* pObj) {
    fn_802400A4(pObj);
    pObj->mFlags = 0;
    pObj->mpVtbl = (void**)lbl_803C4D98;
    return pObj;
}

extern "C" void fn_8024720C(Unk80244D98* pObj) {
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        RPUtlGameResourceMgr::instance()->getArchive(1), (const char*)(lbl_8038C410 + 0x65), NULL);
    pAccessor->mountArchive(pFile, NULL);
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, (const char*)(lbl_8038C410 + 0x70));

    const char* pName = lbl_804C2F08;
    s32 i = 0;
    do {
        (&pObj->mpAnm)[i] = pObj->mpLayout->createAnmObj(NULL, pAccessor, pName);
    } while (--i >= 0);

    pName = lbl_804C2F0C;
    i = 0;
    do {
        (&pObj->mpPane)[i] = pObj->mpLayout->findPane(pName);
    } while (--i >= 0);

    const char* names[6] = {
        "T_point_00", "T_point_01", "T_point_02", "T_point_03", "T_point_04", "T_point_05",
    };
    i = 5;
    do {
        pObj->mpTextBox[i] = pObj->mpLayout->findTextBox(names[i]);
    } while (--i >= 0);

    RPSysMessage* pMessage = GetSceneMessage();
    pObj->mpTextBox[2]->setMessage(pMessage, 0x533E, 0, 0);
    pObj->mpTextBox[3]->setMessage(pMessage, 0x533E, 0, 0);
    pObj->mpTextBox[4]->setMessage(pMessage, 0x533E, 1, 0);
    pObj->mpTextBox[5]->setMessage(pMessage, 0x533E, 1, 0);
}

extern "C" void fn_80247170(u8* pObj) {
    *(u32*)(pObj + 0x2C) = 4;
    startDynAnmOut__11RPSysLayoutFs(*(void**)(pObj + 0x8), 0);
    *(s32*)(pObj + 0x30) = -1;
    unbindAllAnmObj__11RPSysLayoutFv(*(void**)(pObj + 0x8));
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        *(void**)(pObj + 0xC), *(void**)(pObj + 0x10), true);
    u8* pAnm = *(u8**)(pObj + 0xC);
    *(f32*)(pAnm + 0x14) = (f32)(*(s16*)(pAnm + 0x8));
    *(u8*)(pAnm + 0x5) = 0;
    *(u16*)(pAnm + 0x6) = 1;
    *(s32*)(pObj + 0x30) = 0;
}

// TODO(fork): 98.80% registers: the 0x2C flags word loads into r4 where retail has r5, so
// bPlaying takes r5 where retail has r4 (state is r6 in both)
extern "C" void fn_80246FD0(u8* pObj) {
    if (*(s32*)(pObj + 0x2C) & 1) {
        if (!(*(s32*)(pObj + 0x2C) & 2)) {
            *(s32*)(pObj + 0x2C) = (*(s32*)(pObj + 0x2C) | 2) & ~4;
            (*(RPSysLayout**)(pObj + 0x8))->startDynAnmIn(0);
        } else if ((*(RPSysLayout**)(pObj + 0x8))->isFinishedDynAnmIn()) {
            *(s32*)(pObj + 0x2C) |= 4;
        } else {
            *(s32*)(pObj + 0x2C) &= ~4;
        }
    } else {
        bool bPlaying = false;
        s32 state = *(s32*)(pObj + 0x2C) & 2;
        if (!state) {
            if (*(s32*)(pObj + 0x2C) & 4) {
                bPlaying = true;
            }
        }
        if (!bPlaying) {
            if (state) {
                *(s32*)(pObj + 0x2C) &= ~6;
                startDynAnmOut__11RPSysLayoutFs(*(void**)(pObj + 0x8), 0);
            } else if ((*(RPSysLayout**)(pObj + 0x8))->isFinishedDynAnmOut()) {
                *(s32*)(pObj + 0x2C) |= 4;
            } else {
                *(s32*)(pObj + 0x2C) &= ~4;
            }
        }
    }

    RPSysStringUtility::GetStringHalfSizeNumber(
        *(s32*)(pObj + 0x30), (wchar_t*)(pObj + 0x34), 0x80, 0);
    (*(RPSysLytTextBox**)(pObj + 0x14))->setText((const wchar_t*)(pObj + 0x34), 0);
    (*(RPSysLytTextBox**)(pObj + 0x18))->setText((const wchar_t*)(pObj + 0x34), 0);

    s32 singular = RPSysStringUtility::IsSingular(*(s32*)(pObj + 0x30));
    (*(nw4r::lyt::Pane**)(pObj + 0x1C))->SetVisible(singular);
    (*(nw4r::lyt::Pane**)(pObj + 0x20))->SetVisible(singular);
    (*(nw4r::lyt::Pane**)(pObj + 0x24))->SetVisible(!singular);
    (*(nw4r::lyt::Pane**)(pObj + 0x28))->SetInfluencedAlpha(!singular);

    calc__11RPSysLayoutFv(*(void**)(pObj + 0x8));
}

extern "C" void fn_80246FA0(Unk80244D98* pObj) {
    s32 result = 0;
    u32 flags = pObj->mFlags;
    if (!(flags & 2)) {
        if (flags & 4) {
            result = 1;
        }
    }
    if (result != 0) {
        return;
    }
    pObj->mpLayout->draw();
}

extern "C" void fn_80246F90(Unk80244D98* pObj) {
    pObj->mFlags |= 1;
}

extern "C" void fn_80246F80(Unk80244D98* pObj) {
    pObj->mFlags &= ~1;
}

extern "C" void fn_80246EEC(Unk80244D98* pObj, s32 arg) {
    if (pObj->mNumber != arg) {
        pObj->mpLayout->unbindAllAnmObj();
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm, pObj->mpPane, true);
        pObj->mpAnm->restart();
    }
    pObj->mNumber = arg;
}

// TODO(fork): R13 kept, the base destructor is called by its mangled name
// (see the note above the externs): this is the deleting destructor of Unk80244D70.
extern "C" void* fn_80246E90(Unk80244D70* pObj, s32 flag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }
        if (flag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

// TODO(fork): R13 kept, the base destructor is called by its mangled name
// (see the note above the externs): this is the deleting destructor of Unk80244D4C.
extern "C" void* fn_80246E34(Unk80244D4C* pObj, s32 flag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }
        if (flag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

// TODO(fork): R13 kept, the base destructor is called by its mangled name
// (see the note above the externs): this is the deleting destructor of Unk80244D28.
extern "C" void* fn_80246DD8(Unk80244D28* pObj, s32 flag) {
    if (pObj != NULL) {
        if (pObj != NULL) {
            __dt__15RP_DEBUG_STUB_2Fv(pObj, 0);
        }
        if (flag > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

// TODO(fork): 78.91% scheduling: the pair float copies from lbl_804BF670/lbl_804BF674 stay load-store sequential where retail pairs the two loads before the two stores
extern "C" Unk80244D28* fn_8024668C(Unk80244D28* pObj) {
    fn_802400A4(pObj);
    pObj->mpVtbl = (void**)lbl_803C4D28;
    pObj->mFlags = 0;

    Unk80244D28Entry* pEntry = pObj->mEntry;
    do {
        pEntry->mState = 1;
        pEntry->mpUnk04 = NULL;
        pEntry->mPadIndex = 0;
        pEntry->mUnk0CU = lbl_804BF670[0].u;
        pEntry->mUnk10U = lbl_804BF674;
        pEntry->mUnk14U = lbl_804BF670[0].u;
        pEntry->mUnk18U = lbl_804BF674;
        pEntry->mUnk1CU = lbl_804BF670[0].u;
        pEntry->mUnk20U = lbl_804BF674;
        pEntry->mBlend = lbl_804C2ED8;
        pEntry->mTimer = 0;
        pEntry->mUnk2C = 0;
        pEntry++;
    } while (pEntry < &pObj->mEntry[4]);

    Unk80244D28Target* pTarget = pObj->mTarget;
    do {
        pTarget->mUnk00 = 0;
        pTarget->mUnk04 = 0;
        pTarget->mUnk08 = 0;
        pTarget->mUnk0C = 0;
        pTarget->mUnk10U = lbl_804BF670[0].u;
        pTarget->mUnk14U = lbl_804BF674;
        pTarget->mpUnk18 = NULL;
        pTarget->mUnk28 = 0;
        pTarget++;
    } while (pTarget < &pObj->mTarget[8]);

    for (s32 i = 3; i >= 0; i--) {
        Unk80244D70* pWidget = (Unk80244D70*)::operator new(0x160);
        if (pWidget != NULL) {
            fn_802400A4(pWidget);
            pWidget->mpVtbl = (void**)lbl_803C4D70;
            pWidget->mUnk5C = 0;
            pWidget->mPadIndex = i;
        }
        pObj->mpWidget[i] = pWidget;
        Unk80244D4C* pIndicator = (Unk80244D4C*)::operator new(0x2C);
        if (pIndicator != NULL) {
            fn_802400A4(pIndicator);
            pIndicator->mpVtbl = (void**)lbl_803C4D4C;
            pIndicator->mPadIndex = i;
        }
        pObj->mpIndicator[i] = pIndicator;
    }

    return pObj;
}

// TODO(fork): 91.50% registers: frame 0x70 vs retail 0x80 and the pointer-init store schedule differs; raw offsets follow this unit's existing idiom
extern "C" void fn_80246254(u8* pObj) {
    void* pAccessor = create__19RPSysLytResAccessorFPQ23EGG4Heap(NULL);
    void* pFile = GetFileFromArchive__20RPSysResourceManagerFPQ23EGG7ArchivePCcPUl(
        *(void**)((u8*)spInstance__20RPUtlGameResourceMgr + 0x8), (const char*)(lbl_8038C000 + 0x323), NULL);
    mountArchive__19RPSysLytResAccessorFPvPCc(pAccessor, pFile, NULL);
    *(void**)(pObj + 0x8) = create__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        NULL, pAccessor, (const char*)(lbl_8038C000 + 0x35E));

    const char* paneNames[8];
    struct Unk32 { u32 words[8]; };
    *(Unk32*)paneNames = *(Unk32*)lbl_8038BF58;
    for (s32 i = 7; i >= 0; i--) {
        *(void**)(pObj + i * 4 + 0xC) =
            (*(RPSysLayout**)(pObj + 0x8))->findPane(paneNames[i]);
    }

    const char* textNames[11];
    struct Unk44 { u32 words[11]; };
    *(Unk44*)textNames = *(Unk44*)lbl_8038BF78;
    for (s32 i = 10; i >= 0; i--) {
        *(void**)(pObj + i * 4 + 0x2C) =
            (*(RPSysLayout**)(pObj + 0x8))->findTextBox(textNames[i]);
    }

    void* pMessage = *(void**)((u8*)lbl_804BF730 + 0x60);
    void* pMessage2 = *(void**)((u8*)lbl_804BF730 + 0x64);
    (*(RPSysLytTextBox**)(pObj + 0x2C))->setMessage((RPSysMessage*)pMessage, 0x52D0, 0, 0);
    (*(RPSysLytTextBox**)(pObj + 0x30))->setMessage((RPSysMessage*)pMessage, 0x52DA, 0, 0);
    (*(RPSysLytTextBox**)(pObj + 0x34))->setMessage((RPSysMessage*)pMessage, 0x52DA, 0, 0);
    (*(RPSysLytTextBox**)(pObj + 0x3C))->setMessage((RPSysMessage*)pMessage, 0x52DB, 0, 0);
    (*(RPSysLytTextBox**)(pObj + 0x40))->setMessage((RPSysMessage*)pMessage, 0x52DB, 0, 0);
    (*(RPSysLytTextBox**)(pObj + 0x48))->setMessage((RPSysMessage*)pMessage, 0x52DC, 0, 0);
    (*(RPSysLytTextBox**)(pObj + 0x4C))->setMessage((RPSysMessage*)pMessage, 0x52DC, 0, 0);
    (*(RPSysLytTextBox**)(pObj + 0x38))->setMessage((RPSysMessage*)pMessage, 0x52E4, 0, 0);
    (*(RPSysLytTextBox**)(pObj + 0x44))->setMessage((RPSysMessage*)pMessage, 0x52E4, 0, 0);
    (*(RPSysLytTextBox**)(pObj + 0x50))->setMessage((RPSysMessage*)pMessage, 0x52E4, 0, 0);
    (*(RPSysLytTextBox**)(pObj + 0x54))->setMessage((RPSysMessage*)pMessage2, 0x1C2, 1, 0);

    u8* p200 = pObj + 0x200;
    u8* p1D4 = pObj + 0x1D4;
    u8* p17C = pObj + 0x17C;
    u8* p1A8 = pObj + 0x1A8;
    u8* p22C = pObj + 0x22C;
    u8* p150 = pObj + 0x150;
    u8* p284 = pObj + 0x284;
    u8* p258 = pObj + 0x258;
    *(void**)(pObj + 0x150) = p1D4;
    *(void**)(pObj + 0x154) = p1D4;
    *(void**)(pObj + 0x158) = p1A8;
    *(void**)(pObj + 0x15C) = p200;
    *(void**)(pObj + 0x17C) = p284;
    *(void**)(pObj + 0x180) = p1A8;
    *(void**)(pObj + 0x184) = p22C;
    *(void**)(pObj + 0x188) = p1D4;
    *(void**)(pObj + 0x1A8) = p17C;
    *(void**)(pObj + 0x1AC) = p284;
    *(void**)(pObj + 0x1B0) = p200;
    *(void**)(pObj + 0x1B4) = p150;
    *(void**)(pObj + 0x1D4) = p150;
    *(void**)(pObj + 0x1D8) = p150;
    *(void**)(pObj + 0x1DC) = p17C;
    *(void**)(pObj + 0x1E0) = p22C;
    *(void**)(pObj + 0x200) = p22C;
    *(void**)(pObj + 0x204) = p258;
    *(void**)(pObj + 0x208) = p150;
    *(void**)(pObj + 0x20C) = p1A8;
    *(void**)(pObj + 0x22C) = p258;
    *(void**)(pObj + 0x230) = p200;
    *(void**)(pObj + 0x234) = p1D4;
    *(void**)(pObj + 0x238) = p17C;
    *(void**)(pObj + 0x258) = p200;
    *(void**)(pObj + 0x25C) = p22C;
    *(void**)(pObj + 0x260) = p1D4;
    *(void**)(pObj + 0x264) = p17C;
    *(void**)(pObj + 0x284) = p1A8;
    *(void**)(pObj + 0x288) = p17C;
    *(void**)(pObj + 0x28C) = p200;
    *(void**)(pObj + 0x290) = p200;

    u8* pBase = pObj + 0x58;
    for (s32 i = 2; i >= 0; i--) {
        *(void**)(pBase + 0x220) = createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
            *(void**)(pObj + 0x8), NULL, pAccessor, (const char*)(lbl_8038C000 + 0x371));
        *(void**)(pBase + 0x21C) = createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
            *(void**)(pObj + 0x8), NULL, pAccessor, (const char*)(lbl_8038C000 + 0x371));
        *(void**)(pBase + 0x224) = createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
            *(void**)(pObj + 0x8), NULL, pAccessor, (const char*)(lbl_8038C000 + 0x394));
        pBase -= 0x2C;
    }

    *(void**)(pObj + 0x2A4) = createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        *(void**)(pObj + 0x8), NULL, pAccessor, (const char*)(lbl_8038C000 + 0x3B5));
    *(void**)(pObj + 0x2A0) = createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        *(void**)(pObj + 0x8), NULL, pAccessor, (const char*)(lbl_8038C000 + 0x371 + 0x44));
    *(void**)(pObj + 0x2A8) = createAnmObj__11RPSysLayoutFPQ23EGG4HeapP19RPSysLytResAccessorPCc(
        *(void**)(pObj + 0x8), NULL, pAccessor, (const char*)(lbl_8038C000 + 0x3D6));

    u8* pField = pObj + 0xC;
    s32 j = 3;
    do {
        fn_80240090(*(void**)(pField + 0x5C));
        fn_80240090(*(void**)(pField + 0x6C));
        j--;
        pField -= 4;
    } while (j >= 0);
}

// TODO(fork): 99.86% registers, but only the code rules block the last 0.14%: one `s32 i` shared by
// all three loops matches 100% (an earlier attempt); that body still breaks R13/R4 because the
// unit declares its calls as mangled extern "C" and reads pObj by raw offset. Write this function
// with RPSysLayout/RPSysLytResAccessor and a typed scene object first, then take it to 100%.
extern "C" void fn_802460B4(Unk80244D70* pObj) {
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        RPUtlGameResourceMgr::instance()->getArchive(1), (const char*)(lbl_8038C000 + 0x323), NULL);
    pAccessor->mountArchive(pFile, NULL);
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, (const char*)(lbl_8038C000 + 0x341));

    s32 j;
    const char* names1[5] = {
        "posSelect_01_offIndi_00.brlan", "posSelect_01_onIndi_00.brlan", "posSelect_01_out_00.brlan",
        "posSelect_01_icoCPU_00.brlan",  "posSelect_01_icoPlayer_00.brlan",
    };
    for (s32 i = 4; i >= 0; i--) {
        pObj->mpAnm[i] = pObj->mpLayout->createAnmObj(NULL, pAccessor, names1[i]);
    }

    const char* names2[9] = {
        "N_skillRoot_00", "P_indi_00", "P_indi_01", "P_indi_02", "P_indi_03",
        "N_skill_00",     "W_name_01", "W_name_02", "N_indiRoot_00",
    };
    for (j = 8; j >= 0; j--) {
        pObj->mpPane[j] = pObj->mpLayout->findPane(names2[j]);
    }

    const char* names3[2] = { "T_name_00", "T_name_01" };
    for (j = 1; j >= 0; j--) {
        pObj->mpTextBox[j] = pObj->mpLayout->findTextBox(names3[j]);
    }

    pObj->mpWindow = pObj->mpLayout->findWindow((const char*)(lbl_8038C000 + 0x354));
}

// TODO(fork): 99.75% registers: the pane find loop counter takes r28 where retail has r29
extern "C" void fn_80245FC0(Unk80244D4C* pObj) {
    s32 i;
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        RPUtlGameResourceMgr::instance()->getArchive(1), (const char*)(lbl_8038C000 + 0x323), NULL);
    pAccessor->mountArchive(pFile, NULL);
    pObj->mpLayout = RPSysLayout::create(NULL, pAccessor, (const char*)(lbl_8038C000 + 0x32E));
    const char* names1[2] = { lbl_804C2EA8, lbl_804C2EAC };
    for (s32 i = 1; i >= 0; i--) {
        pObj->mpAnm[i] = pObj->mpLayout->createAnmObj(NULL, pAccessor, names1[i]);
    }
    const char* names2[2] = { lbl_804C2EB0, lbl_804C2EB4 };
    i = 1;
    while (i >= 0) {
        pObj->mpPane[i] = pObj->mpLayout->findPane(names2[i]);
        i--;
    }
}

// TODO(fork): 99.26% registers: the loop-invariant float and the constant pair take f1/f0 swapped
extern "C" void fn_80245E48(u8* pObj) {
    *(u32*)(pObj + 0x58) = 4;
    startDynAnmOut__11RPSysLayoutFs(*(void**)(pObj + 0x8), 0);
    unbindAllAnmObj__11RPSysLayoutFv(*(void**)(pObj + 0x8));

    u8* p6 = pObj + 0x9C;
    u8* p5 = pObj + 0x150 + (*(s32*)(lbl_804A6000 + 0x10) + 4) * 0x2C;
    s32 n1 = 3;
    const f32 zero = lbl_804C2EC0;
    do {
        *(u32*)(p6 + 0x7C) = 1;
        *(u32*)(p6 + 0x80) = (u32)p5;
        *(u32*)(p6 + 0x84) = n1;
        *(f32*)(p6 + 0x88) = lbl_804BF670[0].f;
        *(f32*)(p6 + 0x8C) = lbl_804BF670[1].f;
        *(f32*)(p6 + 0x90) = lbl_804BF670[0].f;
        *(f32*)(p6 + 0x94) = lbl_804BF670[1].f;
        *(f32*)(p6 + 0x98) = lbl_804BF670[0].f;
        *(f32*)(p6 + 0x9C) = lbl_804BF670[1].f;
        *(f32*)(p6 + 0xA0) = zero;
        *(u32*)(p6 + 0xA4) = 0;
        *(u32*)(p6 + 0xA8) = 0;
        *(u32*)(p6 + 0xAC) = 0;
        p6 -= 0x34;
    } while (--n1 >= 0);

    *(s32*)(pObj + 0x14C) = *(s32*)((u8*)lbl_804BF770 + 0x24);

    u8* p5b = pObj + 0x134;
    s32 n2 = 7;
    do {
        *(f32*)(p5b + 0x160) = lbl_804BF670[0].f;
        *(f32*)(p5b + 0x164) = lbl_804BF670[1].f;
        *(u32*)(p5b + 0x168) = 0;
        *(u32*)(p5b + 0x178) = 0;
        p5b -= 0x2C;
    } while (--n2 >= 0);

    u8* p4 = pObj + 0x18;
    s32 n3 = 3;
    do {
        *(f32*)(p4 + 0x2B0) = lbl_804BF670[0].f;
        *(f32*)(p4 + 0x2B4) = lbl_804BF670[1].f;
        p4 -= 0x8;
    } while (--n3 >= 0);

    *(u32*)(pObj + 0x2D4) = (u32)-1;
    *(u32*)(pObj + 0x2D0) = (u32)-1;

    u8* p30 = pObj + 0xC;
    s32 n4 = 3;
    do {
        fn_80240074(*(void**)(p30 + 0x5C));
        fn_80240074(*(void**)(p30 + 0x6C));
        p30 -= 4;
    } while (--n4 >= 0);
}

extern "C" void fn_80245D20(Unk80244D70* pObj) {
    pObj->mUnk5C = 0;
    pObj->mpLayout->unbindAllAnmObj();
    pObj->mpAnm[0]->restart();
    pObj->mpAnm[1]->restart();
    pObj->mpAnm[2]->setRate(0.0f);
    pObj->mpAnm[2]->restart();
    pObj->mpAnm[3]->restart();
    pObj->mpAnm[4]->restart();
    pObj->mPos.x = lbl_804BF670[0].f;
    pObj->mPos.y = lbl_804BF670[1].f;
}

extern "C" void fn_80245C90(Unk80244D4C* pObj) {
    pObj->mpLayout->unbindAllAnmObj();
    pObj->mPos.x = lbl_804BF670[0].f;
    pObj->mPos.y = lbl_804BF670[1].f;
    pObj->mUnk28 = 0;
    pObj->mpLayout->unbindAllAnmObj();
    RPSysLayout::bindAnmObjToPane(pObj->mpAnm[1], pObj->mpPane[1], true);
    RPSysLytAnmObj* pAnm = pObj->mpAnm[1];
    s16 frame = (s16)(pAnm->getFrameMax() - 1.0f);
    pAnm->play(frame);
}

// TODO(fork): 98.61% registers: the second loop's saved-array pointer, index and entry pointer
// take r26/r28/r27 where retail has r28/r26/r29 (its `saved` base is allocated first in retail)
extern "C" void fn_80245B00(u8* pObj) {
    s32 hidden = 0;
    s32 playing = 0;
    s32 flags = *(s32*)(pObj + 0x58);
    if (!(flags & 2)) {
        if (flags & 4) {
            playing = 1;
        }
    }
    if (playing != 0) {
        if (!(flags & 0x20)) {
            hidden = 1;
        }
    }
    if (hidden != 0) {
        return;
    }

    void* saved[4];
    s32 i = *(s32*)(pObj + 0x14C) - 1;
    u8* pEntry = pObj + i * 0x34;
    do {
        saved[i] = *(void**)(pEntry + 0xA8);
        *(void**)(pEntry + 0xA8) = NULL;
        pEntry -= 0x34;
    } while (--i >= 0);

    fn_80244D94(pObj);
    fn_802449E8(pObj);
    fn_8024471C(pObj);

    if (*(s32*)(pObj + 0x58) & 8) {
        return;
    }

    i = *(s32*)(pObj + 0x14C) - 1;
    pEntry = pObj + i * 0x34;
    void** ppSaved = saved + i;
    do {
        void* p = *(void**)(pEntry + 0xA8);
        if (p != NULL && p != *ppSaved) {
            void* pCtrl = getNthController__Q23EGG17CoreControllerMgrFi(
                sInstance__Q23EGG17CoreControllerMgr, *(s32*)(pEntry + 0x8));
            ((RPSysCoreController*)pCtrl)->rumble(RPSysCoreController::ERumblePattern_Cursor);
            RPSndAudioMgr::instance()->startSystemSeWithRemote(0x11, 1 << *(s32*)(pEntry + 0x8));
            RPSndAudioMgr::instance()->startSystemSeWithRemote(0x12, 0xF);
        }
        ppSaved--;
        pEntry -= 0x34;
    } while (--i >= 0);
}

// TODO(fork): 79.38% scheduling: transform loops still schedule differently from retail's stack round-trips; raw offsets follow this unit's existing idiom
extern "C" void fn_8024572C(u8* pObj) {
    s32 flags = *(s32*)(pObj + 0x58);
    if ((flags & 1) != 0) {
        if ((flags & 2) != 0) {
            if ((*(RPSysLayout**)(pObj + 0x8))->isFinishedDynAnmIn()) {
                *(s32*)(pObj + 0x58) = flags | 4;
            } else {
                *(s32*)(pObj + 0x58) = flags & ~4;
            }
        } else {
            *(s32*)(pObj + 0x58) = (flags | 0x32) & ~4;
            (*(RPSysLayout**)(pObj + 0x8))->startDynAnmIn(0);

            f32 scale = 6.5f;
            u8* pOut = pObj + 0x18;
            s32 i = 3;
            s32 off = 0xC;
            do {
                u8* pItem = *(u8**)(*(u8**)((u8*)lbl_804BF768 + 0x18) + off + 4);
                EGG::Vector3f vec = *(EGG::Vector3f*)(pItem + 0x74);
                vec.x += scale * *(f32*)(pItem + 0x5C);
                vec.y += scale * *(f32*)(pItem + 0x60);
                vec.z += scale * *(f32*)(pItem + 0x64);
                EGG::Vector3f out;
                fn_8023198C(*(void**)((u8*)lbl_804BF768 + 0x14), 0, &vec, &out);
                EGG::Vector2f pos2;
                pos2.x = out.x;
                pos2.y = out.y;
                *(f32*)(pOut + 0x2B0) = pos2.x;
                *(f32*)(pOut + 0x2B4) = pos2.y;
                i--;
                off -= 4;
                pOut -= 8;
            } while (i >= 0);

            f32 xOff = -40.0f;
            f32 yOff = lbl_804C2F00;
            u8* pPair = pObj + 0x18;
            u8* pField = pObj + 0xC;
            s32 j = 3;
            do {
                EGG::Vector2f pos2 = *(EGG::Vector2f*)(pPair + 0x2B0);
                u8* pA = *(u8**)(pField + 0x5C);
                *(f32*)(pA + 0x50) = pos2.x;
                *(f32*)(pA + 0x54) = pos2.y + xOff;
                pos2.x += (((j & 1) != 0) ? (-10.0f) : 10.0f);
                u8* pB = *(u8**)(pField + 0x6C);
                *(f32*)(pB + 0x20) = pos2.x;
                *(f32*)(pB + 0x24) = pos2.y + yOff;
                j--;
                pPair -= 8;
                pField -= 4;
            } while (j >= 0);
        }
    } else {
        bool bPlaying = false;
        s32 state = flags & 2;
        if (!state) {
            if ((flags & 4) != 0) {
                bPlaying = true;
            }
        }
        bool bFlag = false;
        if (bPlaying) {
            if ((flags & 0x20) == 0) {
                bFlag = true;
            }
        }
        if (bFlag) {
            return;
        }
        if (state) {
            *(s32*)(pObj + 0x58) = flags & ~6;
            startDynAnmOut__11RPSysLayoutFs(*(void**)(pObj + 0x8), 0);
        } else if ((*(RPSysLayout**)(pObj + 0x8))->isFinishedDynAnmOut()) {
            *(s32*)(pObj + 0x58) = flags | 4;
        } else {
            *(s32*)(pObj + 0x58) = flags & ~4;
        }
    }

    calc__11RPSysLayoutFv(*(void**)(pObj + 0x8));
    *(f32*)(pObj + 0x210) = *(f32*)(*(u8**)(pObj + 0xC) + 0x90);
    *(f32*)(pObj + 0x214) = *(f32*)(*(u8**)(pObj + 0xC) + 0xA0);
    *(f32*)(pObj + 0x23C) = *(f32*)(*(u8**)(pObj + 0x10) + 0x90);
    *(f32*)(pObj + 0x240) = *(f32*)(*(u8**)(pObj + 0x10) + 0xA0);
    *(f32*)(pObj + 0x268) = *(f32*)(*(u8**)(pObj + 0x14) + 0x90);
    *(f32*)(pObj + 0x26C) = *(f32*)(*(u8**)(pObj + 0x14) + 0xA0);
    *(f32*)(pObj + 0x294) = *(f32*)(*(u8**)(pObj + 0x18) + 0x90);
    *(f32*)(pObj + 0x298) = *(f32*)(*(u8**)(pObj + 0x18) + 0xA0);
    *(f32*)(pObj + 0x160) = *(f32*)(pObj + 0x2B0);
    *(f32*)(pObj + 0x164) = *(f32*)(pObj + 0x2B4);
    *(f32*)(pObj + 0x18C) = *(f32*)(pObj + 0x2B8);
    *(f32*)(pObj + 0x190) = *(f32*)(pObj + 0x2BC);
    *(f32*)(pObj + 0x1B8) = *(f32*)(pObj + 0x2C0);
    *(f32*)(pObj + 0x1BC) = *(f32*)(pObj + 0x2C4);
    *(f32*)(pObj + 0x1E4) = *(f32*)(pObj + 0x2C8);
    *(f32*)(pObj + 0x1E8) = *(f32*)(pObj + 0x2CC);

    u8* pField = pObj + 0xC;
    s32 k = 3;
    do {
        if ((*(s32*)(pObj + 0x58) & 0x10) == 0) {
            u8* pItem = *(u8**)(pField + 0x5C);
            if ((*(u32*)(pItem + 0x5C) & 1) == 0) {
                u8* pAnm = *(u8**)(pItem + 0x18);
                *(f32*)(pAnm + 0x10) = 1.0f;
                *(f32*)(pAnm + 0x14) = (f32)(*(s16*)(pAnm + 0x8));
                *(u8*)(pAnm + 0x5) = 0;
                *(u16*)(pAnm + 0x6) = 1;
                *(u32*)(pItem + 0x5C) |= 1;
            }
        }
        fn_8024002C(*(void**)(pField + 0x5C));
        fn_8024002C(*(void**)(pField + 0x6C));
        u8* pItem = *(u8**)(pField + 0x5C);
        s32 value = 0;
        if ((*(u32*)(pItem + 0x5C) & 1) != 0) {
            value = *(u8*)(*(u8**)(pItem + 0x18) + 0x5) & 1;
        }
        if (value != 0) {
            *(s32*)(pObj + 0x58) &= ~0x1C;
        }
        k--;
        pField -= 4;
    } while (k >= 0);
}

// TODO(fork): 97.42% registers: bool flag gets one norm where retail has two, saved-register order differs; raw offsets
// follow this unit's existing idiom. Reading the message without the getter scores 97.52% but is no closer in shape.
extern "C" void fn_802454C8(u8* pObj) {
    RPSysMessage* pMessage;
    u8* pCtrl = *(u8**)(*(u8**)((u8*)lbl_804BF768 + 0x18) + *(s32*)(pObj + 0x8) * 4 + 4);
    u8* pAnm = *(u8**)(pObj + 0x24);
    bool b = *(s32*)(pCtrl + 0x2C) != 0;
    *(u8*)(pAnm + 0xB7) = (*(u8*)(pAnm + 0xB7) & 0xFE) | b;

    EGG::Vector3f vec;
    vec.x = *(f32*)(pObj + 0x50);
    vec.y = *(f32*)(pObj + 0x54);
    vec.z = 0.0f;
    fn_8023191C(*(void**)((u8*)lbl_804BF768 + 0x14), &vec, &vec);
    u8* pDst = *(u8**)(pObj + 0x24);
    *(f32*)(pDst + 0x2C) = vec.x;
    *(f32*)(pDst + 0x30) = vec.y;
    *(f32*)(pDst + 0x34) = vec.z;

    s32 number = fn_80248CE8(*(f32*)(*(u8**)(pCtrl + 0x38) + 0x18));
    RPSysStringUtility::GetStringHalfSizeNumber(number, (wchar_t*)(pObj + 0x60), 0x80, 0);

    pMessage = GetSceneMessage();
    void* pArg = *(void**)(*(u8**)(pCtrl + 0x38) + 0xC);
    u32 fmt = fn_80248CE0(*(void**)(pCtrl + 0x38));
    (*(RPSysLytTextBox**)(pObj + 0x48))
        ->setMessage(pMessage, 0x52EE, 0, 3, pArg, fmt, (wchar_t*)(pObj + 0x60));
    pArg = *(void**)(*(u8**)(pCtrl + 0x38) + 0xC);
    fmt = fn_80248CE0(*(void**)(pCtrl + 0x38));
    (*(RPSysLytTextBox**)(pObj + 0x4C))
        ->setMessage(pMessage, 0x52EE, 0, 3, pArg, fmt, (wchar_t*)(pObj + 0x60));

    s32 player = *(s32*)(*(u8**)(pCtrl + 0x38) + 0x8);
    unbindAllAnmObj__11RPSysLayoutFv(*(void**)(pObj + 0xC));
    bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
        *(void**)(pObj + 0x18), *(void**)(pObj + 0x38), true);
    if (player < 0) {
        bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
            *(void**)(pObj + 0x1C), *(void**)(pObj + 0x3C), true);
        bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
            *(void**)(pObj + 0x1C), *(void**)(pObj + 0x40), true);
        bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
            *(void**)(pObj + 0x1C), *(void**)(pObj + 0x44), true);
    } else {
        bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
            *(void**)(pObj + 0x20), *(void**)(pObj + 0x3C), true);
        bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
            *(void**)(pObj + 0x20), *(void**)(pObj + 0x40), true);
        bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
            *(void**)(pObj + 0x20), *(void**)(pObj + 0x44), true);

        u8* pField = pObj + 0xC;
        s32 i = 3;
        do {
            void* pC = getNthController__Q23EGG17CoreControllerMgrFi(
                sInstance__Q23EGG17CoreControllerMgr, player);
            if (i == *(s32*)((u8*)pC + 4)) {
                bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
                    *(void**)(pObj + 0x14), *(void**)(pField + 0x28), true);
            } else {
                bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(
                    *(void**)(pObj + 0x10), *(void**)(pField + 0x28), true);
            }
            i--;
            pField -= 4;
        } while (i >= 0);
    }

    if (player >= 0) {
        (*(RPSysLytWindow**)(pObj + 0x58))->applyPlayerColor((u32)player, true);
    } else {
        (*(RPSysLytWindow**)(pObj + 0x58))->applyCpuColor(true);
    }
    calc__11RPSysLayoutFv(*(void**)(pObj + 0xC));
}

extern "C" void fn_80245358(Unk80244D4C* pObj) {
    Unk80244D94Player* pPlayer = lbl_804BF768->mppPlayer[pObj->mPadIndex + 1];
    s32 flag = (pPlayer->mUnk2C == 0);
    s32 cur = pObj->mUnk28;
    if (cur == 0 && flag != 0) {
        pObj->mpLayout->unbindAllAnmObj();
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[0], pObj->mpPane[1], true);
        pObj->mpAnm[0]->restart();
    } else if (cur != 0 && flag == 0) {
        pObj->mpLayout->unbindAllAnmObj();
        RPSysLayout::bindAnmObjToPane(pObj->mpAnm[1], pObj->mpPane[1], true);
        pObj->mpAnm[1]->restart();
    }
    pObj->mUnk28 = flag;
    EGG::Vector3f vec;
    vec.x = pObj->mPos.x;
    vec.y = pObj->mPos.y;
    vec.z = 0.0f;
    fn_8023191C(lbl_804BF768->mpUnk14, &vec, &vec);
    pObj->mpPane[0]->SetTranslate(vec);
    pObj->mpLayout->calc();
}

extern "C" void fn_80245290(Unk80244D28* pObj, s32 arg) {
    if (arg == 0) {
        Unk80244D28Entry* pEntry = &pObj->mEntry[pObj->mNumEntries - 1];
        s32 i = pObj->mNumEntries - 1;
        f32 zero = 1.0f;
        do {
            EGG::CoreController* pCtrl =
                EGG::CoreControllerMgr::instance()->getNthController(
                    pEntry->mPadIndex);
            if (pCtrl->getCoreStatus()->getDPDValidFlag() > 0) {
                pEntry->mState = 1;
                pCtrl = EGG::CoreControllerMgr::instance()->getNthController(
                    pEntry->mPadIndex);
                EGG::Vector2f pos = pCtrl->getCoreStatus()->getDpdPos();
                f32 y, x;
                x = pos.x;
                pEntry->mUnk14 = x;
                y = pos.y;
                pEntry->mUnk18 = y;
                pEntry->mUnk0C = x;
                pEntry->mUnk10 = y;
                pEntry->mBlend = zero;
            }
            i--;
            pEntry--;
        } while (i >= 0);
    }
}

// TODO(fork): 87.33% scheduling: float tail (lerp/cursor) scheduling differs; raw offsets follow this unit's existing idiom
extern "C" void fn_80244D94(u8* pObj) {
    s32 i = *(s32*)(pObj + 0x14C) - 1;
    u8* pEntry = pObj + 0x7C + i * 0x34;
    f32 ten = 10.0f;
    f32 half = 0.5f;
    f32 zero = 0.0f;
    f32 one = 1.0f;
    f32 step = 0.2f;
    do {
        s32 state = *(s32*)pEntry;
        if (state == 0) {
            u8* pCtrl = (u8*)getNthController__Q23EGG17CoreControllerMgrFi(
                sInstance__Q23EGG17CoreControllerMgr, *(s32*)(pEntry + 0x8));
            if ((*(u32*)(pCtrl + 0x90C) & 0x80002) != 0) {
                *(void**)(pEntry + 0x4) = *(void**)(*(u8**)(pEntry + 0x4) + 0x0);
                *(f32*)(pEntry + 0x14) = *(f32*)(pEntry + 0x1C);
                *(f32*)(pEntry + 0x18) = *(f32*)(pEntry + 0x20);
                *(f32*)(pEntry + 0x24) = zero;
            } else {
                pCtrl = (u8*)getNthController__Q23EGG17CoreControllerMgrFi(
                    sInstance__Q23EGG17CoreControllerMgr, *(s32*)(pEntry + 0x8));
                if ((*(u32*)(pCtrl + 0x90C) & 0x40001) != 0) {
                    *(void**)(pEntry + 0x4) = *(void**)(*(u8**)(pEntry + 0x4) + 0x4);
                    *(f32*)(pEntry + 0x14) = *(f32*)(pEntry + 0x1C);
                    *(f32*)(pEntry + 0x18) = *(f32*)(pEntry + 0x20);
                    *(f32*)(pEntry + 0x24) = zero;
                }
            }
            pCtrl = (u8*)getNthController__Q23EGG17CoreControllerMgrFi(
                sInstance__Q23EGG17CoreControllerMgr, *(s32*)(pEntry + 0x8));
            if ((*(u32*)(pCtrl + 0x90C) & 0x10008) != 0) {
                *(void**)(pEntry + 0x4) = *(void**)(*(u8**)(pEntry + 0x4) + 0x8);
                *(f32*)(pEntry + 0x14) = *(f32*)(pEntry + 0x1C);
                *(f32*)(pEntry + 0x18) = *(f32*)(pEntry + 0x20);
                *(f32*)(pEntry + 0x24) = zero;
            } else {
                pCtrl = (u8*)getNthController__Q23EGG17CoreControllerMgrFi(
                    sInstance__Q23EGG17CoreControllerMgr, *(s32*)(pEntry + 0x8));
                if ((*(u32*)(pCtrl + 0x90C) & 0x20004) != 0) {
                    *(void**)(pEntry + 0x4) = *(void**)(*(u8**)(pEntry + 0x4) + 0xC);
                    *(f32*)(pEntry + 0x14) = *(f32*)(pEntry + 0x1C);
                    *(f32*)(pEntry + 0x18) = *(f32*)(pEntry + 0x20);
                    *(f32*)(pEntry + 0x24) = zero;
                }
            }
            pCtrl = (u8*)getNthController__Q23EGG17CoreControllerMgrFi(
                sInstance__Q23EGG17CoreControllerMgr, *(s32*)(pEntry + 0x8));
            if ((*(u32*)(pCtrl + 0x14) & 0xF0F) != 0) {
                *(s32*)(pEntry + 0x28) = 0x5A;
            }
            *(f32*)(pEntry + 0xC) = *(f32*)(*(u8**)(pEntry + 0x4) + 0x10);
            *(f32*)(pEntry + 0x10) = *(f32*)(*(u8**)(pEntry + 0x4) + 0x14);
            s32 timer = *(s32*)(pEntry + 0x28) - 1;
            *(s32*)(pEntry + 0x28) = timer;
            if (timer <= 0) {
                *(s32*)(pEntry + 0x28) = 0;
                pCtrl = (u8*)getNthController__Q23EGG17CoreControllerMgrFi(
                    sInstance__Q23EGG17CoreControllerMgr, *(s32*)(pEntry + 0x8));
                if ((s8)*(u8*)(pCtrl + 0x72) > 0) {
                    *(s32*)pEntry = 1;
                    pCtrl = (u8*)getNthController__Q23EGG17CoreControllerMgrFi(
                        sInstance__Q23EGG17CoreControllerMgr, *(s32*)(pEntry + 0x8));
                    EGG::Vector2f pos;
                    getDpdPos__Q23EGG10CoreStatusCFv(&pos, pCtrl + 0x14);
                    *(f32*)(pEntry + 0x14) = pos.x;
                    *(f32*)(pEntry + 0x18) = pos.y;
                    *(f32*)(pEntry + 0x14) = pos.x * (half * (f32)sTVModeWidths__Q23EGG6Screen[sTVMode__Q23EGG6Screen]);
                    *(f32*)(pEntry + 0x18) = *(f32*)(pEntry + 0x18) * (half * -(f32)sTVModeHeights__Q23EGG6Screen[sTVMode__Q23EGG6Screen]);
                    *(f32*)(pEntry + 0xC) = *(f32*)(pEntry + 0x14);
                    *(f32*)(pEntry + 0x10) = *(f32*)(pEntry + 0x18);
                    *(f32*)(pEntry + 0x24) = zero;
                }
            }
        } else if (state == 1) {
            u8* pCtrl = (u8*)getNthController__Q23EGG17CoreControllerMgrFi(
                sInstance__Q23EGG17CoreControllerMgr, *(s32*)(pEntry + 0x8));
            if ((*(u32*)(pCtrl + 0x90C) & 0x80002) != 0 ||
                (*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(
                    sInstance__Q23EGG17CoreControllerMgr, *(s32*)(pEntry + 0x8)) + 0x90C) & 0x40001) != 0 ||
                (*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(
                    sInstance__Q23EGG17CoreControllerMgr, *(s32*)(pEntry + 0x8)) + 0x90C) & 0x10008) != 0 ||
                (*(u32*)((u8*)getNthController__Q23EGG17CoreControllerMgrFi(
                    sInstance__Q23EGG17CoreControllerMgr, *(s32*)(pEntry + 0x8)) + 0x90C) & 0x20004) != 0) {
                *(s32*)pEntry = 0;
                *(s32*)(pEntry + 0x28) = 0x5A;
                *(f32*)(pEntry + 0x14) = *(f32*)(*(u8**)(pEntry + 0x4) + 0x10);
                *(f32*)(pEntry + 0x18) = *(f32*)(*(u8**)(pEntry + 0x4) + 0x14);
                *(f32*)(pEntry + 0x24) = zero;
                *(f32*)(pEntry + 0xC) = *(f32*)(*(u8**)(pEntry + 0x4) + 0x10);
                *(f32*)(pEntry + 0x10) = *(f32*)(*(u8**)(pEntry + 0x4) + 0x14);
            } else {
                pCtrl = (u8*)getNthController__Q23EGG17CoreControllerMgrFi(
                    sInstance__Q23EGG17CoreControllerMgr, *(s32*)(pEntry + 0x8));
                EGG::Vector2f pos;
                getDpdPos__Q23EGG10CoreStatusCFv(&pos, pCtrl + 0x14);
                *(f32*)(pEntry + 0xC) = pos.x;
                *(f32*)(pEntry + 0x10) = pos.y;
                *(f32*)(pEntry + 0xC) = pos.x * (half * (f32)sTVModeWidths__Q23EGG6Screen[sTVMode__Q23EGG6Screen]);
                *(f32*)(pEntry + 0x10) = *(f32*)(pEntry + 0x10) * (half * -(f32)sTVModeHeights__Q23EGG6Screen[sTVMode__Q23EGG6Screen]);
            }
        }
        if (*(s32*)pEntry == 0) {
            f32 t = *(f32*)(pEntry + 0x24) + step;
            f32 targetX = *(f32*)(pEntry + 0xC);
            f32 targetY = *(f32*)(pEntry + 0x10);
            *(f32*)(pEntry + 0x24) = t;
            targetX += ten * (f32)*(s32*)(pEntry + 0x8);
            if (t > one) {
                *(f32*)(pEntry + 0x24) = one;
            }
            f32 x = *(f32*)(pEntry + 0x14);
            x = (*(f32*)(pEntry + 0x24) * (targetX - x)) + x;
            *(f32*)(pEntry + 0x1C) = x;
            f32 y = *(f32*)(pEntry + 0x18);
            y = (*(f32*)(pEntry + 0x24) * (targetY - y)) + y;
            *(f32*)(pEntry + 0x20) = y;
            EGG::Vector2f cursor;
            cursor.x = x;
            cursor.y = y;
            RPSysCursorDrawMgr::instance()->setPlayerCursorPos(
                cursor, (RPSysCursorDrawMgr::EPlayer)*(s32*)(pEntry + 0x8), true);
            *(s32*)(pEntry + 0x30) = 1;
        } else {
            u8* pCtrl = (u8*)getNthController__Q23EGG17CoreControllerMgrFi(
                sInstance__Q23EGG17CoreControllerMgr, *(s32*)(pEntry + 0x8));
            *(s32*)(pEntry + 0x30) = ((s8)*(u8*)(pCtrl + 0x72) > 0);
        }
        i--;
        pEntry -= 0x34;
    } while (i >= 0);
}
