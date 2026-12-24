#include <Pack/RPSports/RPBsbScene/RPBsbGame.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPBsbScene/RPBsbAreaHit.h>
#include <Pack/RPSports/RPBsbScene/RPBsbField.h>
#include <Pack/RPSports/RPBsbScene/RPBsbMotion.h>
#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoard.h>
#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoardData.h>
#include <Pack/RPSports/RPBsbScene/RPBsbSoundObj.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80265870.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026D800.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_802739E0.h>
#include <Pack/RPUtility/RPUtlVec3.h>

// Declarations of data defined in other units
extern "C" u8 lbl_804BF615;
extern "C" s32 lbl_804BDC0C;
extern "C" RPBsbInputMode* lbl_804BF708;
extern "C" void* lbl_804BF740;
extern RPBsbGameTextLayout* lbl_804BF818;

// Declarations of functions defined in other units
extern "C" s32 fn_801BFD0C(void* pObj);
extern "C" void fn_801BFD20(Unk803C17F8* pNode);
extern "C" void fn_801BFD48(Unk803C17F8* pNode, s32 key, Unk803C17F8* pAfter);
extern "C" void fn_801BEB00(f32 (*pMtx)[4], f32 x, f32 y, f32 z);
extern "C" void fn_801BEB18(f32 (*pMtx)[4]);
extern "C" f32 fn_801BEB1C(f32 range);
extern "C" u8* fn_801BEBC0();
extern "C" void fn_801C48F4(RPUtlBaseSequence* pObj, RPUtlSequenceStateBase* pState);
extern "C" BOOL fn_801C4914(RPUtlBaseSequence* pObj);
extern "C" s32 fn_801EE6A8(void* pScene);
extern "C" void fn_801F5014(void* pObj, u8 id, int handle, f32 volume, f32 pan, int flag);
extern "C" void fn_801F5634(void* pLayout, int arg1, int arg2, GXColor* pColor);
extern "C" u32 fn_801F7E70(void* p);
extern "C" u32 fn_801F7E8C(void* p);
extern "C" u32 fn_801F7EA8();
extern "C" f32 fn_801F8360(void* p, int idx);
extern "C" void fn_801F8890(void* p, int id);
extern "C" void fn_801F8E04(void* pObj);
extern "C" void fn_801F8E7C(void* pObj, void* pArg);
extern "C" void* fn_801F9390(void* pMgr, int idx);
extern "C" void* fn_801F93FC(void* pMgr);
extern "C" void* fn_801F9410(void* pMgr);
extern "C" s32 fn_801FBE84(void* p);
extern "C" void fn_801FBEB4(void* p);
extern "C" void fn_80253060(f32* pOut, void* pArg);
extern "C" void fn_8025307C(void* pObj);
extern "C" void fn_802531C8(RPBsbField* pArg, int arg);
extern "C" void fn_80253DBC(void* p, int flag);
extern "C" void fn_80254AD0(void* pOut, void* pData);
extern "C" s32 fn_80256B7C(s32 value, RPBsbFieldData2* pStatic, RPBsbField* pArg);
extern "C" s32 fn_80256EDC(s32 arg, RPBsbField* pField, f32 angle);
extern "C" s32 fn_802571A0(void* pBox, void* pPos);
extern "C" int fn_8025728C(void* pBox, Vec* pVec);
extern "C" int fn_8025733C(void* pBox, Vec* pVec);
extern "C" void fn_80257418(f32* pOut, void* pArg, int arg2);
extern "C" void fn_80257444(f32* pOut, void* pArg, int arg2);
extern "C" void fn_8025749C(nw4r::math::VEC3* pOut, void* pIn);
extern "C" void fn_8025889C(void* pObj);
extern "C" void fn_802589B8(RPBsbAreaHitTarget* pObj, void* pArg);
extern "C" void fn_802591CC(RPBsbAreaHitTarget* pObj, int arg1, int arg2);
extern "C" void fn_802591F4(RPBsbAreaHitTarget* pObj);
extern "C" void fn_8025E4CC(void* pObj, int arg1, f32 f1, f32 f2);
extern "C" void fn_80268754(void* pObj);
extern "C" void fn_80268954(void* pObj);
extern "C" RPBsbAreaHitTarget* fn_80269DF4(RPBsbAreaHitTarget* pObj);
extern "C" void fn_8026DFB0(void* pObj, RPBsbAreaHitTarget* pArg);
extern "C" void fn_8027383C(void* pObj, int id);
extern "C" s32 fn_80273E8C(RPBsbGameTextLayout* pObj, s32 arg);
extern "C" void fn_80273F24(RPBsbGameTextLayout* pObj, s32 arg, void* arg2);
extern "C" void fn_802752AC(void* pObj);
extern "C" void fn_80275810(void* pObj, void* pArg);
extern "C" void fn_80278AF4(void* pObj, s32 arg);
extern "C" Unk8026F108* fn_80278D34(Unk8026F108* pThis, void* pScreen, nw4r::math::VEC3* pPos, s32 index);
extern "C" void fn_8028D9E8(Unk803C76F0* pThis, s32 arg);
extern "C" void fn_8028DAC4(Unk803C76F0* pThis, s32 arg1, s32 arg2);

// Functions of this unit used before their definition
extern "C" s32 fn_80271D74(RPBsbGame* pObj);
extern "C" void fn_80271908(f32* pDst, void* pSrc);
extern "C" void fn_802718EC(RPBsbGame* pObj, RPBsbField* pArg);
extern "C" void fn_802713E0(RPBsbGame* pObj, RPBsbField* pArg, f32 value);
extern "C" void fn_80271294(RPBsbGame* pObj, RPBsbField* pArg, f32 value);
extern "C" void fn_80271228(RPBsbGame* pObj, RPBsbField* pArg, f32 value);

//! Tuning values of the game modes, in frames unless noted
f32 lbl_804BE308 = 40.0f;
f32 lbl_804BE30C = 80.0f;
f32 lbl_804BE310 = 150.0f;
f32 lbl_804BE314 = 25.0f;
f32 lbl_804BE318 = 25.0f;
f32 lbl_804BE31C = 8.0f;
f32 lbl_804BE320 = 8.75f;
f32 lbl_804BE324 = 7.4f;
f32 lbl_804BE328 = 200.0f;
f32 lbl_804BE32C = 40.0f;
s32 lbl_804BE330 = 20; // seconds one guide text stays
f32 lbl_804BE334 = 80.0f;
f32 lbl_804BE338 = 60.0f;
f32 lbl_804BE33C = 60.0f;

