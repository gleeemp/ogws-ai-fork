#include <types.h>

// Extern Functions
extern "C" void __dl__FPv(void* pBlock);
extern "C" void fn_801C48F4(void* pObj, void* pSub);
extern "C" void fn_801C4900(void* pObj, void* pSub);
extern "C" void fn_801C4914(void* pObj);
extern "C" void fn_8024E9DC(void* pObj, s32 arg);
extern "C" void fn_8025889C(void* pObj);
extern "C" void fn_8028A9F0(void* pObj);

extern "C" void fn_802805D4(u8* pThis);
extern "C" void fn_8025307C(void* pObj);
extern "C" void fn_80206AE8(void* pMsg);
extern "C" void fn_80206A10(void* pMsg, s32 arg, u32 value);
extern "C" void fn_80206A30(void* pMsg, s32 arg);
extern "C" void fn_801F9150(void* pObj, void* pMsg, s32 arg);
extern "C" s32 fn_80273E2C(void* pObj);
extern "C" s32 fn_80271C58(void* pObj);
extern "C" void fn_8026C63C(void* pObj, float f);
extern "C" void fn_8026884C(void* pObj);
extern "C" s32 fn_80264EEC(void* pObj);
extern "C" void fn_8026516C(void* pObj);
extern "C" void fn_802718EC(void* pObj, void* pSub);
extern "C" void fn_80270A64(void* pObj);
extern "C" void fn_80273950(void* pObj, s32 arg);
extern "C" void fn_80270A70(void* pObj, void* a, void* b, void* c);
extern "C" void fn_80265280(void* pObj);
extern "C" void fn_80278AF4(void* pObj, s32 arg);
extern "C" void fn_80253DBC(void* pObj, s32 arg);
extern "C" void fn_802718C8(u8* pThis, float f);
extern "C" void fn_80270F58(void* pObj, s32 arg);
extern "C" void fn_80271564(u8* pThis, float f);
extern "C" s32 fn_80271EE8(void* pObj);
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_80272884(u8* pThis);
extern "C" s32 fn_8024E9C8(void* pObj);
extern "C" void fn_8028A6C4(void* pObj, s32 arg);
extern "C" void fn_8028A730(void* pObj, u32 arg);
extern "C" void fn_8028A9FC(void* pObj);
extern "C" void fn_8028A850(void* pObj);
extern "C" void fn_8028A988(void* pObj, s32 arg);
extern "C" void fn_80280470(u8* pThis, float f);
extern "C" void fn_80268754(void* pObj);
extern "C" void fn_80271170(void* pObj, s32 arg);
extern "C" void fn_80273F24(void* pObj, s32 arg, s32 arg2);
extern "C" s32 fn_80278AA0(void* pObj);
extern "C" void fn_8027DB78(void* pObj);
extern "C" void fn_8024F148(void* pObj);
extern "C" void fn_8024F1FC(void* pObj);
extern "C" void fn_8024F204(void* pObj, s32 arg);
extern "C" void fn_80274CF0(void* pObj);
extern "C" void fn_801F5634(void* pObj, s32 a, s32 b, void* pBuf);
extern "C" void fn_80265108(void* pObj, s32 arg);
extern "C" void fn_8024F460(void* pObj);
extern "C" void fn_80274E54(void* pObj);
extern "C" void fn_80257568(void* pObj, void* pArg);
extern "C" void fn_8025E2A8(void* pObj, s32 arg);
extern "C" float lbl_804BE580;
extern "C" float lbl_804BE58C;
extern "C" float lbl_804C3CF0;

// Extern Data
extern "C" float lbl_804BE574;
extern "C" u8 lbl_804C3CE8;
extern "C" u8 lbl_804C3CE9;
extern "C" u8 lbl_804C3CEA;
extern "C" u8 lbl_804C3CEB;
extern "C" void* lbl_804BF730;

// Extern Data
extern "C" float lbl_804BE570;
extern "C" void* lbl_804BF740;
extern "C" float lbl_804BE5A8;
extern "C" float lbl_804BE5AC;
extern "C" float lbl_804BF830;
extern "C" float lbl_804BE590;
extern "C" u32 lbl_8038D6B0[];
extern "C" float lbl_804C3CD0;
extern "C" float lbl_804C3CE4;
extern "C" float lbl_804C3D00;
extern "C" float lbl_804C3CEC;
extern "C" float lbl_804C3D10;
extern "C" u32 lbl_804BE598;

