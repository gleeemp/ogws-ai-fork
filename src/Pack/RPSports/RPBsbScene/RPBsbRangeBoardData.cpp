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

// Virtual objects, one class per call shape; the slot is the count of
// declared virtuals before the called one (the first sits at 0x08).
class VtObj1Arg {
public:
    virtual void v0(void* arg);
};

class VtObj2 {
public:
    virtual void v0();
    virtual void v1();
};

class VtObj2Arg3 {
public:
    virtual void v0();
    virtual void v1(void* a, void* b, char* c);
};

class VtObj3 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
};

class VtObj3Arg3 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2(void* a, void* b, char* c);
};

class VtObj4 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};

class VtObj4Arg3 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(void* a, void* b, char* c);
};

class VtObj5 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
};

class VtObj9 {
public:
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

class VtObj10 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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

// Object at 0x11C: its vptr sits at 0x28 and the called slot is 0x2C.
class RangeBoardDataElem30 {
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
    virtual void v9();
};

extern "C" void fn_80282BC8(u8* pThis) {
    void* p30;
    u8* p;
    s32 i;

    fn_80272908(pThis);
    (*(VtObj4**)(pThis + 0x128))->v3();

    p30 = fn_801F93FC(lbl_804BF740);
    fn_80271A50(pThis, p30);
    *(void**)(*(u8**)(pThis + 0x110) + 0x4) = fn_801F93C4(lbl_804BF740, p30);

    (*(RangeBoardDataElem30**)(pThis + 0x11C))->v9();
    (*(VtObj4**)(pThis + 0x204))->v3();
    (*(VtObj4**)(pThis + 0x208))->v3();
    (*(VtObj4**)(pThis + 0x20C))->v3();
    (*(VtObj2**)(pThis + 0x210))->v1();

    *(s32*)(pThis + 0x258) = -1;
    *(s32*)(pThis + 0x25C) = 0;
    *(u8*)(pThis + 0x260) = 0;
    *(u8*)(pThis + 0x261) = 0;
    *(u8*)(*(u8**)(pThis + 0x27C) + 0x38) = 0;
    *(u8*)(*(u8**)(pThis + 0x280) + 0x38) = 0;

    fn_801BEB18(pThis + 0x218);

    float value = lbl_804C3D2C;
    *(f32*)(pThis + 0x248) = value;
    *(f32*)(pThis + 0x24C) = value;
    *(f32*)(pThis + 0x250) = value;

    p = *(u8**)(*(u8**)(pThis + 0x28C) + 0x4);
    p[3] = 6;
    p[4] = 6;
    p = *(u8**)(*(u8**)(pThis + 0x288) + 0x4);
    p[3] = 7;
    p[4] = 7;
    p = *(u8**)(*(u8**)(pThis + 0x284) + 0x4);
    p[3] = 8;
    p[4] = 8;
    p = *(u8**)(*(u8**)(pThis + 0x280) + 0x4);
    p[3] = 9;
    p[4] = 9;
    p = *(u8**)(*(u8**)(pThis + 0x27C) + 0x4);
    p[3] = 10;
    p[4] = 10;

    p = pThis;
    for (i = 0; i < 5; i++) {
        (*(VtObj5**)(p + 0x27C))->v4();
        p += 4;
    }
}

extern "C" void fn_80282D6C(u8* pThis) {
    s32 i;

    fn_802729E4(pThis);

    (*(VtObj3**)(pThis + 0x208))->v2();
    (*(VtObj3**)(pThis + 0x204))->v2();
    (*(VtObj3**)(pThis + 0x128))->v2();

    for (i = 0; i < 4; i++) {
        ((RangeBoardDataElem*)(*(u8**)(pThis + 0x124) + i * 0x4F0))->v8();
    }

    (*(RangeBoardDataElem**)(pThis + 0x11C))->v8();
    (*(VtObj1Arg**)(pThis + 0x210))->v0(fn_801C15C4(lbl_804BF698, 1));
    (*(VtObj3**)(pThis + 0x20C))->v2();

    char* pStr = lbl_8038D6FC;
    (*(VtObj2Arg3**)(pThis + 0x27C))->v1(lbl_804BE5C8, lbl_804BE5DC, pStr + 0xE6);
    (*(VtObj3Arg3**)(pThis + 0x280))->v2(lbl_804BE5CC, lbl_804BE5E0, pStr + 0xEB);
    (*(VtObj4Arg3**)(pThis + 0x284))->v3(lbl_804BE5D0, lbl_804BE5E4, pStr + 0xEE);
    (*(VtObj4Arg3**)(pThis + 0x288))->v3(lbl_804BE5D4, lbl_804BE5E8, pStr + 0xF7);
    (*(VtObj4Arg3**)(pThis + 0x28C))->v3(lbl_804BE5D8, lbl_804BE5EC, pStr + 0x100);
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