f32 lbl_804BF800;
f32 lbl_804BF804;
f32 lbl_804BF808;
f32 lbl_804BF80C;

//! Corner of the infield a ball has to pass
RPUtlVec3 lbl_804A7A24(80.0f, 0.0f, 80.0f);

/**
 * @brief Scene object with the pad object the opening waits for
 *
 * TODO(fork): placeholder; Unk804BF730 does not name the word at 0x74.
 */
struct Unk80272644Scene {
    char unk00[0x74]; // at 0x0
    void* mpUnk74;    // at 0x74
};

/**
 * @brief Tests whether the pad object of the scene is done
 */
static inline bool IsPadReady() {
    void* pPad = ((Unk80272644Scene*)lbl_804BF730)->mpUnk74;
    if (pPad != NULL && fn_801FBE84(pPad)) {
        return true;
    }
    return false;
}

/**
 * @brief Object at 0x28 of Unk80270D94
 *
 * TODO(fork): placeholder; only the word at 0x1C is known (it is tested
 * against 1).
 */
struct Unk80270A90State {
    char unk00[0x1C]; // at 0x0
    s32 mUnk1C;       // at 0x1C
};

/**
 * @brief Creates one of the two cameras
 */
static inline Unk8026F108* New80278D34(void* pScreen, nw4r::math::VEC3* pPos, s32 index) {
    Unk8026F108* pObj = (Unk8026F108*)::operator new(0x3B4);
    if (pObj != NULL) {
        pObj = fn_80278D34(pObj, pScreen, pPos, index);
    }
    return pObj;
}

/**
 * @brief Constructor
 */
RPBsbTimer::RPBsbTimer()
    : mpUnk00(NULL), mpUnk04(NULL), mUnk10(0), mUnk14(0), mValue(0.0f) {
    mpUnk0C = NULL;
    mpUnk08 = NULL;
}

/**
 * @brief Updates the timer of the object from the current input value
 */
extern "C" void fn_802731B4(RPBsbTimer* pObj) {
    if (lbl_804BF708 == NULL) {
        return;
    }
    switch (lbl_804BF708->mMode) {
    case 2: {
        void* p = fn_801F9390(lbl_804BF740, 0);
        f32 f30 = 0.0f;
        f32 f31 = fn_801F8360(p, 0);
        if (f31 > 0.0f && f31 < 1200.0f) {
            f30 = fn_801BEB1C(100.0f) - 50.0f;
        }
        f32 f = (f31 + f30) / 1200.0f;
        if (f > 1.0f) {
            f = 1.0f;
        } else if (f < 0.0f) {
            f = 0.0f;
        }
        pObj->mValue = f;
        break;
    }
    }
}

/**
 * @brief Constructor
 */
RPBsbGame::RPBsbGame()
    : mpUnkEC(NULL), mUnkF0(1.0f), mUnkF4(0.0f), mUnkF8(0.0f), mUnkFC(0), mpUnk100(NULL), mpUnk104(NULL), mpUnk118(NULL), mpUnk11C(NULL), mpUnk120(NULL), mpUnk124(NULL), mpUnk128(NULL), mpUnk134(NULL), mpUnk138(NULL), mpUnk13C(NULL), mpUnk140(NULL) {
    mpUnk12C[0] = NULL;
    mpUnk110 = NULL;
    mpUnk12C[1] = NULL;
    mpUnk114 = NULL;
    mpUnk108 = NULL;
    mpUnk10C = NULL;

    mState0.set(this, &RPBsbGame::VF_0x5C, &RPBsbGame::VF_0x60);
    mState1.set(this, &RPBsbGame::VF_0x64, &RPBsbGame::VF_0x68);
    mState2.set(this, &RPBsbGame::VF_0x6C, &RPBsbGame::VF_0x70);
    mState3.set(this, &RPBsbGame::VF_0x74, &RPBsbGame::VF_0x78);
    mState4.set(this, &RPBsbGame::VF_0x7C, &RPBsbGame::VF_0x80);
    mState5.set(this, &RPBsbGame::VF_0x84, &RPBsbGame::VF_0x88);
}

/**
 * @brief Destructor
 */
RPBsbGame::~RPBsbGame() {}

/**
 * @brief Builds the objects every game mode has
 *
 * @param pArg Setup of the scene
 */
void RPBsbGame::VF_0x18(RPBsbTimer* pArg) {
    mpUnk104 = lbl_804BF818;
    mpUnk100 = pArg;

    void* p0 = pArg->mpUnk00;
    MotionObj* p1 = (MotionObj*)pArg->mpUnk04;
    void* p2 = pArg->mpUnk08;
    void* p3 = pArg->mpUnk0C;

    mpUnk110 = p1;
    mpUnk114 = &p1[1];
    mpUnk134 = new RPBsbFieldSoundActorObj();

    nw4r::math::VEC3 pos;
    fn_8025749C(&pos, p0);

    mpUnk108 = New80278D34(p2, &pos, 0);
    mpUnk108->Unk40();
    mpUnk10C = New80278D34(p3, &pos, 1);
    mpUnk10C->Unk40();

    mpUnkEC = new Unk80270D94();
    mpUnk138 = new Unk80270A0C();
    mpUnk138->create();
    mpUnk13C = new Unk803C64F8();
    mpUnk13C->create();
}

/**
 * @brief Sets up the shared objects
 */
void RPBsbGame::VF_0x1C() {
    mpUnk108->Unk44();
    mpUnk10C->Unk44();
    mpUnk138->init();
    mpUnk13C->init();
}

/**
 * @brief Resets the shared objects and goes back to the first state
 */
void RPBsbGame::VF_0x20() {
    fn_801C4914(this);
    mUnkFC = 0;
    fn_80268954(mpUnk118);
    mpUnk108->Unk48();
    mpUnk10C->Unk48();

    for (s32 i = 0; i < 2; i++) {
        mpUnk12C[i]->unk0C();
    }

    mpUnk138->reset();
    mpUnk13C->reset();
    mpUnkEC->reset();
}

/**
 * @brief Unused
 */
s32 RPBsbGame::VF_0x24() {
    return 0;
}

/**
 * @brief Unused
 */
void RPBsbGame::VF_0x28() {}

/**
 * @brief Releases the shared objects
 */
void RPBsbGame::VF_0x48() {
    mpUnk108->Unk54();
    mpUnk10C->Unk54();
    mpUnk138->VF_0x24();
    mpUnk13C->VF_0x24();
}