class RangeBoardVtObj {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
};

class RangeBoardPmfObj {
public:
    void vfn_0x0();
};

struct RangeBoardCall8 {
    u32 unk0;                             // at 0x0
    RangeBoardPmfObj* mpObj;              // at 0x4
    void (RangeBoardPmfObj::*mpFunc)();    // at 0x8
};

struct RangeBoardCall14 {
    u32 unk0;                             // at 0x0
    RangeBoardPmfObj* mpObj;              // at 0x4
    u32 unk8[3];                          // at 0x8
    void (RangeBoardPmfObj::*mpFunc)();    // at 0x14
};


class RangeBoardVtObj34 {
public:
    u32 unk0[10];          // at 0x0
    virtual void v0();     // at 0x28
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10(float f);
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33(float f);
    virtual void v34(void* p);
};

extern "C" void fn_8027E41C(u8* pThis) {
    u8* p = *(u8**)(pThis + 0x1CC);
    u8* q = *(u8**)(p + 0x128);
    if (fn_8024E9C8(*(void**)(p + 0x2BC)) != 0) {
        fn_801C48F4(pThis, pThis + 0x16C);
        fn_80253DBC(q, 0);
    }
}

extern "C" void fn_8027E47C(u8* pThis) {
    float value = lbl_804C3CD0;
    *(u32*)(pThis + 0x1D0) = 0;
    *(float*)(pThis + 0x1D4) = value;
    fn_8024E9DC(*(void**)(*(u8**)(pThis + 0x1CC) + 0x2BC), 1);
}

extern "C" void fn_8027E49C(u8* pThis) {
    u8* p = *(u8**)(pThis + 0x1CC);
    u8* q100 = *(u8**)(*(u8**)(p + 0x100));
    u8* q104 = *(u8**)(p + 0x104);
    u8* q108 = *(u8**)(p + 0x108);
    u8* q10C = *(u8**)(p + 0x10C);
    u8* q2B0 = *(u8**)(p + 0x2B0);
    float v = *(float*)(pThis + 0x1D4) - *(float*)(pThis + 0x1DC);
    *(float*)(pThis + 0x1D4) = v;
    if (v < lbl_804C3CD0) {
        *(float*)(pThis + 0x1D4) = lbl_804C3CD0;
        if (fn_80273E2C(q104) == 0) {
            if (*(s32*)(q108 + 0x204) == 6) {
                fn_80265280(q2B0);
            }
            fn_80278AF4(q108, 3);
            fn_80278AF4(q10C, 3);
            fn_80271EE8(p);
            *(float*)(q100 + 0x58) = lbl_804C3CE4;
            fn_801C48F4(pThis, pThis + 0x4C);
        }
    }
}

extern "C" void fn_8027E560(u8* pThis) {
    u8* p = *(u8**)(pThis + 0x1CC);
    if (fn_80271EE8(p) == 0 && *(u32*)(p + 0x224) == 0) {
        *(float*)(pThis + 0x1D4) = lbl_804BE590;
    }
    u8* q = pThis;
    for (s32 i = 0; i < 5; i++) {
        fn_801BFD20(*(void**)(q + 0x1E0));
        q += 4;
    }
}

extern "C" void fn_8027E6D8(u8* pThis) {
    *(u32*)(pThis + 0x1D0) = 0;
}

extern "C" void* fn_8027FB1C(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        __dl__FPv(pObj);
    }
    return pObj;
}

extern "C" void fn_8027F190(u8* pThis) {
    *(float*)(pThis + 0x1D4) = lbl_804C3CEC;
}

extern "C" void fn_8027F8D8(u8* pThis) {
    fn_8024E9DC(*(void**)((u8*)*(void**)(pThis + 0x1CC) + 0x2BC), 0);
}

extern "C" void fn_8027F8E8(u8* pThis) {
    fn_801C48F4(pThis, pThis + 0x2C);
}

extern "C" void fn_8027F8F0(u8* pThis) {
    fn_801C4900(pThis, pThis + 0x18C);
}

