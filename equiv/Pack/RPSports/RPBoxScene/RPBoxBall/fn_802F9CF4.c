// Behaviour-equivalent tier: constructor of the boxing object whose primary
// vtable is lbl_803C98D0; written from the disassembly, certified by
// equiv_test, not by bytes.
//
// It builds the primary base (its constructor is __ct__11Unk803C18A0Fv), then
// stores the primary vtable and its second table (0x28 into the data blob) at
// 0x1C, the four bytes at 0x34 from lbl_804C54C0, two 0x20-byte sub-objects at
// 0x38 and 0x58 (four words of -1, two floats of 0.0f, a null word and a
// vtable word at 0x54 / 0x74), and the four 0x110-byte entries at 0x20.
#include <Pack/types_pack.h>

#include <Pack/RPUtility/RPUtlDebugStub1Obj.h>

// Extern Data
extern u8 lbl_803C98D0[];
extern u8 lbl_803C9984[];
extern u8 lbl_803C9990[];
extern f32 lbl_804C5400;
extern u8 lbl_804C54C0[];

// A 0x20-byte sub-object of the boxing object
typedef struct RPBoxBallSub20 {
    u32 mUnk0;              // at 0x0
    s32 mUnk4;              // at 0x4
    s32 mUnk8;              // at 0x8
    s32 mUnkC;              // at 0xC
    f32 mUnk10;             // at 0x10
    f32 mUnk14;             // at 0x14
    u32 mUnk18;             // at 0x18
    u32 mUnk1C;             // at 0x1C
} RPBoxBallSub20;

// Object built by fn_802F9CF4 (the unit's own view)
typedef struct Unk802F9CF4 {
    u8* mpVtbl;             // at 0x0 (the primary base's vtable, lbl_803C98D0)
    char unk04[0x1C - 0x4]; // at 0x4
    u8* mpVtbl1C;           // at 0x1C (the vtable at lbl_803C98D0 + 0x28)
    void* mpEntries[4];     // at 0x20
    char unk30[0x34 - 0x30]; // at 0x30
    u8 mUnk34[4];           // at 0x34
    RPBoxBallSub20 mSub38;  // at 0x38
    RPBoxBallSub20 mSub58;  // at 0x58
} Unk802F9CF4;

// Extern Functions
extern "C" void __ct__11Unk803C18A0Fv(void* p);
extern "C" void* fn_802F8B78(void* p, void* pArg, u8 arg2);

/**
 * @brief Constructs the boxing object
 */
extern "C" void* fn_802F9CF4(Unk802F9CF4* pObj) {
    __ct__11Unk803C18A0Fv(pObj);

    u8* pVtbl = lbl_803C98D0;
    pObj->mpVtbl = pVtbl;
    pObj->mpVtbl1C = pVtbl + 0x28;

    pObj->mUnk34[0] = lbl_804C54C0[0];
    pObj->mUnk34[1] = lbl_804C54C0[1];
    pObj->mUnk34[2] = lbl_804C54C0[2];
    pObj->mUnk34[3] = lbl_804C54C0[3];

    pObj->mSub38.mUnk1C = (u32)lbl_803C9990;
    pObj->mSub38.mUnk4 = -1;
    pObj->mSub38.mUnkC = -1;
    pObj->mSub38.mUnk8 = -1;
    pObj->mSub38.mUnk0 = 0xFFFFFFFF;
    pObj->mSub38.mUnk14 = lbl_804C5400;
    pObj->mSub38.mUnk10 = lbl_804C5400;
    pObj->mSub38.mUnk18 = 0;

    pObj->mSub58.mUnk1C = (u32)lbl_803C9984;
    pObj->mSub58.mUnk4 = -1;
    pObj->mSub58.mUnkC = -1;
    pObj->mSub58.mUnk8 = -1;
    pObj->mSub58.mUnk0 = 0xFFFFFFFF;
    pObj->mSub58.mUnk14 = lbl_804C5400;
    pObj->mSub58.mUnk10 = lbl_804C5400;
    pObj->mSub58.mUnk18 = 0;

    for (int i = 0; i < 4; i++) {
        void* pEntry = ::operator new(0x110);
        if (pEntry != NULL) {
            pEntry = fn_802F8B78(pEntry, pObj, (u8)i);
        }
        pObj->mpEntries[i] = pEntry;
    }

    return pObj;
}