/**
 * @brief Gets a tuning value nothing in this file sets
 */
extern "C" f32 fn_8027287C(void) {
    return lbl_804BF808;
}

/**
 * @brief Enters the opening state
 */
void RPBsbGame::VF_0x5C() {
    if (lbl_804BF708->mMode != 1) {
        mpUnk108->mpUnk274 = (Unk8026F120*)mpUnk120;
        fn_80278AF4(mpUnk108, 0xD);
    }

    mUnkFC = 0;
    mUnkF8 = 0.0f;
}

/**
 * @brief Runs the opening state
 */
void RPBsbGame::VF_0x60() {
    void* pLayout;
    s32 mode;
    f32 value;

    value = mUnkF0;
    mode = lbl_804BF708->mMode;
    pLayout = lbl_804BF730->mpUnk6C;

    mpUnk120->mpUnk54 = NULL;
    fn_8025E4CC(mpUnk120, 0, value, 0.0f);
    mpUnk11C->unk30(value);
    mUnkF8 += value;

    switch (mUnkFC) {
    case 0:
        if (mUnkF8 > lbl_804BE308) {
            fn_8027383C(mpUnk134, 0x4E);

            if (mode == 1) {
                fn_801C48F4(this, &mState2);
            } else {
                if (((Unk80272644Scene*)lbl_804BF730)->mpUnk74 != NULL) {
                    fn_801FBEB4(((Unk80272644Scene*)lbl_804BF730)->mpUnk74);
                }
                mUnkFC++;
            }
        }
        break;
    case 1:
        if (IsPadReady()) {
            GXColor color = (GXColor){255, 255, 255, 255};
            fn_801F5634(pLayout, 5, 1, &color);
            mUnkFC++;
        }
        break;
    case 2:
        fn_80278AF4(mpUnk108, 3);
        mpUnk120->mUnk124 = 0;

        if (fn_80271D74(this)) {
            fn_801C48F4(this, &mState1);
        } else {
            fn_801C48F4(this, &mState2);
        }
        break;
    }
}

/**
 * @brief Enters the practice state and starts the guide
 */
void RPBsbGame::VF_0x64() {
    mUnkF8 = 0.0f;
    mUnkFC = 0;
    fn_80278AF4(mpUnk108, 3);
    mpUnk12C[1]->mpField = mpUnk128;

    if (mpUnk100->mUnk10 == 0 && mpUnk100->mUnk14 == 0) {
        if (mpUnk120->mUnkF5) {
            mpUnk138->start(2, 3);
        } else {
            mpUnk138->start(0, 1);
        }
    } else if (mpUnk120->mUnkF5) {
        mpUnk138->start(2, -1);
    } else {
        mpUnk138->start(0, -1);
    }
}

/**
 * @brief Runs the practice state
 */
void RPBsbGame::VF_0x68() {
    RPBsbAreaHitOwner* pOwner = mpUnk12C[1];
    RPBsbField* pField = mpUnk128;
    void* pBound = mpUnk100->mpUnk00;
    nw4r::math::VEC3 pos;

    fn_80254AD0(&pos, pField->mpData);
    pOwner->mpField = pField;
    pOwner->unk14(mUnkF0);
    RPBsbGame::VF_0x8C(mUnkF0);

    switch (mUnkFC) {
    case 0:
        pOwner->unk24();
        mUnkFC++;
        break;
    case 1:
        if (((RPBsbRangeBoardObj130*)pOwner)->mUnk3C) {
            fn_802718EC(this, pField);
            mUnkF8 = 0.0f;
            mUnkFC++;
        } else if (mpUnk138->mUnk18 == 6) {
            mUnkFC = 3;
            mUnkF8 = 0.0f;
        }

        if (fn_801EE6A8(lbl_804BF730)) {
            mpUnk138->skip();
            mUnkFC = 4;
        }
        break;
    case 2:
        if (mpUnk138->mUnk18 == 6) {
            mUnkFC++;
            mUnkF8 = 0.0f;
        } else if (mUnkF8 > lbl_804BE328) {
            mUnkFC = 0;
        }

        if (fn_802571A0(pBound, &pos)) {
            fn_80253DBC(pField, 0);
        }

        if (fn_801EE6A8(lbl_804BF730)) {
            mpUnk138->skip();
            mUnkFC = 4;
        }
        break;
    case 3:
        if (mUnkF8 > lbl_804BE32C) {
            fn_801C48F4(this, &mState2);
        }
        break;
    case 4:
        if (mpUnk138->mUnk18 == 6) {
            mUnkFC = 3;
            mUnkF8 = 0.0f;
        }

        if (fn_802571A0(pBound, &pos)) {
            fn_80253DBC(pField, 0);
        }
        break;
    }

    mUnkF8 += mUnkF0;
}

/**
 * @brief Enters the start state
 */
void RPBsbGame::VF_0x6C() {
    mUnkFC = 0;
    mUnkF8 = 0.0f;
}

/**
 * @brief Runs the start state: names the game mode, then goes on
 */
void RPBsbGame::VF_0x70() {
    f32 value = mUnkF0;

    RPBsbGame::VF_0x8C(value);
    mUnkF8 += value;

    switch (mUnkFC) {
    case 0:
        if (mUnkF8 > lbl_804BE30C) {
            switch (mpUnk100->mUnk10) {
            case 1:
                fn_801F8890(lbl_804BF730->mpUnk70, 0x44);
                break;
            case 2:
                fn_801F8890(lbl_804BF730->mpUnk70, 0x45);
                break;
            case 3:
                fn_801F8890(lbl_804BF730->mpUnk70, 0x46);
                break;
            }
            mUnkF8 = 0.0f;
            mUnkFC++;
        }
        break;
    case 1:
        if (mUnkF8 > lbl_804BE310) {
            fn_801C48F4(this, &mState3);
        }
        break;
    }
}

/**
 * @brief Empty state function
 */
void RPBsbGame::VF_0x74() {}

/**
 * @brief Empty state function
 */
void RPBsbGame::VF_0x78() {}

/**
 * @brief Empty state function
 */
void RPBsbGame::VF_0x7C() {}

/**
 * @brief Empty state function
 */
void RPBsbGame::VF_0x80() {}

/**
 * @brief Empty state function
 */
void RPBsbGame::VF_0x84() {}

/**
 * @brief Empty state function
 */
