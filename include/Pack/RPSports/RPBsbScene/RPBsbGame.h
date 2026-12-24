#ifndef RP_SPORTS_BSB_GAME_H
#define RP_SPORTS_BSB_GAME_H
#include <Pack/types_pack.h>

#include <Pack/RPAudio/RPSndAudioMgr.h>
#include <Pack/RPSports/RPBsbScene/RPBsbGuide.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_8026FED0.h>
#include <Pack/RPSports/RPBsbScene/RPBsb_80272A5C.h>
#include <Pack/RPUtility/RPUtlBaseSequence.h>

extern f32 lbl_804BE33C;

//! @addtogroup rp_bsb
//! @{

// Forward declarations
class MotionObj;
class RPBsbAreaHitOwner;
class RPBsbAreaHitTarget;
class RPBsbField;
class RPBsbFieldSoundActorObj;
class RPBsbGameTextLayout;
class RPBsbUmpire;
class Unk803C591C;
struct Unk80270A90State;

/**
 * @brief Judge of a hit: names the text shown for it (0x38 bytes)
 *
 * TODO(fork): placeholder names, taken from the destructors' addresses.
 */
class Unk80270D94 : public Unk803C17F8 {
public:
    Unk80270D94()
        : mUnk14(0), mTimer(0.0f), mpGame(NULL), mpTarget(NULL), mpField(NULL), mpState(NULL), mpLayout(NULL), mUnk34(3) {}

    virtual ~Unk80270D94(); // at 0x8
    virtual void reset();   // at 0x14
    virtual int calc();     // at 0x18

    u32 mUnk14;                    // at 0x14 (the step)
    f32 mTimer;                    // at 0x18
    RPBsbUmpire* mpGame;           // at 0x1C
    Unk803C591C* mpTarget;         // at 0x20
    RPBsbField* mpField;           // at 0x24
    Unk80270A90State* mpState;     // at 0x28
    s32 mUnk2C;                    // at 0x2C
    RPBsbGameTextLayout* mpLayout; // at 0x30
    s32 mUnk34;                    // at 0x34
};

/**
 * @brief Guide shown while the players practise (0x34 bytes)
 */
class Unk80270A0C : public Unk803C17F8 {
public:
    Unk80270A0C()
        : mpChannel(NULL), mUnk18(0), mUnk24(-1), mUnk28(0), mUnk2C(-1.0f) {
        mpChannel = new Unk803C76C8();
        mUnk1C = -1;
        mUnk20 = -1;
    }

    virtual ~Unk80270A0C(); // at 0x8
    virtual void create();  // at 0xC
    virtual void init();    // at 0x10
    virtual void reset();   // at 0x14
    virtual int calc();     // at 0x18
    virtual int draw();     // at 0x1C
    virtual void VF_0x24(); // at 0x24

    void start(s32 first, s32 second);

    //! Ends the guide early
    void skip() {
        if (mUnk18 != 6) {
            mUnk18 = 5;
            mpChannel->unkC450();

            if (mUnk28) {
                RPSndAudioMgr::instance()->stopWaveSound((int)lbl_804BE33C);
                mUnk28 = 0;
            }
        }
    }

    Unk803C76C8* mpChannel; // at 0x14
    s32 mUnk18;             // at 0x18 (the step)
    s32 mUnk1C;             // at 0x1C
    s32 mUnk20;             // at 0x20
    s32 mUnk24;             // at 0x24
    u8 mUnk28;              // at 0x28 (the voice is playing)
    f32 mUnk2C;             // at 0x2C
    f32 mUnk30;             // at 0x30
};

/**
 * @brief Base of the game modes of a baseball scene (0x144 bytes)
 *
 * TODO(fork): placeholder names, here and in the four modes below; no symbol
 * in the binary names the classes. The units that hold the other functions
 * still reach these objects through their own views (Unk8024F1FCGame,
 * Unk803C6148, RPBsbAreaHit, Unk803C6FF0).
 */
class RPBsbGame : public RPUtlBaseSequence {
public:
    RPBsbGame();

