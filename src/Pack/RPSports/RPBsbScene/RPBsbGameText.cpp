#include <Pack/RPUtility/RPUtlVec3.h>
#include <types.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPBsbScene/RPBsbGuide.h>
#include <Pack/RPSports/RPBsbScene/RPBsbRangeBoardData.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80265870.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80272A5C.h>
#include <Pack/RPUtility/RPUtlObject.h>

/**
 * @brief State machine driven by this unit
 */
struct Unk802706C8Obj {
    u8 pad_00[0x14];                  // at 0x0
    Unk803C76C8* mpChannel;           // at 0x14
    u32 mState;                       // at 0x18
    s32 mUnk1C;                       // at 0x1C
    s32 mUnk20;                       // at 0x20
    s32 mUnk24;                       // at 0x24
    // TODO(fork): the word at 0x28 is stored whole by fn_80270A70 and its
    // first byte is the sound flag fn_802706C8 tests; no one view yields both.
    union {
        u32 mUnk28;    // at 0x28
        u8 mUnk28Byte; // at 0x28
    };
    f32 mUnk2C;                       // at 0x2C
    f32 mUnk30;                       // at 0x30
};

/**
 * @brief View of the object initialized by fn_80270D80
 */
struct Unk80270D80Obj {
    u8 pad_00[0x14]; // at 0x0
    void* mp14;      // at 0x14
    f32 mUnk18;      // at 0x18
};

/**
 * @brief Larger object viewed by the tail helpers
 */
struct Unk80270DF0Obj {
    u8 pad_00[0x11C]; // at 0x0
    void* mp11C;      // at 0x11C
    u8 pad_120[0x8];  // at 0x120
    void* mp128;      // at 0x128
};

// Declarations of data defined in other units
extern const f32 lbl_804C3838;
extern const f32 lbl_804C3850;
extern const f32 lbl_804C3854;
extern const f32 lbl_804C3858;
extern const f32 lbl_804C385C;
extern const f32 lbl_804C3860;
extern const f32 lbl_804BE31C;
extern const f32 lbl_804BE320;
extern const f32 lbl_804BE324;
extern const f32 lbl_804BE334;
extern const f32 lbl_804BE338;
extern const f32 lbl_804BE33C;
extern s32 lbl_804BE330;
extern const u8 lbl_8038CEA0[];

// Declarations of functions defined in other units
extern "C" void fn_801BFD20(void* pObj);
extern "C" void fn_801BFD48(void* pObj, u32 mask, int value);
extern "C" void fn_8025307C(void* pObj);
extern "C" void fn_8025889C(void* pObj);

/**
 * @brief Object at 0x28 of Unk80270A90Obj
 *
 * TODO(fork): placeholder; only the word at 0x1C is known (it is tested
 * against 1).
 */
struct Unk80270A90State {
    char unk00[0x1C]; // at 0x0
    s32 mUnk1C;      // at 0x1C
};

/**
 * @brief Object whose state machine fn_80270A90 steps (the text display)
 *
 * TODO(fork): placeholder name; the members are the classes the words reach
 * where one is known.
 */
struct Unk80270A90Obj {
    u8 pad_00[0x14];               // at 0x0
    u32 mState;                    // at 0x14
    f32 mTimer;                    // at 0x18
    Unk80265870Obj* mpGame;        // at 0x1C
    Unk803C591C* mpTarget;         // at 0x20
    RPBsbField* mpField;           // at 0x24
    Unk80270A90State* mpState;     // at 0x28
    s32 mUnk2C;                    // at 0x2C
    RPBsbGameTextLayout* mpLayout; // at 0x30
    s32 mUnk34;                    // at 0x34
};

extern "C" void fn_80254AD0(f32* pOut, RPBsbFieldData* pData);
extern "C" s32 fn_80256EDC(s32 arg, RPBsbField* pField, f32 angle);
extern "C" s32 fn_80273E8C(RPBsbGameTextLayout* pObj, s32 arg);
extern "C" void fn_80273F24(RPBsbGameTextLayout* pObj, s32 arg, void* arg2);

/**
 * @brief Empty stub
 */
extern "C" void fn_80270E18() {}

/**
 * @brief Empty stub
 */
extern "C" void fn_80270E14() {}

/**
 * @brief Empty stub
 */
extern "C" void fn_80270E10() {}

/**
 * @brief Forwards the object at 0x11C when present
 */
extern "C" void fn_80270DFC(Unk80270DF0Obj* pObj) {
    if (pObj->mp11C != NULL) {
        fn_8025889C(pObj->mp11C);
    }
}

/**
 * @brief Empty stub
 */