void RPBsbGame::VF_0x88() {}

/**
 * @brief Tests whether the setup asks for two players
 */
extern "C" s32 fn_80271EE8(RPBsbGame* pObj) {
    return pObj->mpUnk100->mUnk14 == 0;
}

/**
 * @brief Tests whether every player is at skill level 0
 */
extern "C" u32 fn_801F7E8C(void* p);
extern "C" u32 fn_801F7E70(void* p);
extern "C" s32 fn_80271D74(RPBsbGame* pObj) {
    RPBsbInputMode* pGlobal = lbl_804BF708;
    void* pMgr = lbl_804BF740;
    void* p30 = fn_801F93FC(pMgr);
    void* p31 = fn_801F9410(pMgr);
    RPBsbTimer* p = pObj->mpUnk100;
    if (p->mUnk10 == 0) {
        if (p->mUnk14 == 0) {
            f32 a = fn_801F8360(fn_801F9390(pMgr, 0), 0);
            f32 b = fn_801F8360(fn_801F9390(pMgr, 1), 0);
            if (a <= 0.0f) {
                if (b <= 0.0f) {
                    return 1;
                }
            }
        } else if (fn_801F8360(fn_801F9390(pMgr, 0), 0) <= 0.0f) {
            return 1;
        }
    } else if (pGlobal->mMode != 1 && p30 == 0) {
        s32 sum = 0;
        for (s32 i = 0; i < (s32)p31; i++) {
            void* q = fn_801F9390(pMgr, i);
            u8 a = fn_801F7EA8();
            u8 b = fn_801F7E8C(q);
            u8 c = fn_801F7E70(q);
            sum = sum + b + (c + a);
        }
        if (sum == 0) {
            return 1;
        }
    }
    return 0;
}

/**
 * @brief Tests whether every player is at or below skill level 300
 */
extern "C" void* fn_801F9390(void* pMgr, int idx);
extern "C" f32 fn_801F8360(void* p, int idx);
extern "C" void* fn_801F93FC(void* pMgr);
extern "C" void* fn_801F9410(void* pMgr);
extern "C" u32 fn_801F7EA8();
extern "C" s32 fn_80271C58(RPBsbGame* pObj) {
    void* pMgr = lbl_804BF740;
    fn_801F93FC(pMgr);
    fn_801F9410(pMgr);
    RPBsbTimer* p = pObj->mpUnk100;
    if (p->mUnk10 == 0) {
        if (p->mUnk14 == 0) {
            f32 a = fn_801F8360(fn_801F9390(pMgr, 0), 0);
            f32 b = fn_801F8360(fn_801F9390(pMgr, 1), 0);
            if (a <= 300.0f) {
                if (b <= 300.0f) {
                    return 1;
                }
            }
        } else if (fn_801F8360(fn_801F9390(pMgr, 0), 0) <= 300.0f) {
            return 1;
        }
    } else if (p->mUnk10 == 1) {
        fn_801F9390(pMgr, -1);
        if ((s32)(u8)fn_801F7EA8() <= 5) {
            return 1;
        }
    }
    return 0;
}

/**
 * @brief Creates and wires the target at offset 0x11C
 *
 * @param pObj Object
 */
extern "C" void fn_80271B7C(RPBsbGame* pObj) {
    void* p = lbl_804BF730->mpUnk90;

    fn_801F8E04(p);
    void* q = fn_801BEBC0();
    fn_801F8E7C(p, q);

    RPBsbAreaHitTarget* r = (RPBsbAreaHitTarget*)::operator new(0x498);

    if (r != NULL) {
        r = fn_80269DF4(r);
    }

    pObj->mpUnk11C = r;
    pObj->mpUnk11C->mUnk38 = (u32)q;
    pObj->mpUnk11C->mUnk34 = 1;
    fn_802591CC(pObj->mpUnk11C, 1, -1);
    pObj->mpUnk11C->mUnk114 = 1;
    fn_802591F4(pObj->mpUnk11C);
    pObj->mpUnk11C->unk24();
    fn_802589B8(pObj->mpUnk11C, pObj->mpUnk12C[1]);
    fn_8026DFB0(pObj->mpUnk12C[1], pObj->mpUnk11C);
    pObj->mpUnk12C[0]->mpUnk10 = pObj->mpUnk11C;
}

/**
 * @brief Connects the shared objects before play
 */
extern "C" void fn_80271ADC(RPBsbGame* pObj) {
    fn_801BFD48(&pObj->mpUnk108->mNode, 0x4000, NULL);

    pObj->mpUnk108->mpUnk274 = (Unk8026F120*)pObj->mpUnk120;
    fn_80278AF4(pObj->mpUnk108, 3);

    fn_801BFD48(&pObj->mpUnk10C->mNode, 0x4000, NULL);
    fn_80268954(pObj->mpUnk118);

    RPBsbAreaHitBound* pBound = (RPBsbAreaHitBound*)pObj->mpUnk100->mpUnk00;
    pBound->mUnk5C = 1;

    pObj->mpUnkEC->mpGame = pObj->mpUnk118;
    pObj->mpUnkEC->mpLayout = pObj->mpUnk104;
    pObj->mpUnkEC->mUnk2C = (s32)pBound;
}

/**
 * @brief Calls the virtual function of every target and selects one
 *
 * @param pObj Object
 * @param index Target to select
 */
extern "C" void fn_80271A50(RPBsbGame* pObj, int index) {
    for (int i = 0; i < 4; i++) {
        pObj->mpUnk124[i].unk2C();
    }

    pObj->mpUnk120 = &pObj->mpUnk124[index];
    pObj->mpUnk120->mpUnk2B4 = pObj->mpUnk11C;
}

/**
 * @brief Activates the object when it is inside the view bounds
 *
 * @param arg0 Argument object
 * @param pObj Object
 * @param pArg Argument object
 * @param pArg2 Argument
 */
extern "C" void fn_80271994(void* arg0, void* pObj, u8* pArg, void* pArg2) {
    if (pObj != NULL && fn_801BFD0C(pObj) == 0) {
        f32 v0[3];
        f32 v1[3];

        void (*pFn)(f32*, void*) = fn_80271908;
        pFn(v0, arg0);
        fn_80254AD0(v1, *(void**)(pArg + 8));

        if (v1[0] < v0[0] && v1[2] < v0[2]) {
            f32 v2[3];

            fn_80253060(v2, *(void**)(pArg + 8));
            f32 mag = PSVECMag((const Vec*)v2);
            fn_80275810(pObj, pArg2);
            (void)mag;
        }
    }
}

