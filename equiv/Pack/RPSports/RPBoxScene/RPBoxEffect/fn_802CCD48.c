// Behaviour-equivalent tier: the box effect object's per-frame state machine. Each state (0-4) runs
// from the object's timer and moves to the next state; state 1 also fades a screen-effect colour and
// triggers sounds at fixed frames. Written from the disassembly, certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpView.h>

// Extern Data
extern "C" f32 lbl_804C4D78;
extern "C" f32 lbl_804C4D7C;
extern "C" f32 lbl_804C4D80;
extern "C" f32 lbl_804C4DB8;
extern "C" u8 lbl_804C4D60[2][4];
extern "C" u8 lbl_804C4D6B;
extern "C" u8 lbl_804C4D6C;
extern "C" u8 lbl_804C4D6D;
extern "C" u8 lbl_804C4D6E;
extern "C" u8 lbl_804C4DD4;
extern "C" u8 lbl_804C4DD5;
extern "C" u8 lbl_804C4DD6;
extern "C" u8 lbl_804C4DD7;

//! @brief Object updated by fn_802CCD48
struct Unk802CCD48 {
    s32 unk0;       // at 0x0
    u8 pad4[3];     // at 0x4
    u8 unk7;        // at 0x7
    u8 pad8[0x10];  // at 0x8
    u8 unk18;       // at 0x18
    u8 unk19;       // at 0x19
    u8 pad1A[2];    // at 0x1A
    f32 unk1C;      // at 0x1C
    u8 pad20[0x18]; // at 0x20
    s32 unk38;      // at 0x38
};

//! @brief Screen effect's colour members, laid out as RPGrpView::ScreenEffect has them
struct Unk802CCD48_ScreenEffect {
    GXColor mColorMultiply; // at 0x0
    GXColor mColorAdd;      // at 0x4
    GXColor mColorBlend;    // at 0x8
    f32 mBlurOffset;        // at 0xC
    u8 mBlurAlpha;          // at 0x10
};

//! @brief Overlay of RPGrpView: its screen effect, which the class keeps protected
struct Unk802CCD48_View {
    u8 pad00[0x18];                  // at 0x0
    Unk802CCD48_ScreenEffect* unk18; // at 0x18
};

//! @brief Draw-manager object whose words fn_802CCD48 reads through lbl_804BF958
struct Unk804BF958_A0 {
    u8 pad0[4]; // at 0x0
    u32 unk4;   // at 0x4
    u32 unk8;   // at 0x8
};

struct Unk804BF958_A4 {
    u8 pad00[0x70]; // at 0x0
    u32 unk70;      // at 0x70
};

struct Unk804BF958_9C {
    u8 pad00[0x434]; // at 0x0
    void* unk434;    // at 0x434
};

//! @brief Global object at 0x804BF958
struct Unk804BF958 {
    u8 pad00[0x6C];        // at 0x0
    void* unk6C;           // at 0x6C
    u8 pad70[0x2C];        // at 0x70
    Unk804BF958_9C* unk9C; // at 0x9C
    Unk804BF958_A0* unkA0; // at 0xA0
    Unk804BF958_A4* unkA4; // at 0xA4
};

extern Unk804BF958* lbl_804BF958;

// Extern Functions
struct Unk802CC160;
extern "C" void fn_802CC160(Unk802CC160* pObj);
extern "C" void fn_802E7F04(void* pObj, s32 value);
extern "C" void fn_802EBEC0(void* pObj, u32 value);
extern "C" void fn_802CBBF0(Unk802CCD48* pObj, u32 value);
extern "C" void fn_801F5014(void* pObj, u32 a, f32 b, f32 c, u8 d, u32 e);
extern "C" int fn_801F4FA8(void* pObj, u8 value);
extern "C" void fn_802EC938(void* pObj, u32 value);
extern "C" void fn_801EE840(void* pObj);
extern "C" void fn_801F5634(void* pObj, u32 a, u32 b, GXColor* pColor);