    virtual ~RPBsbGame();                   // at 0x8
    virtual void VF_0x18(RPBsbTimer* pArg); // at 0x18
    virtual void VF_0x1C();                 // at 0x1C
    virtual void VF_0x20();                 // at 0x20
    virtual s32 VF_0x24();                 // at 0x24
    virtual void VF_0x28();                 // at 0x28
    virtual void VF_0x2C();                 // at 0x2C
    virtual void VF_0x30(f32 value);        // at 0x30
    virtual void VF_0x34();                 // at 0x34
    virtual void VF_0x38();                 // at 0x38
    virtual void VF_0x3C();                 // at 0x3C
    virtual void VF_0x40();                 // at 0x40
    virtual void VF_0x44();                 // at 0x44
    virtual void VF_0x48();                 // at 0x48
    virtual s32 VF_0x4C() { return 0; } // at 0x4C
    virtual void VF_0x50() {} // at 0x50
    virtual void VF_0x54();                 // at 0x54 fn_802687F8
    virtual s32 VF_0x58() { return 0; } // at 0x58
    virtual void VF_0x5C();                 // at 0x5C
    virtual void VF_0x60();                 // at 0x60
    virtual void VF_0x64();                 // at 0x64
    virtual void VF_0x68();                 // at 0x68
    virtual void VF_0x6C();                 // at 0x6C
    virtual void VF_0x70();                 // at 0x70
    virtual void VF_0x74();                 // at 0x74
    virtual void VF_0x78();                 // at 0x78
    virtual void VF_0x7C();                 // at 0x7C
    virtual void VF_0x80();                 // at 0x80
    virtual void VF_0x84();                 // at 0x84
    virtual void VF_0x88();                 // at 0x88
    virtual void VF_0x8C(f32 value);        // at 0x8C
    virtual void VF_0x90(void* pArg);       // at 0x90

    //! Gets the pitcher the ball starts from
    Unk803C591C* GetTarget() const {
        return mpUnk120;
    }

public:
    RPUtlSequenceState<RPBsbGame> mState0; // at 0x2C
    RPUtlSequenceState<RPBsbGame> mState1; // at 0x4C
    RPUtlSequenceState<RPBsbGame> mState2; // at 0x6C
    RPUtlSequenceState<RPBsbGame> mState3; // at 0x8C
    RPUtlSequenceState<RPBsbGame> mState4; // at 0xAC
    RPUtlSequenceState<RPBsbGame> mState5; // at 0xCC
    Unk80270D94* mpUnkEC;                            // at 0xEC
    f32 mUnkF0;                            // at 0xF0
    f32 mUnkF4;                            // at 0xF4
    f32 mUnkF8;                            // at 0xF8
    s32 mUnkFC;                            // at 0xFC
    RPBsbTimer* mpUnk100;                        // at 0x100
    RPBsbGameTextLayout* mpUnk104;                        // at 0x104
    Unk8026F108* mpUnk108;                        // at 0x108
    Unk8026F108* mpUnk10C;                        // at 0x10C
    MotionObj* mpUnk110;                        // at 0x110
    MotionObj* mpUnk114;                        // at 0x114
    RPBsbUmpire* mpUnk118;                        // at 0x118
    RPBsbAreaHitTarget* mpUnk11C;                        // at 0x11C
    Unk803C591C* mpUnk120;                        // at 0x120
    Unk803C591C* mpUnk124;                        // at 0x124
    RPBsbField* mpUnk128;                        // at 0x128
    RPBsbAreaHitOwner* mpUnk12C[2];                     // at 0x12C
    RPBsbFieldSoundActorObj* mpUnk134;                        // at 0x134
    Unk80270A0C* mpUnk138;                        // at 0x138
    Unk803C64F8* mpUnk13C;                        // at 0x13C
    void* mpUnk140;                        // at 0x140
};

/**
 * @brief The full game (0x2C0 bytes)
 */
class RPBsbGameMatch : public RPBsbGame {
public:
    RPBsbGameMatch();