/**
 * @brief Activates the specified object when it is idle and moving fast enough
 *
 * @param arg0 Unused
 * @param pObj Object to activate
 * @param pArg Field the object advances
 */
extern "C" void fn_8027192C(void*, void* pObj, RPBsbField* pArg) {
    if (pObj != NULL && fn_801BFD0C(pObj) == 0 &&
        pArg->mpData->mUnkB8 > 30.0f) {
        fn_802752AC(pObj);
    }
}

/**
 * @brief Copies a global vector to the specified destination
 */
extern "C" void fn_80271908(f32* pDst, void* pSrc) {
    (void)pSrc;
    pDst[0] = lbl_804A7A24.x;
    pDst[1] = lbl_804A7A24.y;
    pDst[2] = lbl_804A7A24.z;
}

/**
 * @brief Returns the constant used as the frame length limit
 */
extern "C" f32 fn_80271900() {
    return 0.125f;
}

/**
 * @brief Clears the object's speed and the field data's speed
 *
 * @param pObj Object
 * @param pArg Field the object advances
 */
extern "C" void fn_802718EC(RPBsbGame* pObj, RPBsbField* pArg) {
    f32 zero = 0.0f;
    pObj->mUnkF4 = zero;
    pArg->mpData->mUnkB8 = zero;
}

/**
 * @brief Adds the value to the object's speed and clamps it to the limit
 *
 * @param pObj Object
 * @param value Frame value
 */
extern "C" void fn_802718C8(RPBsbGame* pObj, f32 value) {
    static f32 sLimit = 100000.0f;

    f32 limit = sLimit;
    f32 n = pObj->mUnkF4;
    f32 next = n + value;

    pObj->mUnkF4 = next;

    if (next > limit) {
        pObj->mUnkF4 = 0.0f;
    }
}

/**
 * @brief Builds a matrix from the object's transform and stores it in the target
 *
 * @param pObj Object
 * @param pArg Target the matrix is stored in
 */
extern "C" void fn_802717CC(RPBsbGame* pObj, Unk803C591C* pArg) {
    static f32 sYaw = 2.3561945f;

    nw4r::math::MTX34 m;
    f32 v[3];

    fn_80257418(v, pObj->mpUnk100->mpUnk00, 1);
    fn_801BEB18(m.m);

    if (pArg->mUnkF5 != 0) {
        fn_801BEB00(m.m, 0.0f, NW4R_MATH_PI + sYaw, 0.0f);
    } else {
        fn_801BEB00(m.m, 0.0f, sYaw, 0.0f);
    }

    m.m[0][3] = v[0];
    m.m[1][3] = v[1];
    m.m[2][3] = v[2];

    f32* pOut = (f32*)&pArg->mMtx7C;
    pOut[0] = m.m[0][0];
    pOut[1] = m.m[0][1];
    pOut[2] = m.m[0][2];
    pOut[3] = m.m[0][3];
    pOut[4] = m.m[1][0];
    pOut[5] = m.m[1][1];
    pOut[6] = m.m[1][2];
    pOut[7] = m.m[1][3];
    pOut[8] = m.m[2][0];
    pOut[9] = m.m[2][1];
    pOut[10] = m.m[2][2];
    pOut[11] = m.m[2][3];
}

/**
 * @brief Builds a matrix from the object's transform and stores it
 *
 * @param pObj Object
 * @param pArg Target the matrix is stored in
 */
extern "C" void fn_8027169C(RPBsbGame* pObj, Unk803C591C* pArg) {
    static f32 sYaw = -0.7853982f;

    nw4r::math::MTX34 m;
    void* p = pObj->mpUnk100->mpUnk00;

    fn_801BEB18(m.m);

    if (pArg->mUnkF5 != 0) {
        fn_801BEB00(m.m, 0.0f, NW4R_MATH_PI + sYaw, 0.0f);

        f32 v[3];
        fn_80257444(v, p, 1);
        m.m[0][3] = v[0];
        m.m[1][3] = v[1];
        m.m[2][3] = v[2];
    } else {
        fn_801BEB00(m.m, 0.0f, sYaw, 0.0f);

        f32 v[3];
        fn_80257444(v, p, 0);
        m.m[0][3] = v[0];
        m.m[1][3] = v[1];
        m.m[2][3] = v[2];
    }

    f32* pOut = (f32*)&pArg->mMtx7C;
    pOut[0] = m.m[0][0];
    pOut[1] = m.m[0][1];
    pOut[2] = m.m[0][2];
    pOut[3] = m.m[0][3];
    pOut[4] = m.m[1][0];
    pOut[5] = m.m[1][1];
    pOut[6] = m.m[1][2];
    pOut[7] = m.m[1][3];
    pOut[8] = m.m[2][0];
    pOut[9] = m.m[2][1];
    pOut[10] = m.m[2][2];
    pOut[11] = m.m[2][3];
}

/**
 * @brief Updates the two widgets at offset 0x12C
 *
 * @param pObj Object
 * @param value Frame value
 */
extern "C" void fn_8027162C(RPBsbGame* pObj, f32 value) {
    for (int i = 0; i < 2; i++) {
        RPBsbAreaHitOwner* p = pObj->mpUnk12C[i];

        if (p != NULL) {
            p->unk10(value);
        }
    }
}

/**
 * @brief Updates the field, the pitcher and the umpire
 *
 * @param value Frame value
 */
void RPBsbGame::VF_0x8C(f32 value) {
    fn_80271228(this, mpUnk128, value);
    mpUnk11C->unk30(value);
    VF_0x90(mpUnk118->mpContext);
    fn_80268754(mpUnk118);
}

/**
 * @brief Forgets the target's field and advances the target
 *
 * @param pObj Object
 * @param value Frame value
 */
extern "C" void fn_80271564(RPBsbGame* pObj, f32 value) {
    pObj->mpUnk120->mpUnk54 = NULL;
    fn_8025E4CC(pObj->mpUnk120, 0, value, 0.0f);
}

/**
 * @brief Steps the field's animation, resets it on the last frame
 *
 * @param pObj Object
 * @param pArg Field the object advances
 * @param value Frame value
 */