extern "C" void fn_80270DF8() {}

/**
 * @brief Forwards the object at 0x128
 */
extern "C" void fn_80270DF0(Unk80270DF0Obj* pObj) {
    return fn_8025307C(pObj->mp128);
}

/**
 * @brief Empty stub
 */
extern "C" void fn_80270DEC() {}

/**
 * @brief Object of this unit that extends the node
 *
 * TODO(fork): placeholder name, taken from the destructor's address.
 */
class Unk80270D94 : public Unk803C17F8 {
public:
    virtual ~Unk80270D94(); // at 0x8
};

/**
 * @brief Destructor
 */
Unk80270D94::~Unk80270D94() {}

/**
 * @brief Resets the timer and clears the channel pointer
 */
extern "C" void fn_80270D80(Unk80270D80Obj* pObj) {
    pObj->mp14 = NULL;
    pObj->mUnk18 = lbl_804C3838;
}

/**
 * @brief Steps the text-display state machine
 *
 * @param pObj Object to step
 * @return Always 0
 */
extern "C" s32 fn_80270A90(Unk80270A90Obj* pObj) {
    f32 pos[3];
    f32 f1;
    u32 flags;
    s32 one;
    RPBsbFieldData* pData;

    flags = pObj->mpGame->mFlags;
    pData = pObj->mpField->mpData;
    fn_80254AD0(pos, pData);
    one = pObj->mpState->mUnk1C == 1;
    f1 = pObj->mpTarget->mUnk278;

    switch (pObj->mState) {
    case 0: {
        pObj->mTimer = 0.0f;
        break;
    }
    case 1: {
        if (one) {
            break;
        }
        if (pObj->mpTarget->mUnk280 != 0) {
            if (f1 >= lbl_804BE31C) {
                static RPUtlVec3 sVec7A8C(4.5f, 0.0f, 4.5f);

                f32 f4 = pos[0] + pos[2];
                f32 f2 = -1.0f * sVec7A8C.x + f4;
                f32 f3 = -1.0f * sVec7A8C.z + f2;

                if (f3 > 0.0f) {
                    pObj->mState = 2;
                } else {
                    pObj->mState = 3;
                }
            } else if (pData->mUnkAC != 0) {
                pObj->mState = 3;
            }
        } else if (flags & 0x10000) {
            if (pObj->mpTarget->mUnk280 != 0) {
                pObj->mUnk34 = 5;
                pObj->mTimer = 0.0f;
                pObj->mState = 4;
            } else {
                pObj->mState = 5;
            }
        }
        break;
    }
    case 2: {
        if (pData->mUnkAD != 0) {
            if (f1 > lbl_804BE320) {
                if (fn_80256EDC(pObj->mUnk2C, pObj->mpField, 180.0f) == 0) {
                    pObj->mUnk34 = 4;
                    pObj->mTimer = 20.0f;
                    pObj->mState = 4;
                    break;
                }
            }
            pObj->mState = 5;
        } else if (flags & 0x10000) {
            pObj->mUnk34 = 3;
            pObj->mTimer = 0.0f;
            pObj->mState = 4;
        }
        break;
    }
    case 3: {
        if (pData->mUnkAD != 0) {
            if (f1 < lbl_804BE324) {
                if (fn_80256EDC(pObj->mUnk2C, pObj->mpField, 180.0f) == 0) {
                    pObj->mUnk34 = 6;
                    pObj->mTimer = 20.0f;
                    pObj->mState = 4;
                    break;
                }
            }
            pObj->mState = 5;
        } else if (flags & 0x10000) {
            pObj->mUnk34 = 5;
            pObj->mTimer = 0.0f;
            pObj->mState = 4;
        }
        break;
    }
    case 4: {
        if (pObj->mTimer < 0.0f) {
            fn_80273F24(pObj->mpLayout, pObj->mUnk34, NULL);
            pObj->mState = 5;
        }
        break;
    }
    case 5: {
        if (fn_80273E8C(pObj->mpLayout, pObj->mUnk34) == 0) {
            pObj->mState = 6;
        }
        break;
    }
    case 6: {
        break;
    }
    }

    pObj->mTimer = pObj->mTimer - 1.0f;
    return 0;
}

/**
 * @brief Configures the state machine and enables a pad mask
 */
extern "C" void fn_80270A70(Unk802706C8Obj* pObj, s32 arg1, s32 arg2,
                            s32 arg3) {
    pObj->mUnk20 = arg1;
    pObj->mUnk24 = arg2;
    pObj->mpChannel = (Unk803C76C8*)1;
    pObj->mUnk28 = arg3;
    return fn_801BFD48(pObj, 0x4000, 0);
}