    virtual ~RPBsbGameMatch();              // at 0x8
    virtual void calcStart();               // at 0x14 fn_80250B74
    virtual void VF_0x18(RPBsbTimer* pArg); // at 0x18 fn_80252374
    virtual void VF_0x1C();                 // at 0x1C fn_80251BC8
    virtual void VF_0x20();                 // at 0x20 fn_802519F4
    virtual s32 VF_0x24();                 // at 0x24 fn_8025198C
    virtual void VF_0x28();                 // at 0x28 fn_802518A0
    virtual void VF_0x30(f32 value);        // at 0x30 fn_8024ECFC
    virtual void VF_0x3C();                 // at 0x3C fn_8024EC90
    virtual void VF_0x40();                 // at 0x40 fn_8024EC8C
    virtual void VF_0x44();                 // at 0x44 fn_8024EC88
    virtual void VF_0x48();                 // at 0x48 fn_802517D4
    virtual void VF_0x54();                 // at 0x54 fn_8024EEC4
    virtual void VF_0x6C();                 // at 0x6C fn_802507B8
    virtual void VF_0x70();                 // at 0x70 fn_802506FC
    virtual void VF_0x84();                 // at 0x84 fn_8024F5E8
    virtual void VF_0x88();                 // at 0x88 fn_8024F5E4
    virtual void VF_0x90(void* pArg);       // at 0x90 fn_8024EDD0
    virtual void VF_0x94();                 // at 0x94 fn_80250AD0
    virtual void VF_0x98();                 // at 0x98 fn_802507CC
    virtual void VF_0x9C();                 // at 0x9C fn_802500F4
    virtual void VF_0xA0();                 // at 0xA0 fn_8024FFA0
    virtual void VF_0xA4();                 // at 0xA4 fn_80250588
    virtual void VF_0xA8();                 // at 0xA8 fn_80250298
    virtual void VF_0xAC();                 // at 0xAC fn_8024FF90
    virtual void VF_0xB0();                 // at 0xB0 fn_8024FE60
    virtual void VF_0xB4();                 // at 0xB4 fn_8024FE48
    virtual void VF_0xB8();                 // at 0xB8 fn_8024F7C0
    virtual void VF_0xBC();                 // at 0xBC fn_8024F5F0
    virtual void VF_0xC0();                 // at 0xC0 fn_8024F5EC

public:
    RPUtlSequenceState<RPBsbGameMatch> mState6;  // at 0x144
    RPUtlSequenceState<RPBsbGameMatch> mState7;  // at 0x164
    RPUtlSequenceState<RPBsbGameMatch> mState8;  // at 0x184
    RPUtlSequenceState<RPBsbGameMatch> mState9;  // at 0x1A4
    RPUtlSequenceState<RPBsbGameMatch> mState10; // at 0x1C4
    RPUtlSequenceState<RPBsbGameMatch> mState11; // at 0x1E4
    RPUtlSequenceState<RPBsbGameMatch> mState12; // at 0x204
    s32 mUnk224;                                 // at 0x224
    s32 mUnk228;                                 // at 0x228
    s32 mUnk22C[9];                              // at 0x22C
    s32 mUnk250[3][3];                           // at 0x250
    u8 mUnk274;                                  // at 0x274
    void* mpUnk278;                              // at 0x278
    void* mpUnk27C;                              // at 0x27C
    void* mpUnk280;                              // at 0x280
    void* mpUnk284;                              // at 0x284
    void* mpUnk288;                              // at 0x288
    void* mpUnk28C;                              // at 0x28C
    void* mpUnk290;                              // at 0x290
    void* mpUnk294;                              // at 0x294
    void* mpUnk298[2];                           // at 0x298
    void* mpUnk2A0;                              // at 0x2A0
    void* mpUnk2A4;                              // at 0x2A4
    void* mpUnk2A8;                              // at 0x2A8
    void* mpUnk2AC;                              // at 0x2AC
    void* mpUnk2B0;                              // at 0x2B0
    void* mpUnk2B4;                              // at 0x2B4
    void* mpUnk2B8;                              // at 0x2B8
    void* mpUnk2BC;                              // at 0x2BC
};

/**
 * @brief Game mode 1 (0x238 bytes)
 */
class RPBsbGameShot : public RPBsbGame {
public:
    RPBsbGameShot();

