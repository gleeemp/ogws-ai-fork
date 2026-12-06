#include <Pack/RPKernel.h>

// Forward declarations
struct RPUtlLytEntry;

//! Mirror of the layout animation object's observable fields
struct RPUtlLytAnm {
    void* mpAnimTrans; // at 0x0
    //! Frame controller (RPSysFrameCtrl)
    u8 mPlayMode;     // at 0x4
    u8 mFlags;        // at 0x5
    s16 mIsEnabled;   // at 0x6
    s16 mStartFrame;  // at 0x8
    s16 mEndFrame;    // at 0xA
    s16 mLoopFrame;   // at 0xC
    f32 mUpdateRate;  // at 0x10
    f32 mFrame;       // at 0x14
};

//! Layout entry (0x14 bytes)
struct RPUtlLytEntry {
    void* mpVTable;   // at 0x0
    RPUtlLytAnm* mpAnmObj; // at 0x4
    void* mpLayout;   // at 0x8
    void* mpData;     // at 0xC
    s32 mCount;       // at 0x10
};

//! Layout wrapper
struct RPUtlLyt {
    void* mpVTable;       // at 0x0
    RPUtlLytAnm* mpAnmObj; // at 0x4
    void* mpLayoutA;      // at 0x8
    u8 pad0C[0x8];         // at 0xC
    void* mpAccessor;     // at 0x14
    RPSysLayout* mpLayout; // at 0x18
    RPUtlLytEntry* mpEntries; // at 0x1C
    s32 mNumEntries;      // at 0x20
    void** mppPanes;      // at 0x24
    s32 mNumPanes;        // at 0x28
};

//! Pane wrapper (only the flags byte is used here)
struct RPUtlLytPane {
    u8 pad[0xB7];
    u8 mFlags; // at 0xB7
};

extern "C" void* __nwa__FUl(u32 size);
extern "C" void* __construct_new_array(void* pArray, void* pCtor,
                                      void* pDtor, u32 size, u32 count);
extern "C" void __dl__FPv(void* p);

extern "C" void fn_801BFE0C(RPUtlLyt* p, int arg);
extern "C" void fn_801BFE4C(RPUtlLyt* p);
extern "C" int fn_801BFD20(RPUtlLyt* p);
extern "C" void* fn_801C15D4(void* p, const char* pName, int arg);

extern u8 lbl_804A4830[];
extern s32 lbl_804BDC0C;
extern u8 lbl_804BF615;
extern void* lbl_804BF698;

extern void* lbl_803C19A8[];
extern void* lbl_803C19D4[];

extern "C" void fn_801C40C4(RPUtlLyt* p) {
    p->mpAnmObj->mIsEnabled = 0;
}

extern "C" void fn_801C40D4(RPUtlLyt* p) {
    RPSysLytAnmObj* pAnmObj = (RPSysLytAnmObj*)p->mpAnmObj;

    pAnmObj->play((s16)(pAnmObj->getFrameMax() - 1.0f));
    p->mpAnmObj->mIsEnabled = 0;
}

extern "C" void fn_801C413C(RPUtlLyt* p) {
    RPUtlLytAnm* pAnmObj = p->mpAnmObj;

    pAnmObj->mFrame = (f32)pAnmObj->mStartFrame;
    pAnmObj->mFlags = 0;
    pAnmObj->mIsEnabled = 1;
    p->mpAnmObj->mIsEnabled = 0;
}

extern "C" void fn_801C4188(RPUtlLyt* p) {
    p->mpAnmObj->mPlayMode = 1;
    p->mpAnmObj->mUpdateRate = -1.0f;

    RPSysLytAnmObj* pAnmObj = (RPSysLytAnmObj*)p->mpAnmObj;
    pAnmObj->play((s16)(pAnmObj->getFrameMax() - 1.0f));
}

extern "C" void fn_801C41F0(RPUtlLyt* p) {
    p->mpAnmObj->mPlayMode = 0;
    p->mpAnmObj->mUpdateRate = 1.0f;
    RPUtlLytAnm* pAnmObj = p->mpAnmObj;
    pAnmObj->mFrame = (f32)pAnmObj->mStartFrame;
    pAnmObj->mFlags = 0;
    pAnmObj->mIsEnabled = 1;
}

extern "C" void fn_801C4248(RPUtlLyt* p) {
    p->mpAnmObj->mPlayMode = 2;
    p->mpAnmObj->mUpdateRate = 1.0f;
    RPUtlLytAnm* pAnmObj = p->mpAnmObj;
    pAnmObj->mFrame = (f32)pAnmObj->mStartFrame;
    pAnmObj->mFlags = 0;
    pAnmObj->mIsEnabled = 1;
}

extern "C" void fn_801C42A4(RPUtlLyt* p, nw4r::lyt::Pane* pPane) {
    return RPSysLayout::forceBindAnmObjToPane((RPSysLytAnmObj*)p->mpAnmObj,
                                             pPane, true);
}

