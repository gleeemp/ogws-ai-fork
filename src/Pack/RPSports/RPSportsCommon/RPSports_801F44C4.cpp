#include <types.h>
#include <nw4r/math.h>
#include <nw4r/ut/ut_Color.h>
#include <egg/gfxe/eggDrawGX.h>
#include <egg/gfxe/eggScreen.h>
#include <egg/gfxe/eggTextureBuffer.h>
#include <Pack/RPSports/RPSportsCommon/RPSportsLytWipeReplay.h>

#include <Pack/RPGraphics/RPGrpView.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPGraphics/RPGrpLightManager.h>
#include <Pack/RPGraphics/RPGrpCaptureTexture.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSystem/RPSysResourceManager.h>
#include <revolution/GX.h>
#include <revolution/MTX.h>

// Declarations of functions defined in other units

extern u8 lbl_804C2044;
extern const f32 lbl_804C2050;
extern u8 lbl_804C2045;
extern u8 lbl_804C2046;
extern u8 lbl_804C2047;
extern const u16 lbl_804C2040[2];
extern const f32 lbl_804C2084;
extern const f32 lbl_804C2088;
extern const f32 lbl_804C2090;
extern const f32 lbl_804C2094;
extern const f32 lbl_804C204C;
extern s16 lbl_80387E58[];
extern s32 lbl_804BDC0C;
extern u8 lbl_804BF615;
extern void* spCurrent__13RPGrpRenderer;
extern void* spCurrentScreen__13RPGrpRenderer;
extern void* spInstance__16RPSysHomeMenuMgr;

struct UnkSub;

/**
 * @brief Data before the vtable of the objects driven by this unit
 */
class UnkSubVtBase {
public:
    u8 pad_00[0x28]; // at 0x0
};

/**
 * @brief Virtual interface of the objects driven by this unit (vtable at 0x28)
 */
class UnkSubVt : public UnkSubVtBase {
public:
    virtual void unk08();               // at 0x8
    virtual void unk0C();               // at 0xC
    virtual void unk10();               // at 0x10
    virtual void unk14();               // at 0x14
    virtual void unk18();               // at 0x18
    virtual void unk1C(u8 idx, s32 arg); // at 0x1C
    virtual void unk20();               // at 0x20
    virtual s32 unk24(s32 arg);         // at 0x24
    virtual void unk28(s32 arg);        // at 0x28
};

/**
 * @brief State object driven by this unit
 */
struct UnkSub {
    s32 m00;            // at 0x0
    union {
        s32 m04; // at 0x4
        //! Halves of the word above: fn_801F4D44 sets bit 0 of the low one
        //! with a 16-bit read-modify-write.
        struct {
            u16 m04lo; // at 0x4
            u16 m04hi; // at 0x6
        };
    };
    s32 m08;            // at 0x8
    s32 m0C;            // at 0xC
    s32 m10;            // at 0x10
    f32 m14;            // at 0x14
    f32 m18;            // at 0x18
    s32 m1C;            // at 0x1C
    u8 pad_20[4];       // at 0x20
    s16 m24;            // at 0x24
    s8 m26;             // at 0x26
    void* mpVtbl;       // at 0x28
    s16 m2C;            // at 0x2C
    u8 m2E;             // at 0x2E
    u8 m2F;             // at 0x2F
    union {
        struct {
            u8 m30;         // at 0x30
            u8 m31;         // at 0x31
            u8 pad_32[2];   // at 0x32
        };
        f32 m30f;           // at 0x30
    };
    f32 m34;            // at 0x34
    u8 pad_38[7];       // at 0x38
    u8 m3F;             // at 0x3F
    u8 m40;             // at 0x40
    s8 m41;             // at 0x41
    u8 pad_42[2];       // at 0x42
    union {
        struct {
            u32 m44; // at 0x44
            u32 m48; // at 0x48
            u32 m4C; // at 0x4C
            u32 m50; // at 0x50
            u32 m54; // at 0x54
            u32 m58; // at 0x58
        };
        struct {
            u32 pad_44[2];           // at 0x44
            RPGrpScreen* mppIn[2];   // at 0x4C
            RPGrpScreen* mppOut[2];  // at 0x54
        };
    };
};

/**
 * @brief Entry of the three-slot tables of this unit
 */
struct UnkBase28 {
    u8 pad_00[0x28];
};

/**
 * @brief Virtual object driven by this unit (vptr at 0x28, call slot at 0x1C)
 */
struct UnkVirtual : UnkBase28 {
    virtual void fn00();
    virtual void fn04();
    virtual void fn08();
    virtual void fn0C();
    virtual void fn10(u8 idx, s32 arg);
    virtual void fn1C(u8 idx, s32 arg);
};

struct UnkEntry {
    u8 m00;       // at 0x0
    u8 m01;       // at 0x1
    u8 m02;       // at 0x2
    u8 m03;       // at 0x3
    UnkSub* mp04; // at 0x4
    u8 m08;             // at 0x8
    u8 m09;             // at 0x9
    u8 pad_0A[2];       // at 0xA
    RPGrpCamera* mp0C;  // at 0xC
    RPGrpScreen* mpScreen; // at 0x10
    u16 m14;      // at 0x14
    s16 m16;      // at 0x16
};

/**
 * @brief Object driven by this unit
 */
struct Unk801F44C4 {
    union {
        UnkEntry* mpEntries;  // at 0x0
        UnkEntry mEntries[3]; // at 0x0
        struct {
            u8 pad_00[0x20]; // at 0x0
            void* mpVtbl20;  // at 0x20
            s16 m24;         // at 0x24
            s8 m26;          // at 0x26
            void* mpVtbl28;  // at 0x28
            s16 m2C;         // at 0x2C
            u8 m2E;          // at 0x2E
            u8 m2F;          // at 0x2F
            u8 m30;          // at 0x30
            u8 m31;          // at 0x31
            u8 pad_32[2];    // at 0x32
            f32 m34;         // at 0x34
            UnkSub* mp38;    // at 0x38
            union {
                EGG::Screen* mpScreen; // at 0x3C
                struct {
                    u8 pad_3C[2]; // at 0x3C
                    u8 m3E;       // at 0x3E
                    u8 pad_3F;    // at 0x3F
                } mPtrView;
            };
            u8 m40;       // at 0x40
            s8 m41;       // at 0x41
            u8 pad_42[2]; // at 0x42
            s32 m44;      // at 0x44
        } mView;
    };
    s32 m48;         // at 0x48
    UnkSub* mp4C;    // at 0x4C
    UnkSub* mp50;    // at 0x50
    RPSportsWipePanel* mp54; // at 0x54
    UnkSub* mp58[3]; // at 0x58
    u8 pad_64[0x3C]; // at 0x64
    UnkSub* mpA0[2]; // at 0xA0
    UnkSub* mpA8;    // at 0xA8
    s32 mAC;         // at 0xAC
    u8 mB0;          // at 0xB0
    u8 pad_B1[3];    // at 0xB1
    void* mpB4;      // at 0xB4
};

