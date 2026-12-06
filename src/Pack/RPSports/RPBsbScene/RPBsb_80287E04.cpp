#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysStringUtility.h>

// Extern Functions
extern "C" void fn_801BFE0C(void* pObj, u32 arg);
extern "C" void fn_801BF1CC(void* pOut, void* pA, void* pB);
extern "C" void fn_801C48F4(void* pObj, void* pArg);
extern "C" s32 fn_801C4900(void* pObj, void* pArg);
extern "C" void fn_801C4914(void* pObj);
extern "C" void fn_80258820(void* pObj);
extern "C" void fn_8025892C(void* pObj, void* pArg);
extern "C" void fn_80258978(void* pOut, void* pObj);
extern "C" void fn_802589C0(void* pObj, void* pArg);
extern "C" void fn_8026038C(void* pObj, s32 arg);
extern "C" void fn_80260ED8(void* pObj, const char* pStr, f32 arg, s32 flag);
extern "C" void fn_802622F8(void* pObj);
extern "C" void fn_8026230C(void* pObj);
extern "C" void fn_80262334(void* pObj);
extern "C" void fn_80262344(void* pObj, void* pArg, f32 arg);
extern "C" void fn_8026256C(void* pObj, s32 arg);
extern "C" void fn_80254AD0(void* pOut, void* pIn);
extern "C" s32 fn_802629CC(void* pObj);
extern "C" void fn_802573EC(void* pOut, void* pA, u32 b);
extern "C" void fn_801BEB18(void* pOut);
extern "C" void fn_801C42F0(void* pObj, void* pArg);
extern "C" void fn_801C42FC(void* pObj, void* pArg);
extern "C" void fn_801C41F0(void* pObj);
extern "C" void fn_801C4248(void* pObj);
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_801C43D0(void* pObj, s32 idx, void* pArg);
extern "C" void fn_80262D54(void* pObj, f32 arg);
extern "C" void fn_80262320(void* pObj);
extern "C" void fn_8024F074(void* pObj);
extern "C" void fn_8024F00C(void* pObj);
extern "C" RPSysLytTextBox* fn_801C4528(void* pObj, s32 arg);
extern "C" void fn_801BF32C(void* pOut, void* pIn, f32 scale);
extern "C" s32 fn_8027402C(void* pObj);
extern "C" void fn_80262364(void* pObj, void* pVec, f32 arg);
extern "C" void fn_80260334(void* pObj);
extern "C" void fn_80263158(void* pObj);
extern "C" void fn_802631C8(void* pObj, f32 arg1, f32 arg2);
extern "C" void fn_802859B8(void* pObj, void* pArg, s32 arg);
extern "C" s32 fn_802628DC(void* pObj);
extern "C" s32 fn_80262930(void* pObj);
extern "C" void fn_802629F0(void* pObj);
extern "C" void fn_802630E8(void* pObj, void* pArg);

// Extern Data
extern u32 lbl_803C7548[];
extern u32 lbl_803C7560[];
extern char lbl_8038DB20[];
extern char lbl_804A87D0[];
extern void* lbl_804BF818;
extern char lbl_804A87DC[];
extern char lbl_804A883C[];
extern char lbl_804A8854[];
extern f32 lbl_804BE680;
extern f32 lbl_804BE684;
extern f32 lbl_804BE694;
extern f32 lbl_804BE724;
extern f32 lbl_804BE728;
extern f32 lbl_804BE72C;
extern f32 lbl_804BE730;
extern f32 lbl_804BE734;
extern f32 lbl_804BE798;
extern f32 lbl_804C3DA4;
extern f32 lbl_804C3DA8;
extern const f32 lbl_804C3DAC;
extern f32 lbl_804C3DBC;
extern f32 lbl_804C3DCC;
extern f32 lbl_804C3DF8;
extern f32 lbl_804C3E00;
extern f32 lbl_804C3E08;
extern f32 lbl_804C3E0C;
extern f32 lbl_804C3E10;

extern "C" void fn_80288988() {}

extern "C" void fn_80288AB4(u8* pObj) {
    fn_801C48F4(pObj, pObj + 0x2C);
}

extern "C" void fn_80288ABC(u8* pObj) {
    fn_801C4900(pObj, pObj + 0x1EC);
}

