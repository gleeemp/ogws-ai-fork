#include <Pack/RPKernel.h>
#include <Pack/RPUtility/RPUtlLytEntry.h>
#include <Pack/RPUtility/RPUtlLyt.h>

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

//! Pane wrapper (only the flags byte is used here)
struct RPUtlLytPane {
    u8 pad[0xB7];
    u8 mFlags; // at 0xB7
};

extern "C" int fn_801BFD20(Unk803C19A8* p);
extern "C" void* fn_801C15D4(void* p, const char* pName, int arg);

extern u8 lbl_804A4830[];
extern s32 lbl_804BDC0C;
extern u8 lbl_804BF615;
extern void* lbl_804BF698;

Unk803C19A8::Unk803C19A8()
    : mpAccessor(NULL), mpLayout(NULL), mpEntries(NULL), mNumEntries(0),
      mppPanes(NULL), mNumPanes(0) {}

Unk803C19A8::~Unk803C19A8() {}

void Unk803C19A8::create() {}

void Unk803C19A8::init() {}

extern "C" void fn_801C45D4(Unk803C19A8* p, const char* pName,
                            const char* pLayoutName) {
    void* pData = lbl_804BF698;
    RPSysLytResAccessor* pAccessor = RPSysLytResAccessor::create(NULL);

    pAccessor->mountArchive(fn_801C15D4(pData, pName, 1), NULL);
    RPSysLayout* pLayout = RPSysLayout::create(NULL, pAccessor, pLayoutName);
    p->mpAccessor = pAccessor;
    p->mpLayout = pLayout;
}

void Unk803C19A8::reset() {}

int Unk803C19A8::calc() {
    if (mpLayout != NULL) {
        mpLayout->calc();
    }
    return 0;
}

void Unk803C19A8::VF_0x24() {
    fn_801BFD20(this);
}

int Unk803C19A8::draw() {
    if (lbl_804A4830[0x14] == lbl_804BF615) {
        if (lbl_804BDC0C == 5 && mpLayout != NULL) {
            mpLayout->draw();
        }
    }
    return 0;
}

extern "C" RPUtlLytEntry* fn_801C4538(Unk803C19A8* p, s32 index) {
    return &p->mpEntries[index];
}

extern "C" void* fn_801C4528(Unk803C19A8* p, s32 index) {
    return p->mppPanes[index];
}

extern "C" void fn_801C446C(Unk803C19A8* p, s32 numEntries, s32 numPanes) {
    p->mNumEntries = numEntries;
    if (numEntries > 0) {
        p->mpEntries = new RPUtlLytEntry[numEntries];
    }
    p->mNumPanes = numPanes;
    if (numPanes > 0) {
        p->mppPanes = (void**)::operator new[](numPanes * sizeof(void*));
        for (s32 i = 0; i < p->mNumPanes; i++) {
            p->mppPanes[i] = NULL;
        }
    }
}

extern "C" RPUtlLytEntry* fn_801C43E4(Unk803C19A8* p, s32 index,
                                      const char* pName, s32 count) {
    RPUtlLytEntry* pEntry = &p->mpEntries[index];

    RPSysLytAnmObj* pAnmObj = ((RPSysLayout*)p->mpLayout)
                                 ->createAnmObj(NULL, (RPSysLytResAccessor*)p->mpAccessor,
                                                pName);
    pEntry->mpLayout = p->mpLayout;
    pEntry->mpAnmObj = (RPUtlLytAnm*)pAnmObj;
    if (count > 0) {
        pEntry->mCount = count;
        pEntry->mpData = ::operator new[](count * 0xC);
    }
    return pEntry;
}

void Unk803C19A8::findPanes() {}

extern "C" void fn_801C43D0(Unk803C19A8* p, s32 index, void* pPane) {
    p->mppPanes[index] = pPane;
}

extern "C" void fn_801C43B0(Unk803C19A8* p, s32 index, u8 flags) {
    RPUtlLytPane* pPane = (RPUtlLytPane*)p->mppPanes[index];

    pPane->mFlags = (pPane->mFlags & 0xFE) | flags;
}