// Names of the model, character animation and colour animation resources,
// three of each: model names, colour names, then character names.
extern const char* lbl_803C29B0[];
extern u8 lbl_803C2C68[];
extern u8 lbl_803C2D08[];

extern const char lbl_80387EA0[];
extern u8 lbl_803C2CF0[];
extern u8 lbl_803C2C94[];

// Declarations of functions defined in other units
extern "C" void* fn_801F2FB4(void* pThis, void* pObj, s32 index);
extern "C" void* fn_801F27E8(void* pThis, void* pObj, s32 index);
extern "C" void* fn_801F2430(void* pThis, void* pObj);
extern "C" void* fn_801ADE90(RPGrpModelManager* pManager, u8 index);

// Declarations of functions defined in other units
extern void* spCurrent__17RPGrpModelManager;
extern "C" void fn_801AE1B4(void* pManager, u32 index, u32 p1, u32 p2,
                            u32 p3, u32 p4);
extern "C" void fn_801AF628(void* pRenderer, u8 viewNo, RPGrpCamera* pCamera,
                           RPGrpScreen* pScreen);

extern "C" void fn_801F6A3C() {}

extern "C" void* fn_801F69FC(void* pMem, s32 flag) {
    if (pMem != NULL && flag > 0) {
        ::operator delete(pMem);
    }
    return pMem;
}

extern "C" void* fn_801F69BC(void* pMem, s32 flag) {
    if (pMem != NULL && flag > 0) {
        ::operator delete(pMem);
    }
    return pMem;
}

extern "C" void* fn_801F697C(void* pMem, s32 flag) {
    if (pMem != NULL && flag > 0) {
        ::operator delete(pMem);
    }
    return pMem;
}

extern "C" s32 fn_801F6974() {
    return 0;
}

extern "C" void* fn_801F6934(void* pMem, s32 flag) {
    if (pMem != NULL && flag > 0) {
        ::operator delete(pMem);
    }
    return pMem;
}

extern "C" void fn_801F6930() {}

extern "C" void* fn_801F68F0(void* pMem, s32 flag) {
    if (pMem != NULL && flag > 0) {
        ::operator delete(pMem);
    }
    return pMem;
}

extern "C" void fn_801F68EC() {}

extern "C" void* fn_801F68AC(void* pMem, s32 flag) {
    if (pMem != NULL && flag > 0) {
        ::operator delete(pMem);
    }
    return pMem;
}

extern "C" void fn_801F68A8() {}

/**
 * @brief Initialises the object of this unit
 */
extern "C" u8* fn_801F67CC(u8* pObj, u8 arg) {
    *(u8*)(pObj + 0x0) = arg;
    s16 neg = -1;
    *(u8*)(pObj + 0x2) = 0;
    *(u32*)(pObj + 0x4C) = 0;
    *(u32*)(pObj + 0x50) = 0;
    *(u32*)(pObj + 0x54) = 0;
    *(u32*)(pObj + 0xA8) = 0;
    *(u32*)(pObj + 0xAC) = 0;
    *(u32*)(pObj + 0xB4) = 0;
    for (int i = 0; i < 3; i++) {
        *(u8*)(pObj + 0x8 + i * 0x18) = 0;
        *(u8*)(pObj + 0x9 + i * 0x18) = 0;
        *(u32*)(pObj + 0xC + i * 0x18) = 0;
        *(u32*)(pObj + 0x10 + i * 0x18) = 0;
        *(u32*)(pObj + 0x4 + i * 0x18) = 0;
        *(s16*)(pObj + 0x14 + i * 0x18) = 0;
        *(s16*)(pObj + 0x16 + i * 0x18) = neg;
        *(s16*)(pObj + 0x18 + i * 0x18) = neg;
    }
    *(u32*)(pObj + 0x58) = 0;
    *(u32*)(pObj + 0x5C) = 0;
    *(u32*)(pObj + 0x60) = 0;
    *(u32*)(pObj + 0x64) = 0;
    *(u32*)(pObj + 0x68) = 0;
    *(u32*)(pObj + 0x6C) = 0;
    *(u32*)(pObj + 0x70) = 0;
    *(u32*)(pObj + 0x74) = 0;
    *(u32*)(pObj + 0x78) = 0;
    *(u32*)(pObj + 0x7C) = 0;
    *(u32*)(pObj + 0x80) = 0;
    *(u32*)(pObj + 0x84) = 0;
    *(u32*)(pObj + 0x88) = 0;
    *(u32*)(pObj + 0x8C) = 0;
    *(u32*)(pObj + 0x90) = 0;
    *(u32*)(pObj + 0x94) = 0;
    *(u32*)(pObj + 0x98) = 0;
    *(u32*)(pObj + 0x9C) = 0;
    *(u32*)(pObj + 0xA0) = 0;
    *(u32*)(pObj + 0xA4) = 0;
    return pObj;
}

extern "C" void fn_801F67C8() {}

/**
 * @brief Sets up one camera and screen per entry and gives each its view
 *
 * @param pObj Object
 * @param arg1 First entry's view index
 * @param arg2 Second entry's view index
 * @param arg3 Third entry's view index
 */
extern "C" void fn_801F6680(Unk801F44C4* pObj, u8 arg1, u8 arg2, u8 arg3) {
    pObj->mEntries[0].m08 = arg1;
    pObj->mEntries[1].m08 = arg2;
    pObj->mEntries[2].m08 = arg3;

    if (arg1 < arg2 && arg1 < arg3) {
        pObj->mEntries[0].m02 = arg1;
    } else if (arg2 < arg1 && arg2 < arg3) {
        pObj->mEntries[0].m02 = arg2;
    } else {
        pObj->mEntries[0].m02 = arg3;
    }

    fn_801AE1B4(spCurrent__17RPGrpModelManager, 7, 0, 3, 0, 0);

    for (s32 i = 0; i < 3; i++) {
        UnkEntry* pEntry = &pObj->mEntries[i];

        pEntry->m09 = 0;
        pEntry->mp0C = new RPGrpCamera();

        RPGrpScreen* pScreen = new RPGrpScreen();

        pEntry->mpScreen = pScreen;
        fn_801AF628(spCurrent__13RPGrpRenderer, pEntry->m08, pEntry->mp0C,
                    pScreen);

        // TODO(fork): mp04 holds the RPGrpView of this entry, not an UnkSub
        RPGrpView* pView =
            ((RPGrpRenderer*)spCurrent__13RPGrpRenderer)->GetView(pEntry->m08);
        pEntry->mp04 = (UnkSub*)pView;
        ((RPGrpView*)pEntry->mp04)->SetDrawScene(7);
        ((RPGrpView*)pEntry->mp04)->SetFlags(RPGrpView::EFlag_FillBufferTexture);
        pEntry->m14 = 0;
    }
}

