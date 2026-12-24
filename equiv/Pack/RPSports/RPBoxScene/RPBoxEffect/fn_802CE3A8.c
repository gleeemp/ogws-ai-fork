// Behaviour-equivalent tier: the boxing effect object's per-frame update. It is a three-state
// machine driven by the object's own timer: state 0 queues the round's sound messages (or counts
// the sound index out), state 1 moves on after 0x50 frames, and state 2 fires the phase's effects
// at fixed frames and ends the effect at 0x78. Written from the disassembly; certified by
// equiv_test, not by bytes.
#include <Pack/types_pack.h>
#include <Pack/RPSports/RPBoxScene/RPBox_802CB9F4.h>

// Extern Data
extern "C" const f32 lbl_804C4D78;

//! @brief Boxing HUD singleton the message functions dispatch to
extern void* lbl_804BF990;

//! @brief Player record of the scene: a flag halfword and the sound object it plays
struct Unk804BF958_Player {
    u8 pad00[0x1E]; // at 0x0
    u16 unk1E;      // at 0x1E
    u8 pad20[0x94]; // at 0x20
    void* unkB4;    // at 0xB4
};

//! @brief Sub-object at 0x9C of the scene: its two player records
struct Unk804BF958_9C {
    u8 pad00[0x414];            // at 0x0
    Unk804BF958_Player* unk414; // at 0x414
    Unk804BF958_Player* unk418; // at 0x418
};

//! @brief Boxing scene at lbl_804BF958, as far as this update reads it
struct Unk804BF958 {
    u8 pad00[0x6C];        // at 0x0
    void* unk6C;           // at 0x6C
    u8 pad70[0x2C];        // at 0x70
    Unk804BF958_9C* unk9C; // at 0x9C
    u8 padA0[0x4];         // at 0xA0
    void* unkA4;           // at 0xA4
};

extern Unk804BF958* lbl_804BF958;

/**
 * @brief The effect object this update runs
 *
 * The unit's RPBoxMainGame.h sees the same object as RPBoxMainGameObjAC; the
 * layout is kept here because that class declares virtual functions, which
 * would move its members behind a vptr.
 */
struct Unk802CE3A8 {
    u32 m0;         // at 0x0
    u8 pad4[1];     // at 0x4
    u8 m5;          // at 0x5
    u8 pad6[0x12];  // at 0x6
    u8 m18;         // at 0x18 (current state)
    u8 m19;         // at 0x19 (state requested for the next update)
    u8 pad1A[2];    // at 0x1A
    f32 m1C;        // at 0x1C (frames in the current state)
    u8 pad20[4];    // at 0x20
    s32 m24;        // at 0x24 (sound index)
};

// Extern Functions
extern "C" void fn_80306A48(Unk80306A48* pMsg);
extern "C" void fn_80306FB4(void* pObj, void* pMsg);
extern "C" s32 fn_80306F98(void* pObj);
extern "C" int fn_802F5AB0(void* pObj);
extern "C" int fn_801EE52C(void* pObj, s8 value);
extern "C" void fn_802EC8E8(void* pObj, u32 value);
extern "C" void fn_802EC938(void* pObj, u32 value);
extern "C" void fn_802ECF7C(void* pObj, u32 value);
extern "C" void fn_802ED010(void* pObj, u32 a, u32 b);
extern "C" void fn_801F5014(void* pObj, u32 a, f32 b, f32 c, u8 d, u32 e);

//! @brief Whether the sound played by `pSound` has finished
static inline int IsFinished(void* pSound) {
    return fn_801EE52C(lbl_804BF958, (s8)fn_802F5AB0(pSound));
}

//! @brief Whether there is a second player whose sound has finished
static inline int IsSecondFinished(const Unk802CE3A8* pObj) {
    return pObj->m0 == 1 && IsFinished(lbl_804BF958->unk9C->unk418->unkB4);
}

//! @brief Whether either player's sound has finished
static inline int IsAnyFinished(const Unk802CE3A8* pObj) {
    return IsFinished(lbl_804BF958->unk9C->unk414->unkB4) != 0 || IsSecondFinished(pObj);
}

//! @brief Fills a sound message and submits it to the HUD singleton
static inline void SendSound(u8 sound, s32 length, u32 arg) {
    Unk80306A48 msg;

    fn_80306A48(&msg);
    msg.m00 = 4;
    msg.m04 = sound;
    if (length != 0) {
        msg.m08 = length;
    }
    msg.m44 = arg;
    fn_80306FB4(lbl_804BF990, &msg);
}

extern "C" void fn_802CE3A8(Unk802CE3A8* pObj) {
    switch (pObj->m18) {
    case 0: {
        s32 n = (s32)pObj->m1C;
        int sent = 0;

        if (n == 0 || fn_80306F98(lbl_804BF990) == 0) {
            s32 tbl[6];
            int cond = !(lbl_804BF958->unk9C->unk414->unk1E & 0x40);

            tbl[0] = cond ? 5 : 0x11;
            tbl[1] = cond ? 0 : 0xC;
            tbl[2] = cond ? 1 : 0xD;
            tbl[3] = cond ? 2 : 0xE;
            tbl[4] = cond ? 3 : 0xF;
            tbl[5] = cond ? 4 : 0x10;

            if (pObj->m24 >= 6) {
                pObj->m19 = 1;
            } else {
                SendSound((u8)tbl[pObj->m24], 0x258, (pObj->m0 == 1) ? 1 : 2);
                pObj->m24++;
            }
        } else if (IsAnyFinished(pObj)) {
            s32 tbl[6];
            int cond = !(lbl_804BF958->unk9C->unk414->unk1E & 0x40);

            tbl[0] = cond ? 0xB : 0x17;
            tbl[1] = cond ? 6 : 0x12;
            tbl[2] = cond ? 7 : 0x13;
            tbl[3] = cond ? 8 : 0x14;
            tbl[4] = cond ? 9 : 0x15;
            tbl[5] = cond ? 0xA : 0x16;

            SendSound((u8)tbl[pObj->m24 - 1], 0, (pObj->m0 == 1) ? 1 : 2);
            pObj->m19 = 1;
            fn_802EC8E8(lbl_804BF958->unkA4, 0x3C);
            sent = 1;
        }

        if (sent == 0) {
            if (n == 0x4B) {
                fn_802EC938(lbl_804BF958->unkA4, 6);
            }
            if (n == 0xDFC) {
                fn_802EC8E8(lbl_804BF958->unkA4, 0x3C);
            }
        }
        break;
    }

    case 1:
        if ((s32)pObj->m1C > 0x50) {
            pObj->m19 = 2;
            fn_802ECF7C(lbl_804BF958->unkA4, 0);
        }
        break;

    case 2: {
        s32 n = (s32)pObj->m1C;

        if (n == 0x1E) {
            fn_801F5014(lbl_804BF958->unk6C, 2, lbl_804C4D78, lbl_804C4D78, 0xC, 0);
        }
        if (n == 0x34) {
            fn_802ED010(lbl_804BF958->unkA4, 3, 0xF);
        }
        if ((u32)pObj->m1C >= 0x78) {
            pObj->m5 = 4;
        }
        break;
    }
    }
}
