#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysStringUtility.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80287E04.h>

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

extern "C" void fn_80288AB4(RPBsbBattingObj* pObj) {
    fn_801C48F4(pObj, &pObj->mUnk2C);
}

extern "C" void fn_80288ABC(RPBsbBattingObj* pObj) {
    fn_801C4900(pObj, &pObj->mUnk1EC);
}

extern "C" void fn_80288AC4(RPBsbBattingObj* pObj) {
    fn_801C4900(pObj, &pObj->mUnk1CC);
}

extern "C" void fn_80288ACC(RPBsbBattingObj* pObj) {
    fn_801C4900(pObj, &pObj->mUnk1AC);
}

extern "C" void fn_80288AD4(RPBsbBattingObj* pObj) {
    fn_801C4900(pObj, &pObj->mUnk22C);
}

extern "C" void fn_80288BBC(RPBsbBattingObj* pObj) {
    fn_801C4900(pObj, &pObj->mUnkAC);
}

extern "C" void fn_80288BC4(RPBsbBattingObj* pObj) {
    fn_801C4900(pObj, &pObj->mUnk8C);
}

extern "C" void fn_80288C24(RPBsbBattingObj* pObj) {
    fn_801C48F4(pObj, &pObj->mUnk1AC);
}

extern "C" void fn_80288E44(RPBsbBattingObj* pObj) {
    fn_801C4914(pObj);
}

extern "C" void fn_80288E48(RPBsbBattingObj* pObj, u32 arg) {
    pObj->mpUnk24C = (RPBsbBattingSubObj*)arg;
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

extern "C" void fn_80289FCC(RPBsbBattingPaneHolder* pObj) {
    pObj->mUnk4 = 0;
}

extern "C" void fn_80289FD8(RPBsbBattingPaneHolder* pObj, u32, u32 idx, u32 arg) {
    pObj->mpUnk14[idx] = (RPBsbBattingSubObj*)arg;
}

extern "C" void fn_80289FE8(RPBsbBattingPaneHolder* pObj, u32 arg) {
    pObj->mpUnk38 = (RPBsbBattingSubObj*)arg;
}

extern "C" u32 fn_8028A1B0(RPBsbBattingPaneHolderB* pObj) {
    return (u32)pObj->mpUnk18[0];
}

extern "C" void fn_8028A084() {}

extern "C" void fn_8028A214() {}

extern "C" void fn_8028A218() {}

extern "C" void fn_8028A2E4() {}

extern "C" void fn_8028A21C(RPBsbBattingPaneHolderB* pObj) {
    pObj->mUnk4 = 0;
    pObj->mUnk10[1] = -1;
    pObj->mUnk10[0] = -1;
}

extern "C" void fn_8028A234(RPBsbBattingPaneHolderB* pObj, u32, u32 idx, u32 arg) {
    pObj->mpUnk18[idx] = (RPBsbBattingSubObj*)arg;
}

extern "C" void fn_8028A244(RPBsbBattingPaneHolderB* pObj, u32 arg) {
    pObj->mpUnk3C = (RPBsbBattingSubObj*)arg;
}

struct RPBsbVec {
    f32 x;
    f32 y;
    f32 z;
};

//! @brief Resets the batting state object
extern "C" void fn_802883F4(RPBsbBattingObj* pObj) {
    f32 value = lbl_804C3DAC;

    pObj->mUnk254 = value;
    RPBsbBattingSubObj* pInner = pObj->mpUnk24C;
    pInner->mUnk3FD = 0;
    pInner->mUnk3E4 = value;
    fn_8026230C(pInner);
    fn_8026038C(pInner, 0);
    pInner->mUnk408 = 0;
    pInner->mUnk409 = 0;
    pInner->mUnk3DC = lbl_804BE680;
    pInner->mUnk3D8 = lbl_804BE680;
    fn_8026256C(pInner, 0);
}

//! @brief Stops the batting object and resets its speed
extern "C" void fn_80288600(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pInner = pObj->mpUnk24C;

    fn_802631C8(pInner, lbl_804C3DA8, lbl_804C3DA8);
    fn_80262334(pInner);
    pInner->mUnk124 = 0;
    pObj->mUnk254 = lbl_804C3DAC;
}

//! @brief Advances the batting swing and normalizes its direction
extern "C" void fn_8028865C(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pInner = pObj->mpUnk24C;
    RPBsbVec a;
    RPBsbVec b;
    f32 speed = pInner->mUnk118;

    fn_80258978(&a, pInner);
    fn_801BF1CC(&b, &pInner->mUnkDC, &a);
    bool shortSwing = b.x * b.x + b.y * b.y + b.z * b.z <= lbl_804C3DA4;
    if (!shortSwing) {
        PSVECNormalize((const Vec*)&b, (Vec*)&b);
        fn_80262364(pInner, &b, lbl_804BE724);
    }
    f32 limit = lbl_804C3DBC;
    if (limit < (pObj->mUnk254 += speed)) {
        fn_80260334(pInner);
        fn_801C48F4(pObj, &pObj->mUnk2C);
    }
}

//! @brief Updates the batting aim from the swing vector
extern "C" void fn_8028879C(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pInner = pObj->mpUnk24C;
    RPBsbVec a;
    RPBsbVec b;
    RPBsbVec out;
    f32 speed = pInner->mUnk118;

    fn_80258978(&a, pInner);
    fn_801BF1CC(&b, &pInner->mUnk188, &a);
    f32 zero = lbl_804C3DAC;
    b.y = zero;
    bool shortSwing = b.x * b.x + b.y * b.y + b.z * b.z <= lbl_804C3DA4;
    if (shortSwing) {
        out.x = out.y = out.z = zero;
        fn_80260334(pInner);
        fn_801C48F4(pObj, &pObj->mUnk10C);
    } else {
        f32 mag = PSVECMag((Vec*)&b);
        PSVECNormalize((const Vec*)&b, (Vec*)&b);
        f32 limit = pInner->mUnk224 * speed;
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
            fn_801C48F4(pObj, &pObj->mUnk10C);
        }
    }
    pInner->mUnk164.x = out.x;
    pInner->mUnk164.y = out.y;
    pInner->mUnk164.z = out.z;
}