/**
 * @brief Resets the screens and state objects of this unit
 */
extern "C" void fn_801F60F4(Unk801F44C4* pObj) {
    s16* pTable = lbl_80387E58;

    for (int i = 0; i < 3; i++) {
        UnkEntry* pEntry = &pObj->mEntries[i];

        pEntry->m09 = 0;
        pEntry->mp0C->Identity();

        EGG::Screen* pScreen = (EGG::Screen*)pEntry->mpScreen;
        f32 width = (f32)EGG::Screen::GetSizeXMax();
        f32 height = (f32)EGG::Screen::GetSizeYMax();

        pScreen->SetPositionX(0.0f);
        pScreen->SetPositionY(0.0f);
        pScreen->SetSizeX(width);
        pScreen->SetSizeY(height);
        pScreen->SetCanvasMode(EGG::Frustum::CANVAS_CC);

        *(u16*)&pEntry->mp04->m04 &= ~1;
        pEntry->m14 = 0;
    }

    ((UnkVirtual*)pObj->mp4C)->fn04();
    ((UnkVirtual*)pObj->mp50)->fn04();
    if (pObj->mp54 != NULL) {
        pObj->mp54->unk0C();
    }

    s32 slot = pTable[*(u8*)pObj];
    while (slot <= pTable[*(u8*)pObj + 6]) {
        ((UnkVirtual*)pObj->mp58[slot])->fn04();
        slot++;
    }

    {
        int j = 0;

        do {
            ((UnkVirtual*)pObj->mp58[j])->fn04();
            j++;
        } while (j <= 3);
    }

    s32 k = pTable[*(u8*)pObj + 0xC];
    while (k <= pTable[*(u8*)pObj + 0x12]) {
        ((UnkVirtual*)pObj->mpA0[k])->fn04();
        k++;
    }

    if (pObj->mpA8 != NULL) {
        ((UnkVirtual*)pObj->mpA8)->fn04();
    }

    pObj->mEntries[0].m01 = 0;
    pObj->mAC = 0;
    pObj->mB0 = 0;
}

/**
 * @brief Updates the screens of the three entries
 */
// TODO(fork): 77.91% scheduling: the repeated angle-fix blocks and the entry index fields at +0x16/+0x18 are not yet reproduced exactly
extern "C" void fn_801F5C00(Unk801F44C4* pObj) {
    for (int i = 0; i < 3; i++) {
        UnkEntry* pEntry = &pObj->mEntries[i];

        if (pEntry->m14 != 0) {
            RPGrpView* pView = *(RPGrpView**)((u8*)spCurrent__13RPGrpRenderer +
                                              pEntry->m09 * 4 + 0x14);

            pEntry->mpScreen->CopyFromAnother(*pView->GetEnableScreen());
            *(f32*)((u8*)pEntry->mpScreen + 0x18) = lbl_804C2050;

            {
                u8* pScreen = (u8*)pEntry->mpScreen;

                if (*(f32*)(pScreen + 0x10) != lbl_804C2094) {
                    f32 sinValue;
                    f32 cosValue;

                    *(f32*)(pScreen + 0x10) = lbl_804C2094;
                    nw4r::math::SinCosFIdx(&sinValue, &cosValue,
                                           lbl_804C2088 * (lbl_804C2094 * lbl_804C2084));
                    *(f32*)(pScreen + 0x14) = sinValue / cosValue;
                }
            }

            {
                u8* pScreen = (u8*)pEntry->mpScreen;

                if (*(s32*)(pScreen + 0x4) != 0) {
                    *(u16*)(pScreen + 0x34) |= 1;
                    *(s32*)(pScreen + 0x4) = 0;
                }
            }

            if (pEntry->m14 & 1) {
                u8* pScreen = (u8*)pEntry->mpScreen;

                if (*(f32*)(pScreen + 0x10) != lbl_804C2094) {
                    f32 sinValue;
                    f32 cosValue;

                    *(f32*)(pScreen + 0x10) = lbl_804C2094;
                    nw4r::math::SinCosFIdx(&sinValue, &cosValue,
                                           lbl_804C2088 * (lbl_804C2094 * lbl_804C2084));
                    *(f32*)(pScreen + 0x14) = sinValue / cosValue;
                }

                {
                    UnkSub* pSub = pObj->mp4C;
                    s32 busy = pSub->m04 == 1 || pSub->m08 == 1;
                    if (busy == 0) {
                        pEntry->m14 &= ~1;
                    }
                }
            }

            if (pEntry->m14 & 2) {
                u8* pScreen = (u8*)pEntry->mpScreen;

                if (*(f32*)(pScreen + 0x10) != lbl_804C2094) {
                    f32 sinValue;
                    f32 cosValue;

                    *(f32*)(pScreen + 0x10) = lbl_804C2094;
                    nw4r::math::SinCosFIdx(&sinValue, &cosValue,
                                           lbl_804C2088 * (lbl_804C2094 * lbl_804C2084));
                    *(f32*)(pScreen + 0x14) = sinValue / cosValue;
                }

                {
                    UnkSub* pSub = pObj->mp50;
                    s32 busy = pSub->m04 == 1 || pSub->m08 == 1;
                    if (busy == 0) {
                        pEntry->m14 &= ~2;
                    }
                }
            }

            if (pEntry->m14 & 4) {
                u8* pScreen = (u8*)pEntry->mpScreen;

                if (*(f32*)(pScreen + 0x10) != lbl_804C2094) {
                    f32 sinValue;
                    f32 cosValue;

                    *(f32*)(pScreen + 0x10) = lbl_804C2094;
                    nw4r::math::SinCosFIdx(&sinValue, &cosValue,
                                           lbl_804C2088 * (lbl_804C2094 * lbl_804C2084));
                    *(f32*)(pScreen + 0x14) = sinValue / cosValue;
                }

                {
                    RPSportsWipeState* pSub = pObj->mp54;
                    s32 busy = 0;
                    s32 flag = 0;

                    if (pSub->mUnk4 == 1 || pSub->mUnk8 == 1) {
                        busy = 1;
                    }
                    if (busy == 0 && pSub->mUnk26 == 1) {
                        flag = 1;
                    }
                    if (flag != 0) {
                        pEntry->m14 &= ~4;
                    }
                }
            }

            if (pEntry->m14 & 8) {
                UnkSub* pSub = pObj->mp58[pEntry->m16];
                s32 busy = pSub->m04 == 1 || pSub->m08 == 1;
                if (busy == 0) {
                    pEntry->m14 &= ~8;
                    pEntry->m16 = -1;
                }
            }

            if (pEntry->m14 & 0x10) {
                UnkSub* pSub = pObj->mpA0[*(s16*)((u8*)pEntry + 0x18)];
                s32 busy = pSub->m04 == 1 || pSub->m08 == 1;
                if (busy == 0) {
                    pEntry->m14 &= ~0x10;
                    *(s16*)((u8*)pEntry + 0x18) = -1;
                }
            }

            if (pEntry->m14 & 0x20) {
                UnkSub* pSub = pObj->mpA8;
                s32 busy = pSub->m04 == 1 || pSub->m08 == 1;
                if (busy == 0) {
                    pEntry->m14 &= ~0x20;
                }
            }
        } else {
            *(u16*)&pEntry->mp04->m04 &= ~1;
        }
    }

    ((UnkVirtual*)pObj->mp4C)->fn08();
    ((UnkVirtual*)pObj->mp50)->fn08();
    if (pObj->mp54 != NULL) {
        pObj->mp54->unk10();
    }

    {
        u8 index = *(u8*)pObj;
        s16 i = lbl_80387E58[index];

        while (i <= lbl_80387E58[index + 6]) {
            ((UnkVirtual*)pObj->mp58[i])->fn08();
            i++;
        }
    }

    {
        int i = 0;

        do {
            ((UnkVirtual*)pObj->mp58[i])->fn08();
            i++;
        } while (i <= 3);
    }

    {
        u8 index = *(u8*)pObj;
        s16 i = lbl_80387E58[index + 0xC];

        while (i <= lbl_80387E58[index + 0x12]) {
            ((UnkVirtual*)pObj->mpA0[i])->fn08();
            i++;
        }
    }

    if (pObj->mpA8 != NULL) {
        ((UnkVirtual*)pObj->mpA8)->fn08();
    }
}