/**
 * @brief Clears the channel pointer
 */
extern "C" void fn_80270A64(Unk802706C8Obj* pObj) {
    pObj->mpChannel = NULL;
}

/**
 * @brief Object of this unit that extends the node
 *
 * TODO(fork): placeholder name, taken from the destructor's address.
 */
class Unk80270A0C : public Unk803C17F8 {
public:
    virtual ~Unk80270A0C(); // at 0x8
};

/**
 * @brief Destructor
 */
Unk80270A0C::~Unk80270A0C() {}

/**
 * @brief Forwards to the channel's 0x0C virtual
 */
extern "C" void fn_802709F8(Unk802706C8Obj* pObj) {
    pObj->mpChannel->unk0C();
}

/**
 * @brief Forwards to the channel's 0x10 virtual
 */
extern "C" void fn_802709E4(Unk802706C8Obj* pObj) {
    pObj->mpChannel->unk10();
}

/**
 * @brief Resets the state machine
 */
extern "C" void fn_802709A0(Unk802706C8Obj* pObj) {
    pObj->mpChannel->unk18();
    pObj->mState = 0;
}

/**
 * @brief Steps the game-text state machine
 *
 * @param pObj Object to step
 * @return Always 0
 */
extern "C" s32 fn_802706C8(Unk802706C8Obj* pObj) {
    f32 f;

    pObj->mpChannel->unk20();
    f = pObj->mUnk2C + lbl_804C3850;
    pObj->mUnk2C = f;

    switch (pObj->mState) {
    case 0: {
        if (pObj->mUnk1C < 0) {
            break;
        }

        s32 time = lbl_804BE330 * 60;
        pObj->mUnk24 = pObj->mUnk1C;
        switch (pObj->mUnk1C) {
        case 0:
            pObj->mpChannel->unkC790(0, time);
            break;
        case 1:
            pObj->mpChannel->unkC790(1, time);
            break;
        case 2:
            pObj->mpChannel->unkC790(2, time);
            break;
        case 3:
            pObj->mpChannel->unkC790(3, time);
            break;
        }
        pObj->mState = 1;
        break;
    }
    case 1: {
        if (f > lbl_804BE334) {
            if (!pObj->mUnk28Byte) {
                RPSndAudioMgr* pSnd = RPSndAudioMgr::instance();
                const char* pName = (const char*)lbl_8038CEA0;

                if (!pSnd->isFanfareDisabled() || pName[0] != 'B' ||
                    pName[1] != 'g' || pName[2] != 'm') {
                    ((RPSndAudioMgrVt*)pSnd)->V45(
                        (u8*)pSnd->getWaveSoundHandle(), pName);
                }
                pObj->mUnk28Byte = 1;
            }
            pObj->mState = 2;
        }
        break;
    }
    case 2: {
        if (pObj->mpChannel->mUnk28 == 0) {
            if (pObj->mUnk20 < 0) {
                fn_801BFD20(pObj);
                pObj->mState = 6;
            } else {
                pObj->mState = 3;
            }
        }
        break;
    }
    case 3: {
        if (pObj->mUnk20 < 0) {
            break;
        }

        s32 time = lbl_804BE330 * 60;
        pObj->mUnk24 = pObj->mUnk20;
        switch (pObj->mUnk20) {
        case 0:
            pObj->mpChannel->unkC790(0, time);
            break;
        case 1:
            pObj->mpChannel->unkC790(1, time);
            break;
        case 2:
            pObj->mpChannel->unkC790(2, time);
            break;
        case 3:
            pObj->mpChannel->unkC790(3, time);
            break;
        }
        pObj->mState = 4;
        break;
    }
    case 4: {
        if (pObj->mpChannel->mUnk28 == 0) {
            pObj->mState = 6;
            fn_801BFD20(pObj);
        }
        break;
    }
    case 5: {
        if (pObj->mpChannel->mUnk28 == 0) {
            pObj->mState = 6;
            fn_801BFD20(pObj);
        }
        break;
    }
    case 6: {
        break;
    }
    }

    if (pObj->mUnk28Byte) {
        if (pObj->mUnk2C > pObj->mUnk30 - lbl_804BE338) {
            RPSndAudioMgr* pSnd = RPSndAudioMgr::instance();
            s32 arg = (s32)lbl_804BE33C;
            nw4r::snd::SoundHandle* pHandle = pSnd->getWaveSoundHandle();

            if (pHandle->IsAttachedSound()) {
                pHandle->Stop(arg);
            }
            pObj->mUnk28Byte = 0;
        }
    }

    return 0;
}