//! @brief Updates the batting object's aim vector
extern "C" void fn_80288738(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pInner = pObj->mpUnk24C;
    RPBsbVec a;
    RPBsbVec b;

    pObj->mUnk254 = lbl_804C3DAC;
    fn_80258978(&a, pInner);
    fn_801BF1CC(&b, &pInner->mUnk188, &a);
    pInner->mUnk164.x = b.x;
    pInner->mUnk164.y = b.y;
    pInner->mUnk164.z = b.z;
}

//! @brief Sets up the batting cursor
extern "C" void fn_8028890C(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pInner = pObj->mpUnk24C;

    fn_8026038C(pInner, 0);
    fn_802622F8(pInner);
    if (pInner->mUnk114 == 2) {
        fn_80260ED8(pInner, lbl_804A883C, lbl_804BE684, 1);
    } else {
        fn_80260ED8(pInner, lbl_804A8854, lbl_804BE684, 0);
    }
}

//! @brief Tests whether the batting state is ready
extern "C" s32 fn_80288ADC(RPBsbBattingObj* pObj) {
    if ((fn_801C4900(pObj, &pObj->mUnk12C) != 0 && pObj->mUnk250 == 3) ||
        (fn_801C4900(pObj, &pObj->mUnk14C) != 0 && pObj->mUnk250 == 2)) {
        return 1;
    }
    return 0;
}

//! @brief Tests whether the batting state is ready
extern "C" s32 fn_80288B4C(RPBsbBattingObj* pObj) {
    if ((fn_801C4900(pObj, &pObj->mUnk12C) != 0 && pObj->mUnk250 == 3) ||
        (fn_801C4900(pObj, &pObj->mUnk14C) != 0 && pObj->mUnk250 == 2)) {
        return 1;
    }
    return 0;
}

//! @brief Tests whether either batting pane is attached
extern "C" s32 fn_80288BCC(RPBsbBattingObj* pObj) {
    if (fn_801C4900(pObj, &pObj->mUnk16C) != 0 || fn_801C4900(pObj, &pObj->mUnk18C) != 0) {
        return 1;
    } else {
        return 0;
    }
}