extern "C" void fn_80288AC4(u8* pObj) {
    fn_801C4900(pObj, pObj + 0x1CC);
}

extern "C" void fn_80288ACC(u8* pObj) {
    fn_801C4900(pObj, pObj + 0x1AC);
}

extern "C" void fn_80288AD4(u8* pObj) {
    fn_801C4900(pObj, pObj + 0x22C);
}

extern "C" void fn_80288BBC(u8* pObj) {
    fn_801C4900(pObj, pObj + 0xAC);
}

extern "C" void fn_80288BC4(u8* pObj) {
    fn_801C4900(pObj, pObj + 0x8C);
}

extern "C" void fn_80288C24(u8* pObj) {
    fn_801C48F4(pObj, pObj + 0x1AC);
}

extern "C" void fn_80288E44(u8* pObj) {
    fn_801C4914(pObj);
}

extern "C" void fn_80288E48(u8* pObj, u32 arg) {
    *(u32*)(pObj + 0x24C) = arg;
}

//! @brief Destroys the object and frees it when requested
extern "C" void* fn_80288E50(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

//! @brief Destroys the object and frees it when requested
extern "C" void* fn_80289850(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

//! @brief Destroys the object and frees it when requested
extern "C" void* fn_80289FF0(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

//! @brief Destroys the object and frees it when requested
extern "C" void* fn_8028A24C(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

//! @brief Destroys the object and frees it when requested
extern "C" void* fn_8028A3CC(void* pObj, int size) {
    if (pObj != NULL) {
        fn_801BFE0C(pObj, 0);
        if (size > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

//! @brief Destroys the object and frees it when requested
extern "C" void* fn_8028A570(void* pObj, int size) {
    if (pObj != NULL) {
        fn_801BFE0C(pObj, 0);
        if (size > 0) {
            ::operator delete(pObj);
        }
    }
    return pObj;
}

extern "C" void fn_80289FCC(u8* pObj) {
    *(u32*)(pObj + 4) = 0;
}

extern "C" void fn_80289FD8(u8* pObj, u32, u32 idx, u32 arg) {
    *(u32*)(pObj + idx * 4 + 0x14) = arg;
}

extern "C" void fn_80289FE8(u8* pObj, u32 arg) {
    *(u32*)(pObj + 0x38) = arg;
}

extern "C" u32 fn_8028A1B0(u8* pObj) {
    return *(u32*)(pObj + 0x18);
}

extern "C" void fn_8028A084() {}

extern "C" void fn_8028A214() {}

extern "C" void fn_8028A218() {}

extern "C" void fn_8028A2E4() {}

extern "C" void fn_8028A21C(u8* pObj) {
    *(u32*)(pObj + 4) = 0;
    *(u32*)(pObj + 0x14) = (u32)-1;
    *(u32*)(pObj + 0x10) = (u32)-1;
}

extern "C" void fn_8028A234(u8* pObj, u32, u32 idx, u32 arg) {
    *(u32*)(pObj + idx * 4 + 0x18) = arg;
}

extern "C" void fn_8028A244(u8* pObj, u32 arg) {
    *(u32*)(pObj + 0x3C) = arg;
}

struct RPBsbVec {
    f32 x;
    f32 y;
    f32 z;
};

//! @brief Resets the batting state object
extern "C" void fn_802883F4(u8* pObj) {
    f32 value = lbl_804C3DAC;

    *(f32*)(pObj + 0x254) = value;
    u8* pInner = *(u8**)(pObj + 0x24C);
    *(u8*)(pInner + 0x3FD) = 0;
    *(f32*)(pInner + 0x3E4) = value;
    fn_8026230C(pInner);
    fn_8026038C(pInner, 0);
    *(u8*)(pInner + 0x408) = 0;
    *(u8*)(pInner + 0x409) = 0;
    *(f32*)(pInner + 0x3DC) = lbl_804BE680;
    *(f32*)(pInner + 0x3D8) = lbl_804BE680;
    fn_8026256C(pInner, 0);
}

//! @brief Stops the batting object and resets its speed
extern "C" void fn_80288600(u8* pObj) {
    u8* pInner = *(u8**)(pObj + 0x24C);

    fn_802631C8(pInner, lbl_804C3DA8, lbl_804C3DA8);
    fn_80262334(pInner);
    *(u8*)(pInner + 0x124) = 0;
    *(f32*)(pObj + 0x254) = lbl_804C3DAC;
}

//! @brief Advances the batting swing and normalizes its direction
extern "C" void fn_8028865C(u8* pObj) {
    u8* pInner = *(u8**)(pObj + 0x24C);
    RPBsbVec a;
    RPBsbVec b;
    f32 speed = *(f32*)(pInner + 0x118);

    fn_80258978(&a, pInner);
    fn_801BF1CC(&b, pInner + 0xDC, &a);
    bool shortSwing = b.x * b.x + b.y * b.y + b.z * b.z <= lbl_804C3DA4;
    if (!shortSwing) {
        PSVECNormalize((const Vec*)&b, (Vec*)&b);
        fn_80262364(pInner, &b, lbl_804BE724);
    }
    f32 limit = lbl_804C3DBC;
    if (limit < (*(f32*)(pObj + 0x254) += speed)) {
        fn_80260334(pInner);
        fn_801C48F4(pObj, pObj + 0x2C);
    }
}

//! @brief Updates the batting aim from the swing vector
extern "C" void fn_8028879C(u8* pObj) {
    u8* pInner = *(u8**)(pObj + 0x24C);
    RPBsbVec a;
    RPBsbVec b;
    RPBsbVec out;
    f32 speed = *(f32*)(pInner + 0x118);

    fn_80258978(&a, pInner);
    fn_801BF1CC(&b, pInner + 0x188, &a);
    f32 zero = lbl_804C3DAC;
    b.y = zero;
    bool shortSwing = b.x * b.x + b.y * b.y + b.z * b.z <= lbl_804C3DA4;
    if (shortSwing) {
        out.x = out.y = out.z = zero;
        fn_80260334(pInner);
        fn_801C48F4(pObj, pObj + 0x10C);
    } else {
        f32 mag = PSVECMag((Vec*)&b);
        PSVECNormalize((const Vec*)&b, (Vec*)&b);
        f32 limit = *(f32*)(pInner + 0x224) * speed;
        if (mag > limit) {
            RPBsbVec v;
            fn_801BF32C(&v, &b, limit);
            out.x = v.x;
            out.y = v.y;
            out.z = v.z;
        } else {
            RPBsbVec v;
            fn_801BF32C(&v, &b, mag);
            out.x = v.x;
            out.y = v.y;
            out.z = v.z;
            fn_80260334(pInner);
            fn_801C48F4(pObj, pObj + 0x10C);
        }
    }
    *(f32*)(pInner + 0x164) = out.x;
    *(f32*)(pInner + 0x168) = out.y;
    *(f32*)(pInner + 0x16C) = out.z;
}

//! @brief Updates the batting object's aim vector
extern "C" void fn_80288738(u8* pObj) {
    u8* pInner = *(u8**)(pObj + 0x24C);
    RPBsbVec a;
    RPBsbVec b;

    *(f32*)(pObj + 0x254) = lbl_804C3DAC;
    fn_80258978(&a, pInner);
    fn_801BF1CC(&b, pInner + 0x188, &a);
    *(f32*)(pInner + 0x164) = b.x;
    *(f32*)(pInner + 0x168) = b.y;
    *(f32*)(pInner + 0x16C) = b.z;
}

//! @brief Sets up the batting cursor
extern "C" void fn_8028890C(u8* pObj) {
    u8* pInner = *(u8**)(pObj + 0x24C);

    fn_8026038C(pInner, 0);
    fn_802622F8(pInner);
    if (*(s32*)(pInner + 0x114) == 2) {
        fn_80260ED8(pInner, lbl_804A883C, lbl_804BE684, 1);
    } else {
        fn_80260ED8(pInner, lbl_804A8854, lbl_804BE684, 0);
    }
}

//! @brief Tests whether the batting state is ready
extern "C" s32 fn_80288ADC(u8* pObj) {
    if ((fn_801C4900(pObj, pObj + 0x12C) != 0 && *(s32*)(pObj + 0x250) == 3) ||
        (fn_801C4900(pObj, pObj + 0x14C) != 0 && *(s32*)(pObj + 0x250) == 2)) {
        return 1;
    }
    return 0;
}

//! @brief Tests whether the batting state is ready
extern "C" s32 fn_80288B4C(u8* pObj) {
    if ((fn_801C4900(pObj, pObj + 0x12C) != 0 && *(s32*)(pObj + 0x250) == 3) ||
        (fn_801C4900(pObj, pObj + 0x14C) != 0 && *(s32*)(pObj + 0x250) == 2)) {
        return 1;
    }
    return 0;
}

//! @brief Tests whether either batting pane is attached
extern "C" s32 fn_80288BCC(u8* pObj) {
    if (fn_801C4900(pObj, pObj + 0x16C) != 0 || fn_801C4900(pObj, pObj + 0x18C) != 0) {
        return 1;
    } else {
        return 0;
    }
}

//! @brief Releases the batting object
extern "C" void fn_80288C2C(u8* pObj) {
    u8* pInner = *(u8**)(pObj + 0x24C);

    if (fn_801C4900(pObj, pObj + 0x2C) != 0 || fn_801C4900(pObj, pObj + 0x4C) != 0) {
        fn_801C48F4(pObj, pObj + 0x2C);
        goto end;
    }
    if (fn_801C4900(pObj, pObj + 0x20C) != 0) {
        goto end;
    }
    if (fn_801C4900(pObj, pObj + 0x22C) != 0) {
        goto end;
    }
    if (fn_802629CC(pInner) != 0) {
        fn_802631C8(pInner, lbl_804C3DA8, lbl_804C3DA8);
    } else {
        fn_802631C8(pInner, lbl_804C3DCC, lbl_804C3DA8);
    }
    fn_802859B8(pObj, pInner + 0x1B8, 1);
end:
    *(u8*)(pInner + 0x124) = 0;
    fn_80262344(pInner, lbl_804A87DC, lbl_804BE694);
}

//! @brief Resets the batting object
extern "C" void fn_80288D1C(u8* pObj) {
    u8* pInner = *(u8**)(pObj + 0x24C);

    fn_8025892C(pInner, pInner + 0x1B8);
    fn_80263158(pInner);
    fn_802631C8(pInner, lbl_804C3DA8, lbl_804C3DA8);
    fn_80262334(pInner);
    fn_801C48F4(pObj, pObj + 0x2C);
}

//! @brief Releases the current batting pane
extern "C" void fn_80288D88(u8* pObj) {
    u8* pInner = *(u8**)(pObj + 0x24C);

    if (*(s32*)(pInner + 0x114) == 2) {
        fn_801C48F4(pObj, pObj + 0x20C);
    } else {
        fn_801C48F4(pObj, pObj + 0x4C);
    }
    fn_80258820(pInner);
}

//! @brief Tests whether any batting pane is attached
extern "C" s32 fn_80288DD8(u8* pObj) {
    if (fn_801C4900(pObj, pObj + 0x2C) != 0 || fn_801C4900(pObj, pObj + 0x4C) != 0 ||
        fn_801C4900(pObj, pObj + 0x20C) != 0) {
        return 1;
    } else {
        return 0;
    }
}

//! @brief Calls the member function pointer at offset 0x8
struct RPBsbPmfInner {
    virtual void v0();
};

struct RPBsbPmfOuter8 {
    u8 mPad[4];
    RPBsbPmfInner* mpObj;             // at 0x4
    void (RPBsbPmfInner::*mpPmf)();   // at 0x8
};

struct RPBsbPmfOuter14 {
    u8 mPad[4];
    RPBsbPmfInner* mpObj;              // at 0x4
    u8 mPad2[0xC];
    void (RPBsbPmfInner::*mpPmf2)();   // at 0x14
};

extern "C" void fn_80289890(RPBsbPmfOuter8* pObj) {
    (pObj->mpObj->*pObj->mpPmf)();
}

extern "C" void fn_802898C0(RPBsbPmfOuter14* pObj) {
    (pObj->mpObj->*pObj->mpPmf2)();
}

//! @brief Initializes the batting state data
extern "C" void fn_8028A030(u8* pObj) {
    f32 zero = lbl_804C3DF8;

    *(u32*)(pObj + 0x4) = 0;
    *(u32*)(pObj + 0x0) = (u32)lbl_803C7548;
    *(u32*)(pObj + 0x8) = 0;
    *(f32*)(pObj + 0xC) = zero;
    *(u8*)(pObj + 0x10) = 0;
    *(u32*)(pObj + 0x38) = 0;
    *(u32*)(pObj + 0x3C) = 0;
    *(u32*)(pObj + 0x14) = 0;
    *(u32*)(pObj + 0x18) = 0;
    *(u32*)(pObj + 0x1C) = 0;
    *(u32*)(pObj + 0x20) = 0;
    *(u32*)(pObj + 0x24) = 0;
    *(u32*)(pObj + 0x28) = 0;
    *(u32*)(pObj + 0x2C) = 0;
    *(u32*)(pObj + 0x30) = 0;
    *(u32*)(pObj + 0x34) = 0;
}

//! @brief Copies the batting matrix into each pane and updates it
extern "C" void fn_8028A0E4(u8* pObj) {
    f32 pos[4];
    f32 mtx[12];

    fn_802573EC(pos, *(void**)(pObj + 0x3C), *(u32*)(pObj + 0x8));
    fn_801BEB18(mtx);
    mtx[3] = pos[0];
    mtx[7] = pos[1];
    mtx[11] = pos[2];
    for (int i = 0; i < 9; i++) {
        u8* pInner = *(u8**)(pObj + 0x18);
        pObj += 4;
        for (int j = 0; j < 12; j++) {
            *(f32*)(pInner + 0x7C + j * 4) = mtx[j];
        }
    }
}

//! @brief Finds and registers the batting layout panes
extern "C" void fn_8028A5C8(u8* pObj) {
    fn_801C43D0(pObj, 0, ((RPSysLayout*)*(void**)(pObj + 0x18))->findTextBox(lbl_8038DB20 + 0x252));
    fn_801C43D0(pObj, 2, ((RPSysLayout*)*(void**)(pObj + 0x18))->findTextBox(lbl_8038DB20 + 0x25C));
    fn_801C43D0(pObj, 4, ((RPSysLayout*)*(void**)(pObj + 0x18))->findPane(lbl_8038DB20 + 0x265));
    fn_801C43D0(pObj, 5, ((RPSysLayout*)*(void**)(pObj + 0x18))->findPane(lbl_8038DB20 + 0x26E));
    fn_801C43D0(pObj, 6, ((RPSysLayout*)*(void**)(pObj + 0x18))->findPane(lbl_8038DB20 + 0x27D));
    fn_801C43D0(pObj, 7, ((RPSysLayout*)*(void**)(pObj + 0x18))->findTextBox(lbl_8038DB20 + 0x28B));
    fn_801C43D0(pObj, 8, ((RPSysLayout*)*(void**)(pObj + 0x18))->findTextBox(lbl_8038DB20 + 0x299));
}

//! @brief Tells each of the nine panes about the layout
extern "C" void fn_8028A088(u8* pObj, void* pArg) {
    u8* p = pObj;
    for (int i = 0; i < 9; i++) {
        fn_802589C0(*(void**)(p + 0x18), pArg);
        p += 4;
    }
}

//! @brief Returns the pane selected by the two indices
extern "C" void* fn_8028A1B8(u8* pObj) {
    u32 idx1 = *(u32*)(pObj + 0x8);
    u8* p = pObj + idx1 * 4;
    u32 idx2 = *(u32*)(p + 0x10);
    p = pObj + idx2 * 4;
    return *(void**)(p + 0x18);
}

//! @brief Advances the pane index and wraps at nine
extern "C" void fn_8028A1D8(u8* pObj) {
    s32 idx = *(s32*)(pObj + 0x8);
    u8* p = pObj + idx * 4;
    *(s32*)(p + 0x10) = *(s32*)(p + 0x10) + 1;
    idx = *(s32*)(pObj + 0x8);
    p = pObj + idx * 4;
    if (*(s32*)(p + 0x10) < 9) {
        return;
    }
    *(s32*)(p + 0x10) = 0;
}

//! @brief Initializes the batting state data with a vtable
extern "C" void fn_8028A28C(u8* pObj) {
    f32 value = lbl_804C3E00;

    *(u32*)(pObj + 0x0) = (u32)lbl_803C7560;
    *(u32*)(pObj + 0x4) = 0;
    *(u32*)(pObj + 0x8) = 0;
    *(f32*)(pObj + 0xC) = value;
    *(u32*)(pObj + 0x3C) = 0;
    *(u32*)(pObj + 0x18) = 0;
    *(u32*)(pObj + 0x1C) = 0;
    *(u32*)(pObj + 0x20) = 0;
    *(u32*)(pObj + 0x24) = 0;
    *(u32*)(pObj + 0x28) = 0;
    *(u32*)(pObj + 0x2C) = 0;
    *(u32*)(pObj + 0x30) = 0;
    *(u32*)(pObj + 0x34) = 0;
    *(u32*)(pObj + 0x38) = 0;
    *(u32*)(pObj + 0x14) = (u32)-1;
    *(u32*)(pObj + 0x10) = (u32)-1;
}

//! @brief Tests whether any pane is visible
extern "C" s32 fn_80289ACC(u8* pObj) {
    u8* p = pObj;
    u8* pInner;
    for (int i = 0; i < 9; i++) {
        pInner = *(u8**)(p + 0x14);
        if (fn_802628DC(pInner) != 0 && *(u8*)(pInner + 0x3FF) != 0) {
            return 1;
        }
        p += 4;
    }
    return 0;
}

//! @brief Copies the batting matrix into each pane
extern "C" void fn_80289CC0(u8* pObj) {
    f32 pos[4];
    f32 mtx[12];

    fn_802573EC(pos, *(void**)(pObj + 0x38), *(u32*)(pObj + 0x8));
    fn_801BEB18(mtx);
    mtx[3] = pos[0];
    mtx[7] = pos[1];
    mtx[11] = pos[2];
    for (int i = 0; i < 9; i++) {
        u8* pInner = *(u8**)(pObj + 0x14);
        for (int j = 0; j < 12; j++) {
            *(f32*)(pInner + 0x7C + j * 4) = mtx[j];
        }
        fn_80263158(pInner);
        pObj += 4;
    }
}

//! @brief Releases each attached pane
extern "C" void fn_80289D9C(u8* pObj) {
    u8* p = pObj;
    for (int i = 0; i < 9; i++) {
        u8* pInner = *(u8**)(p + 0x14);
        if (pInner != NULL && fn_80262930(pInner) != 0) {
            fn_802629F0(pInner);
        }
        p += 4;
    }
}

//! @brief Updates every pane and advances the batting state machine
extern "C" void fn_80289E0C(u8* pObj, f32 arg) {
    u8* p = pObj;
    s32 flag = 0;

    for (int i = 0; i < 9; i++) {
        u8* pInner = *(u8**)(p + 0x14);
        fn_80262D54(pInner, arg);
        if (fn_802628DC(pInner) != 0) {
            flag = 1;
        }
        p += 4;
    }
    switch (*(s32*)(pObj + 0x4)) {
    case 0:
        if (flag != 0) {
            fn_8024F074(*(void**)(pObj + 0x3C));
            *(s32*)(pObj + 0x4) = *(s32*)(pObj + 0x4) + 1;
        }
        break;
    case 1:
        if (flag == 0) {
            f32 value = lbl_804C3DF8;
            *(s32*)(pObj + 0x4) = *(s32*)(pObj + 0x4) + 1;
            *(f32*)(pObj + 0xC) = value;
        }
        break;
    case 2:
        if (*(f32*)(pObj + 0xC) > lbl_804BE798) {
            fn_8024F00C(*(void**)(pObj + 0x3C));
            *(u8*)(pObj + 0x10) = 0;
            *(s32*)(pObj + 0x4) = 0;
        }
        break;
    }
    *(f32*)(pObj + 0xC) = *(f32*)(pObj + 0xC) + arg;
}

//! @brief Advances the batting state machine
extern "C" s32 fn_8028A2E8(u8* pObj) {
    switch (*(s32*)(pObj + 0x14)) {
    case 0:
        fn_801C42F0(*(void**)(pObj + 0x1C), *(void**)(pObj + 0x20));
        fn_801C42F0(*(void**)(pObj + 0x18), *(void**)(pObj + 0x20));
        fn_801C42F0(*(void**)(pObj + 0x18), *(void**)(pObj + 0x24));
        fn_801C42FC(*(void**)(pObj + 0x18), *(void**)(pObj + 0x20));
        fn_801C42FC(*(void**)(pObj + 0x18), *(void**)(pObj + 0x24));
        fn_801C41F0(*(void**)(pObj + 0x18));
        *(s32*)(pObj + 0x14) = *(s32*)(pObj + 0x14) + 1;
        break;
    case 1: {
        u8* p = *(u8**)(pObj + 0x18);
        u8* q = *(u8**)(p + 4);
        if ((q[5] & 1) != 0) {
            fn_801C42F0(p, *(void**)(pObj + 0x20));
            fn_801C42FC(*(void**)(pObj + 0x1C), *(void**)(pObj + 0x20));
            fn_801C4248(*(void**)(pObj + 0x1C));
            fn_801BFD20(pObj);
            *(s32*)(pObj + 0x14) = *(s32*)(pObj + 0x14) + 1;
        }
        break;
    }
    case 2:
        break;
    }
    return 0;
}

//! @brief Updates the batting count text
// TODO(fork): 99.86% registers: the 0x1C/0x2C pointer loads come out of the scheduler in the other order
// (retail loads 0x1C into r30 before the cmpwi and 0x2C into r31 after it); the bodies and calls match.
extern "C" s32 fn_8028A424(u8* pObj) {
    switch (*(s32*)(pObj + 0x14)) {
    case 0:
        fn_801C41F0(*(void**)(pObj + 0x24));
        *(f32*)(pObj + 0x18) = lbl_804C3E08;
        *(s32*)(pObj + 0x14) = *(s32*)(pObj + 0x14) + 1;
        break;
    case 1:
        if (*(f32*)(pObj + 0x18) >= lbl_804C3E0C) {
            u8* pB = *(u8**)(pObj + 0x2C);
            u8* pA = *(u8**)(pObj + 0x1C);
            s32 idx = *(s32*)(pObj + 0x20);
            switch (idx) {
            case 0: {
                wchar_t buf[0x20];
                fn_8027402C(lbl_804BF818);
                RPSysStringUtility::GetStringFullSizeNumber((s32)pA, buf, 0x20, false);
                fn_801C4528(pB, 0)->setText(buf, 0);
                break;
            }
            case 1: {
                wchar_t buf[0x20];
                fn_8027402C(lbl_804BF818);
                RPSysStringUtility::GetStringFullSizeNumber((s32)pA, buf, 0x20, false);
                fn_801C4528(pB, 2)->setText(buf, 0);
                break;
            }
            }
            fn_801BFD20(pObj);
            *(s32*)(pObj + 0x14) = *(s32*)(pObj + 0x14) + 1;
        }
        break;
    case 2:
        break;
    }
    *(f32*)(pObj + 0x18) = *(f32*)(pObj + 0x18) + lbl_804C3E10;
    return 0;
}

//! @brief Sets up the batting swing object
extern "C" void fn_8028898C(u8* pObj) {
    u8* pInner = *(u8**)(pObj + 0x24C);
    nw4r::math::VEC3 a;
    nw4r::math::VEC3 b;

    fn_802631C8(pInner, lbl_804C3DA8, lbl_804C3DA8);
    fn_80262320(pInner);
    fn_80260334(pInner);
    if (*(s32*)(pInner + 0x114) == 2) {
        fn_80260ED8(pInner, lbl_804A87D0 + 0x6C, lbl_804BE684, 1);
    } else {
        fn_80260ED8(pInner, lbl_804A87D0 + 0x84, lbl_804BE684, 0);
    }
    fn_80262344(pInner, lbl_804A87D0 + 0xC, lbl_804C3DA8);
    fn_80258978(&a, pInner);
    fn_801BF1CC(&b, pInner + 0xDC, &a);
    bool shortSwing = b.LenSq() <= lbl_804C3DA4;
    if (!shortSwing) {
        PSVECNormalize((const Vec*)&b, (Vec*)&b);
        fn_80262364(pInner, &b, lbl_804C3DA8);
    }
    f32 value = lbl_804C3DAC;
    *(f32*)(pInner + 0x164) = *(f32*)(pInner + 0x168) = *(f32*)(pInner + 0x16C) = value;
    *(u8*)(pInner + 0x3E1) = 0;
    *(f32*)(pInner + 0x3D8) = lbl_804BE680;
}

//! @brief Resets every pane's batting vector
extern "C" void fn_80289F24(u8* pObj) {
    f32 zero = lbl_804C3DF8;
    RPBsbVec v;
    u8* p = pObj;

    v.x = zero;
    v.y = zero;
    v.z = zero;
    for (int i = 0; i < 9; i++) {
        u8* pInner = *(u8**)(p + 0x14);
        ((void (*)(u8*))((void**)*(u32*)(pInner + 0x28))[0xB])(pInner);
        *(f32*)(pInner + 0x170) = v.x;
        *(f32*)(pInner + 0x174) = v.y;
        *(f32*)(pInner + 0x178) = v.z;
        p += 4;
    }
    *(u8*)(pObj + 0x10) = 0;
}

//! @brief Finds the pane with the given id and hands it the argument
extern "C" void fn_80289B44(u8* pObj, s32 arg, void* pArg, s32 group) {
    u8* pSlot = NULL;

    *(u8*)(pObj + 0x10) = 1;
    u8* p = pObj;
    for (int i = 0; i < 9; i++) {
        pSlot = *(u8**)(p + 0x14);
        if (arg == *(s32*)(pSlot + 0x10C)) {
            break;
        }
        p += 4;
    }
    fn_802630E8(pSlot, pArg);

    if (group != 0) {
        for (s32 id = 1; id <= 3; id++) {
            u8* pEntry = pObj;
            bool found = false;
            for (int i = 0; i < 9; i++) {
                u8* pInner = *(u8**)(pEntry + 0x14);
                if (id == *(s32*)(pInner + 0x40C)) {
                    fn_802630E8(pInner, pArg);
                    found = true;
                    break;
                }
                pEntry += 4;
            }
            if (!found) {
                break;
            }
        }
    } else {
        for (int i = 0; i < 9; i++) {
            u8* pInner = *(u8**)(pObj + 0x14);
            if (fn_80262930(pInner) != 0) {
                fn_802630E8(pInner, pArg);
            }
            pObj += 4;
        }
    }
}

//! @brief Updates the batting swing state
extern "C" void fn_80288470(u8* pObj) {
    RPBsbVec v;
    u8* p8;
    u8* p = *(u8**)(pObj + 0x24C);
    u8* pInner = *(u8**)(p + 0x54);
    f32 speed = *(f32*)(p + 0x118);
    p8 = *(u8**)(pInner + 0x8);

    fn_80254AD0(&v, p8);
    v.y = lbl_804C3DAC;
    PSVECMag((Vec*)&v);

    s32 ret = fn_802629CC(p);

    s32 flag = 0;
    if (*(u8*)(p8 + 0xAD) != 0) {
        *(u8*)(p + 0x124) = 1;
        *(u32*)(p + 0x3F0) = 0;
        *(f32*)(pObj + 0x254) += speed;

        f32 limit;
        switch (*(s32*)(p + 0x114)) {
        case 1:
            limit = lbl_804BE730;
            break;
        case 2:
            limit = lbl_804BE734;
            break;
        default:
            limit = (ret != 0) ? lbl_804BE728 : lbl_804BE72C;
            break;
        }

        if (*(f32*)(pObj + 0x254) > limit) {
            s32 a = *(s32*)(p + 0x400);
            s32 b = *(s32*)(p + 0x404);

            if (ret != 0) {
                switch (*(s32*)(p + 0x114)) {
                case 1:
                    if (a >= 0 && a < 2) {
                        flag = 1;
                    }
                    break;
                case 2:
                    if (a == 0) {
                        flag = 1;
                    }
                    break;
                default:
                    if (b >= 0 && b < 2) {
                        flag = 1;
                    }
                    break;
                }
            } else if (b >= 0 && b <= 1) {
                flag = 1;
            }
        }
    }

    if (flag != 0 && *(u8*)(p8 + 0xA9) == 0) {
        fn_801C48F4(pObj, pObj + 0x6C);
    }
}