extern "C" int fn_801C4384(Unk803C19A8* p, s32 index) {
    RPUtlLytEntry* pEntry = &p->mpEntries[index];

    if (pEntry->mpAnmObj != NULL) {
        return pEntry->mpAnmObj->mFlags & 1;
    }
    return 1;
}

RPUtlLytEntry::RPUtlLytEntry() {
    mpAnmObj = NULL;
    mpLayout = NULL;
    mpData = NULL;
    mCount = 0;
}

RPUtlLytEntry::~RPUtlLytEntry() {}

extern "C" void fn_801C4308(RPUtlLytEntry* p, const char* pName) {
    ((RPSysLayout*)p->mpLayout)
        ->bindAnmObjToPane((RPSysLytAnmObj*)p->mpAnmObj, pName, true);
}

extern "C" void fn_801C42FC(RPUtlLytEntry* p, nw4r::lyt::Pane* pPane) {
    return RPSysLayout::bindAnmObjToPane((RPSysLytAnmObj*)p->mpAnmObj, pPane,
                                        true);
}

extern "C" void fn_801C42F0(RPUtlLytEntry* p, nw4r::lyt::Pane* pPane) {
    return RPSysLayout::unbindAnmObjToPane((RPSysLytAnmObj*)p->mpAnmObj, pPane,
                                          true);
}

extern "C" void fn_801C42B0(RPUtlLytEntry* p, const char* pName) {
    RPSysLayout* pLayout = (RPSysLayout*)p->mpLayout;
    nw4r::lyt::Pane* pPane = pLayout->findPane(pName);

    RPSysLayout::forceBindAnmObjToPane((RPSysLytAnmObj*)p->mpAnmObj, pPane,
                                      true);
}

extern "C" void fn_801C42A4(RPUtlLytEntry* p, nw4r::lyt::Pane* pPane) {
    return RPSysLayout::forceBindAnmObjToPane((RPSysLytAnmObj*)p->mpAnmObj,
                                             pPane, true);
}

extern "C" void fn_801C4248(RPUtlLytEntry* p) {
    p->mpAnmObj->mPlayMode = 2;
    p->mpAnmObj->mUpdateRate = 1.0f;
    RPUtlLytAnm* pAnmObj = p->mpAnmObj;
    pAnmObj->mFrame = (f32)pAnmObj->mStartFrame;
    pAnmObj->mFlags = 0;
    pAnmObj->mIsEnabled = 1;
}

extern "C" void fn_801C41F0(RPUtlLytEntry* p) {
    p->mpAnmObj->mPlayMode = 0;
    p->mpAnmObj->mUpdateRate = 1.0f;
    RPUtlLytAnm* pAnmObj = p->mpAnmObj;
    pAnmObj->mFrame = (f32)pAnmObj->mStartFrame;
    pAnmObj->mFlags = 0;
    pAnmObj->mIsEnabled = 1;
}

extern "C" void fn_801C4188(RPUtlLytEntry* p) {
    p->mpAnmObj->mPlayMode = 1;
    p->mpAnmObj->mUpdateRate = -1.0f;

    RPSysLytAnmObj* pAnmObj = (RPSysLytAnmObj*)p->mpAnmObj;
    pAnmObj->play((s16)(pAnmObj->getFrameMax() - 1.0f));
}

extern "C" void fn_801C413C(RPUtlLytEntry* p) {
    RPUtlLytAnm* pAnmObj = p->mpAnmObj;

    pAnmObj->mFrame = (f32)pAnmObj->mStartFrame;
    pAnmObj->mFlags = 0;
    pAnmObj->mIsEnabled = 1;
    p->mpAnmObj->mIsEnabled = 0;
}

extern "C" void fn_801C40D4(RPUtlLytEntry* p) {
    RPSysLytAnmObj* pAnmObj = (RPSysLytAnmObj*)p->mpAnmObj;

    pAnmObj->play((s16)(pAnmObj->getFrameMax() - 1.0f));
    p->mpAnmObj->mIsEnabled = 0;
}

extern "C" void fn_801C40C4(RPUtlLytEntry* p) {
    p->mpAnmObj->mIsEnabled = 0;
}