//! @brief Releases the batting object
extern "C" void fn_80288C2C(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pInner = pObj->mpUnk24C;

    if (fn_801C4900(pObj, &pObj->mUnk2C) != 0 || fn_801C4900(pObj, &pObj->mUnk4C) != 0) {
        fn_801C48F4(pObj, &pObj->mUnk2C);
        goto end;
    }
    if (fn_801C4900(pObj, &pObj->mUnk20C) != 0) {
        goto end;
    }
    if (fn_801C4900(pObj, &pObj->mUnk22C) != 0) {
        goto end;
    }
    if (fn_802629CC(pInner) != 0) {
        fn_802631C8(pInner, lbl_804C3DA8, lbl_804C3DA8);
    } else {
        fn_802631C8(pInner, lbl_804C3DCC, lbl_804C3DA8);
    }
    fn_802859B8(pObj, &pInner->mUnk1B8, 1);
end:
    pInner->mUnk124 = 0;
    fn_80262344(pInner, lbl_804A87DC, lbl_804BE694);
}

//! @brief Resets the batting object
extern "C" void fn_80288D1C(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pInner = pObj->mpUnk24C;

    fn_8025892C(pInner, &pInner->mUnk1B8);
    fn_80263158(pInner);
    fn_802631C8(pInner, lbl_804C3DA8, lbl_804C3DA8);
    fn_80262334(pInner);
    fn_801C48F4(pObj, &pObj->mUnk2C);
}

//! @brief Releases the current batting pane
extern "C" void fn_80288D88(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pInner = pObj->mpUnk24C;

    if (pInner->mUnk114 == 2) {
        fn_801C48F4(pObj, &pObj->mUnk20C);
    } else {
        fn_801C48F4(pObj, &pObj->mUnk4C);
    }
    fn_80258820(pInner);
}