extern "C" void fn_802713E0(RPBsbGame* pObj, RPBsbField* pArg, f32 value) {
    static s32 sStepNum = 20;

    RPBsbFieldData* p = pArg->GetData();
    Unk803C591C* p120 = pObj->GetTarget();
    s32 v = (s32)pObj->mpUnk100->mpUnk00;
    f32 step;
    f32 t;
    s32 count;

    static RPBsbFieldData2 sHit;

    count = sStepNum;
    t = 0.0f;
    p120->mpUnk54 = pArg;
    step = value / (f32)count;

    for (s32 i = 0; i < count; i++) {
        pArg->VF_18(step);
        fn_8025E4CC(p120, 0, step, t);
        if (p->mUnkAC != 0) {
            p->mUnkAB = 0;
            pObj->mUnkF4 = 0.0f;
            pArg->mpData->mUnkB8 = 0.0f;
            fn_802531C8(pArg, 1);
            break;
        }
        t += step;
    }

    if (fn_80256B7C(v, &sHit, pArg) != 0) {
        p->mUnkAA = 1;
        pArg->mpData2->mUnk0C = sHit.mUnk0C;
    }
}

/**
 * @brief Steps the field's animation and copies its state
 *
 * @param pObj Object
 * @param pArg Field the object advances
 * @param value Frame value
 */
extern "C" void fn_80271294(RPBsbGame* pObj, RPBsbField* pArg, f32 value) {
    static s32 sStepNum = 10;

    RPBsbFieldData* p = pArg->GetData();
    s32 v = (s32)pObj->mpUnk100->mpUnk00;
    f32 step;
    f32 t;
    s32 count;

    static RPBsbFieldData2 sHit;

    count = sStepNum;
    t = 0.0f;
    step = value / (f32)count;
    s32 flag = 0;

    for (s32 i = 0; i < count; i++) {
        pArg->VF_18(step);
        if (pArg->mUnk0D != 0 && fn_80256B7C(v, &sHit, pArg) != 0) {
            flag = 1;
            pArg->mpData2->mUnk0C = sHit.mUnk0C;
        }
        t += step;
    }

    if (flag != 0) {
        p->mUnkAA = 1;
    }
}

/**
 * @brief Updates the object when it is ready
 *
 * @param pObj Object
 * @param pArg Field the object advances
 * @param value Frame value
 */
extern "C" void fn_80271228(RPBsbGame* pObj, RPBsbField* pArg, f32 value) {
    if (pArg->mpData->mUnkAD == 0) {
        fn_802713E0(pObj, pArg, value);
    } else {
        fn_80271294(pObj, pArg, value);
        fn_8025E4CC(pObj->mpUnk120, 0, value, 0.0f);
    }
}

/**
 * @brief Fills the umpire's view of the objects in play
 */
void RPBsbGame::VF_0x90(void* pArg) {
    s32* pOut = (s32*)pArg;

    pOut[0] = (s32)mpUnk11C;
    pOut[1] = (s32)mpUnk120;
    pOut[2] = (s32)mpUnk128;
    pOut[8] = -1;
}

/**
 * @brief Sets the text of the specified object from the layout entry
 */
extern "C" int fn_80271178(Unk80265870Judge* pObj, RPBsbField* pField,
                           int visible) {
    Vec vec;
    RPBsbFieldData* pData = pField->mpData;

    fn_80254AD0(&vec, pData);

    Unk80265870Box* pBox = pObj->mpBoxes->mpBox;
    if (pBox != NULL) {
        if (pData->mUnkAB != 0 || visible != 0) {
            return fn_8025733C(pBox, &vec);
        }
        return fn_8025728C(pBox, &vec);
    }
    return 0;
}

/**
 * @brief Plays the sound of the specified id
 */
extern "C" void fn_80271170(RPBsbGame* pObj, int id) {
    fn_8027383C(pObj->mpUnk134, id);
}

/**
 * @brief Plays the sound of the specified state
 */
extern "C" void fn_80271124(RPBsbGame* pObj, int state) {
    switch (state) {
    case 1:
        fn_8027383C(pObj->mpUnk134, 0x55);
        break;
    case 2:
        fn_8027383C(pObj->mpUnk134, 0x5B);
        break;
    case 3:
        fn_8027383C(pObj->mpUnk134, 0x5C);
        break;
    }
}

/**
 * @brief Plays the sound of the specified result
 */
extern "C" void fn_802710CC(RPBsbGame* pObj, int result) {
    if (result == 0) {
        fn_8027383C(pObj->mpUnk134, 0x54);
        RPSndAudioMgr::instance()->startFanfare(0x4A);
    } else {
        fn_8027383C(pObj->mpUnk134, 0x5F);
        RPSndAudioMgr::instance()->startFanfare(0x4B);
    }
}

/**
 * @brief Starts the stream sound of the specified mode
 *
 * @param arg Mode
 */
extern "C" void fn_80271010(void*, int arg) {
    switch (arg) {
    case 0:
        RPSndAudioMgr::instance()->startStream(0x42);
        break;
    case 1:
        break;
    }
}

/**
 * @brief Starts a fanfare
 */
extern "C" bool fn_80271008(void* self, u32 id) {
    return RPSndAudioMgr::instance()->startFanfare(id);
}

/**
 * @brief Stops the current stream sound
 *
 * @param frames Fade out length
 */
extern "C" void fn_80270FE0(void*, int frames) {
    RPSndAudioMgr::instance()->stopStream(frames);
}

/**
 * @brief Starts a system sound effect, skipping BGM while fanfares are disabled
 */
extern "C" void fn_80270F58(void*, u32 id) {
    RPSndAudioMgr::instance()->startSystemSe(id);
}

/**
 * @brief Tests whether the specified point is below the threshold
 *
 * @param pVec Point read as a float height
 */
extern "C" int fn_80270F40(void*, Vec* pVec) {
    static f32 sBottom = -10.0f;

    return pVec->y < sBottom;
}

/**
 * @brief Starts a sound effect
 */
extern "C" void fn_80270F14() {
    void* pSe = lbl_804BF730->mpUnk6C;

    if (pSe == NULL) {
        return;
    }

    fn_801F5014(pSe, 4, 6, 0.0f, lbl_804BE314, 0);
}

/**
 * @brief Starts a sound effect
 */
extern "C" void fn_80270EE8() {
    void* pSe = lbl_804BF730->mpUnk6C;

    if (pSe == NULL) {
        return;
    }

    fn_801F5014(pSe, 4, 7, 0.0f, lbl_804BE318, 0);
}

/**
 * @brief Starts a sound effect
 */
