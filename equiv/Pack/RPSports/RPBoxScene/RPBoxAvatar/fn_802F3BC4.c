// Behaviour-equivalent C for fn_802F3BC4 (unit Pack/RPSports/RPBoxScene/RPBoxAvatar).
//
// Advances the boxing avatar's camera state for one frame: counts up the
// camera's frame timer while its target frame is unchanged and snaps to the
// new view when the target changes, then updates the camera and drops the
// "needs update" flag.

typedef unsigned char u8;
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
    u8 unk100[0x174 - 0x100];
    void* mpVtbl;               // at 0x174
    u32 mUnk178;                // at 0x178
    u8 unk17C[0x218 - 0x17C];
    u8 mUnk218;                 // at 0x218
    u8 unk219[0x224 - 0x219];
    u16 mUnk224;                // at 0x224
    u16 mUnk226;                // at 0x226
    u16 mUnk228;                // at 0x228
    u16 mUnk22A;                // at 0x22A
    f32 mUnk22C;                // at 0x22C
    f32 mUnk230;                // at 0x230
    u32 mUnk234;                // at 0x234
    u8 unk238[0x23C - 0x238];
    u16 mUnk23C;                // at 0x23C
    u16 mUnk23E;                // at 0x23E
};

typedef void (*CamVtblSlot)(struct Cam* pCam, u32 arg);

extern f32 lbl_804C5224;
extern f32 lbl_804C5230;

extern "C" void fn_802E9494(struct Cam* pCam);

extern "C" void fn_802F3BC4(struct Cam* pCam) {
    pCam->mUnk230 = pCam->mUnk22C;
    if (pCam->mUnk226 != 0xFFFF) {
        if (pCam->mUnk226 != pCam->mUnk224) {
            pCam->mUnk228 = pCam->mUnk224;
            pCam->mUnk224 = pCam->mUnk226;
        }
        pCam->mUnk226 = 0xFFFF;
    }

    if (pCam->mUnk224 != pCam->mUnk228) {
        pCam->mUnk22A = pCam->mUnk228;
        pCam->mUnk230 = lbl_804C5224;
        pCam->mUnk22C = lbl_804C5224;
        pCam->mUnk234 = 0;
    } else {
        pCam->mUnk22C += lbl_804C5230;
    }

    pCam->mUnk228 = pCam->mUnk224;
    ((CamVtblSlot*)pCam->mpVtbl)[0x1C / 4](pCam, pCam->mUnk224);

    if (pCam->mUnk178 != 1 && (pCam->mUnk23E & 1) == 0 && pCam->mUnk218 == 0) {
        pCam->mUnk226 = 0;
    }

    fn_802E9494(pCam);

    pCam->mUnk23E &= ~1;
}