extern "C" void fn_8027F8F8(void* pObj) {
    fn_801C4914(pObj);
}

extern "C" void fn_802808A0(u8* pThis) {
    s32 raw = *(s32*)(pThis + 0x1D4);
    float t = (float)raw / lbl_804BF830;
    if (t > lbl_804C3D00) {
        t = lbl_804C3D00;
    } else if (t < lbl_804C3D10) {
        t = lbl_804C3D10;
    }
    *(float*)(pThis + 0xF8) = lbl_804BE5AC + t * (lbl_804BE5A8 - lbl_804BE5AC);
}

extern "C" void fn_801F8750(void* pObj);
extern "C" void fn_80270FE0(void* pObj, s32 arg);
extern "C" void fn_80271010(void* pObj, s32 arg);
extern "C" void* lbl_804BF730;
extern "C" float lbl_804BE5A0;
extern "C" float lbl_804BE5A4;

extern "C" void fn_8028070C(u8* pThis) {
    ((RangeBoardVtObj34*)pThis)->v33(*(float*)(pThis + 0xF0));
    float timer = *(float*)(pThis + 0xF8) + *(float*)(pThis + 0xF0);
    *(float*)(pThis + 0xF8) = timer;
    switch (*(s32*)(pThis + 0xFC)) {
    case 0:
        if (timer > lbl_804BE5A0) {
            fn_801F8750(*(void**)((u8*)lbl_804BF730 + 0x70));
            fn_80270FE0(pThis, 5);
            *(u8*)(*(u32*)(*(u32*)(pThis + 0x100)) + 0x5C) = 0;
            *(float*)(pThis + 0xF8) = 0.0f;
            (*(s32*)(pThis + 0xFC))++;
        }
        break;
    case 1:
        if (timer > lbl_804BE5A4) {
            fn_80271010(pThis, 1);
            fn_801C48F4(pThis, pThis + 0xCC);
        }
        break;
    }
}

extern "C" void fn_802807E4(u8* pThis) {
    float value = lbl_804C3D10;
    *(u32*)(pThis + 0xFC) = 0;
    *(float*)(pThis + 0xF8) = value;
    fn_8028A9F0(*(void**)(pThis + 0x1C8));
}

extern "C" void* fn_80280310(void* pObj, s32 freeFlag) {
    if (pObj != NULL && freeFlag > 0) {
        __dl__FPv(pObj);
    }
    return pObj;
}

extern "C" void fn_802803B0(u8* pThis, s32 arg) {
    if (arg < 0) {
        fn_80270F58(pThis, 0x26);
        fn_80273950(*(void**)(pThis + 0x134), 0);
    } else {
        s32 idx = arg - 1;
        if (idx < 0) {
            idx = 0;
        } else if (idx > 9) {
            idx = 9;
        }
        fn_80270F58(pThis, lbl_8038D6B0[idx]);
        if (arg == 0xF || arg == 0x14 || (arg >= 0x19 && arg <= 0x1E)) {
            fn_80270F58(pThis, 0x2F);
        }
        fn_80273950(*(void**)(pThis + 0x134), (s8)arg);
    }
}

extern "C" void fn_80280350(RangeBoardCall8* pObj) {
    (pObj->mpObj->*pObj->mpFunc)();
}

extern "C" void fn_80280380(RangeBoardCall14* pObj) {
    (pObj->mpObj->*pObj->mpFunc)();
}

extern "C" void fn_8027E8B0(u8* pThis) {
    u8* p = *(u8**)(pThis + 0x1CC);
    fn_80271EE8(p);
    *(float*)(pThis + 0x1D4) = lbl_804BE570;
    *(u32*)(pThis + 0x1D0) = 0;
    fn_80270F58(p, 0x37);
}


extern "C" void fn_8027F6E8(u8* pThis) {
    u8* p = *(u8**)(pThis + 0x1CC);
    u32 idx = *(u32*)(p + 0x224);
    u8* a = *(u8**)(p + (idx ^ 1) * 4 + 0x12C);
    u8* b = *(u8**)(p + idx * 4 + 0x12C);
    ((RangeBoardVtObj*)a)->v6();
    ((RangeBoardVtObj*)b)->v6();
    float v = lbl_804C3CD0;
    *(u32*)(pThis + 0x1D0) = 0;
    *(float*)(pThis + 0x1D4) = v;
}