/**
 * @brief Draws or captures based on the global state
 */
// TODO(fork): 93.32% registers: retail keeps pObj in r31 and the table base in r30 (ours swaps the two) and reads
// the loop bound through a per-block s16* pointer; its indirect calls also reuse r12 for both loads
extern "C" void fn_801F5724(Unk801F44C4* pObj) {
    s16* pTable = lbl_80387E58;

    ((UnkVirtual*)pObj->mp4C)->fn0C();
    ((UnkVirtual*)pObj->mp50)->fn0C();
    if (pObj->mp54 != NULL) {
        pObj->mp54->unk14();
    }

    s32 state = lbl_804BDC0C;

    if (state == 1) {
        u8 index = *(u8*)pObj;
        s32 i = pTable[index];

        while (i <= pTable[index + 6]) {
            ((UnkSubVt*)pObj->mp58[i])->unk18();
            i++;
        }

        {
            int j = 0;

            do {
                ((UnkSubVt*)pObj->mp58[j])->unk18();
                j++;
            } while (j <= 3);
        }

        {
            u8 index2 = *(u8*)pObj;
            s32 k = pTable[index2 + 0xC];

            while (k <= pTable[index2 + 0x12]) {
                ((UnkSubVt*)pObj->mpA0[k])->unk18();
                k++;
            }
        }

        if (pObj->mpA8 != NULL) {
            ((UnkSubVt*)pObj->mpA8)->unk18();
        }
    } else if (state == 0) {
        if (*(u8*)((u8*)spInstance__16RPSysHomeMenuMgr + 0xB) != 0) {
            if (pObj->mB0 == 0) {
                pObj->mAC = 0;

                for (u8 i = 0; i < 0x1F; i++) {
                    u8* pView = *(u8**)((u8*)spCurrent__13RPGrpRenderer + i * 4 + 0x14);

                    if (pView != NULL && (*(u16*)(pView + 0x4) & 1) != 0) {
                        pObj->mAC |= 1 << i;
                    }
                }
                return;
            }

            for (u8 i = 0; i < 0x1F; i++) {
                u8* pView = *(u8**)((u8*)spCurrent__13RPGrpRenderer + i * 4 + 0x14);

                if (pView != NULL && (pObj->mAC & (1 << i)) != 0) {
                    *(u16*)(pView + 0x4) &= 0xFFFE;
                }
            }
            return;
        }

        if (pObj->mB0 != 0) {
            pObj->mB0 = 0;
            ((EGG::TextureBuffer*)pObj->mpB4)->free();
            pObj->mpB4 = NULL;
        }
    } else if (lbl_804BF615 == 0x1F) {
        if (state == 2) {
            if (*(u8*)((u8*)spInstance__16RPSysHomeMenuMgr + 0xB) != 0) {
                EGG::Screen* pScreen = (EGG::Screen*)spCurrentScreen__13RPGrpRenderer;

                if (pObj->mB0 == 0) {
                    const EGG::Screen::DataEfb& data = pScreen->GetDataEfb();
                    EGG::TextureBuffer* pTex;

                    pObj->mB0 = 1;
                    pTex = EGG::TextureBuffer::alloc((u16)(s32)data.vp.width,
                                                     (u16)(s32)data.vp.height, GX_TF_RGBA8);
                    pObj->mpB4 = pTex;
                    pTex->capture((u16)(s32)data.vp.x, (u16)(s32)data.vp.y, false, -1);
                    return;
                }

                {
                    EGG::Screen screen(*pScreen);
                    nw4r::math::MTX34 mtx;

                    screen.SetNearZ(lbl_804C204C);
                    screen.SetFarZ(lbl_804C2050);
                    screen.SetCanvasMode(EGG::Frustum::CANVAS_LU);
                    screen.SetProjectionType(EGG::Frustum::PROJ_ORTHO);
                    screen.EGG::Screen::SetProjectionGX();
                    EGG::DrawGX::BeginDrawScreen(true, true, true);
                    GXInvalidateTexAll();
                    ((EGG::TextureBuffer*)pObj->mpB4)->load(GX_TEXMAP0);
                    PSMTXScale(mtx, (f32)pScreen->GetWidth(), (f32)pScreen->GetHeight(), 1.0f);
                    EGG::DrawGX::DrawScreenTexture(mtx, EGG::DrawGX::WHITE);
                    return;
                }
            }
        } else if (state == 3) {
            if (pObj->mB0 != 0) {
                for (u8 i = 0; i < 0x1F; i++) {
                    u8* pView = *(u8**)((u8*)spCurrent__13RPGrpRenderer + i * 4 + 0x14);

                    if (pView != NULL && (pObj->mAC & (1 << i)) != 0) {
                        *(u16*)(pView + 0x4) |= 1;
                    }
                }
            }
        }
    }
}

/**
 * @brief Sets a flag of the state object of a slot
 */
extern "C" void fn_801F5634(Unk801F44C4* pObj, u8 id, s32 value) {
    // TODO(fork): 96.50% registers: retail truncates the slot index to a byte
    // at the call and at the entry lookup; mwcc elides both here.
    u8 index;

    if (id == pObj->mEntries[0].m09) {
        index = 0;
    } else if (id == pObj->mEntries[1].m09) {
        index = 1;
    } else if (id == pObj->mEntries[2].m09) {
        index = 2;
    } else {
        index = pObj->mEntries[0].m01;
        pObj->mEntries[index].m09 = id;
        pObj->mEntries[0].m01 = (pObj->mEntries[0].m01 + 1) % 3;
    }
    ((UnkVirtual*)pObj->mp4C)->fn10(index, lbl_804C2040[value]);
    pObj->mEntries[index].m14 |= 1;
    *(u16*)&pObj->mEntries[index].mp04->m04 |= 1;
}

