#include <Pack/types_pack.h>

#include <Pack/RPSports/RPBsbScene/RPBsbFieldCloud.h>

extern "C" void fn_8026E8BC(void* pObj);
extern "C" void __ct__11Unk803C1870Fv(void* pObj);
extern "C" void fn_801BEB18(void* pMtx);
extern "C" void* __nw__FUl(u32 size);
extern "C" void __ct__Q23EGG8DisposerFv(void* pObj);
extern "C" void __ct__17RPSndMoveValueF32Fv(void* pObj);
extern "C" void List_Append__Q24nw4r2utFPQ34nw4r2ut4ListPv(void* pList, void* pObj);
extern "C" void __construct_array(void* pBlock, void* pCtor, void* pDtor, u32 size, u32 count);
extern "C" void __ct__Q34nw4r3snd11SoundHandleFv(void* pObj);
extern "C" void __dt__Q34nw4r3snd11SoundHandleFv(void* pObj);

extern "C" u8 lbl_803C5480[];
extern "C" u8 lbl_803C3FF8[];
extern "C" u8 lbl_803C52B0[];
extern "C" u8 __vt__19RPSndAudioActorBase[];
extern "C" u8 sActorList__19RPSndAudioActorBase[];

extern "C" const f32 lbl_804C336C;
extern "C" const f32 lbl_804C339C;
extern "C" const f32 lbl_804C3360;

// Field cloud constructor: the base constructor, the model-owning base, a
// zeroed transform and then an optional sound actor (0x78 bytes).
extern "C" RPBsbFieldCloud* fn_80258134(RPBsbFieldCloud* pSelf) {
    u8* p = (u8*)pSelf;

    fn_8026E8BC(pSelf);
    __ct__11Unk803C1870Fv(&pSelf->mUnk08);

    *(void**)p = lbl_803C5480;
    *(void**)(p + 0x8) = lbl_803C5480 + 0x14;

    pSelf->mpUnk4C = NULL;
    pSelf->mUnk58 = lbl_804C339C;
    pSelf->mUnk5C = 0;
    pSelf->mpUnk60 = NULL;
    pSelf->mpUnk64 = NULL;
    pSelf->mpUnk68 = NULL;
    pSelf->mUnk10 = lbl_804C336C;
    pSelf->mUnk14 = lbl_804C336C;
    pSelf->mUnk18 = lbl_804C336C;

    fn_801BEB18(&pSelf->mUnk1C);

    u8* pObj = (u8*)__nw__FUl(0x78);
    if (pObj != NULL) {
        __ct__Q23EGG8DisposerFv(pObj);
        *(void**)pObj = __vt__19RPSndAudioActorBase;
        __ct__17RPSndMoveValueF32Fv(pObj + 0x20);
        *(u8*)(pObj + 0x10) = 0;
        *(u32*)(pObj + 0x14) = 1;
        List_Append__Q24nw4r2utFPQ34nw4r2ut4ListPv(sActorList__19RPSndAudioActorBase, pObj);
        *(void**)(pObj + 0x3C) = lbl_803C3FF8;
        __construct_array(pObj + 0x48, (void*)__ct__Q34nw4r3snd11SoundHandleFv,
                          (void*)__dt__Q34nw4r3snd11SoundHandleFv, 4, 8);
        *(u32*)(pObj + 0x40) = 8;
        *(u32*)(pObj + 0x44) = 8;
        *(void**)pObj = lbl_803C52B0;
        *(void**)(pObj + 0x3C) = lbl_803C52B0 + 0x24;
        *(f32*)(pObj + 0x70) = lbl_804C3360;
        *(f32*)(pObj + 0x6C) = lbl_804C3360;
        *(u32*)(pObj + 0x74) = 0;
    }
    pSelf->mpUnk4C = pObj;
    pSelf->mpUnk50 = NULL;
    pSelf->mpUnk54 = NULL;
    *(void**)(p + 0x6C) = NULL;
    *(void**)(p + 0x74) = NULL;
    *(void**)(p + 0x7C) = NULL;
    *(void**)(p + 0x70) = NULL;
    *(void**)(p + 0x78) = NULL;
    *(void**)(p + 0x80) = NULL;
    return pSelf;
}