//! @brief Tests whether any batting pane is attached
extern "C" s32 fn_80288DD8(RPBsbBattingObj* pObj) {
    if (fn_801C4900(pObj, &pObj->mUnk2C) != 0 || fn_801C4900(pObj, &pObj->mUnk4C) != 0 ||
        fn_801C4900(pObj, &pObj->mUnk20C) != 0) {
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
extern "C" void fn_8028A030(RPBsbBattingPaneHolder* pObj) {
    f32 zero = lbl_804C3DF8;

    pObj->mUnk4 = 0;
    pObj->mpUnk0 = (void*)lbl_803C7548;
    pObj->mUnk8 = 0;
    pObj->mUnkC = zero;
    pObj->mUnk10 = 0;
    pObj->mpUnk38 = 0;
    pObj->mpUnk3C = 0;
    pObj->mpUnk14[0] = 0;
    pObj->mpUnk14[1] = 0;
    pObj->mpUnk14[2] = 0;
    pObj->mpUnk14[3] = 0;
    pObj->mpUnk14[4] = 0;
    pObj->mpUnk14[5] = 0;
    pObj->mpUnk14[6] = 0;
    pObj->mpUnk14[7] = 0;
    pObj->mpUnk14[8] = 0;
}

//! @brief Copies the batting matrix into each pane and updates it
extern "C" void fn_8028A0E4(RPBsbBattingPaneHolderB* pObj) {
    f32 pos[4];
    f32 mtx[12];

    fn_802573EC(pos, pObj->mpUnk3C, pObj->mUnk8);
    fn_801BEB18(mtx);
    mtx[3] = pos[0];
    mtx[7] = pos[1];
    mtx[11] = pos[2];
    for (int i = 0; i < 9; i++) {
        RPBsbBattingSubObj* pInner = pObj->mpUnk18[i];
        for (int j = 0; j < 12; j++) {
            pInner->mUnk7C[j] = mtx[j];
        }
    }
}

//! @brief Finds and registers the batting layout panes
extern "C" void fn_8028A5C8(RPBsbLytHolder* pObj) {
    fn_801C43D0(pObj, 0, pObj->mpUnk18->findTextBox(lbl_8038DB20 + 0x252));
    fn_801C43D0(pObj, 2, pObj->mpUnk18->findTextBox(lbl_8038DB20 + 0x25C));
    fn_801C43D0(pObj, 4, pObj->mpUnk18->findPane(lbl_8038DB20 + 0x265));
    fn_801C43D0(pObj, 5, pObj->mpUnk18->findPane(lbl_8038DB20 + 0x26E));
    fn_801C43D0(pObj, 6, pObj->mpUnk18->findPane(lbl_8038DB20 + 0x27D));
    fn_801C43D0(pObj, 7, pObj->mpUnk18->findTextBox(lbl_8038DB20 + 0x28B));
    fn_801C43D0(pObj, 8, pObj->mpUnk18->findTextBox(lbl_8038DB20 + 0x299));
}

//! @brief Tells each of the nine panes about the layout
extern "C" void fn_8028A088(RPBsbBattingPaneHolderB* pObj, void* pArg) {
    for (int i = 0; i < 9; i++) {
        fn_802589C0(pObj->mpUnk18[i], pArg);
    }
}

//! @brief Returns the pane selected by the two indices
extern "C" void* fn_8028A1B8(RPBsbBattingPaneHolderB* pObj) {
    u32 idx1 = pObj->mUnk8;
    u32 idx2 = pObj->mUnk10[idx1];
    return pObj->mpUnk18[idx2];
}

//! @brief Advances the pane index and wraps at nine
extern "C" void fn_8028A1D8(RPBsbBattingPaneHolderB* pObj) {
    s32 idx = pObj->mUnk8;
    pObj->mUnk10[idx] = pObj->mUnk10[idx] + 1;
    idx = pObj->mUnk8;
    if (pObj->mUnk10[idx] < 9) {
        return;
    }
    pObj->mUnk10[idx] = 0;
}

//! @brief Initializes the batting state data with a vtable
extern "C" void fn_8028A28C(RPBsbBattingPaneHolderB* pObj) {
    f32 value = lbl_804C3E00;

    pObj->mpUnk0 = (void*)lbl_803C7560;
    pObj->mUnk4 = 0;
    pObj->mUnk8 = 0;
    pObj->mUnkC = value;
    pObj->mpUnk3C = 0;
    pObj->mpUnk18[0] = 0;
    pObj->mpUnk18[1] = 0;
    pObj->mpUnk18[2] = 0;
    pObj->mpUnk18[3] = 0;
    pObj->mpUnk18[4] = 0;
    pObj->mpUnk18[5] = 0;
    pObj->mpUnk18[6] = 0;
    pObj->mpUnk18[7] = 0;
    pObj->mpUnk18[8] = 0;
    pObj->mUnk10[1] = -1;
    pObj->mUnk10[0] = -1;
}

//! @brief Tests whether any pane is visible
extern "C" s32 fn_80289ACC(RPBsbBattingPaneHolder* pObj) {
    RPBsbBattingSubObj* pInner;
    for (int i = 0; i < 9; i++) {
        pInner = pObj->mpUnk14[i];
        if (fn_802628DC(pInner) != 0 && pInner->mUnk3FF != 0) {
            return 1;
        }
    }
    return 0;
}

//! @brief Copies the batting matrix into each pane
extern "C" void fn_80289CC0(RPBsbBattingPaneHolder* pObj) {
    f32 pos[4];
    f32 mtx[12];

    fn_802573EC(pos, pObj->mpUnk38, pObj->mUnk8);
    fn_801BEB18(mtx);
    mtx[3] = pos[0];
    mtx[7] = pos[1];
    mtx[11] = pos[2];
    for (int i = 0; i < 9; i++) {
        RPBsbBattingSubObj* pInner = pObj->mpUnk14[i];
        for (int j = 0; j < 12; j++) {
            pInner->mUnk7C[j] = mtx[j];
        }
        fn_80263158(pInner);
    }
}

//! @brief Releases each attached pane
extern "C" void fn_80289D9C(RPBsbBattingPaneHolder* pObj) {
    for (int i = 0; i < 9; i++) {
        RPBsbBattingSubObj* pInner = pObj->mpUnk14[i];
        if (pInner != NULL && fn_80262930(pInner) != 0) {
            fn_802629F0(pInner);
        }
    }
}

//! @brief Updates every pane and advances the batting state machine
extern "C" void fn_80289E0C(RPBsbBattingPaneHolder* pObj, f32 arg) {
    s32 flag = 0;

    for (int i = 0; i < 9; i++) {
        RPBsbBattingSubObj* pInner = pObj->mpUnk14[i];
        fn_80262D54(pInner, arg);
        if (fn_802628DC(pInner) != 0) {
            flag = 1;
        }
    }
    switch (pObj->mUnk4) {
    case 0:
        if (flag != 0) {
            fn_8024F074(pObj->mpUnk3C);
            pObj->mUnk4 = pObj->mUnk4 + 1;
        }
        break;
    case 1:
        if (flag == 0) {
            f32 value = lbl_804C3DF8;
            pObj->mUnk4 = pObj->mUnk4 + 1;
            pObj->mUnkC = value;
        }
        break;
    case 2:
        if (pObj->mUnkC > lbl_804BE798) {
            fn_8024F00C(pObj->mpUnk3C);
            pObj->mUnk10 = 0;
            pObj->mUnk4 = 0;
        }
        break;
    }
    pObj->mUnkC = pObj->mUnkC + arg;
}

//! @brief Advances the batting state machine
extern "C" s32 fn_8028A2E8(RPBsbLytSeqObj* pObj) {
    switch (pObj->mUnk14) {
    case 0:
        fn_801C42F0(pObj->mpUnk1C, pObj->mpUnk20);
        fn_801C42F0(pObj->mpUnk18, pObj->mpUnk20);
        fn_801C42F0(pObj->mpUnk18, pObj->mpUnk24);
        fn_801C42FC(pObj->mpUnk18, pObj->mpUnk20);
        fn_801C42FC(pObj->mpUnk18, pObj->mpUnk24);
        fn_801C41F0(pObj->mpUnk18);
        pObj->mUnk14 = pObj->mUnk14 + 1;
        break;
    case 1: {
        RPBsbLytHolder* p = pObj->mpUnk18;
        if ((p->mpUnk4->mUnk5 & 1) != 0) {
            fn_801C42F0(p, pObj->mpUnk20);
            fn_801C42FC(pObj->mpUnk1C, pObj->mpUnk20);
            fn_801C4248(pObj->mpUnk1C);
            fn_801BFD20(pObj);
            pObj->mUnk14 = pObj->mUnk14 + 1;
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
extern "C" s32 fn_8028A424(RPBsbCountTextObj* pObj) {
    switch (pObj->mUnk14) {
    case 0:
        fn_801C41F0(pObj->mpUnk24);
        pObj->mUnk18 = lbl_804C3E08;
        pObj->mUnk14 = pObj->mUnk14 + 1;
        break;
    case 1:
        if (pObj->mUnk18 >= lbl_804C3E0C) {
            RPBsbLytHolder* pB = pObj->mpUnk2C;
            s32 pA = pObj->mUnk1C;
            s32 idx = pObj->mUnk20;
            switch (idx) {
            case 0: {
                wchar_t buf[0x20];
                fn_8027402C(lbl_804BF818);
                RPSysStringUtility::GetStringFullSizeNumber(pA, buf, 0x20, false);
                fn_801C4528(pB, 0)->setText(buf, 0);
                break;
            }
            case 1: {
                wchar_t buf[0x20];
                fn_8027402C(lbl_804BF818);
                RPSysStringUtility::GetStringFullSizeNumber(pA, buf, 0x20, false);
                fn_801C4528(pB, 2)->setText(buf, 0);
                break;
            }
            }
            fn_801BFD20(pObj);
            pObj->mUnk14 = pObj->mUnk14 + 1;
        }
        break;
    case 2:
        break;
    }
    pObj->mUnk18 = pObj->mUnk18 + lbl_804C3E10;
    return 0;
}

//! @brief Sets up the batting swing object
extern "C" void fn_8028898C(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pInner = pObj->mpUnk24C;
    nw4r::math::VEC3 a;
    nw4r::math::VEC3 b;

    fn_802631C8(pInner, lbl_804C3DA8, lbl_804C3DA8);
    fn_80262320(pInner);
    fn_80260334(pInner);
    if (pInner->mUnk114 == 2) {
        fn_80260ED8(pInner, lbl_804A87D0 + 0x6C, lbl_804BE684, 1);
    } else {
        fn_80260ED8(pInner, lbl_804A87D0 + 0x84, lbl_804BE684, 0);
    }
    fn_80262344(pInner, lbl_804A87D0 + 0xC, lbl_804C3DA8);
    fn_80258978(&a, pInner);
    fn_801BF1CC(&b, &pInner->mUnkDC, &a);
    bool shortSwing = b.LenSq() <= lbl_804C3DA4;
    if (!shortSwing) {
        PSVECNormalize((const Vec*)&b, (Vec*)&b);
        fn_80262364(pInner, &b, lbl_804C3DA8);
    }
    f32 value = lbl_804C3DAC;
    pInner->mUnk164.x = pInner->mUnk164.y = pInner->mUnk164.z = value;
    pInner->mUnk3E1 = 0;
    pInner->mUnk3D8 = lbl_804BE680;
}

//! @brief Resets every pane's batting vector
extern "C" void fn_80289F24(RPBsbBattingPaneHolder* pObj) {
    f32 zero = lbl_804C3DF8;
    RPBsbVec v;

    v.x = zero;
    v.y = zero;
    v.z = zero;
    for (int i = 0; i < 9; i++) {
        RPBsbBattingSubObj* pInner = pObj->mpUnk14[i];
        // TODO(fork): R13 kept, the embedded sub-object's vtable word at
        // 0x28 and slot 0xB have no known real class to call through.
        ((void (*)(RPBsbBattingSubObj*))((void**)pInner->mpUnk28)[0xB])(pInner);
        pInner->mUnk170.x = v.x;
        pInner->mUnk170.y = v.y;
        pInner->mUnk170.z = v.z;
    }
    pObj->mUnk10 = 0;
}

//! @brief Finds the pane with the given id and hands it the argument
extern "C" void fn_80289B44(RPBsbBattingPaneHolder* pObj, s32 arg, void* pArg, s32 group) {
    RPBsbBattingSubObj* pSlot = NULL;

    pObj->mUnk10 = 1;
    for (int i = 0; i < 9; i++) {
        pSlot = pObj->mpUnk14[i];
        if (arg == pSlot->mUnk10C) {
            break;
        }
    }
    fn_802630E8(pSlot, pArg);

    if (group != 0) {
        for (s32 id = 1; id <= 3; id++) {
            bool found = false;
            for (int i = 0; i < 9; i++) {
                RPBsbBattingSubObj* pInner = pObj->mpUnk14[i];
                if (id == pInner->mUnk40C) {
                    fn_802630E8(pInner, pArg);
                    found = true;
                    break;
                }
            }
            if (!found) {
                break;
            }
        }
    } else {
        for (int i = 0; i < 9; i++) {
            RPBsbBattingSubObj* pInner = pObj->mpUnk14[i];
            if (fn_80262930(pInner) != 0) {
                fn_802630E8(pInner, pArg);
            }
        }
    }
}

//! @brief Updates the batting swing state
extern "C" void fn_80288470(RPBsbBattingObj* pObj) {
    RPBsbVec v;
    RPBsbBattingLeafObj* p8;
    RPBsbBattingSubObj* p = pObj->mpUnk24C;
    RPBsbBattingSub54Obj* pInner = p->mpUnk54;
    f32 speed = p->mUnk118;
    p8 = pInner->mpUnk8;

    fn_80254AD0(&v, p8);
    v.y = lbl_804C3DAC;
    PSVECMag((Vec*)&v);

    s32 ret = fn_802629CC(p);

    s32 flag = 0;
    if (p8->mUnkAD != 0) {
        p->mUnk124 = 1;
        p->mUnk3F0 = 0;
        pObj->mUnk254 += speed;

        f32 limit;
        switch (p->mUnk114) {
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

        if (pObj->mUnk254 > limit) {
            s32 a = p->mUnk400;
            s32 b = p->mUnk404;

            if (ret != 0) {
                switch (p->mUnk114) {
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

    if (flag != 0 && p8->mUnkA9 == 0) {
        fn_801C48F4(pObj, &pObj->mUnk6C);
    }
}