extern "C" s32 fn_801F560C(Unk801F44C4* pObj) {
    UnkSub* pSub = pObj->mp4C;

    return pSub->m04 != 1 && pSub->m08 != 1;
}

/**
 * @brief Sets a flag of the state object of a slot
 */
extern "C" void fn_801F5524(Unk801F44C4* pObj, u8 id, u8 value) {
    s32 index;

    if (id == pObj->mEntries[0].m09) {
        index = 0;
    } else if (id == pObj->mEntries[1].m09) {
        index = 1;
    } else if (id == pObj->mEntries[2].m09) {
        index = 2;
    } else {
        index = pObj->mEntries[0].m01;
        pObj->mEntries[index].m09 = id;
        pObj->mEntries[0].m01 = (pObj->mEntries[0].m01 + 1) % 3;
    }
    ((UnkVirtual*)pObj->mp50)->fn1C(index, value);
    pObj->mEntries[index].m14 |= 2;
    *(u16*)&pObj->mEntries[index].mp04->m04 |= 1;
}

extern "C" s32 fn_801F54FC(Unk801F44C4* pObj) {
    UnkSub* pSub = pObj->mp50;

    return pSub->m04 != 1 && pSub->m08 != 1;
}

/**
 * @brief Tests whether the state object of the slot is busy
 */
extern "C" s32 fn_801F54B8(Unk801F44C4* pObj) {
    UnkSub* pSub = pObj->mp50;
    s32 result = 0;
    s32 busy = 0;

    if (pSub->m04 == 1 || pSub->m08 == 1) {
        busy = 1;
    }
    if (busy != 0 && *(u8*)&pSub->m44 != 0) {
        result = 1;
    }
    return result;
}

/**
 * @brief Starts the wipe of a slot and copies the screen projection
 *
 * @param pObj Object
 * @param id Slot id
 * @param viewA Index of the first view
 * @param viewB Index of the second view
 */
// TODO(fork): 97.79% registers: the frame and every instruction now match; retail
// colours viewA's register below index/pSub/i where this body takes the top one,
// and masks the slot index to a byte before the call and the entry lookup.
extern "C" void fn_801F5298(Unk801F44C4* pObj, u8 id, u8 viewA, u8 viewB) {
    s32 index;
    RPSportsWipePanel* pSub;
    UnkEntry* pEntry;
    s32 i;

    if (id == pObj->mEntries[0].m09) {
        index = 0;
    } else if (id == pObj->mEntries[1].m09) {
        index = 1;
    } else if (id == pObj->mEntries[2].m09) {
        index = 2;
    } else {
        index = pObj->mEntries[0].m01;
        pObj->mEntries[index].m09 = id;
        pObj->mEntries[0].m01 = (pObj->mEntries[0].m01 + 1) % 3;
    }

    pObj->mp54->unk1C(index, 0);

    pSub = pObj->mp54;
    pSub->mViewA = viewA;
    pSub->mViewB = viewB;

    for (i = 0; i < 2; i++) {
        pSub->mppOut[i] = RPGrpRenderer::GetCurrent()
                              ->GetView(*(&pSub->mViewA + i))
                              ->AttachScreen(pSub->mppIn[i]);

        pSub->mppIn[i]->SetFovy(pSub->mppOut[i]->GetFovy());
        pSub->mppIn[i]->SetNearZ(pSub->mppOut[i]->GetNearZ());
        pSub->mppIn[i]->SetFarZ(pSub->mppOut[i]->GetFarZ());
    }

    pEntry = &pObj->mEntries[index];
    pEntry->m14 |= 4;
    *(u16*)&pEntry->mp04->m04 |= 1;
}

extern "C" void fn_801F5248(Unk801F44C4* pObj) {
    UnkEntry* pEntry = pObj->mEntries;

    for (int i = 0; i < 3; pEntry++, i++) {
        if ((pEntry->m14 |= 4) != 0) {
            pObj->mp54->unk1C(i, 1);
            return;
        }
    }
}

/**
 * @brief Gets the player of the state object
 */
extern "C" u8 fn_801F5240(Unk801F44C4* pObj) {
    return pObj->mView.mPtrView.m3E;
}

/**
 * @brief Starts the wipe of a slot and plays the game-set fanfare
 *
 * @param pObj Object
 * @param id Slot id
 * @param result Game result (0 win, 1 lose, 2 tie)
 * @param playSound Whether to play the fanfare
 * @param frame1 First frame value
 * @param frame2 Second frame value
 */
// TODO(fork): 75.87% registers: the fanfare inline loads the vtable after its
// BGM check in retail and before it here; slot index keeps its byte truncation.
// fabricated: the entry lookup repeats in six functions of this unit; a real
// helper name is unknown, but the inlined byte return is what retail's join
// mask shows.
static inline u8 GetEntryIndex(Unk801F44C4* pObj, u8 id) {
    if (id == pObj->mEntries[0].m09) {
        return 0;
    }
    if (id == pObj->mEntries[1].m09) {
        return 1;
    }
    if (id == pObj->mEntries[2].m09) {
        return 2;
    }
    u8 index = pObj->mEntries[0].m01;
    pObj->mEntries[index].m09 = id;
    pObj->mEntries[0].m01 = (pObj->mEntries[0].m01 + 1) % 3;
    return index;
}

extern "C" void fn_801F5014(Unk801F44C4* pObj, u8 id, u32 result,
                            s32 playSound, f32 frame1, f32 frame2) {
    UnkSub* pSub;
    UnkEntry* pEntry;

    u8 index = GetEntryIndex(pObj, id);

    pSub = pObj->mp58[result];
    pEntry = &pObj->mEntries[index];

    pSub->m24 = index;
    pSub->m30f = frame1;
    pSub->m34 = frame2;
    pSub->m10 = -1;
    pSub->m0C = -1;
    pSub->m18 = 0.0f;
    pSub->m14 = 0.0f;
    pSub->m1C = 0;
    pSub->m08 = 1;
    pSub->m04 = 1;

    pEntry->m14 |= 8;
    pEntry->m16 = result;
    *(u16*)&pEntry->mp04->m04 |= 1;

    if (playSound == 0) {
        return;
    }

    if (pObj->mEntries[0].m00 == 1 || pObj->mEntries[0].m00 == 0 ||
        pObj->mEntries[0].m00 == 3) {
        switch (result) {
        case 0: {
            const char* pSe = lbl_80387EA0 + 0x5C5;
            RPSndAudioMgr::instance()->startSystemSe(pSe);
            break;
        }
        case 1: {
            const char* pSe = lbl_80387EA0 + 0x5D9;
            RPSndAudioMgr::instance()->startSystemSe(pSe);
            break;
        }
        case 2: {
            const char* pSe = lbl_80387EA0 + 0x5EE;
            RPSndAudioMgr::instance()->startSystemSe(pSe);
            break;
        }
        }
    }
}

