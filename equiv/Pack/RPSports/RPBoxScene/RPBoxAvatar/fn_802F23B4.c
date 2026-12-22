// Behaviour-equivalent C for fn_802F23B4 (unit Pack/RPSports/RPBoxScene/RPBoxAvatar).
//
// Sets up a camera of the boxing avatar - the same two blocks of defaults the
// inlined parts of fn_802F25F4 and fn_802F3CC0 write - and re-initialises the
// base camera between them.
//
// Retail keeps the f32 default in one register across both blocks, which MWCC
// spills with paired-single instructions that the harness' emulator cannot
// execute; reading lbl_804C5224 at each store instead is the same stores in the
// same order, without them.

typedef unsigned short u16;
typedef unsigned long u32;
typedef float f32;

struct Cam {
    f32 unk00[0x224 / 4];
    u16 mUnk224;                // at 0x224
    u16 mUnk226;                // at 0x226
    u16 mUnk228;                // at 0x228
    u16 mUnk22A;                // at 0x22A
    f32 mUnk22C;                // at 0x22C
    f32 mUnk230;                // at 0x230
    u32 mUnk234;                // at 0x234
    u32 unk238;                 // at 0x238
    u16 mUnk23C;                // at 0x23C
    u16 unk23E;                 // at 0x23E
    u32 mUnk240;                // at 0x240
    u32 mUnk244;                // at 0x244
    u32 mUnk248;                // at 0x248
    u32 mUnk24C;                // at 0x24C
    f32 mUnk250;                // at 0x250
    f32 mUnk254;                // at 0x254
    u32 mUnk258;                // at 0x258
};

extern f32 lbl_804C5224;
extern "C" void fn_802E958C(void* pObj);

extern "C" void fn_802F23B4(struct Cam* pObj) {
    pObj->mUnk22A = 0xFFFF;
    pObj->mUnk228 = 0xFFFF;
    pObj->mUnk230 = lbl_804C5224;
    pObj->mUnk22C = lbl_804C5224;
    pObj->mUnk234 = 0;
    pObj->mUnk226 = 0;
    pObj->mUnk224 = 0;
    pObj->mUnk23C = 0;

    fn_802E958C(pObj);

    pObj->mUnk24C = -1;
    pObj->mUnk248 = -1;
    pObj->mUnk254 = lbl_804C5224;
    pObj->mUnk250 = lbl_804C5224;
    pObj->mUnk258 = 0;
    pObj->mUnk244 = 0;
    pObj->mUnk240 = 0;
}
