#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoardData.h>

#include <types.h>

// Extern Functions
extern "C" void fn_80272908(void* pObj);
extern "C" void fn_802729E4(void* pObj);
extern "C" void* fn_801F93FC(void* pMgr);
extern "C" void fn_80271A50(void* pObj, void* pArg);
extern "C" void* fn_801F93C4(void* pMgr, void* pArg);
extern "C" void fn_801BEB18(void* pObj);
extern "C" void* fn_801C15C4(void* pObj, s32 arg);

// Extern Data
extern "C" void* lbl_804BF740;
extern "C" void* lbl_804BF698;
extern "C" float lbl_804C3D2C;
extern "C" void* lbl_804BE5C8;
extern "C" void* lbl_804BE5CC;
extern "C" void* lbl_804BE5D0;
extern "C" void* lbl_804BE5D4;
extern "C" void* lbl_804BE5D8;
extern "C" void* lbl_804BE5DC;
extern "C" void* lbl_804BE5E0;
extern "C" void* lbl_804BE5E4;
extern "C" void* lbl_804BE5E8;
extern "C" void* lbl_804BE5EC;
extern "C" char lbl_8038D6FC[];

// Virtual object of the widget at 0x128 and 0x204..0x208 (two slots)
class VtObj2 {
public:
    virtual void v0();
    virtual void v1();
};

// Element of the array at 0x124: its vptr sits at 0x28.
class RangeBoardDataElem {
public:
    u8 unk0[0x28];  // at 0x0
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
};

extern "C" void fn_80282BC8(Unk803C6FF0* pThis) {
    void* pLayout;
    Unk803C70C8Target* pTarget;
    s32 i;

    fn_80272908(pThis);
    pThis->mpUnk128->unk14();

    pLayout = fn_801F93FC(lbl_804BF740);
    fn_80271A50(pThis, pLayout);
    pThis->mpUnk110->mpUnk04 = fn_801F93C4(lbl_804BF740, pLayout);

    pThis->mpUnk11C->unk2C();
    pThis->mpUnk204->unk14();
    pThis->mpUnk208->unk14();
    pThis->mpUnk20C->unk14();
    pThis->mpUnk210->unk0C();

    pThis->mUnk258 = -1;
    pThis->mUnk25C = 0;
    pThis->mUnk260 = 0;
    pThis->mUnk261 = 0;
    pThis->mpPanels[0]->mUnk38 = 0;
    pThis->mpPanels[1]->mUnk38 = 0;

    fn_801BEB18(&pThis->mUnk218);

    f32 value = lbl_804C3D2C;
    pThis->mUnk248 = value;
    pThis->mUnk24C = value;
    pThis->mUnk250 = value;

    pTarget = pThis->mpPanels[4]->mpTarget;
    pTarget->mUnk03 = 6;
    pTarget->mUnk04 = 6;
    pTarget = pThis->mpPanels[3]->mpTarget;
    pTarget->mUnk03 = 7;
    pTarget->mUnk04 = 7;
    pTarget = pThis->mpPanels[2]->mpTarget;
    pTarget->mUnk03 = 8;
    pTarget->mUnk04 = 8;
    pTarget = pThis->mpPanels[1]->mpTarget;
    pTarget->mUnk03 = 9;
    pTarget->mUnk04 = 9;
    pTarget = pThis->mpPanels[0]->mpTarget;
    pTarget->mUnk03 = 10;
    pTarget->mUnk04 = 10;

    for (i = 0; i < 5; i++) {
        pThis->mpPanels[i]->unk18();
    }
}

/**
 * @brief Releases the targets, the panels and sets up the five panes
 *
 * @param pThis Range board object
 */
extern "C" void fn_80282D6C(Unk803C6FF0* pThis) {
    s32 i;

    fn_802729E4(pThis);

    pThis->mpUnk208->unk10();
    pThis->mpUnk204->unk10();
    pThis->mpUnk128->unk10();

    for (i = 0; i < 4; i++) {
        pThis->mpTargets[i].unk28();
    }

    pThis->mpUnk11C->unk28();
    pThis->mpUnk210->unk08(fn_801C15C4(lbl_804BF698, 1));
    pThis->mpUnk20C->unk10();

    char* pStr = lbl_8038D6FC;
    pThis->mpPanels[0]->unk0C(lbl_804BE5C8, lbl_804BE5DC, pStr + 0xE6);
    pThis->mpPanels[1]->unk10(lbl_804BE5CC, lbl_804BE5E0, pStr + 0xEB);
    pThis->mpPanels[2]->unk14(lbl_804BE5D0, lbl_804BE5E4, pStr + 0xEE);
    pThis->mpPanels[3]->unk14(lbl_804BE5D4, lbl_804BE5E8, pStr + 0xF7);
    pThis->mpPanels[4]->unk14(lbl_804BE5D8, lbl_804BE5EC, pStr + 0x100);
}

// Declarations for fn_80282F08
extern "C" void fn_80272A5C(void* pObj);
extern "C" void fn_8025749C(void* pOut, void* pIn);
extern "C" void* fn_80268A30(void* pObj);
extern "C" void fn_80268894(void* pObj, void* pArg);
extern "C" void* fn_8026DB18(void* pObj, void* pArg);
extern "C" void* fn_8026CEA0(void* pObj);
extern "C" void* __construct_new_array(void* pArray, void* pCtor, void* pDtor,
                                       u32 elemSize, u32 count);
