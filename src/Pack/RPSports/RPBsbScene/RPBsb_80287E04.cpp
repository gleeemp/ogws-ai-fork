#include <Pack/types_pack.h>

#include <Pack/RPKernel/RPSysLayout.h>
#include <Pack/RPKernel/RPSysLytTextBox.h>
#include <Pack/RPKernel/RPSysStringUtility.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80260314.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80287E04.h>
#include <Pack/RPUtility/RPUtlVec3.h>
#include <Pack/RPUtility/RPUtlObject.h>

// Extern Functions
extern "C" void fn_801BF1CC(void* pOut, void* pA, void* pB);
extern "C" void fn_801C48F4(void* pObj, void* pArg);
extern "C" s32 fn_801C4900(void* pObj, void* pArg);
extern "C" void fn_801C4914(void* pObj);
extern "C" void fn_80258820(void* pObj);
extern "C" void fn_8025892C(void* pObj, void* pArg);
extern "C" void fn_80258978(void* pOut, void* pObj);
extern "C" void fn_802589C0(void* pObj, void* pArg);
extern "C" void fn_8026038C(void* pObj, s32 arg);
extern "C" void fn_80260ED8(void* pObj, const RPUtlVec3* pStr, f32 arg, s32 flag);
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
extern "C" void fn_801BF308(void* pOut, void* pA, void* pB);
extern "C" void fn_801BF3E8(void* pOut, void* pA, void* pB);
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
extern "C" void fn_80261CF0(RPBsbBattingSubObj* pObj);
extern "C" s32 fn_80261DA0(RPBsbBattingSubObj* pObj);
extern "C" s32 fn_80262010(RPBsbBattingSubObj* pObj);
extern "C" s32 fn_802621B4(RPBsbBattingSubObj* pObj, s32 arg);
extern "C" void fn_80264EB4(void* pOut, void* pObj);
extern "C" void fn_80264E98(void* pOut, void* pObj);
extern "C" s32 fn_80264ED0(void* pObj);
extern "C" void fn_80264EE0(void* pOut, void* pObj);
extern "C" s32 fn_80265074(void* pObj, s32* pOut);
extern "C" void fn_802858F0(void* pOut, RPBsbBattingObj* pObj);
extern "C" void fn_80285A94(RPBsbBattingObj* pObj, f32 arg);
extern "C" void fn_801C4994(void* pObj);
extern "C" void (RPBsbPmfInner::*const lbl_803C72E0[34])();

// Extern Data
extern u32 lbl_803C7548[];
extern u32 lbl_803C7560[];
extern u32 lbl_803C7478[];
extern u32 lbl_803C7520[];
extern const char lbl_8038DB20[];
// Vectors of the unit; RPBsbBatting.cpp uses some of them
RPUtlVec3 lbl_804A87DC(0.0f, 1.0f, 0.0f);
RPUtlVec3 lbl_804A87F4(0.0f, 0.0f, 0.0f);
RPUtlVec3 lbl_804A880C(3.0f, 0.0f, 2.0f);
RPUtlVec3 lbl_804A8824(3.0f, 0.0f, 0.0f);
RPUtlVec3 lbl_804A883C(-1.0f, 0.2f, 1.0f);
RPUtlVec3 lbl_804A8854(0.8f, -1.0f, 0.7f);
RPUtlVec3 lbl_804A886C(0.5f, 1.0f, 0.1f);
RPUtlVec3 lbl_804A8884(0.3f, 1.0f, 0.1f);
RPUtlVec3 lbl_804A889C(-0.6f, 1.0f, 0.1f);
RPUtlVec3 lbl_804A88B4(0.1f, -0.1f, 1.0f);
RPUtlVec3 lbl_804A88CC(0.0f, -3.0f, 0.0f);
extern void* lbl_804BF818;
extern f32 lbl_804BE668[2];
extern f32 lbl_804BE670[2];
extern f32 lbl_804BE678[2];
extern f32 lbl_804BE690;
f32 lbl_804BE680 = 5.0f;
f32 lbl_804BE684 = 3.0f;
f32 lbl_804BE694 = 0.1f;
f32 lbl_804BE724 = 0.2f;
f32 lbl_804BE728 = 24.0f;
f32 lbl_804BE72C = 40.0f;
f32 lbl_804BE730 = 10.0f;
f32 lbl_804BE734 = 30.0f;
extern f32 lbl_804BE798;
extern const f32 lbl_804C3DA4;
extern const f32 lbl_804C3DA8;
extern const f32 lbl_804C3DAC;
extern const f32 lbl_804C3DBC;
extern const f32 lbl_804C3DCC;
extern const f32 lbl_804C3DF8;
extern const f32 lbl_804C3E00;
extern const f32 lbl_804C3E08;
extern const f32 lbl_804C3E0C;
extern const f32 lbl_804C3E10;