extern "C" void fn_801C42B0(RPUtlLyt* p, const char* pName) {
    RPSysLayout* pLayout = (RPSysLayout*)p->mpLayoutA;
    nw4r::lyt::Pane* pPane = pLayout->findPane(pName);

    RPSysLayout::forceBindAnmObjToPane((RPSysLytAnmObj*)p->mpAnmObj, pPane,
                                      true);
}

extern "C" void fn_801C42F0(RPUtlLyt* p, nw4r::lyt::Pane* pPane) {
    return RPSysLayout::unbindAnmObjToPane((RPSysLytAnmObj*)p->mpAnmObj, pPane,
                                          true);
}

extern "C" void fn_801C42FC(RPUtlLyt* p, nw4r::lyt::Pane* pPane) {
    return RPSysLayout::bindAnmObjToPane((RPSysLytAnmObj*)p->mpAnmObj, pPane,
                                        true);
}

extern "C" void fn_801C4308(RPUtlLyt* p, const char* pName) {
    ((RPSysLayout*)p->mpLayoutA)
        ->bindAnmObjToPane((RPSysLytAnmObj*)p->mpAnmObj, pName, true);
}

extern "C" RPUtlLytEntry* fn_801C4320(RPUtlLytEntry* pEntry, int mode) {
    if (pEntry != NULL && mode > 0) {
        __dl__FPv(pEntry);
    }
    return pEntry;
}

extern "C" RPUtlLytEntry* fn_801C4360(RPUtlLytEntry* pEntry) {
    pEntry->mpAnmObj = NULL;
    pEntry->mpVTable = lbl_803C19D4;
    pEntry->mpLayout = NULL;
    pEntry->mpData = NULL;
    pEntry->mCount = 0;
    return pEntry;
}

extern "C" int fn_801C4384(RPUtlLyt* p, s32 index) {
    RPUtlLytEntry* pEntry = &p->mpEntries[index];

    if (pEntry->mpAnmObj != NULL) {
        return pEntry->mpAnmObj->mFlags & 1;
    }
    return 1;
}

extern "C" void fn_801C43B0(RPUtlLyt* p, s32 index, u8 flags) {
    RPUtlLytPane* pPane = (RPUtlLytPane*)p->mppPanes[index];

    pPane->mFlags = (pPane->mFlags & 0xFE) | flags;
}

extern "C" void fn_801C43D0(RPUtlLyt* p, s32 index, void* pPane) {
    p->mppPanes[index] = pPane;
}

extern "C" void fn_801C43E0() {}

extern "C" RPUtlLytEntry* fn_801C43E4(RPUtlLyt* p, s32 index,
                                      const char* pName, s32 count) {
    RPUtlLytEntry* pEntry = &p->mpEntries[index];

    RPSysLytAnmObj* pAnmObj = ((RPSysLayout*)p->mpLayout)
                                 ->createAnmObj(NULL, (RPSysLytResAccessor*)p->mpAccessor,
                                                pName);
    pEntry->mpLayout = p->mpLayout;
    pEntry->mpAnmObj = (RPUtlLytAnm*)pAnmObj;
    if (count > 0) {
        pEntry->mCount = count;
        pEntry->mpData = __nwa__FUl(count * 0xC);
    }
    return pEntry;
}

extern "C" void* fn_801C4528(RPUtlLyt* p, s32 index) {
    return p->mppPanes[index];
}

extern "C" RPUtlLytEntry* fn_801C4538(RPUtlLyt* p, s32 index) {
    return &p->mpEntries[index];
}

extern "C" int fn_801C4548(RPUtlLyt* p) {
    if (lbl_804A4830[0x14] == lbl_804BF615) {
        if (lbl_804BDC0C == 5 && p->mpLayout != NULL) {
            p->mpLayout->draw();
        }
    }
    return 0;
}

extern "C" int fn_801C459C(RPUtlLyt* p) {
    return fn_801BFD20(p);
}

extern "C" int fn_801C45A0(RPUtlLyt* p) {
    if (p->mpLayout != NULL) {
        p->mpLayout->calc();
    }
    return 0;
}

extern "C" void fn_801C45D0() {}

extern "C" void fn_801C45D4(RPUtlLyt* p, const char* pName,
                            const char* pLayoutName) {
    void* pData = lbl_804BF698;
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);

    pAccessor->mountArchive(fn_801C15D4(pData, pName, 1), NULL);
    RPSysLayout* pLayout = RPSysLayout::create(NULL, pAccessor, pLayoutName);
    p->mpAccessor = pAccessor;
    p->mpLayout = pLayout;
}

extern "C" void fn_801C464C() {}

extern "C" void fn_801C4650() {}

extern "C" RPUtlLyt* fn_801C4654(RPUtlLyt* p, int mode) {
    if (p != NULL) {
        fn_801BFE0C(p, 0);
        if (mode > 0) {
            __dl__FPv(p);
        }
    }
    return p;
}

extern "C" RPUtlLyt* fn_801C46AC(RPUtlLyt* p) {
    fn_801BFE4C(p);
    p->mpAccessor = NULL;
    p->mpVTable = lbl_803C19A8;
    p->mpLayout = NULL;
    p->mpEntries = NULL;
    p->mNumEntries = 0;
    p->mppPanes = NULL;
    p->mNumPanes = 0;
    return p;
}
