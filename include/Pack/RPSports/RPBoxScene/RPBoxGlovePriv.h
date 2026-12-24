#ifndef RP_SPORTS_RP_BOX_SCENE_RPBOXGLOVE_PRIV_H
#define RP_SPORTS_RP_BOX_SCENE_RPBOXGLOVE_PRIV_H
#include <Pack/RPUtility/RPUtlState.h>
#include <Pack/RPSports/RPBoxScene/RPBoxCurve.h>
#include <egg/gfxe/eggScreen.h>
#include <types.h>
#include <nw4r/math.h>
#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPGraphics/RPGrpModel.h>
#include <Pack/RPGraphics/RPGrpModelAnm.h>
#include <Pack/RPGraphics/RPGrpDrawPathManager.h>
#include <Pack/RPGraphics/RPGrpDrawPathShadowTexture.h>
#include <Pack/RPGraphics/RPGrpDrawPathXluSnap.h>
#include <Pack/RPGraphics/RPGrpModelManager.h>
#include <Pack/RPGraphics/RPGrpModelRecord.h>
#include <Pack/RPGraphics/RPGrpModelResManager.h>
#include <Pack/RPKernel/RPSysKokeshiManager.h>
#include <Pack/RPGraphics/RPGrpRenderer.h>
#include <Pack/RPGraphics/RPGrpShadowTexture.h>
#include <Pack/RPGraphics/RPGrpView.h>
#include <Pack/RPSports/RPBoxScene/RPBoxGlove.h>
#include <Pack/RPSports/RPBoxScene/RPBoxLytLife.h>
#include <Pack/RPUtility/RPUtlDohMath.h>
#include <Pack/RPUtility/RPUtlRandom.h>
#include <Pack/RPKernel/RPSysEffectBase.h>
#include <Pack/RPKernel/RPSysEffectCreator.h>

//! Declarations that the glove, trail, pose and camera units share

extern void* lbl_804BF958;

//! Boxing scene, as far as the glove reads it
struct UnkBoxMode {
    s32 mUnk00;              // at 0x0
    u8 mUnk04;               // at 0x4
    u8 unk05[0x8 - 0x5];     // at 0x5
    f32 mUnk08;              // at 0x8
    u8 unk0C[0x38 - 0xC];    // at 0xC
    s32 mState;              // at 0x38
    u8 unk3C[0xD5 - 0x3C];   // at 0x3C
    u8 mUnkD5;               // at 0xD5
};

//! Screen state record: the camera of the replay scene
struct UnkBoxRecord : public Unk802E9604Cam {
    u8 unk220[0x224 - 0x220]; // at 0x220
    RPUtlState<u16> mState;   // at 0x224
    u16 mUnk23C;              // at 0x23C

    //! Asks for a state
    void RequestState(u16 state) {
        mState.mNextState = state;
        mUnk23C = 0;
    }

    //! Whether the camera just left this state
    bool IsDone(u16 state) const {
        return mState.mPrevState == state && mUnk23C == 0;
    }
};

//! Holder of the screen state record
struct UnkBoxInfo {
    u8 unk00[0x10];        // at 0x0
    UnkBoxRecord* mpRecord; // at 0x10
    UnkBoxRecord* mpUnk14;  // at 0x14
    UnkBoxRecord* mpCamera; // at 0x18
    UnkBoxRecord* mpCameras[2]; // at 0x1C
};

//! List of the boxers in the scene
struct UnkBoxMgr {
    u8 unk00[0x414];                // at 0x0
    UnkBoxer* mpPlayers[5];         // at 0x414
    UnkBoxInfo* mpInfo;             // at 0x428
    u8 unk42C[0x438 - 0x42C];       // at 0x42C
    void* mpUnk438;                 // at 0x438
};

//! Scene object
//! State of the current round, as the fight camera reads it
struct UnkBoxRound {
    u8 unk00[0x4];            // at 0x0
    s32 mState;               // at 0x4
    u8 unk08[0x14 - 0x8];     // at 0x8
    f32 mUnk14;               // at 0x14
    u8 unk18[0x24 - 0x18];    // at 0x18
    f32 mUnk24;               // at 0x24
    u8 unk28;                 // at 0x28
    u8 mUnk29;                // at 0x29
    u8 unk2A[0x33 - 0x2A];    // at 0x2A
    u8 mUnk33;                // at 0x33
    u8 unk34[0x38 - 0x34];    // at 0x34
    u8 mDownFlags;            // at 0x38
    u8 mHitFlags;             // at 0x39
    u8 unk3A[0x44 - 0x3A];    // at 0x3A
    u32 mUnk44;               // at 0x44
    //! Tells whether a boxer is down at the end of the round
    bool IsDown(u8 no) const {
        return mState == 7 && (mDownFlags & (1 << no));
    }