/**
 * @brief Sets a flag of the state object of a slot
 */
extern "C" void fn_801F4FF8(Unk801F44C4* pObj, u32 index) {
    pObj->mp58[index]->m40 |= 1;
}

/**
 * @brief Sets a flag of the state object of a slot
 */
extern "C" void fn_801F4FDC(Unk801F44C4* pObj, u32 index) {
    pObj->mp58[index]->m40 |= 2;
}

/**
 * @brief Tests whether the state object of a slot is busy
 */
extern "C" s32 fn_801F4FA8(Unk801F44C4* pObj, u32 index) {
    UnkSub* pSub = pObj->mp58[index];
    s32 result = 0;

    if (pSub->m04 != 1) {
        if (pSub->m08 != 1) {
            result = 1;
        }
    }
    return result;
}

/**
 * @brief Gets the state object of one slot
 */
static inline UnkSub* GetState(Unk801F44C4* pObj, s16 slot) {
    return pObj->mpA0[slot];
}

/**
 * @brief Binds a controller to one of the three entries and fills the state
 * object of one slot
 *
 * @param pObj Object
 * @param padId Controller the game assigned this player
 * @param slot Slot whose state object is filled
 * @param tableIndex Entry of the state object's table to copy
 * @param field30 Stored at 0x30 of the state object
 * @param field34 Stored at 0x34 of the state object
 */
extern "C" void fn_801F4EB0(Unk801F44C4* pObj, u8 padId, s16 slot,
                            s32 tableIndex, f32 field30, f32 field34) {
    u8 index = GetEntryIndex(pObj, padId);

    UnkSub* pState = GetState(pObj, slot);

    *(s32*)((u8*)pState + 0x2C) = ((s32*)pState->m48)[(u16)tableIndex];
    pState->m24 = (s16)index;
    pState->m30f = field30;
    pState->m34 = field34;
    pState->m10 = -1;
    pState->m0C = -1;
    pState->m18 = lbl_804C204C;
    pState->m14 = lbl_804C204C;
    pState->m1C = 0;
    pState->m08 = 1;
    pState->m04 = 1;

    pObj->mEntries[index].m14 |= 0x10;
    *(s16*)((u8*)&pObj->mEntries[index] + 0x18) = slot;
    pObj->mEntries[index].mp04->m04lo |= 1;
}

/**
 * @brief Tests whether the state object of a slot is busy
 */
extern "C" s32 fn_801F4E7C(Unk801F44C4* pObj, u32 index) {
    UnkSub* pSub = pObj->mpA0[index];
    s32 result = 0;

    if (pSub->m04 != 1) {
        if (pSub->m08 != 1) {
            result = 1;
        }
    }
    return result;
}

// TODO(fork): 92.82% registers: the entry search, the modulo-3 advance and every
// store of the state object match retail; left are the register homes of the
// entry index (retail keeps it in r9 across the search, mwcc in r0) and the
// order in which the three constants of the state object's stores are set up,
// which also costs two instructions (76 against 78).
/**
 * @brief Binds a controller to one of the three entries of this object, then
 * fills the state object from the two player records
 *
 * @param pObj Object
 * @param padId Controller the game assigned this player
 * @param pIn Record of the player who joins
 * @param pOut Record already bound to the entry
 * @param arg4 Stored at 0x58 of the state object
 * @param field30 Stored at 0x30 of the state object
 * @param field34 Stored at 0x34 of the state object
 */
extern "C" void fn_801F4D44(Unk801F44C4* pObj, u8 padId, UnkSub* pIn,
                            UnkSub* pOut, s32 arg4, f32 field30, f32 field34) {
    u8 index = GetEntryIndex(pObj, padId);

    UnkSub* pState = pObj->mpA8;

    pState->m24 = index;
    pState->m30f = field30;
    pState->m34 = field34;
    pState->m10 = -1;
    pState->m0C = -1;
    pState->m18 = lbl_804C204C;
    pState->m14 = lbl_804C204C;
    pState->m1C = 0;
    pState->m08 = 1;
    pState->m04 = 1;
    pState->m41 = -1;
    pState->m48 = pIn->m00;
    pState->m44 = pOut->m00;

    if (pOut->m00 != pIn->m00) {
        pState->m41 = 0;
    }

    pState->m50 = pIn->m04;
    pState->m4C = pOut->m04;

    if (pOut->m04 != pIn->m04) {
        pState->m41 = 1;
    }

    pState->m58 = arg4;

    pObj->mEntries[index].m14 |= 0x20;
    pObj->mEntries[index].mp04->m04lo |= 1;
}

/**
 * @brief Clears a flag of the state object
 */
extern "C" void fn_801F4D34(Unk801F44C4* pObj) {
    pObj->mpA8->m58 = 0;
}

/**
 * @brief Resets the state of the state object
 */
extern "C" void fn_801F4D00(UnkSub* pSub) {
    pSub->m10 = -1;
    pSub->m0C = -1;
    pSub->m18 = 0.0f;
    pSub->m14 = 0.0f;
    pSub->m1C = 0;
    pSub->m08 = 0;
    pSub->m04 = 0;
    pSub->m24 = -1;
    pSub->m26 = -1;
}

/**
 * @brief Advances the state of the state object
 */
extern "C" void fn_801F4C88(UnkSub* pSub) {
    pSub->m18 = pSub->m14;
    s32 next = pSub->m08;
    if (next != -1) {
        if (next != pSub->m04) {
            pSub->m0C = pSub->m04;
            pSub->m04 = next;
        }
        pSub->m08 = -1;
    }
    if (pSub->m04 != pSub->m0C) {
        pSub->m18 = 0.0f;
        pSub->m10 = pSub->m0C;
        pSub->m14 = 0.0f;
        pSub->m1C = 0;
    } else {
        pSub->m14 = pSub->m14 + lbl_804C2050;
    }
    pSub->m0C = pSub->m04;
}

/**
 * @brief Initialises the state object
 */
extern "C" void fn_801F4C14(UnkSub* pSub) {
    RPSportsWipeId id;

    pSub->m10 = -1;
    pSub->m0C = -1;
    pSub->m18 = 0.0f;
    pSub->m14 = 0.0f;
    pSub->m1C = 0;
    pSub->m08 = 0;
    pSub->m04 = 0;
    pSub->m24 = -1;
    pSub->m26 = -1;
    pSub->m2C = 0;
    id.mData[0] = lbl_804C2044;
    id.mData[1] = lbl_804C2045;
    id.mData[2] = lbl_804C2046;
    id.mData[3] = lbl_804C2047;
    *(RPSportsWipeId*)&pSub->m2E = id;
    pSub->m34 = 0.0f;
}

