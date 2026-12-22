// Behaviour-equivalent tier: the golf field manager's constructor. It sets the base class and vtable, then
// builds the field's sub-objects in order: three 0x50 side objects, the 0xBC sub-object at +0x68, the 0xA4
// pair at +0x54, six sound effects at +0x8C..+0xA0, and the 0x54 sub-object at +0x58 whose five float
// fields are then set from the small-data constants.
#include <Pack/types_pack.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPSports/RPGolScene/RPGolFieldManager.h>

extern "C" {
void __ct__15RP_DEBUG_STUB_1Fv(void* pObj);
void* fn_80290A48(void* pObj);
void* fn_802B8E18(void* pObj);
void* fn_801C26D0(void* pObj, s32 arg);
}

extern "C" u32 lbl_803C78DC[4];
extern "C" u32 lbl_803C78AC[4];
extern "C" char lbl_8038E2BC[];
extern "C" const f32 lbl_804C3F60;
extern "C" const f32 lbl_804C3F64;
extern "C" const f32 lbl_804C3F68;
extern "C" const f32 lbl_804C3F24;
extern "C" const f32 lbl_804C3F28;

//! Allocates a 0x80-byte sound effect from the named table entry, or returns NULL
static RPSysEffect* NewSysEffect(const char* pName) {
    void* pMem = ::operator new(0x80);
    if (pMem != NULL) {
        pMem = new (pMem) RPSysEffect(pName, 1, 0);
    }
    return (RPSysEffect*)pMem;
}

//! Allocates a 0x50 side object and runs its constructor, or returns NULL
static void* NewSide() {
    void* pMem = ::operator new(0x50);
    if (pMem != NULL) {
        pMem = fn_80290A48(pMem);
    }
    return pMem;
}

extern "C" void* fn_80293D74(void* pBlock) {
    RPGolFieldManager* pObj = (RPGolFieldManager*)pBlock;
    u8* p = (u8*)pObj;

    __ct__15RP_DEBUG_STUB_1Fv(pObj);
    *(void**)p = lbl_803C78DC;

    pObj->mpUnk70 = NewSide();
    pObj->mpUnk74 = NewSide();
    pObj->mpUnk78 = NewSide();

    void* pMem = ::operator new(0xBC);
    if (pMem != NULL) {
        pMem = fn_802B8E18(pMem);
    }
    pObj->mpUnk68 = (RPGolFieldSub68*)pMem;

    pObj->mpUnk2C = NULL;
    pObj->mpMatos = NULL;
    pObj->mpUnk38 = NULL;

    u8* pPair = (u8*)::operator new(0xA4);
    if (pPair != NULL) {
        fn_80290A48(pPair);
        *(void**)pPair = lbl_803C78AC;
        fn_80290A48(pPair + 0x50);
    }
    pObj->mpUnk54 = (RPGolFieldPair*)pPair;

    pObj->mpEffects[0] = NewSysEffect(lbl_8038E2BC + 0x108);
    pObj->mpEffects[1] = NewSysEffect(lbl_8038E2BC + 0x118);
    pObj->mpEffects[2] = NewSysEffect(lbl_8038E2BC + 0x12E);
    pObj->mpEffects[3] = NewSysEffect(lbl_8038E2BC + 0x140);
    pObj->mpEffects[4] = NewSysEffect(lbl_8038E2BC + 0x14F);
    pObj->mpEffects[5] = NewSysEffect(lbl_8038E2BC + 0x163);

    pObj->mUnkA4 = 0;
    pObj->mpMatoPins = NULL;

    pMem = ::operator new(0x54);
    if (pMem != NULL) {
        pMem = fn_801C26D0(pMem, 1);
    }
    pObj->mpUnk58 = (RPGolFieldSub58*)pMem;

    pObj->mpUnk58->mUnk50 = lbl_804C3F60;
    pObj->mpUnk58->mUnk20 = lbl_804C3F64;
    pObj->mpUnk58->mUnk38 = lbl_804C3F24;
    pObj->mpUnk58->mUnk3C = lbl_804C3F68;
    pObj->mpUnk58->mUnk40 = lbl_804C3F28;

    return pObj;
}