extern "C" void fn_8025EBE8();
extern "C" void fn_8025EB90();
extern "C" void fn_802591CC(void* pObj, s32 arg1, void* arg2);
extern "C" void fn_802589B8(void* pObj, void* pArg);
extern "C" void* fn_801F9390(void* pLayout, s32 index);
extern "C" s32 fn_801F8470();
extern "C" void fn_80271B7C(void* pObj);
extern "C" void* fn_80254340(void* pObj);
extern "C" void* fn_80283D90(void* pObj);
extern "C" void* fn_80283F8C(void* pObj);
extern "C" void* fn_8027B75C(void* pObj);
extern "C" void* fn_802756B0(void* pObj);
extern "C" void fn_801C1908(void* pObj);
extern "C" char lbl_803C70C8[];

extern "C" void fn_80282F08(u8* pThis, u8* pArg) {
    struct Vec {
        f32 x, y, z;
    } v8;

    u8* p;
    s32 offset;
    void* pMgr = lbl_804BF740;
    s32 i;

    fn_80272A5C(pThis);
    fn_8025749C(&v8, *(void**)pArg);

    if ((p = (u8*)::operator new(0x18C)) != NULL) {
        p = (u8*)fn_80268A30(p);
    }
    *(u8**)(pThis + 0x118) = p;
    fn_80268894(p, &v8);

    *(u8**)(*(u8**)(pThis + 0x118) + 0xF0) = pThis;

    if ((p = (u8*)::operator new(0x50)) != NULL) {
        p = (u8*)fn_8026DB18(p, *(void**)(pThis + 0x110));
    }
    *(u8**)(pThis + 0x12C) = p;
    *(u8**)(p + 4) = pArg;

    if ((p = (u8*)::operator new(0x88)) != NULL) {
        p = (u8*)fn_8026CEA0(p);
    }
    *(u8**)(pThis + 0x130) = p;
    *(u8**)(p + 4) = pArg;

    p = (u8*)__construct_new_array(::operator new[](0x13D0), (void*)fn_8025EBE8,
                                   (void*)fn_8025EB90, 0x4F0, 4);
    *(u8**)(pThis + 0x124) = p;

    i = 0;
    offset = 0;
    for (; i < 4; i++) {
        u8* e = *(u8**)(pThis + 0x124) + offset;
        *(s32*)(e + 0x34) = 0;
        fn_802591CC(e, i, fn_801F93C4(lbl_804BF740, (void*)i));
        *(s32*)(e + 0x114) = 0;
        ((RangeBoardDataElem*)e)->v7();
        fn_802589B8(e, *(void**)(pThis + 0x12C));
        *(f32*)(e + 0xDC) = v8.x;
        *(f32*)(e + 0xE0) = v8.y;
        *(f32*)(e + 0xE4) = v8.z;
        fn_801F9390(pMgr, i);
        *(u8*)(e + 0xF5) = fn_801F8470();
        offset += 0x4F0;
    }

    fn_80271B7C(pThis);

    if ((p = (u8*)::operator new(0x94)) != NULL) {
        p = (u8*)fn_80254340(p);
    }
    *(u8**)(pThis + 0x128) = p;
    ((VtObj2*)p)->v1();

    p = *(u8**)(pThis + 0x128);
    f32 value = lbl_804C3D2C;
    *(f32*)(p + 0x18) = value;
    *(f32*)(p + 0x1C) = value;
    *(f32*)(p + 0x20) = value;

    if ((p = (u8*)::operator new(0x30)) != NULL) {
        p = (u8*)fn_80283D90(p);
    }
    *(u8**)(pThis + 0x20C) = p;
    ((VtObj2*)p)->v1();

    if ((p = (u8*)::operator new(0x24)) != NULL) {
        p = (u8*)fn_80283F8C(p);
    }
    *(u8**)(pThis + 0x204) = p;
    ((VtObj2*)p)->v1();

    *(s32*)(*(u8**)(pThis + 0x204) + 0x14) = *(s32*)(pThis + 0x20C);

    if ((p = (u8*)::operator new(0x24)) != NULL) {
        p = (u8*)fn_8027B75C(p);
    }
    *(u8**)(pThis + 0x210) = p;

    if ((p = (u8*)::operator new(0x30)) != NULL) {
        p = (u8*)fn_802756B0(p);
    }
    *(u8**)(pThis + 0x208) = p;
    ((VtObj2*)p)->v1();

    *(s32*)(*(u8**)(pThis + 0x208) + 0x14) = *(s32*)(pThis + 0x210);

    for (s32 j = 0; j < 5; j++) {
        p = (u8*)::operator new(0x3C);
        if (p != NULL) {
            fn_801C1908(p);
            *(void**)p = lbl_803C70C8;
            *(u8*)(p + 0x38) = 0;
            fn_801BEB18(p + 8);
        }
        *(u8**)(pThis + 0x27C) = p;
        pThis += 4;
    }
}