/**
 * @brief Advances the state object by one frame
 */
// TODO(fork): 98.56% registers: retail reads m04 twice, once for the switch and once
// for the store to m0C (one instruction more than this body, which mwcc common-subexpressions)
// and the vtable call loads its base into r12 where this body uses r5.
extern "C" void fn_801F4A98(UnkSub* pSub) {
    s32 next = pSub->m08;
    pSub->m18 = pSub->m14;
    if (next != -1) {
        if (next != pSub->m04) {
            pSub->m0C = pSub->m04;
            pSub->m04 = next;
        }
        pSub->m08 = -1;
    }

    if (pSub->m04 != pSub->m0C) {
        f32 zero = lbl_804C204C;
        pSub->m10 = pSub->m0C;
        pSub->m18 = zero;
        pSub->m14 = zero;
        pSub->m1C = 0;
    } else {
        pSub->m14 += lbl_804C2050;
    }

    s32 state = pSub->m04;
    pSub->m0C = pSub->m04;
    s32 frame = (s32)pSub->m14;

    switch (state) {
    case 0:
        if (frame == 0) {
            pSub->m34 = lbl_804C204C;
        }
        ((UnkSubVt*)pSub)->unk28(frame);
        return;
    case 1:
        if (pSub->m2C > 0) {
            pSub->m34 = (f32)frame / (f32)pSub->m2C;
        }
        if (((UnkSubVt*)pSub)->unk24(frame) != 0 ||
            (pSub->m2C >= 0 && pSub->m2C <= frame)) {
            pSub->m08 = 0;
        }
        return;
    }
}

/**
 * @brief Starts the state object on an entry with an explicit colour
 */
extern "C" void fn_801F4A34(UnkSub* pSub, s16 entry, s16 duration, const u8* pColor) {
    pSub->m08 = -1;
    pSub->m04 = -1;
    u8 r = pColor[0];
    u8 g = pColor[1];
    u8 b = pColor[2];
    u8 a = pColor[3];
    pSub->m24 = entry;
    pSub->m26 = -1;
    pSub->m2C = duration;
    pSub->m2E = r;
    pSub->m2F = g;
    pSub->m30 = b;
    pSub->m31 = a;
    pSub->m10 = -1;
    pSub->m0C = -1;
    pSub->m18 = 0.0f;
    pSub->m14 = 0.0f;
    pSub->m1C = 0;
    pSub->m08 = 1;
    pSub->m04 = 1;
}

/**
 * @brief Starts the state object on an entry
 */
extern "C" void fn_801F49F8(UnkSub* pSub, s16 entry, s8 player) {
    pSub->m24 = entry;
    pSub->m26 = player;
    pSub->m2C = -1;
    pSub->m10 = -1;
    pSub->m0C = -1;
    pSub->m18 = 0.0f;
    pSub->m14 = 0.0f;
    pSub->m1C = 0;
    pSub->m08 = 1;
    pSub->m04 = 1;
}

/**
 * @brief Initialises the state object
 */
extern "C" void fn_801F4984(UnkSub* pSub) {
    pSub->m10 = -1;
    pSub->m0C = -1;
    pSub->m18 = 0.0f;
    pSub->m14 = 0.0f;
    pSub->m1C = 0;
    pSub->m08 = 0;
    pSub->m04 = 0;
    pSub->m24 = -1;
    pSub->m26 = -1;
    pSub->m2C = 0;

    RPSportsWipeId id;

    id.mData[0] = lbl_804C2044;
    id.mData[1] = lbl_804C2045;
    id.mData[2] = lbl_804C2046;
    id.mData[3] = lbl_804C2047;
    *(RPSportsWipeId*)&pSub->m2E = id;
    pSub->m34 = 0.0f;
}

/**
 * @brief Copies a screen into the screen of the current entry
 */
extern "C" s32 fn_801F4944(Unk801F44C4* pObj) {
    pObj->mView.mpScreen->CopyFromAnother(
        *pObj->mpEntries[pObj->mView.m24].mpScreen);
    return 0;
}

/**
 * @brief Constructs the wipe replay object and its three models
 *
 * @param pObj Object
 * @param pEntries Entry table
 * @return Object
 */
extern "C" RPSportsWipeReplayObj* fn_801F44C4(RPSportsWipeReplayObj* pObj,
                                              RPSportsWipeEntry* pEntries) {
    RPGrpModel* pModel;
    RPGrpModelAnm* pAnm;
    RPGrpHandle handle;
    s32 i;

    pObj->mpEntries = pEntries;
    pObj->mpUnk20 = lbl_803C2D08;
    pObj->mUnk8 = -1;
    pObj->mUnk10 = -1;
    pObj->mUnkC = -1;
    pObj->mUnk4 = -1;
    pObj->mUnk18 = lbl_804C204C;
    pObj->mUnk14 = lbl_804C204C;
    pObj->mUnk1C = 0;
    pObj->mUnk24 = -1;
    pObj->mUnk26 = -1;
    pObj->mpVtbl = lbl_803C2C68;
    pObj->mUnk44 = 0;

    for (i = 0; i < 3; i++) {
        EGG::Archive* pArchive =
            i == 0 ? RPSysResourceManager::instance()->GetStaticCommonArchive()
                   : RPSysResourceManager::instance()->GetStaticLocalArchive();
        void* pFile = RPSysResourceManager::GetFileFromArchive(
            pArchive, lbl_803C29B0[i], NULL);

        handle = RPGrpModelResManager::GetCurrent()->CreateData(
            RPGrpModelResManager::Type_ResFile, pFile);
        pModel = RPGrpModel::Construct(handle, lbl_803C29B0[6 + i], 3, 0, 0);

        pObj->mppModels[i] = pModel;
        pModel->SetDrawScene(7);
        pAnm = pModel->GetModelAnm();

        // TODO(fork): the target calls a binding hook through a second vtable
        // at 0x68 of the animation object; its class is not identified yet.
        pAnm->CreateBuffer(RPGrpModelAnm::Anm_Chr, 1);
        pAnm->RegistFromResFile(RPGrpModelAnm::Anm_Chr, 0, handle,
                                lbl_803C29B0[3 + i]);
        pAnm->CreateBuffer(RPGrpModelAnm::Anm_Clr, 1);
        pAnm->RegistFromResFile(RPGrpModelAnm::Anm_Clr, 0, handle,
                                lbl_803C29B0[6 + i]);
        pAnm->CreateBuffer(RPGrpModelAnm::Anm_TexSrt, 1);
        pAnm->RegistFromResFile(RPGrpModelAnm::Anm_TexSrt, 0, handle,
                                lbl_803C29B0[6 + i]);
    }

    return pObj;
}

/**
 * @brief Draws the captured wipe texture over the screen it was taken from
 *
 * @param pObj Wipe object
 */
