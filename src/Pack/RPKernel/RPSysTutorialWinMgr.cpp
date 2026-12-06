#include <Pack/RPKernel.h>

#include <egg/core.h>

extern "C" void __dl__FPv(void* pBlock);
extern "C" void* fn_801CFE90(void* pObj);
extern "C" void fn_8019A158(void* pObj);
extern "C" void* fn_80199A8C(void* pObj, EGG::Heap* pHeap);

extern "C" void* lbl_804BF560;

/**
 * @brief Layout of the tutorial window manager (offsets observed in the retail binary)
 */
struct TutorialWinMgr {
    u8 unk00[0x8];
    void* mpUnk8; // at 0x8
    u8 unk0C[0x40];
    u32 mFlags; // at 0x4C
    u32 mUnk50; // at 0x50
    u32 mUnk54; // at 0x54
    u16 mUnk58; // at 0x58
    u8 unk5A[6];
    u16 mUnk60; // at 0x60
    u8 unk62[0x264 - 0x62];
    u32 mUnk264; // at 0x264
    u32 mUnk268; // at 0x268
    u32 mUnk26C; // at 0x26C
    u32 mUnk270; // at 0x270
    u32 mUnk274; // at 0x274
    u32 mUnk278; // at 0x278
    u8 unk27C[2];
    u8 mUnk27E; // at 0x27E
    u8 unk27F;
    void* mpUnk280; // at 0x280
};

extern "C" void* fn_80199A4C(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        __dl__FPv(pObj);
    }
    return pObj;
}

extern "C" void fn_80199B48(TutorialWinMgr* pMgr) {
    if ((pMgr->mFlags & 1) && pMgr->mpUnk8 != NULL) {
        RPSysLayout* pLayout =
            *(RPSysLayout**)((u8*)pMgr + 0xC + pMgr->mUnk50 * 4);
        pLayout->draw();
        fn_801CFE90(pMgr->mpUnk280);
    }
}

extern "C" int fn_8019A40C(TutorialWinMgr* pMgr) {
    if (pMgr->mFlags & 1) {
        if (pMgr->mFlags & 0x8) {
            pMgr->mFlags = 0;
            pMgr->mFlags |= 0x81;
            return 1;
        }
        if (pMgr->mUnk27E == 0) {
            pMgr->mUnk58 = 1;
            return 1;
        }
    }
    return 0;
}

extern "C" void fn_8019A644(TutorialWinMgr* pMgr, u32 a, u32 b) {
    pMgr->mUnk50 = a;
    pMgr->mFlags = 0;
    pMgr->mUnk54 = b;
}

extern "C" int fn_8019A5CC(TutorialWinMgr* pMgr, u32 a, u32 b, u32 c) {
    if (!(pMgr->mFlags & 1)) {
        pMgr->mUnk264 = a;
        pMgr->mUnk58 = 0;
        pMgr->mUnk60 = 0;
        pMgr->mUnk268 = b;
        pMgr->mUnk26C = c;
        pMgr->mUnk270 = 0;
        pMgr->mUnk274 = 0;
        pMgr->mUnk278 = 0;
        return 1;
    }
    if (pMgr->mFlags & 0x8) {
        pMgr->mUnk58 = 0;
        pMgr->mFlags = (pMgr->mFlags & ~0x8) | 0x40;
        pMgr->mUnk60 = 0;
        pMgr->mUnk270 = a;
        pMgr->mUnk274 = b;
        pMgr->mUnk278 = c;
        return 1;
    }
    return 0;
}

extern "C" void* fn_8019A658(EGG::Heap* pHeap) {
    if (lbl_804BF560 == NULL) {
        void* pObj = operator new(0x284, pHeap, 4);
        if (pObj != NULL) {
            pObj = fn_80199A8C(pObj, pHeap);
        }
        lbl_804BF560 = pObj;
        return pObj;
    }
    return NULL;
}

extern "C" u32 lbl_803B9C20[];

extern "C" void* fn_80199A8C(void* pThis, EGG::Heap* pHeap) {
    u8* p = (u8*)pThis;
    *(void**)(p + 4) = pHeap;
    *(u32**)p = lbl_803B9C20;
    *(u32*)(p + 0x4C) = 0;
    fn_8019A158(pThis);
    *(u32*)(p + 0x08) = 0;
    *(u32*)(p + 0x0C) = 0;
    *(u32*)(p + 0x14) = 0;
    *(u32*)(p + 0x18) = 0;
    *(u32*)(p + 0x24) = 0;
    *(u32*)(p + 0x2C) = 0;
    *(u32*)(p + 0x30) = 0;
    *(u32*)(p + 0x34) = 0;
    *(u32*)(p + 0x44) = 0;
    *(u8*)(p + 0x27C) = 0;
    *(u32*)(p + 0x10) = 0;
    *(u32*)(p + 0x1C) = 0;
    *(u32*)(p + 0x20) = 0;
    *(u32*)(p + 0x28) = 0;
    *(u32*)(p + 0x38) = 0;
    *(u32*)(p + 0x3C) = 0;
    *(u32*)(p + 0x40) = 0;
    *(u32*)(p + 0x48) = 0;
    *(u8*)(p + 0x27D) = 0;
    *(void**)(p + 0x280) = operator new(0x24, pHeap, 4);
    return pThis;
}