    //! Tells whether a boxer has been hit
    bool IsHit(u8 no) const {
        return (mHitFlags & (1 << no)) || IsDown(no);
    }
};

//! Replay record the scene keeps
struct UnkBoxReplay {
    u16 mFlags;               // at 0x0
    u16 mIndex;               // at 0x2
    u8 unk04[0x14 - 0x4];     // at 0x4
    f32 mFrame;               // at 0x14
    u8 unk18[0x1C - 0x18];    // at 0x18
    s32 mMode;                // at 0x1C
};
//! Value the fight camera fades with the length of the bout
struct UnkBoxFadeValue {
    u8 unk00[0x20]; // at 0x0
    f32 mUnk20;     // at 0x20
};

//! Holder of the value above
struct UnkBoxFade {
    u8 unk00[0x10];          // at 0x0
    UnkBoxFadeValue* mpUnk10; // at 0x10
};

class RPBoxMainGameObjA0;

struct UnkBoxScene {
    u8 unk00[0x34];          // at 0x0
    RPSysEffectCreator* mpEffectCreator; // at 0x34
    u8 unk38[0x9C - 0x38];   // at 0x38
    UnkBoxMgr* mpMgr;        // at 0x9C
    RPBoxMainGameObjA0* mpA0; // at 0xA0
    void* mpSound;           // at 0xA4
    u8 unkA8[0xAC - 0xA8];   // at 0xA8
    UnkBoxMode* mpMode;      // at 0xAC
    UnkBoxReplay* mpReplay;  // at 0xB0
    UnkBoxRound* mpRound;    // at 0xB4
    RPGrpView* mpViews[2];   // at 0xB8
    UnkBoxFade* mpFade;      // at 0xC0
    u8 unkC4[0xE0 - 0xC4];   // at 0xC4
    RPGrpScreen* mpScreens[3]; // at 0xE0
    u8 unkEC[0xFC - 0xEC];   // at 0xEC
    u32 mUnkFC;              // at 0xFC
};

//! Object the scene keeps at 0xA0
struct UnkBoxState {
    u8 unk00[0x8]; // at 0x0
    s32 mUnk08;    // at 0x8
};

//! Sound object the scene keeps at 0xA4
struct UnkBoxAudio {
    u8 unk00[0x6C]; // at 0x0
    void* mpUnk6C;  // at 0x6C
};
extern "C" f32 fn_80302A2C(void* pObj);
extern "C" void fn_802E9774(void* pObj, u8* pOut);

//! Gets one column of a matrix
static inline void GetColumn(const nw4r::math::MTX34& rMtx,
                             nw4r::math::VEC3* pColumn, int column) {
    if (pColumn != NULL) {
        pColumn->x = rMtx.m[0][column];
        pColumn->y = rMtx.m[1][column];
        pColumn->z = rMtx.m[2][column];
    }
}

extern f32 lbl_804BDC30;

// Extern Data

/**
 * @brief Gets how far a value is through a range, from 0 to 1
 */
inline f32 RangeRatio(f32 value, f32 min, f32 max) {
    if (value <= min) {
        return 0.0f;
    }

    if (value >= max) {
        return 1.0f;
    }

    return (value - min) / (max - min);
}
extern "C" void fn_802E4018(RPBoxGlove* pGlove, nw4r::math::MTX34* pMtx)
    __attribute__((never_inline));
extern "C" void fn_802E4140(const RPBoxGlove* pGlove, s32 index,
                            nw4r::math::MTX34* pMtx)
    __attribute__((never_inline));
extern "C" void fn_802E4270(const RPBoxGlove* pGlove, nw4r::math::MTX34* pMtx)
    __attribute__((never_inline));
extern "C" void fn_802E42C8(const RPBoxGlove* pGlove, nw4r::math::MTX34* pMtx)
    __attribute__((never_inline));
extern const u16 lbl_804C53D0;

extern "C" void fn_802E958C(Unk802E9604Cam* pObj);
extern "C" void fn_802E8CD4(void* pObj, u8 player, u32 type,
                            nw4r::math::VEC3* pOut);

#endif
