// Behaviour-equivalent C for fn_802F3B24 (unit Pack/RPSports/RPBoxScene/RPBoxAvatar).
//
// Resets the boxing avatar's camera state: the two timing blocks around the
// reset of the camera view (fn_802E958C), then the eye and target vectors.

typedef unsigned short u16;
typedef unsigned long u32;
typedef float f32;

struct Cam {
    f32 unk00[0xC0 / 4];
    f32 mUnkC0;                 // at 0xC0
    f32 mUnkC4;                 // at 0xC4
    f32 mUnkC8;                 // at 0xC8
    f32 mUnkCC;                 // at 0xCC
    f32 mUnkD0;                 // at 0xD0
    f32 mUnkD4;                 // at 0xD4
    f32 unkD8[0xF4 / 4 - 0xD8 / 4];
    f32 mUnkF4;                 // at 0xF4
    f32 mUnkF8;                 // at 0xF8
    f32 mUnkFC;                 // at 0xFC
    u8 unk100[0x224 - 0x100];
    u16 mUnk224;                // at 0x224
    u16 mUnk226;                // at 0x226
    u16 mUnk228;                // at 0x228
    u16 mUnk22A;                // at 0x22A
    f32 mUnk22C;                // at 0x22C
    f32 mUnk230;                // at 0x230
    u32 mUnk234;                // at 0x234
    u32 unk238;                 // at 0x238
    u16 mUnk23C;                // at 0x23C
};

extern f32 lbl_804C5224;
extern f32 lbl_804C5230;
extern f32 lbl_804C5234;
extern f32 lbl_804C5294;
extern f32 lbl_804C52B4;
extern f32 lbl_804C52B8;
extern f32 lbl_804C52BC;

extern "C" void fn_802E958C(void* pObj);

extern "C" void fn_802F3B24(struct Cam* pObj) {
    pObj->mUnk22A = 0xFFFF;
    pObj->mUnk228 = 0xFFFF;
    pObj->mUnk230 = lbl_804C5224;
    pObj->mUnk22C = lbl_804C5224;
    pObj->mUnk234 = 0;
    pObj->mUnk226 = 0;
    pObj->mUnk224 = 0;
    pObj->mUnk23C = 0;

    fn_802E958C(pObj);

    pObj->mUnkC0 = lbl_804C52B4;
    pObj->mUnkC4 = lbl_804C52B8;
    pObj->mUnkC8 = lbl_804C52BC;
    pObj->mUnkF4 = lbl_804C5224;
    pObj->mUnkF8 = lbl_804C5230;
    pObj->mUnkFC = lbl_804C5224;
    pObj->mUnkCC = lbl_804C5224;
    pObj->mUnkD0 = lbl_804C5294;
    pObj->mUnkD4 = lbl_804C5234;
}