extern "C" void fn_8027F770(u8* pThis) {
    u8* q;
    u8* p = *(u8**)(pThis + 0x1CC);
    float v = *(float*)(pThis + 0x1D4) - *(float*)(pThis + 0x1DC);
    q = *(u8**)(p + 0x2B0);
    *(float*)(pThis + 0x1D4) = v;
    if (fn_80264EEC(q) != 0 && *(float*)(pThis + 0x1D4) < lbl_804C3CD0) {
        *(u8*)(*(u8**)(p + 0x120) + 0x124) = 0;
        fn_8026516C(q);
        fn_801C48F4(pThis, pThis + 0x6C);
    }
}

extern "C" void fn_80265498(void* pObj);

extern "C" void fn_8027F800(u8* pThis) {
    u8* q;
    u8* p = *(u8**)(pThis + 0x1CC);
    q = *(u8**)(p + 0x2B0);
    ((RangeBoardVtObj*)*(void**)(p + 0x128))->v3();
    fn_80265498(q);
    fn_8026884C(*(void**)(p + 0x118));
    *(float*)(pThis + 0x1D4) = lbl_804C3CD0;
    if (fn_80271EE8(p) == 0 && *(u32*)(p + 0x224) == 0) {
        *(float*)(pThis + 0x1D4) = lbl_804BE590;
    }
}

extern "C" void fn_8027F890(u8* pThis) {
    if (fn_8024E9C8(*(void**)((u8*)*(void**)(pThis + 0x1CC) + 0x2BC)) != 0) {
        fn_801C48F4(pThis, pThis + 0x4C);
    }
}




extern "C" void fn_80280B6C(u8* pThis) {
    u32 count = *(u32*)(pThis + 0x1D0);
    float value = lbl_804C3D10;
    count++;
    *(u32*)(pThis + 0x1D0) = count;
    *(float*)(pThis + 0xF8) = value;
    fn_8028A988(*(void**)(pThis + 0x1C8), lbl_804BE598 - count);
}



extern "C" void fn_80280BE8(u8* pThis) {
    u8* p = *(u8**)(pThis + 0x1CC);
    for (s32 i = 0; i < 0x32; i++) {
        if (*(u8*)(p + 0xD) == 0) {
            *(u32*)(pThis + 0x1E0) = i;
            *(u8**)(pThis + 0x128) = p;
            break;
        }
        p += 0x94;
    }
    u8* q = *(u8**)(pThis + 0x128);
    ((RangeBoardVtObj*)q)->v3();
    u8* r = *(u8**)(pThis + 0x130);
    *(u8**)(r + 0x14) = q;
    float f = *(s32*)(pThis + 0x1D4);
    fn_8026C63C(r, f / lbl_804BF830);
    fn_8026884C(*(void**)(pThis + 0x118));
    fn_802718EC(pThis, q);
}


extern "C" void fn_80280B90(u8* pThis) {
    ((RangeBoardVtObj34*)pThis)->v33(*(float*)(pThis + 0xF0));
    if (*(u8*)(*(u8**)(pThis + 0x11C) + 0x485) != 0) {
        fn_801C48F4(pThis, pThis + 0x184);
    }
}

extern "C" void fn_80280CAC(u8* pThis) {
    fn_80271564(pThis, *(float*)(pThis + 0xF0));
    ((RangeBoardVtObj34*)*(void**)(pThis + 0x11C))->v10(*(float*)(pThis + 0xF0));
    fn_801C48F4(pThis, pThis + 0x164);
}

extern "C" void fn_80280D00(u8* pThis) {
    fn_8028A730(*(void**)(pThis + 0x1C8), lbl_804BE598);
    fn_8028A6C4(*(void**)(pThis + 0x1C8), 0);
    fn_8028A9FC(*(void**)(pThis + 0x1C8));
}

extern "C" void fn_80280D48(u8* pThis) {
    fn_802805D4(pThis);
    fn_801C48F4(pThis, pThis + 0x2C);
}

extern "C" void fn_80280EE0(u8* pThis) {
    u8* p = *(u8**)(pThis + 0x1CC);
    for (s32 i = 0; i < 0x32; i++) {
        fn_8025307C(p);
        p += 0x94;
    }
}