struct Unk801F469C : RPSportsWipeState {
    void* mpVtbl;                   // at 0x28
    s16 mUnk2C;                     // at 0x2C
    u8 mId[4];                      // at 0x2E (colour blended with the wipe)
    char unk32[0x34 - 0x32];         // at 0x32
    f32 mUnk34;                     // at 0x34 (blend of mId towards lbl_804C2090)
    RPGrpCaptureTexture* mpCapture; // at 0x38 (texture the draw pass shows)
    RPGrpScreen* mpScreen;          // at 0x3C (screen the texture was captured from)
};

// TODO(fork): 98.45% registers: the blend block's FPR map differs (retail keeps
// the magic double in f2, the channels in f3/f6/f7 and the blend in f8) and the
// entry-visibility check assigns its temporaries the other way round.
extern "C" void fn_801F469C(Unk801F469C* pObj) {
    if (pObj->mUnk4 == 0) {
        return;
    }

    bool visible = pObj->mUnk24 >= 0
                       ? pObj->mpEntries[pObj->mUnk24].mUnk8 == lbl_804BF615
                       : false;
    if (!visible) {
        return;
    }

    if (lbl_804BDC0C != 3) {
        return;
    }

    if (pObj->mUnk4 == 1 && (s32)pObj->mUnk14 == 0) {
        pObj->mpCapture->Capture(-1);
        return;
    }

    RPGrpTexture texture(pObj->mpCapture);

    GXLoadTexObj(&texture.GetTexObj(), GX_TEXMAP0);

    nw4r::math::VEC2 pos(-pObj->mpScreen->GetWidth() * lbl_804C2084,
                        -pObj->mpScreen->GetHeight() * lbl_804C2084);
    nw4r::math::VEC3 world;
    RPGrpView* pView =
        pObj->mUnk24 != -1 ? pObj->mpEntries[pObj->mUnk24].mpView : NULL;

    pView->GetScreenToWorld(&world, pos);

    nw4r::math::MTX34 mtx;

    PSMTXScale(mtx, (f32)pObj->mpScreen->GetWidth(),
               (f32)pObj->mpScreen->GetHeight(), 1.0f);
    PSMTXTransApply(mtx, mtx, world.x, world.y, world.z);

    EGG::DrawGX::BeginDrawScreen(false, true, true);

    f32 blend = pObj->mUnk34;
    f32 inv = 1.0f - blend;
    GXColor color;

    f32 r = pObj->mId[0];
    f32 g = pObj->mId[1];
    f32 b = pObj->mId[2];
    f32 alpha = 0.0f;

    color.r = lbl_804C2090 * inv + r * blend;
    color.g = lbl_804C2090 * inv + g * blend;
    color.b = lbl_804C2090 * inv + b * blend;
    color.a = lbl_804C2090 * inv + alpha * blend;

    EGG::DrawGX::DrawDL(EGG::DrawGX::DL_SCREEN_TEXTURE, mtx, color);
}

/**
 * @brief Builds the wipe objects of this layout screen
 *
 * @param pObj Object
 */
// TODO(fork): 75.57% big: the 0xB0-byte replay panel (mp54) is missing because
// its constructor is only declared inside RPSportsLytWipeReplay.cpp; the rest
// of the difference is register allocation.
extern "C" void fn_801F63CC(Unk801F44C4* pObj) {
    s16* pTable = lbl_80387E58;
    void* pFile = RPSysResourceManager::GetFileFromArchive(
        RPSysResourceManager::instance()->GetStaticCommonArchive(),
        lbl_80387EA0 + 0x602, NULL);
    RPGrpHandle handle = RPGrpModelResManager::GetCurrent()->CreateData(
        RPGrpModelResManager::Type_ResFile, pFile, 0);

    RPGrpLightManager* pLightMgr =
        (RPGrpLightManager*)fn_801ADE90(RPGrpModelManager::GetCurrent(), 7);

    pLightMgr->LoadScnLight(handle, lbl_80387EA0 + 0x617, lbl_804C204C, -1);

    Unk801F469C* pCapture = new Unk801F469C;

    pCapture->mpVtbl = lbl_803C2CF0;
    pCapture->mpEntries = (RPSportsWipeEntry*)pObj;
    pCapture->mpUnk20 = lbl_803C2D08;
    pCapture->mUnk8 = -1;
    pCapture->mUnk10 = -1;
    pCapture->mUnkC = -1;
    pCapture->mUnk4 = -1;
    pCapture->mUnk18 = lbl_804C204C;
    pCapture->mUnk14 = lbl_804C204C;
    pCapture->mUnk1C = 0;
    pCapture->mUnk24 = -1;
    pCapture->mUnk26 = -1;
    pCapture->mpVtbl = lbl_803C2C94;
    pCapture->mpScreen = new RPGrpScreen(RPGrpScreen::GetRootScreen());
    pCapture->mpCapture =
        new RPGrpCaptureTexture(pCapture->mpScreen, GX_TF_RGB565, 0);

    pObj->mp4C = (UnkSub*)pCapture;

    {
        RPSportsWipeReplayObj* pReplay =
            (RPSportsWipeReplayObj*)::operator new(0x48);

        if (pReplay != NULL) {
            fn_801F44C4(pReplay, (RPSportsWipeEntry*)pObj);
        }
        pObj->mp50 = (UnkSub*)pReplay;
    }

    // TODO(fork): if m00 is 0 or 3, mp54 = new WipeReplayObj((u8*)pObj)
    // (0xB0 bytes, constructor private to RPSportsLytWipeReplay.cpp).

    {
        s32 slot = pTable[pObj->mEntries[0].m00];

        while (slot <= pTable[pObj->mEntries[0].m00 + 6]) {
            UnkSub* pSub = (UnkSub*)::operator new(0x4C);
            if (pSub != NULL) {
                pSub = (UnkSub*)fn_801F2FB4(pSub, pObj, slot);
            }
            pObj->mp58[slot] = pSub;
            slot++;
        }
    }

    for (s32 i = 0; i <= 3; i++) {
        UnkSub* pSub = (UnkSub*)::operator new(0x4C);
        if (pSub != NULL) {
            pSub = (UnkSub*)fn_801F2FB4(pSub, pObj, i);
        }
        pObj->mp58[i] = pSub;
    }

    {
        s32 slot = pTable[pObj->mEntries[0].m00 + 0xC];

        while (slot <= pTable[pObj->mEntries[0].m00 + 0x12]) {
            UnkSub* pSub = (UnkSub*)::operator new(0x4C);
            if (pSub != NULL) {
                pSub = (UnkSub*)fn_801F27E8(pSub, pObj, slot);
            }
            pObj->mpA0[slot] = pSub;
            slot++;
        }
    }

    if (pObj->mEntries[0].m00 == 0) {
        UnkSub* pState = (UnkSub*)::operator new(0x30C);
        if (pState != NULL) {
            pState = (UnkSub*)fn_801F2430(pState, pObj);
        }
        pObj->mpA8 = pState;
    }
}