struct RPBsbVec {
    f32 x;
    f32 y;
    f32 z;
};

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

/**
 * @brief Object of this unit that extends the node
 *
 * TODO(fork): placeholder name, taken from the destructor's address.
 */
class Unk8028A570 : public Unk803C17F8 {
public:
    virtual ~Unk8028A570(); // at 0x8
};

/**
 * @brief Destructor
 */
Unk8028A570::~Unk8028A570() {}

//! @brief Updates the batting count text
extern "C" s32 fn_8028A424(RPBsbCountTextObj* pObj) {
    RPBsbLytHolder* pB;
    switch (pObj->mUnk14) {
    case 0:
        fn_801C41F0(pObj->mpUnk24);
        pObj->mUnk18 = lbl_804C3E08;
        pObj->mUnk14 = pObj->mUnk14 + 1;
        break;
    case 1:
        if (pObj->mUnk18 >= lbl_804C3E0C) {
            s32 pA = pObj->mUnk1C;
            s32 idx = pObj->mUnk20;
            pB = pObj->mpUnk2C;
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

/**
 * @brief Object of this unit that extends the node
 *
 * TODO(fork): placeholder name, taken from the destructor's address.
 */
class Unk8028A3CC : public Unk803C17F8 {
public:
    virtual ~Unk8028A3CC(); // at 0x8
};

/**
 * @brief Destructor
 */
Unk8028A3CC::~Unk8028A3CC() {}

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

extern "C" void fn_8028A2E4() {}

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

//! @brief Destroys the object and frees it when requested
extern "C" void* fn_8028A24C(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void fn_8028A244(RPBsbBattingPaneHolderB* pObj, u32 arg) {
    pObj->mpUnk3C = (RPBsbBattingSubObj*)arg;
}

extern "C" void fn_8028A234(RPBsbBattingPaneHolderB* pObj, u32, u32 idx, u32 arg) {
    pObj->mpUnk18[idx] = (RPBsbBattingSubObj*)arg;
}

extern "C" void fn_8028A21C(RPBsbBattingPaneHolderB* pObj) {
    pObj->mUnk4 = 0;
    pObj->mUnk10[1] = -1;
    pObj->mUnk10[0] = -1;
}

extern "C" void fn_8028A218() {}

extern "C" void fn_8028A214() {}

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

//! @brief Returns the pane selected by the two indices
extern "C" void* fn_8028A1B8(RPBsbBattingPaneHolderB* pObj) {
    u32 idx1 = pObj->mUnk8;
    u32 idx2 = pObj->mUnk10[idx1];
    return pObj->mpUnk18[idx2];
}

extern "C" u32 fn_8028A1B0(RPBsbBattingPaneHolderB* pObj) {
    return (u32)pObj->mpUnk18[0];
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

//! @brief Tells each of the nine panes about the layout
extern "C" void fn_8028A088(RPBsbBattingPaneHolderB* pObj, void* pArg) {
    for (int i = 0; i < 9; i++) {
        fn_802589C0(pObj->mpUnk18[i], pArg);
    }
}

extern "C" void fn_8028A084() {}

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

//! @brief Destroys the object and frees it when requested
extern "C" void* fn_80289FF0(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void fn_80289FE8(RPBsbBattingPaneHolder* pObj, u32 arg) {
    pObj->mpUnk38 = (RPBsbBattingSubObj*)arg;
}

extern "C" void fn_80289FD8(RPBsbBattingPaneHolder* pObj, u32, u32 idx, u32 arg) {
    pObj->mpUnk14[idx] = (RPBsbBattingSubObj*)arg;
}

extern "C" void fn_80289FCC(RPBsbBattingPaneHolder* pObj) {
    pObj->mUnk4 = 0;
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

//! @brief Releases each attached pane
extern "C" void fn_80289D9C(RPBsbBattingPaneHolder* pObj) {
    for (int i = 0; i < 9; i++) {
        RPBsbBattingSubObj* pInner = pObj->mpUnk14[i];
        if (pInner != NULL && fn_80262930(pInner) != 0) {
            fn_802629F0(pInner);
        }
    }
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

extern "C" void fn_802898C0(RPBsbPmfOuter14* pObj) {
    (pObj->mpObj->*pObj->mpPmf2)();
}

extern "C" void fn_80289890(RPBsbPmfOuter8* pObj) {
    (pObj->mpObj->*pObj->mpPmf)();
}

//! @brief Destroys the object and frees it when requested
extern "C" void* fn_80289850(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

//! @brief Destroys the object and frees it when requested
extern "C" void* fn_80288E50(void* pObj, int size) {
    if (pObj != NULL && size > 0) {
        ::operator delete(pObj);
    }
    return pObj;
}

extern "C" void fn_80288E48(RPBsbBattingObj* pObj, u32 arg) {
    pObj->mpUnk24C = (RPBsbBattingSubObj*)arg;
}

extern "C" void fn_80288E44(RPBsbBattingObj* pObj) {
    fn_801C4914(pObj);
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

//! @brief Resets the batting object
extern "C" void fn_80288D1C(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pInner = pObj->mpUnk24C;

    fn_8025892C(pInner, &pInner->mUnk1B8);
    fn_80263158(pInner);
    fn_802631C8(pInner, lbl_804C3DA8, lbl_804C3DA8);
    fn_80262334(pInner);
    fn_801C48F4(pObj, &pObj->mUnk2C);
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
    fn_80262344(pInner, &lbl_804A87DC, lbl_804BE694);
}

extern "C" void fn_80288C24(RPBsbBattingObj* pObj) {
    fn_801C48F4(pObj, &pObj->mUnk1AC);
}

//! @brief Tests whether either batting pane is attached
extern "C" s32 fn_80288BCC(RPBsbBattingObj* pObj) {
    if (fn_801C4900(pObj, &pObj->mUnk16C) != 0 || fn_801C4900(pObj, &pObj->mUnk18C) != 0) {
        return 1;
    } else {
        return 0;
    }
}

extern "C" void fn_80288BC4(RPBsbBattingObj* pObj) {
    fn_801C4900(pObj, &pObj->mUnk8C);
}

extern "C" void fn_80288BBC(RPBsbBattingObj* pObj) {
    fn_801C4900(pObj, &pObj->mUnkAC);
}

//! @brief Tests whether the batting state is ready
extern "C" s32 fn_80288B4C(RPBsbBattingObj* pObj) {
    if ((fn_801C4900(pObj, &pObj->mUnk12C) != 0 && pObj->mUnk250 == 3) ||
        (fn_801C4900(pObj, &pObj->mUnk14C) != 0 && pObj->mUnk250 == 2)) {
        return 1;
    }
    return 0;
}

//! @brief Tests whether the batting state is ready
extern "C" s32 fn_80288ADC(RPBsbBattingObj* pObj) {
    if ((fn_801C4900(pObj, &pObj->mUnk12C) != 0 && pObj->mUnk250 == 3) ||
        (fn_801C4900(pObj, &pObj->mUnk14C) != 0 && pObj->mUnk250 == 2)) {
        return 1;
    }
    return 0;
}

extern "C" void fn_80288AD4(RPBsbBattingObj* pObj) {
    fn_801C4900(pObj, &pObj->mUnk22C);
}

extern "C" void fn_80288ACC(RPBsbBattingObj* pObj) {
    fn_801C4900(pObj, &pObj->mUnk1AC);
}

extern "C" void fn_80288AC4(RPBsbBattingObj* pObj) {
    fn_801C4900(pObj, &pObj->mUnk1CC);
}

extern "C" void fn_80288ABC(RPBsbBattingObj* pObj) {
    fn_801C4900(pObj, &pObj->mUnk1EC);
}

extern "C" void fn_80288AB4(RPBsbBattingObj* pObj) {
    fn_801C48F4(pObj, &pObj->mUnk2C);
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
        fn_80260ED8(pInner, &lbl_804A883C, lbl_804BE684, 1);
    } else {
        fn_80260ED8(pInner, &lbl_804A8854, lbl_804BE684, 0);
    }
    fn_80262344(pInner, &lbl_804A87DC, lbl_804C3DA8);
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

extern "C" void fn_80288988() {}

//! @brief Sets up the batting cursor
extern "C" void fn_8028890C(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pInner = pObj->mpUnk24C;

    fn_8026038C(pInner, 0);
    fn_802622F8(pInner);
    if (pInner->mUnk114 == 2) {
        fn_80260ED8(pInner, &lbl_804A883C, lbl_804BE684, 1);
    } else {
        fn_80260ED8(pInner, &lbl_804A8854, lbl_804BE684, 0);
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
    if ((pObj->mUnk254 += speed) > lbl_804C3DBC) {
        fn_80260334(pInner);
        fn_801C48F4(pObj, &pObj->mUnk2C);
    }
}

//! @brief Stops the batting object and resets its speed
extern "C" void fn_80288600(RPBsbBattingObj* pObj) {
    RPBsbBattingSubObj* pInner = pObj->mpUnk24C;

    fn_802631C8(pInner, lbl_804C3DA8, lbl_804C3DA8);
    fn_80262334(pInner);
    pInner->mUnk124 = 0;
    pObj->mUnk254 = lbl_804C3DAC;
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

// TODO(fork): 92.61% registers: the swing branches are right; pSub lands in r31 (retail r29) and the f-registers swap.
//! @brief Updates the batting swing
extern "C" void fn_80287E04(RPBsbBattingObj* pObj) {
    RPBsbVec vC0, vB4, v30, vA8, v9C, v84, v78, v6C, v60, v54, v48, v3C, v24, v18, vC, v90;
    s32 state;

    RPBsbBattingSubObj* pSub = pObj->mpUnk24C;
    f32 speed = pSub->mUnk118;

    fn_80261CF0(pSub);
    s32 ret = fn_802629CC(pSub);

    RPBsbBattingSub54Obj* p54 = pSub->mpUnk54;
    Unk80264194* p234 = pSub->mpUnk234;
    RPBsbBattingLeafObj* p8 = p54->mpUnk8;
    s32 r25 = fn_80264ED0(p234);
    u8 bAB = p8->mUnkAB;

    fn_80264EB4(&vC0, p234);
    fn_80264E98(&vB4, p234);
    fn_802858F0(&v30, pObj);

    vA8.x = v30.x;
    vA8.y = 0.0f;
    vA8.z = v30.z;

    fn_80254AD0(&v9C, p8);
    v9C.y = 0.0f;
    f32 mag = PSVECMag((Vec*)&v9C);

    static RPUtlVec3 sUp(0.0f, 1.0f, 0.0f);

    fn_80264EE0(&v84, p234);
    v84.y = 0.0f;

    fn_801BF1CC(&v78, &v84, &pSub->mUnkDC);
    fn_801BF1CC(&v6C, &v84, &vA8);
    fn_801BF1CC(&v60, &v9C, &vA8);
    fn_801BF3E8(&v54, &v60, &v78);
    fn_801BF308(&v24, &vA8, &v60);
    fn_801BF1CC(&v48, &v24, &v54);

    f32 f29 = v60.x * v78.x + v60.y * v78.y + v60.z * v78.z;
    f32 f28 = v60.x * v54.x + v60.y * v54.y + v60.z * v54.z;

    fn_801BF1CC(&v3C, &v60, &v54);
    f32 mag2 = PSVECMag((Vec*)&v3C);

    s32 flag = 0;
    if (pSub->mUnk114 == 2) {
        v90 = v9C;
    } else if (ret != 0) {
        if (pSub->mUnk3FD != 0) {
            pObj->mUnk254 += speed;
            if (pSub->mUnk114 == 1) {
                if (mag > 180.0f) {
                    flag = 1;
                }
            } else if (mag > 380.0f) {
                flag = 1;
            }
            v90 = v9C;
        } else if (f29 < 0.0f) {
            if (bAB != 0) {
                if (mag2 < 4.0f) {
                    v90 = v9C;
                } else {
                    fn_801BF308(&v18, &v84, &v9C);
                    fn_801BF32C(&vC, &v18, 0.5f);
                    v90 = vC;
                }
            } else {
                v90 = vC0;
            }
        } else if (f28 < 0.0f) {
            v90 = v48;
        } else {
            v90 = v9C;
        }
    } else {
        if (pSub->mUnk3FD != 0 || p54->mUnkE != 0) {
            v90 = v9C;
        } else if (bAB == 0 && r25 == 0) {
            v90 = vC0;
        } else if (bAB != 0) {
            if (mag2 < 4.0f) {
                v90 = v9C;
            } else {
                v90 = v48;
            }
        } else {
            v90 = vC0;
        }
    }

    pSub->mUnk188.x = v90.x;
    pSub->mUnk188.y = v90.y;
    pSub->mUnk188.z = v90.z;

    u32 r22 = pSub->mUnk404;
    if ((s32)r22 < 0 || (s32)r22 >= 2) {
        r22 = 1;
    }

    f32 value = pSub->mpUnk50->VF_0x48();
    if (ret != 0) {
        if (pSub->mUnk114 == 1) {
            value = value * lbl_804BE668[r22];
            fn_802631C8(pSub, value, 1.0f);
        } else {
            value = value * lbl_804BE670[r22];
            fn_802631C8(pSub, value, 1.8f);
        }
    } else {
        value = value * lbl_804BE678[r22];
        fn_802631C8(pSub, value, 1.0f);
    }

    s32 status = fn_80265074(p234, &state);

    pSub->mUnk3EC = fn_80261DA0(pSub);

    if (flag != 0) {
        fn_801C48F4(pObj, &pObj->mUnkEC);
    } else if (fn_80262010(pSub) != 0) {
        fn_801C48F4(pObj, &pObj->mUnk8C);
    } else if (pSub->mUnk3EC > 0 && p8->mUnkA9 == 0 && pSub->mUnk3FD == 0) {
        fn_801C48F4(pObj, &pObj->mUnkAC);
    } else if (fn_802621B4(pSub, 1) != 0) {
        fn_801C48F4(pObj, &pObj->mUnk12C);
    } else if (status != 0 && pSub->mUnk114 != state) {
        fn_802631C8(pSub, 1.8f, 1.0f);
        fn_80260ED8(pSub, &lbl_804A8854, 3.0f, 0);
        fn_802859B8(pObj, &pSub->mUnk1B8, 1);
    }

    fn_80285A94(pObj, pSub->mUnk118);
}

// TODO(fork): 51.58% big: callback layout, owner and pmf stores are right; retail also materialises the 34 table pmfs as stack temporaries.
//! @brief Constructs the batting object and its seventeen callbacks
extern "C" void fn_80288E90(RPBsbBattingObj* pObj) {
    fn_801C4994(pObj);
    pObj->mpVtbl = (void*)lbl_803C7478;

    pObj->mUnk2C.mpVtbl = (void*)lbl_803C7520;
    pObj->mUnk2C.mpOwner = NULL;
    pObj->mUnk2C.mpPmf1 = NULL;
    pObj->mUnk2C.mpPmf2 = NULL;
    pObj->mUnk4C.mpVtbl = (void*)lbl_803C7520;
    pObj->mUnk4C.mpOwner = NULL;
    pObj->mUnk4C.mpPmf1 = NULL;
    pObj->mUnk4C.mpPmf2 = NULL;
    pObj->mUnk6C.mpVtbl = (void*)lbl_803C7520;
    pObj->mUnk6C.mpOwner = NULL;
    pObj->mUnk6C.mpPmf1 = NULL;
    pObj->mUnk6C.mpPmf2 = NULL;
    pObj->mUnk8C.mpVtbl = (void*)lbl_803C7520;
    pObj->mUnk8C.mpOwner = NULL;
    pObj->mUnk8C.mpPmf1 = NULL;
    pObj->mUnk8C.mpPmf2 = NULL;
    pObj->mUnkAC.mpVtbl = (void*)lbl_803C7520;
    pObj->mUnkAC.mpOwner = NULL;
    pObj->mUnkAC.mpPmf1 = NULL;
    pObj->mUnkAC.mpPmf2 = NULL;
    pObj->mUnkCC.mpVtbl = (void*)lbl_803C7520;
    pObj->mUnkCC.mpOwner = NULL;
    pObj->mUnkCC.mpPmf1 = NULL;
    pObj->mUnkCC.mpPmf2 = NULL;
    pObj->mUnkEC.mpVtbl = (void*)lbl_803C7520;
    pObj->mUnkEC.mpOwner = NULL;
    pObj->mUnkEC.mpPmf1 = NULL;
    pObj->mUnkEC.mpPmf2 = NULL;
    pObj->mUnk10C.mpVtbl = (void*)lbl_803C7520;
    pObj->mUnk10C.mpOwner = NULL;
    pObj->mUnk10C.mpPmf1 = NULL;
    pObj->mUnk10C.mpPmf2 = NULL;
    pObj->mUnk12C.mpVtbl = (void*)lbl_803C7520;
    pObj->mUnk12C.mpOwner = NULL;
    pObj->mUnk12C.mpPmf1 = NULL;
    pObj->mUnk12C.mpPmf2 = NULL;
    pObj->mUnk14C.mpVtbl = (void*)lbl_803C7520;
    pObj->mUnk14C.mpOwner = NULL;
    pObj->mUnk14C.mpPmf1 = NULL;
    pObj->mUnk14C.mpPmf2 = NULL;
    pObj->mUnk16C.mpVtbl = (void*)lbl_803C7520;
    pObj->mUnk16C.mpOwner = NULL;
    pObj->mUnk16C.mpPmf1 = NULL;
    pObj->mUnk16C.mpPmf2 = NULL;
    pObj->mUnk18C.mpVtbl = (void*)lbl_803C7520;
    pObj->mUnk18C.mpOwner = NULL;
    pObj->mUnk18C.mpPmf1 = NULL;
    pObj->mUnk18C.mpPmf2 = NULL;
    pObj->mUnk1AC.mpVtbl = (void*)lbl_803C7520;
    pObj->mUnk1AC.mpOwner = NULL;
    pObj->mUnk1AC.mpPmf1 = NULL;
    pObj->mUnk1AC.mpPmf2 = NULL;
    pObj->mUnk1CC.mpVtbl = (void*)lbl_803C7520;
    pObj->mUnk1CC.mpOwner = NULL;
    pObj->mUnk1CC.mpPmf1 = NULL;
    pObj->mUnk1CC.mpPmf2 = NULL;
    pObj->mUnk1EC.mpVtbl = (void*)lbl_803C7520;
    pObj->mUnk1EC.mpOwner = NULL;
    pObj->mUnk1EC.mpPmf1 = NULL;
    pObj->mUnk1EC.mpPmf2 = NULL;
    pObj->mUnk20C.mpVtbl = (void*)lbl_803C7520;
    pObj->mUnk20C.mpOwner = NULL;
    pObj->mUnk20C.mpPmf1 = NULL;
    pObj->mUnk20C.mpPmf2 = NULL;
    pObj->mUnk22C.mpVtbl = (void*)lbl_803C7520;
    pObj->mUnk22C.mpOwner = NULL;

    pObj->mUnk250 = 0;
    pObj->mUnk254 = 0.0f;

    pObj->mUnk2C.mpOwner = pObj;
    pObj->mUnk2C.mpPmf1 = lbl_803C72E0[1];
    pObj->mUnk2C.mpPmf2 = lbl_803C72E0[0];
    pObj->mUnk4C.mpOwner = pObj;
    pObj->mUnk4C.mpPmf1 = lbl_803C72E0[3];
    pObj->mUnk4C.mpPmf2 = lbl_803C72E0[2];
    pObj->mUnk6C.mpOwner = pObj;
    pObj->mUnk6C.mpPmf1 = lbl_803C72E0[5];
    pObj->mUnk6C.mpPmf2 = lbl_803C72E0[4];
    pObj->mUnk8C.mpOwner = pObj;
    pObj->mUnk8C.mpPmf1 = lbl_803C72E0[7];
    pObj->mUnk8C.mpPmf2 = lbl_803C72E0[6];
    pObj->mUnkAC.mpOwner = pObj;
    pObj->mUnkAC.mpPmf1 = lbl_803C72E0[9];
    pObj->mUnkAC.mpPmf2 = lbl_803C72E0[8];
    pObj->mUnkCC.mpOwner = pObj;
    pObj->mUnkCC.mpPmf1 = lbl_803C72E0[11];
    pObj->mUnkCC.mpPmf2 = lbl_803C72E0[10];
    pObj->mUnkEC.mpOwner = pObj;
    pObj->mUnkEC.mpPmf1 = lbl_803C72E0[13];
    pObj->mUnkEC.mpPmf2 = lbl_803C72E0[12];
    pObj->mUnk10C.mpOwner = pObj;
    pObj->mUnk10C.mpPmf1 = lbl_803C72E0[15];
    pObj->mUnk10C.mpPmf2 = lbl_803C72E0[14];
    pObj->mUnk12C.mpOwner = pObj;
    pObj->mUnk12C.mpPmf1 = lbl_803C72E0[17];
    pObj->mUnk12C.mpPmf2 = lbl_803C72E0[16];
    pObj->mUnk14C.mpOwner = pObj;
    pObj->mUnk14C.mpPmf1 = lbl_803C72E0[19];
    pObj->mUnk14C.mpPmf2 = lbl_803C72E0[18];
    pObj->mUnk16C.mpOwner = pObj;
    pObj->mUnk16C.mpPmf1 = lbl_803C72E0[21];
    pObj->mUnk16C.mpPmf2 = lbl_803C72E0[20];
    pObj->mUnk18C.mpOwner = pObj;
    pObj->mUnk18C.mpPmf1 = lbl_803C72E0[23];
    pObj->mUnk18C.mpPmf2 = lbl_803C72E0[22];
    pObj->mUnk1AC.mpOwner = pObj;
    pObj->mUnk1AC.mpPmf1 = lbl_803C72E0[25];
    pObj->mUnk1AC.mpPmf2 = lbl_803C72E0[24];
    pObj->mUnk1CC.mpOwner = pObj;
    pObj->mUnk1CC.mpPmf1 = lbl_803C72E0[27];
    pObj->mUnk1CC.mpPmf2 = lbl_803C72E0[26];
    pObj->mUnk1EC.mpOwner = pObj;
    pObj->mUnk1EC.mpPmf1 = lbl_803C72E0[29];
    pObj->mUnk1EC.mpPmf2 = lbl_803C72E0[28];
    pObj->mUnk20C.mpOwner = pObj;
    pObj->mUnk20C.mpPmf1 = lbl_803C72E0[31];
    pObj->mUnk20C.mpPmf2 = lbl_803C72E0[30];
    pObj->mUnk22C.mpOwner = pObj;
    pObj->mUnk22C.mpPmf1 = lbl_803C72E0[33];
    pObj->mUnk22C.mpPmf2 = lbl_803C72E0[32];
}