extern "C" void fn_80280D8C(u8* pThis) {
    u8 msg[0x30];
    void* p = lbl_804BF740;
    fn_80206AE8(msg);
    fn_80206A10(msg, 0, *(u32*)(pThis + 0x1D4));
    fn_801F9150(p, msg, -1);
    fn_80206A30(msg, -1);
}

extern "C" void fn_80280EA0(u8* pThis) {
    fn_80272884(pThis);
    ((RangeBoardVtObj*)*(void**)(pThis + 0x1C8))->v7();
}

extern "C" void fn_80280D80() {}

extern "C" void fn_80280D84(u8* pThis) {
    fn_801C48F4(pThis, pThis + 0x144);
}


extern "C" void fn_80280F2C(u8* pThis) {
    fn_8025889C(*(void**)(pThis + 0x11C));
}

class RangeBoardVtObj28 {
public:
    u8 unk0[0x28];        // at 0x0
    virtual void v0();
    virtual void v1();
    u8 unk30[0xC4];      // at 0x30
    float field_0xF0;    // at 0xF0
};

extern "C" void fn_80280FC4(RangeBoardVtObj28* pObj, float f) {
    pObj->field_0xF0 = f;
    pObj->v1();
    fn_802718C8((u8*)pObj, f);
    fn_801C4900(pObj, (u8*)pObj + 0xCC);
}

extern "C" void fn_802728FC(void* pObj);
extern "C" void fn_80268750(void* pObj);

extern "C" void fn_80280F34(u8* pThis) {
    fn_802728FC(pThis);
    ((RangeBoardVtObj34*)*(void**)(pThis + 0x11C))->v11();
    ((RangeBoardVtObj34*)*(void**)(pThis + 0x120))->v11();
    fn_80268750(*(void**)(pThis + 0x118));
    u8* p = *(u8**)(pThis + 0x1CC);
    for (s32 i = 0; i < 0x32; i++) {
        ((RangeBoardVtObj*)p)->v5();
        p += 0x94;
    }
}

extern "C" void fn_8027E6E4(u8* pThis) {
    u8* b;
    u8* c;
    u8* d;
    u8* g;
    u32 state;
    u8* e;
    u8* a;
    u8* p;
    float value;

    value = *(float*)(pThis + 0x1D4) - *(float*)(pThis + 0x1DC);
    p = *(u8**)(pThis + 0x1CC);
    b = *(u8**)(p + 0x104);
    c = *(u8**)(p + 0x128);
    state = *(u32*)(pThis + 0x1D0);
    d = *(u8**)(p + 0x284);
    e = *(u8**)(p + 0x108);
    g = *(u8**)(p + 0x280);
    a = *(u8**)((u8*)lbl_804BF730 + 0x6C);
    *(float*)(pThis + 0x1D4) = value;
    switch (state) {
    case 0:
        if (value < lbl_804C3CD0) {
            fn_80271170(p, 0x4F);
            fn_80273F24(b, 0x14, 0);
            *(float*)(pThis + 0x1D4) = lbl_804BE574;
            (*(u32*)(pThis + 0x1D0))++;
        }
        break;
    case 1:
        if (value < lbl_804C3CD0) {
            u8 buf[4];

            buf[0] = lbl_804C3CE8;
            buf[1] = lbl_804C3CE9;
            buf[2] = lbl_804C3CEA;
            buf[3] = lbl_804C3CEB;
            fn_801F5634(a, 5, 1, buf);
            (*(u32*)(pThis + 0x1D0))++;
        }
        break;
    case 2:
        fn_80278AF4(e, 0xC);
        fn_80253DBC(c, 0);
        fn_8024F204(p, 0);
        fn_8024F1FC(p);
        fn_8027DB78(d);
        fn_80274CF0(g);
        (*(u32*)(pThis + 0x1D0))++;
        break;
    case 3:
        if (fn_80278AA0(e) != 0) {
            fn_8024E9DC(*(void**)(p + 0x2BC), 0);
            fn_8024F148(p);
            *(float*)(pThis + 0x1D4) = lbl_804C3CD0;
            (*(u32*)(pThis + 0x1D0))++;
        }
        break;
    case 4:
        if (fn_8024E9C8(*(void**)(p + 0x2BC)) != 0) {
            *(float*)(pThis + 0x1D4) = lbl_804C3CEC;
            fn_801C48F4(pThis, pThis + 0x16C);
        }
        break;
    }
}

