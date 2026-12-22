#ifndef RP_GOL_802C16A4_H
#define RP_GOL_802C16A4_H
#include <Pack/types_pack.h>

//! Bit stream the scene update functions read: fn_802AB198 and fn_802AB230
//! (RPGol_802AAF88.cpp) keep the position at +0x4, the end at +0x8, a flag at
//! +0xC and the remaining count at +0x10.
//! fabricated: name and body; the fields are the ones those functions use.
struct RPGolBitStream {
    char unk00[0x4]; // at 0x0
    u32 mPos;        // at 0x4
    u32 mEnd;        // at 0x8
    u8 mFlag;        // at 0xC
    char unk0D[0x3]; // at 0xD
    s32 mCount;      // at 0x10
};

//! Facade the sports units read layout entries through (lbl_804BF740):
//! fn_801F9390 (RPSports_801F9150.cpp) passes the object at +0x4 and the
//! stored index at +0x8 to the entry lookup.
//! fabricated: name and body; the class itself is unnamed in the binary.
struct RPGolEntryHolder {
    char unk00[0x4]; // at 0x0
    void* mp4;       // at 0x4
    s32 m8;          // at 0x8
};

//! Object the camera manager updates through fn_802C441C: a pointer at +0x78
//! and a float at +0x7C.
//! fabricated: name and body; the class itself is unnamed in the binary.
struct RPGolCameraObj {
    char unk00[0x78]; // at 0x0
    void* m78;        // at 0x78
    f32 m7C;          // at 0x7C
};

#endif
