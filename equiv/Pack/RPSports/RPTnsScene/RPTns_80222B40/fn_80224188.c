// Behaviour-equivalent tier: advances the sound-frame track of the tennis trail
// object and copies its position; written from the disassembly, certified by
// equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelRecord.h>
#include <Pack/RPSports/RPTnsScene/RPTns_802356E4.h>
#include <Pack/RPSports/RPTnsScene/RPTns_80244D94.h>

//! Byte track at Unk80222B40+0x1F0, as this function calls it: a frame count,
//! one byte per frame and a vtable whose first entry is the destructor (MWCC
//! puts the vptr after the data).
//! TODO(fork): placeholder name; nothing in the binary names the class.
class Unk24C80 {
public:
    u16 mFrameNum; // at 0x0
    u8 pad02[2];   // at 0x2
    u8* mpFrames;  // at 0x4

    virtual ~Unk24C80();                         // at 0x8
    virtual void Copy(u8* pDst, const u8* pSrc); // at 0xC
    virtual void Interpolate(u8* pDst, const u8* pSrc0, const u8* pSrc1,
                             f32 t); // at 0x10
    virtual void Clear(u8* pDst);    // at 0x14
};

//! Sound subobject at Unk80244BF768+0x2C, as this function reads it
//! TODO(fork): RPTnsSndObject.h reads 0x8 as one s32; here its high half is the
//! frame
struct RPTnsSndSub {
    char unk00[0x8];         // at 0x0
    u16 mFrame;              // at 0x8
    u16 mUnk0A;              // at 0xA
    f32 mValue;              // at 0xC
    char unk10[0x14 - 0x10]; // at 0x10
    s32 mState;              // at 0x14
};

//! The trail object this function updates, with only the members it reaches
//! TODO(fork): placeholder name and layout; the unit RPTns_80222B40.cpp has the
//! full view.
struct Unk80222B40 {
    void* pVtable;              // at 0x0
    RPGrpModel* p04;            // at 0x4
    char unk08[0x1B0 - 0x8];    // at 0x8
    s32 f1B0;                   // at 0x1B0
    char unk1B4[0x1F0 - 0x1B4]; // at 0x1B4
    Unk24C80* p1F0;             // at 0x1F0
    union {
        u8 bits; // at 0x1F4
        struct {
            u8 high : 1; // at 0x1F4
            u8 low : 7;
        } flag1F4;
    };
    u8 pad1F5[3]; // at 0x1F5
    f32 f1F8;     // at 0x1F8
    f32 f1FC;     // at 0x1FC
    f32 f200;     // at 0x200
};

//! The object at child+0x8, seen from the vector it keeps at 0x3C
//! TODO(fork): placeholder; only that vector is known.
struct Unk24188Vec {
    char unk00[0x3C];        // at 0x0
    nw4r::math::VEC3 mVec3C; // at 0x3C
};

//! One entry of the array at Unk80244BF768+0x18 (RPTns_80244D94.h calls it a
//! player), with the pointer it keeps at 0x8
struct Unk24188Child {
    char unk00[0x8];      // at 0x0
    Unk24188Vec* mpUnk08; // at 0x8
};

extern Unk80244BF768* lbl_804BF768;

extern "C" s32 fn_80216D84(void* pObj);
extern "C" void fn_801BE348(void* pObj);

/**
 * @brief Advances the object's sound-frame track and copies its position
 *
 * @param pObj Object
 */
extern "C" void fn_80224188(Unk80222B40* pObj) {
    RPTnsSndSub* pSnd = lbl_804BF768->mpUnk2C;
    s32 state = pSnd->mState;
    u16 frame = pSnd->mFrame;
    f32 value = pSnd->mValue;

    switch (state) {
    case 0: {
        if (pObj->f1B0 != 0) {
            pObj->p04->mpRecord->SetIndex(frame);
        }

        pObj->flag1F4.high = pObj->f1B0;

        Unk24C80* pTrack = pObj->p1F0;
        pTrack->Copy(pTrack->mpFrames + frame, &pObj->bits);
        break;
    }
    case 1: {
        s32 idx = (s32)value;

        pObj->p04->mpRecord->SetFrame(value);

        Unk24C80* pTrack = pObj->p1F0;
        u16 next = idx + 1;
        if (next >= pTrack->mFrameNum) {
            next = 0;
        }

        f32 frac = value - (f32)idx;
        pTrack->Interpolate(&pObj->bits, pTrack->mpFrames + (u16)idx,
                            pTrack->mpFrames + next, frac);
        break;
    }
    case 2:
        pObj->flag1F4.high = pObj->f1B0;
        break;
    }

    fn_801BE348(pObj);

    if (pObj->flag1F4.high) {
        const nw4r::math::MTX34* pMtx =
            pObj->p04->GetScnObj()->GetMtxPtr(nw4r::g3d::ScnObj::MTX_LOCAL);
        pObj->f1F8 = pMtx->_03;
        pObj->f1FC = pMtx->_13;
        pObj->f200 = pMtx->_23;
    } else {
        s32 idx = fn_80216D84(lbl_804BF768->mpMgr->mpUnk1A0);
        // The header types the array's entries as players; this function
        // reaches the sound object's pointer at 0x8 through them.
        Unk24188Child* pChild =
            (Unk24188Child*)lbl_804BF768->mppPlayer[idx + 1];
        nw4r::math::VEC3 pos = pChild->mpUnk08->mVec3C;
        pObj->f1F8 = pos.x;
        pObj->f1FC = pos.y;
        pObj->f200 = pos.z;
    }
}