extern "C" void fn_80280560(u8* pThis, float f) {
    fn_80280470(pThis, f);
    ((RangeBoardVtObj34*)*(void**)(pThis + 0x11C))->v10(f);
    ((RangeBoardVtObj34*)pThis)->v34(*(void**)(*(u8**)(pThis + 0x118) + 0xEC));
    fn_80268754(*(void**)(pThis + 0x118));
}

extern "C" void fn_8027E5D4(u8* pThis) {
    u8* a;
    u32 state;
    u8* b;
    u8* c;
    u8* d;
    u8* e;
    u8* f;
    u32 flags;
    u8* p;
    float value;

    value = *(float*)(pThis + 0x1D8) - *(float*)(pThis + 0x1DC);
    p = *(u8**)(pThis + 0x1CC);
    state = *(u32*)(pThis + 0x1D0);
    a = *(u8**)(p + 0x100);
    f = *(u8**)(p + 0x118);
    b = *(u8**)(p + 0x2B0);
    c = *(u8**)(p + 0x2B4);
    d = *(u8**)(a);
    e = *(u8**)(p + 0x280);
    flags = *(u32*)(f + 0x188);
    *(float*)(pThis + 0x1D8) = value;
    switch (state) {
    case 0:
        if (value < lbl_804C3CD0) {
            fn_80265108(b, -1);
            fn_801C48F4(pThis, pThis + 0x16C);
        }
        break;
    case 1:
        if (*(u8*)(c + 0x10) != 0) {
            break;
        }
        if ((flags & 0x40000) || (flags & 0x80000)) {
            fn_8024F460(p);
            fn_80274E54(e);
            fn_801C48F4(pThis, pThis + 0x18C);
        } else {
            *(u8*)(*(u8**)(p + 0x120) + 0xF4) = 1;
            fn_80257568(d, *(void**)(p + 0x120));
            fn_801C48F4(pThis, pThis + 0x16C);
        }
        break;
    }
}

extern "C" void fn_8027E908(u8* pThis) {
    u8* a;
    u8* b;
    u8* c;
    u8* e;
    u8* d;
    float value;
    u8* p;

    value = *(float*)(pThis + 0x1D4) - *(float*)(pThis + 0x1DC);
    p = *(u8**)(pThis + 0x1CC);
    a = *(u8**)(p + 0x118);
    e = *(u8**)(p + 0x280);
    b = *(u8**)(p + 0x2B0);
    c = *(u8**)(p + 0x104);
    d = *(u8**)(p + 0x120);
    *(float*)(pThis + 0x1D4) = value;
    switch (*(u32*)(pThis + 0x1D0)) {
    case 0:
        if (value < lbl_804C3CD0) {
            fn_80271170(p, 0x56);
            *(float*)(pThis + 0x1D4) = lbl_804BE580;
            *(u32*)(pThis + 0x1D0) = 0xA;
        }
        break;
    case 1:
        if (value < lbl_804C3CD0) {
            fn_80273F24(c, 0x11, 0);
            fn_8025E2A8(d, 2);
            fn_80271170(p, 0x58);
            *(u32*)(pThis + 0x1D0) = 0xA;
            *(float*)(pThis + 0x1D4) = lbl_804BE58C;
        }
        break;
    case 0xA:
        if (value < lbl_804C3CD0) {
            u32 flags = *(u32*)(a + 0x188);
            if (flags & 0x40) {
                fn_8024F460(p);
                if (flags & 0x20000) {
                    fn_80274E54(e);
                    fn_801C48F4(pThis, pThis + 0x18C);
                } else {
                    fn_801C48F4(pThis, pThis + 0x12C);
                }
            } else {
                fn_80265108(b, -1);
                f32 f0;
                f32 f1;
                f1 = lbl_804C3CF0;
                f0 = lbl_804C3CD0;
                *(float*)(pThis + 0x1D4) = f1;
                *(float*)(pThis + 0x1D8) = f0;
                fn_801C48F4(pThis, pThis + 0x1AC);
            }
        }
        break;
    }
}