extern "C" void fn_80270EBC() {
    void* pSe = lbl_804BF730->mpUnk6C;

    if (pSe == NULL) {
        return;
    }

    fn_801F5014(pSe, 4, 4, 0.0f, lbl_804BF800, 0);
}

/**
 * @brief Starts a sound effect
 */
extern "C" void fn_80270E90() {
    void* pSe = lbl_804BF730->mpUnk6C;

    if (pSe == NULL) {
        return;
    }

    fn_801F5014(pSe, 4, 5, 0.0f, lbl_804BF804, 0);
}

/**
 * @brief Starts the sound of the specified index
 */
extern "C" void fn_80270E1C(void* pObj, int id, int type, int flag) {
    (void)pObj;
    void* pSe = lbl_804BF730->mpUnk6C;

    if (pSe == NULL) {
        return;
    }

    switch (type) {
    case -1:
        fn_801F5014(pSe, id, 1, 0.0f, lbl_804BF80C, flag);
        break;
    case 0:
        fn_801F5014(pSe, id, 2, 0.0f, lbl_804BF80C, flag);
        break;
    case 1:
        fn_801F5014(pSe, id, 0, 0.0f, lbl_804BF80C, flag);
        break;
    }
}

/**
 * @brief Unused
 */
void RPBsbGame::VF_0x40() {}

/**
 * @brief Unused
 */
void RPBsbGame::VF_0x2C() {}

/**
 * @brief Unused
 */
void RPBsbGame::VF_0x30(f32) {}

/**
 * @brief Draws the pitcher when there is one
 */
void RPBsbGame::VF_0x34() {
    if (mpUnk11C != NULL) {
        fn_8025889C(mpUnk11C);
    }
}

/**
 * @brief Unused
 */
void RPBsbGame::VF_0x38() {}

/**
 * @brief Draws the ball
 */
void RPBsbGame::VF_0x3C() {
    fn_8025307C(mpUnk128);
}

/**
 * @brief Unused
 */
void RPBsbGame::VF_0x44() {}

/**
 * @brief Destructor
 */
Unk80270D94::~Unk80270D94() {}

/**
 * @brief Goes back to the waiting state
 */
void Unk80270D94::reset() {
    mUnk14 = 0;
    mTimer = 0.0f;
}

/**
 * @brief Steps the text-display state machine
 *
 * @return Always 0
 */
int Unk80270D94::calc() {
    f32 pos[3];
    f32 f1;
    u32 flags;
    s32 one;
    RPBsbFieldData* pData;

    flags = mpGame->mFlags;
    pData = mpField->mpData;
    fn_80254AD0(pos, pData);
    one = mpState->mUnk1C == 1;
    f1 = mpTarget->mUnk278;

    switch (mUnk14) {
    case 0: {
        mTimer = 0.0f;
        break;
    }
    case 1: {
        if (one) {
            break;
        }
        if (mpTarget->mUnk280 != 0) {
            if (f1 >= lbl_804BE31C) {
                static RPUtlVec3 sVec7A8C(4.5f, 0.0f, 4.5f);

                f32 f4 = pos[0] + pos[2];
                f32 f2 = -1.0f * sVec7A8C.x + f4;
                f32 f3 = -1.0f * sVec7A8C.z + f2;

                if (f3 > 0.0f) {
                    mUnk14 = 2;
                } else {
                    mUnk14 = 3;
                }
            } else if (pData->mUnkAC != 0) {
                mUnk14 = 3;
            }
        } else if (flags & 0x10000) {
            if (mpTarget->mUnk280 != 0) {
                mUnk34 = 5;
                mTimer = 0.0f;
                mUnk14 = 4;
            } else {
                mUnk14 = 5;
            }
        }
        break;
    }
    case 2: {
        if (pData->mUnkAD != 0) {
            if (f1 > lbl_804BE320) {
                if (fn_80256EDC(mUnk2C, mpField, 180.0f) == 0) {
                    mUnk34 = 4;
                    mTimer = 20.0f;
                    mUnk14 = 4;
                    break;
                }
            }
            mUnk14 = 5;
        } else if (flags & 0x10000) {
            mUnk34 = 3;
            mTimer = 0.0f;
            mUnk14 = 4;
        }
        break;
    }
    case 3: {
        if (pData->mUnkAD != 0) {
            if (f1 < lbl_804BE324) {
                if (fn_80256EDC(mUnk2C, mpField, 180.0f) == 0) {
                    mUnk34 = 6;
                    mTimer = 20.0f;
                    mUnk14 = 4;
                    break;
                }
            }
            mUnk14 = 5;
        } else if (flags & 0x10000) {
            mUnk34 = 5;
            mTimer = 0.0f;
            mUnk14 = 4;
        }
        break;
    }
    case 4: {
        if (mTimer < 0.0f) {
            fn_80273F24(mpLayout, mUnk34, NULL);
            mUnk14 = 5;
        }
        break;
    }
    case 5: {
        if (fn_80273E8C(mpLayout, mUnk34) == 0) {
            mUnk14 = 6;
        }
        break;
    }
    case 6: {
        break;
    }
    }

    mTimer = mTimer - 1.0f;
    return 0;
}

/**
 * @brief Starts the judging of a ball
 *
 * @param pObj Judge
 * @param pTarget Pitcher the ball comes from
 * @param pField Ball
 * @param pState State of the hit
 */
extern "C" void fn_80270A70(Unk80270D94* pObj, Unk803C591C* pTarget,
                            RPBsbField* pField, Unk80270A90State* pState) {
    pObj->mpTarget = pTarget;
    pObj->mpField = pField;
    pObj->mUnk14 = 1;
    pObj->mpState = pState;
    return fn_801BFD48(pObj, 0x4000, 0);
}

/**
 * @brief Ends the judging
 */
extern "C" void fn_80270A64(Unk80270D94* pObj) {
    pObj->mUnk14 = 0;
}

/**
 * @brief Destructor
 */
Unk80270A0C::~Unk80270A0C() {}

/**
 * @brief Forwards to the channel's 0x0C virtual
 */
void Unk80270A0C::create() {
    mpChannel->unk0C();
}

/**
 * @brief Forwards to the channel's 0x10 virtual
 */
void Unk80270A0C::init() {
    mpChannel->unk10();
}

/**
 * @brief Resets the state machine
 */
void Unk80270A0C::reset() {
    mpChannel->unk18();
    mUnk18 = 0;
}

/**
 * @brief Steps the game-text state machine
 *
 * @return Always 0
 */