    virtual ~RPBsbGameShot();               // at 0x8
    virtual void calcStart();               // at 0x14 fn_8026F830
    virtual void VF_0x18(RPBsbTimer* pArg); // at 0x18 fn_8026FBFC
    virtual void VF_0x1C();                 // at 0x1C fn_8026FB18
    virtual void VF_0x20();                 // at 0x20 fn_8026FA2C
    virtual s32 VF_0x24();                 // at 0x24 fn_8026F9CC
    virtual void VF_0x28();                 // at 0x28 fn_8026F95C
    virtual void VF_0x48();                 // at 0x48 fn_8026F8CC
    virtual s32 VF_0x4C();                 // at 0x4C fn_8026F8B0
    virtual void VF_0x50();                 // at 0x50 fn_8026F838
    virtual void VF_0x74();                 // at 0x74 fn_8026F6AC
    virtual void VF_0x78();                 // at 0x78 fn_8026F658
    virtual void VF_0x7C();                 // at 0x7C fn_8026EF30
    virtual void VF_0x80();                 // at 0x80 fn_8026EE48
    virtual void VF_0x94();                 // at 0x94 fn_8026F82C
    virtual void VF_0x98();                 // at 0x98 fn_8026F734
    virtual void VF_0x9C();                 // at 0x9C fn_8026F580
    virtual void VF_0xA0();                 // at 0xA0 fn_8026F528
    virtual void VF_0xA4();                 // at 0xA4 fn_8026F4A8
    virtual void VF_0xA8();                 // at 0xA8 fn_8026F3BC
    virtual void VF_0xAC();                 // at 0xAC fn_8026F38C
    virtual void VF_0xB0();                 // at 0xB0 fn_8026F2B4
    virtual void VF_0xB4();                 // at 0xB4 fn_8026F0B4
    virtual void VF_0xB8();                 // at 0xB8 fn_8026F03C
    virtual void VF_0xBC();                 // at 0xBC fn_8026EFE0
    virtual void VF_0xC0();                 // at 0xC0 fn_8026EF48

public:
    RPUtlSequenceState<RPBsbGameShot> mState6;  // at 0x144
    RPUtlSequenceState<RPBsbGameShot> mState7;  // at 0x164
    RPUtlSequenceState<RPBsbGameShot> mState8;  // at 0x184
    RPUtlSequenceState<RPBsbGameShot> mState9;  // at 0x1A4
    RPUtlSequenceState<RPBsbGameShot> mState10; // at 0x1C4
    RPUtlSequenceState<RPBsbGameShot> mState11; // at 0x1E4
    void* mpUnk204;                             // at 0x204
    void* mpUnk208;                             // at 0x208
    void* mpUnk20C;                             // at 0x20C
    void* mpUnk210;                             // at 0x210
    void* mpUnk214;                             // at 0x214
    s32 mUnk218;                                // at 0x218
    s32 mUnk21C;                                // at 0x21C
    s32 mUnk220;                                // at 0x220
    s32 mUnk224;                                // at 0x224
    s32 mUnk228;                                // at 0x228
    s32 mUnk22C;                                // at 0x22C
    f32 mUnk230;                                // at 0x230
    f32 mUnk234;                                // at 0x234
};

/**
 * @brief Game mode 2, the board of range targets (0x1E8 bytes)
 */
class RPBsbGameRangeBoard : public RPBsbGame {
public:
    RPBsbGameRangeBoard();

    virtual ~RPBsbGameRangeBoard();         // at 0x8
    virtual void calcStart();               // at 0x14 fn_80280D84
    virtual void VF_0x18(RPBsbTimer* pArg); // at 0x18 fn_802811A0
    virtual void VF_0x1C();                 // at 0x1C fn_802810E0
    virtual void VF_0x20();                 // at 0x20 fn_80281024
    virtual s32 VF_0x24();                 // at 0x24 fn_80280FC4
    virtual void VF_0x28();                 // at 0x28 fn_80280F34
    virtual void VF_0x34();                 // at 0x34 fn_80280F2C
    virtual void VF_0x3C();                 // at 0x3C fn_80280EE0
    virtual void VF_0x48();                 // at 0x48 fn_80280EA0
    virtual s32 VF_0x4C();                 // at 0x4C fn_80280DF4
    virtual void VF_0x50();                 // at 0x50 fn_80280D8C
    virtual void VF_0x74();                 // at 0x74 fn_80280D00
    virtual void VF_0x78();                 // at 0x78 fn_80280CAC
    virtual void VF_0x7C();                 // at 0x7C fn_802807E4
    virtual void VF_0x80();                 // at 0x80 fn_8028070C
    virtual void VF_0x8C(f32 value);        // at 0x8C fn_80280560
    virtual void VF_0x94();                 // at 0x94 fn_80280D80
    virtual void VF_0x98();                 // at 0x98 fn_80280D48
    virtual void VF_0x9C();                 // at 0x9C fn_80280BE8
    virtual void VF_0xA0();                 // at 0xA0 fn_80280B90
    virtual void VF_0xA4();                 // at 0xA4 fn_80280B6C
    virtual void VF_0xA8();                 // at 0xA8 fn_8028090C
    virtual void VF_0xAC();                 // at 0xAC fn_802808A0
    virtual void VF_0xB0();                 // at 0xB0 fn_802807FC

public:
    RPUtlSequenceState<RPBsbGameRangeBoard> mState6; // at 0x144
    RPUtlSequenceState<RPBsbGameRangeBoard> mState7; // at 0x164
    RPUtlSequenceState<RPBsbGameRangeBoard> mState8; // at 0x184
    RPUtlSequenceState<RPBsbGameRangeBoard> mState9; // at 0x1A4
    s32 mUnk1C4;                                     // at 0x1C4
    s32 mUnk1C8;                                     // at 0x1C8
    s32 mUnk1CC;                                     // at 0x1CC
    s32 mUnk1D0;                                     // at 0x1D0
    s32 mUnk1D4;                                     // at 0x1D4
    s32 mUnk1D8[2];                                  // at 0x1D8
    s32 mUnk1E0;                                     // at 0x1E0
    f32 mUnk1E4;                                     // at 0x1E4
};