/**
 * @brief Advances the box effect object's state machine
 */
extern "C" void fn_802CCD48(Unk802CCD48* pObj) {
    s32 n = (s32)pObj->unk1C;

    switch (pObj->unk18) {
    case 0:
        if (n == 0) {
            void* p434 = lbl_804BF958->unk9C->unk434;
            if (pObj->unk38 == 3) {
                fn_802E7F04(p434, -1);
            } else {
                fn_802E7F04(p434, pObj->unk38 != 1);
            }

            if (pObj->unk7 != 8 || pObj->unk38 != 3) {
                fn_802EBEC0(lbl_804BF958->unkA0, 8);
            }

            lbl_804BF958->unkA4->unk70 = 2;
            fn_802CBBF0(pObj, 0);
        }
        pObj->unk19 = 1;
        break;

    case 1: {
        RPGrpView* pView = RPGrpRenderer::GetCurrent()->GetView(28);
        Unk802CCD48_ScreenEffect* pEffect = ((Unk802CCD48_View*)pView)->unk18;

        if (pEffect->mColorMultiply.r != 0xFF || pEffect->mColorMultiply.g != 0xFF || pEffect->mColorBlend.a != 0) {
            f32 t;
            if ((f32)n <= lbl_804C4D78) {
                t = lbl_804C4D78;
            } else if ((f32)n >= lbl_804C4DB8) {
                t = lbl_804C4D80;
            } else {
                t = ((f32)n - lbl_804C4D78) / lbl_804C4DB8;
            }

            if ((pObj->unk38 == 2 && pObj->unk0 != 1) || pObj->unk38 == 3) {
                u8 v = (u8)(s32)(lbl_804C4D7C * t);
                pEffect->mColorMultiply.r = v;
                pEffect->mColorMultiply.g = v;
                pEffect->mColorMultiply.b = v;
                pEffect->mColorMultiply.a = lbl_804C4D6B;
            } else {
                f32 f = lbl_804C4D80 - t;
                u8 v = (u8)(s32)(lbl_804C4D7C * f);
                pEffect->mColorBlend.r = lbl_804C4D6C;
                pEffect->mColorBlend.g = lbl_804C4D6D;
                pEffect->mColorBlend.b = lbl_804C4D6E;
                pEffect->mColorBlend.a = v;
            }
        }

        bool other = pObj->unk0 != 0 && pObj->unk0 != 7;
        if (n == 0x3C) {
            fn_801F5014(lbl_804BF958->unk6C, 2, lbl_804C4D78, lbl_804C4D78, lbl_804C4D60[other][pObj->unk38], 1);
        }
        if (n >= 0x3C) {
            if (fn_801F4FA8(lbl_804BF958->unk6C, lbl_804C4D60[other][pObj->unk38]) != 0) {
                pObj->unk19 = 2;
            }
        }
        if (n == 0x122) {
            fn_802EC938(lbl_804BF958->unkA4, 0);
        }
        break;
    }

    case 2:
        if (n == 0) {
            fn_802EBEC0(lbl_804BF958->unkA0, 9);
        } else if (lbl_804BF958->unkA0->unk8 == 0 || lbl_804BF958->unkA0->unk4 == 0) {
            pObj->unk19 = 3;
        }
        break;

    case 3:
        if (n >= 0x5A) {
            GXColor color = {lbl_804C4DD4, lbl_804C4DD5, lbl_804C4DD6, lbl_804C4DD7};
            fn_801F5634(lbl_804BF958->unk6C, 7, 0, &color);
            pObj->unk19 = 4;
        }
        break;

    case 4:
        if (n == 0) {
            fn_802CC160((Unk802CC160*)pObj);
            fn_802EBEC0(lbl_804BF958->unkA0, 0xA);
        }
        if (n == 0) {
            fn_801EE840(lbl_804BF958);
        }
        break;
    }
}
