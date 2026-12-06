#include <Pack/RPGraphics.h>

extern "C" void __dl__FPv(void* pBlock);

extern "C" void* fn_801B3DB0(void* pObj, int freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        __dl__FPv(pObj);
    }
    return pObj;
}

/**
 * @brief Field view of RPGrpModelMaterial used by its unnamed functions
 */
struct T2102MaterialView {
    char pad[0x98];
    u8* mpModel;                                // at 0x98
    nw4r::g3d::ScnMdl::CopiedMatAccess mAccess; // at 0x9C
};

extern "C" void fn_801B284C(RPGrpModelMaterial* pMat, u32 mapMode) {
    T2102MaterialView* pView = (T2102MaterialView*)pMat;
    nw4r::g3d::ResTexSrt srt;

    if (*(void**)((u8*)pMat + 0x9C) == NULL) {
        srt = nw4r::g3d::ResTexSrt(pView->mpModel + 0x1A4);
    } else {
        srt = pView->mAccess.GetResTexSrt(false);

        if (srt.IsValid()) {
            srt = srt;
        } else {
            srt = nw4r::g3d::ResTexSrt(pView->mpModel + 0x1A4);
        }
    }

    EGG::G3DUtility::setManualMapMode(srt, mapMode);
}