int Unk80270A0C::calc() {
    mpChannel->unk20();
    mUnk2C += 1.0f;

    switch (mUnk18) {
    case 0: {
        if (mUnk1C < 0) {
            break;
        }

        s32 time = lbl_804BE330 * 60;
        mUnk24 = mUnk1C;
        switch (mUnk1C) {
        case 0:
            mpChannel->unkC790(0, time);
            break;
        case 1:
            mpChannel->unkC790(1, time);
            break;
        case 2:
            mpChannel->unkC790(2, time);
            break;
        case 3:
            mpChannel->unkC790(3, time);
            break;
        }
        mUnk18 = 1;
        break;
    }
    case 1: {
        if (mUnk2C > lbl_804BE334) {
            if (!mUnk28) {
                RPSndAudioMgr* pSnd = RPSndAudioMgr::instance();
                const char* pName = "Bgm_Tutorial";

                if (!pSnd->isFanfareDisabled() || pName[0] != 'B' ||
                    pName[1] != 'g' || pName[2] != 'm') {
                    ((RPSndAudioMgrVt*)pSnd)->V45(
                        (u8*)pSnd->getWaveSoundHandle(), pName);
                }
                mUnk28 = 1;
            }
            mUnk18 = 2;
        }
        break;
    }
    case 2: {
        if (mpChannel->mUnk28 == 0) {
            if (mUnk20 < 0) {
                fn_801BFD20(this);
                mUnk18 = 6;
            } else {
                mUnk18 = 3;
            }
        }
        break;
    }
    case 3: {
        if (mUnk20 < 0) {
            break;
        }

        s32 time = lbl_804BE330 * 60;
        mUnk24 = mUnk20;
        switch (mUnk20) {
        case 0:
            mpChannel->unkC790(0, time);
            break;
        case 1:
            mpChannel->unkC790(1, time);
            break;
        case 2:
            mpChannel->unkC790(2, time);
            break;
        case 3:
            mpChannel->unkC790(3, time);
            break;
        }
        mUnk18 = 4;
        break;
    }
    case 4: {
        if (mpChannel->mUnk28 == 0) {
            mUnk18 = 6;
            fn_801BFD20(this);
        }
        break;
    }
    case 5: {
        if (mpChannel->mUnk28 == 0) {
            mUnk18 = 6;
            fn_801BFD20(this);
        }
        break;
    }
    case 6: {
        break;
    }
    }

    if (mUnk28) {
        if (mUnk2C > mUnk30 - lbl_804BE338) {
            RPSndAudioMgr* pSnd = RPSndAudioMgr::instance();
            s32 arg = (s32)lbl_804BE33C;
            nw4r::snd::SoundHandle* pHandle = pSnd->getWaveSoundHandle();

            if (pHandle->IsAttachedSound()) {
                pHandle->Stop(arg);
            }
            mUnk28 = 0;
        }
    }

    return 0;
}

/**
 * @brief Steps the state machine of this object during a pause
 *
 * @return Always 0
 */
int Unk80270A0C::draw() {
    if (lbl_804A4830.mUnk14 == lbl_804BF615 && lbl_804BDC0C == 5 &&
        mpChannel != NULL) {
        mpChannel->unk1C();
    }

    return 0;
}

/**
 * @brief Passes the call at 0x24 to the object at 0x14 of this one
 */
void Unk80270A0C::VF_0x24() {
    mpChannel->unk24();
}

/**
 * @brief Destructor
 */
Unk803C64F8::~Unk803C64F8() {}

/**
 * @brief Passes the call at 0x0C to the object at 0x14 of this one
 */
void Unk803C64F8::create() {
    mpUnk14->unk0C();
}

/**
 * @brief Passes the call at 0x10 to the object at 0x14 of this one
 */
void Unk803C64F8::init() {
    mpUnk14->unk10();
}

/**
 * @brief Resets the state of this object
 */
void Unk803C64F8::reset() {
    mpUnk14->unk18();
    mMode = 0;
}

/**
 * @brief Steps the state machine of this object
 *
 * @return Always 0
 */
int Unk803C64F8::calc() {
    mpUnk14->unk20();

    switch (mMode) {
    case 0:
    case 2: {
        break;
    }
    case 1: {
        fn_8028DAC4(mpUnk14, 0, -1);
        mMode = 2;
        break;
    }
    case 3: {
        fn_8028D9E8(mpUnk14, 0);
        mMode = 4;
        break;
    }
    case 4: {
        if (mpUnk14->mUnk24 == 0) {
            mMode = 0;
            fn_801BFD20(this);
        }
        break;
    }
    }

    return 0;
}

/**
 * @brief Tells the object at 0x14 that the current mode's menu entry is active
 *
 *
 * @return Always 0
 */
int Unk803C64F8::draw() {
    if (lbl_804A4830.mUnk14 == lbl_804BF615 && lbl_804BDC0C == 5) {
        Unk803C76F0* pUnk14 = mpUnk14;

        if (pUnk14 != NULL) {
            pUnk14->unk1C();
        }
    }

    return 0;
}

/**
 * @brief Unused
 */
extern "C" void fn_80270410() {}

/**
 * @brief Tells the object at 0x14 to finish
 */
void Unk803C64F8::VF_0x24() {
    mpUnk14->unk24();
}

/**
 * @brief Registers the object in the global list and starts it
 *
 * @param pObj Object at the ball's 0x13C
 */
extern "C" void fn_802703B4(Unk803C64F8* pObj) {
    fn_801BFD48(pObj, 0x4000, NULL);

    if (pObj->mMode == 0) {
        pObj->mMode = 1;
    }
}

/**
 * @brief Advances the object to step 3 when it waits in step 2
 *
 * @param pObj Object at the ball's 0x13C
 */
extern "C" void fn_8027039C(Unk803C64F8* pObj) {
    if (pObj->mMode == 2) {
        pObj->mMode = 3;
    }
}

/**
 * @brief Starts the guide
 *
 * @param first Text shown first
 * @param second Text shown after it, or a negative number for none
 */
void Unk80270A0C::start(s32 first, s32 second) {
    fn_801BFD48(this, 0x4000, NULL);
    mUnk18 = 0;
    mUnk1C = first;
    mUnk20 = second;
    mUnk28 = 0;
    mUnk2C = 0.0f;

    if (second >= 0) {
        mUnk30 = 2.0f * (60.0f * (f32)lbl_804BE330);
    } else {
        mUnk30 = 60.0f * (f32)lbl_804BE330;
    }
}