/**
 * @brief Game mode 3, the areas to hit (0x290 bytes)
 */
class RPBsbGameAreaHit : public RPBsbGame {
public:
    RPBsbGameAreaHit();

    virtual ~RPBsbGameAreaHit();            // at 0x8
    virtual void calcStart();               // at 0x14 fn_80282990
    virtual void VF_0x18(RPBsbTimer* pArg); // at 0x18 fn_80282F08
    virtual void VF_0x1C();                 // at 0x1C fn_80282D6C
    virtual void VF_0x20();                 // at 0x20 fn_80282BC8
    virtual s32 VF_0x24();                 // at 0x24 fn_80282B2C
    virtual void VF_0x28();                 // at 0x28 fn_80282A8C
    virtual void VF_0x34();                 // at 0x34 fn_80282A84
    virtual void VF_0x38();                 // at 0x38 fn_80282A80
    virtual void VF_0x3C();                 // at 0x3C fn_80282A78
    virtual void VF_0x44();                 // at 0x44 fn_802817A0
    virtual void VF_0x48();                 // at 0x48 fn_80282A10
    virtual s32 VF_0x4C();                 // at 0x4C fn_80282A00
    virtual void VF_0x50();                 // at 0x50 fn_80282998
    virtual void VF_0x74();                 // at 0x74 fn_80282910
    virtual void VF_0x78();                 // at 0x78 fn_802828BC
    virtual void VF_0x7C();                 // at 0x7C fn_80282124
    virtual void VF_0x80();                 // at 0x80 fn_8028204C
    virtual void VF_0x94();                 // at 0x94 fn_8028298C
    virtual void VF_0x98();                 // at 0x98 fn_80282954
    virtual void VF_0x9C();                 // at 0x9C fn_80282894
    virtual void VF_0xA0();                 // at 0xA0 fn_80282704
    virtual void VF_0xA4();                 // at 0xA4 fn_8028269C
    virtual void VF_0xA8();                 // at 0xA8 fn_80282644
    virtual void VF_0xAC();                 // at 0xAC fn_802825F8
    virtual void VF_0xB0();                 // at 0xB0 fn_80282508
    virtual void VF_0xB4();                 // at 0xB4 fn_802824D0
    virtual void VF_0xB8();                 // at 0xB8 fn_80282398
    virtual void VF_0xBC();                 // at 0xBC fn_80282274
    virtual void VF_0xC0();                 // at 0xC0 fn_80282180

public:
    RPUtlSequenceState<RPBsbGameAreaHit> mState6;  // at 0x144
    RPUtlSequenceState<RPBsbGameAreaHit> mState7;  // at 0x164
    RPUtlSequenceState<RPBsbGameAreaHit> mState8;  // at 0x184
    RPUtlSequenceState<RPBsbGameAreaHit> mState9;  // at 0x1A4
    RPUtlSequenceState<RPBsbGameAreaHit> mState10; // at 0x1C4
    RPUtlSequenceState<RPBsbGameAreaHit> mState11; // at 0x1E4
    void* mpUnk204;                                // at 0x204
    void* mpUnk208;                                // at 0x208
    void* mpUnk20C;                                // at 0x20C
    void* mpUnk210;                                // at 0x210
    u8 mUnk214[0x248 - 0x214];                     // at 0x214
    f32 mUnk248[3];                                // at 0x248
    s32 mUnk254;                                   // at 0x254
    s32 mUnk258;               // at 0x258 (-1 until a player is picked)
    s32 mUnk25C;               // at 0x25C
    u8 mUnk260[0x270 - 0x260]; // at 0x260
    s32 mUnk270;               // at 0x270
    s32 mUnk274;               // at 0x274
    f32 mUnk278;               // at 0x278
    void* mpPanels[5];         // at 0x27C
};

//! @}

#endif
