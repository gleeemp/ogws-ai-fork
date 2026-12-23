// Behaviour-equivalent tier: one query of a boxer - a switch over the query id that reports a
// state of the boxer itself, of its arms or partner, or of the scene command. Clean C for one
// function of RPBox_802D558C; not a match, not linked.
#include <Pack/types_pack.h>

// Extern Functions
extern "C" u32 __cvt_fp2unsigned(f32 value);
extern "C" s32 fn_802E5AAC(void* pObj);

// Extern Data
extern "C" f32 lbl_804BDC30;
extern "C" f32 lbl_804C4E10;
extern "C" f32 lbl_804C4E18;
extern "C" f32 lbl_804C4E1C;
extern "C" f32 lbl_804C4EF8;

/**
 * @brief Scene command object reached through the global
 *
 * TODO(fork): placeholder name; only the fields this query reads are known.
 */
struct EquivCommand {
    u8 pad00[0x04];          // at 0x00
    s32 mUnk04;              // at 0x04
    u8 pad08[0x39 - 0x08];    // at 0x08
    u8 mUnk39;               // at 0x39
    u8 pad3A[0x44 - 0x3A];    // at 0x3A
    u32 mUnk44;              // at 0x44
};

/**
 * @brief Global object whose command pointer this query follows
 *
 * TODO(fork): placeholder name; only 0xB4 is known.
 */
struct EquivScene {
    u8 pad00[0xB4];            // at 0x00
    EquivCommand* mpCommand;   // at 0xB4
};
extern "C" EquivScene* lbl_804BF958;

/**
 * @brief Boxer part (head, torso, arm or leg)
 *
 * MWCC places the vptr after the data declared before the virtuals, at 0x144; the state words
 * this query reads are at 0x170, 0x3E0, 0x4D4, 0x4E4 and 0x680.
 */
class EquivPart {
public:
    u8 pad00[0x44];            // at 0x00
    u32 mUnk44;                // at 0x44
    u8 pad48[0x144 - 0x48];     // at 0x48

    virtual void vf00();       // at 0x08
    virtual void vf01();       // at 0x0C
    virtual void vf02();       // at 0x10
    virtual void vf03();       // at 0x14
    virtual void vf04();       // at 0x18
    virtual void vf05();       // at 0x1C
    virtual void vf06();       // at 0x20
    virtual void vf07();       // at 0x24
    virtual void vf08();       // at 0x28
    virtual void vf09();       // at 0x2C
    virtual void vf10();       // at 0x30
    virtual void vf11();       // at 0x34
    virtual void vf12();       // at 0x38
    virtual void vf13();       // at 0x3C
    virtual s32 vf14(s32 id);  // at 0x40

    u8 pad148[0x170 - 0x148];   // at 0x148
    s32 mUnk170;               // at 0x170
    u8 pad174[0x3E0 - 0x174];   // at 0x174
    s32 mUnk3E0;               // at 0x3E0
    u8 pad3E4[0x4D4 - 0x3E4];   // at 0x3E4
    s32 mUnk4D4;               // at 0x4D4
    u8 pad4D8[0x4E4 - 0x4D8];   // at 0x4D8
    f32 mUnk4E4;               // at 0x4E4
    u8 pad4E8[0x680 - 0x4E8];   // at 0x4E8
    u32 mUnk680;               // at 0x680
};

/**
 * @brief The boxer this query runs on
 *
 * Six parts at 0xE0 (the arms are 2 and 3), the partner at 0xFC.
 */
struct EquivBoxer {
    u8 pad00[0x1E];            // at 0x00
    u16 mUnk1E;                // at 0x1E
    u8 pad20[0x74 - 0x20];      // at 0x20
    s32 mUnk74;                // at 0x74
    u8 pad78[0x84 - 0x78];      // at 0x78
    f32 mUnk84;                // at 0x84
    u8 pad88[0xBC - 0x88];      // at 0x88
    void* mpUnkBC;             // at 0xBC
    u8 padC0[0xC4 - 0xC0];     // at 0xC0
    EquivPart* mpUnkC4;        // at 0xC4
    u8 padC8[0xE0 - 0xC8];      // at 0xC8
    EquivPart* mpUnkE0;        // at 0xE0
    EquivPart* mpUnkE4;        // at 0xE4
    EquivPart* mpUnkE8;        // at 0xE8
    EquivPart* mpUnkEC;        // at 0xEC
    EquivPart* mpUnkF0;        // at 0xF0
    EquivPart* mpUnkF4;        // at 0xF4
    u8 padF8[0xFC - 0xF8];      // at 0xF8
    EquivBoxer* mpPartner;     // at 0xFC
    u8 pad100[0x108 - 0x100];   // at 0x100
    f32 mUnk108;               // at 0x108
    u8 pad10C[0x380 - 0x10C];   // at 0x10C
    f32 mUnk380;               // at 0x380
    u8 pad384[0x3CC - 0x384];   // at 0x384
    f32 mUnk3CC;               // at 0x3CC
    u8 pad3D0[0x3E2 - 0x3D0];   // at 0x3D0
    u8 mUnk3E2;                // at 0x3E2
};

/**
 * @brief True when one of the two arms has the flag bit set at 0x680
 */
static inline bool ArmFlag(EquivBoxer* pObj, u32 mask) {
    return (pObj->mpUnkE8->mUnk680 & mask) != 0 ||
           (pObj->mpUnkEC->mUnk680 & mask) != 0;
}

/**
 * @brief Answers one state query about the boxer
 */
extern "C" s32 fn_802D98BC(EquivBoxer* pObj, s32 query) {
    switch (query) {
    case 0:
        return pObj->mUnk74 == 1 || pObj->mUnk74 == 6;
    case 1:
        return (pObj->mpUnkE8->mUnk4D4 == 2 && pObj->mpUnkE8->mUnk3E0 == 6) ||
               (pObj->mpUnkEC->mUnk4D4 == 2 && pObj->mpUnkEC->mUnk3E0 == 6);
    case 2:
        return pObj->mpPartner != NULL && fn_802D98BC(pObj->mpPartner, 1) != 0;
    case 3:
        return ((pObj->mpUnkE8->mUnk680 & 0x20) && pObj->mpUnkE8->mUnk3E0 == 6) ||
               ((pObj->mpUnkEC->mUnk680 & 0x20) && pObj->mpUnkEC->mUnk3E0 == 6);
    case 4:
        return pObj->mpPartner != NULL && fn_802D98BC(pObj->mpPartner, 3) != 0;
    case 5: {
        bool timeUp = false;
        bool leftArm = false;
        bool rightArm = false;
        bool hasPartner = false;
        bool commandReady = false;
        bool commandActive = false;
        bool commandIdle = false;
        bool hit = false;

        if (pObj->mUnk74 == 1) {
            if ((f32)(u32)pObj->mUnk84 * lbl_804BDC30 > lbl_804C4EF8) {
                timeUp = true;
            }
        }
        if (timeUp) {
            if ((pObj->mpUnkE8->mUnk680 & 0x10) != 0) {
                leftArm = true;
            }
        }
        if (leftArm) {
            if ((pObj->mpUnkEC->mUnk680 & 0x10) != 0) {
                rightArm = true;
            }
        }
        if (rightArm) {
            if (pObj->mpPartner != NULL) {
                hasPartner = true;
            }
        }
        if (hasPartner) {
            if (lbl_804BF958->mpCommand->mUnk04 == 0) {
                commandReady = true;
            }
        }
        if (commandReady) {
            if ((lbl_804BF958->mpCommand->mUnk44 & 1) != 0) {
                commandActive = true;
            }
        }
        if (commandActive) {
            if (lbl_804BF958->mpCommand->mUnk39 == 0) {
                commandIdle = true;
            }
        }
        if (commandIdle) {
            if ((pObj->mUnk1E & 1) != 0) {
                hit = true;
            }
        }
        return hit;
    }
    case 6:
        return pObj->mUnk3E2;
    case 7:
        return fn_802D98BC(pObj, 8) != 0 && pObj->mUnk84 == lbl_804C4E10;
    case 8:
        return pObj->mUnk74 == 4;
    case 9:
        return pObj->mpUnkC4->mUnk170 == 2;
    case 10:
        return fn_802D98BC(pObj, 11) != 0 && pObj->mUnk84 == lbl_804C4E10;
    case 11:
        return pObj->mUnk74 == 5;
    case 12:
        return pObj->mpUnkC4->mUnk170 == 4 && fn_802E5AAC(pObj->mpUnkBC) != 0;
    case 13:
        return (pObj->mpUnkE0->mUnk44 & 4) != 0 || (pObj->mpUnkE4->mUnk44 & 4) != 0;
    case 14:
        return pObj->mpUnkE8->mUnk4D4 == 2 || pObj->mpUnkEC->mUnk4D4 == 2;
    case 15:
        return pObj->mpUnkE8->vf14(2) != 0 || pObj->mpUnkEC->vf14(2) != 0;
    case 16:
        return pObj->mpUnkE8->vf14(1) != 0 || pObj->mpUnkEC->vf14(1) != 0;
    case 17:
        return ArmFlag(pObj, 0x20);
    case 18:
        return ArmFlag(pObj, 0x2);
    case 19:
        return fn_802D98BC(pObj, 29) != 0 &&
               (pObj->mpUnkE8->mUnk4E4 == lbl_804C4E10 ||
                pObj->mpUnkEC->mUnk4E4 == lbl_804C4E10);
    case 20:
        return ArmFlag(pObj, 0x80);
    case 21:
        return ArmFlag(pObj, 0x100);
    case 22:
        return ArmFlag(pObj, 0x200);
    case 23:
        return (pObj->mpUnkE8->mUnk680 & 0x600) != 0 ||
               (pObj->mpUnkE8->mUnk680 & 0x280) != 0 ||
               (pObj->mpUnkEC->mUnk680 & 0x600) != 0 ||
               (pObj->mpUnkEC->mUnk680 & 0x280) != 0;
    case 24:
        return ArmFlag(pObj, 0x800);
    case 25:
        return ArmFlag(pObj, 0x400);
    case 26:
        return ArmFlag(pObj, 0x2000);
    case 27:
        return ArmFlag(pObj, 0x800000);
    case 28:
        return pObj->mpUnkE8->mUnk4D4 == 1 && pObj->mpUnkEC->mUnk4D4 == 1;
    case 29:
        return pObj->mpUnkE8->mUnk4D4 == 3 && pObj->mpUnkEC->mUnk4D4 == 3;
    case 30:
        return pObj->mpUnkE8->mUnk4D4 == 3 || pObj->mpUnkEC->mUnk4D4 == 3;
    case 31:
        return (lbl_804BF958->mpCommand->mUnk44 & 0x10) == 0 && (pObj->mUnk1E & 8) != 0;
    case 32:
        return (pObj->mUnk1E & 4) != 0 &&
               fn_802D98BC(pObj, 2) == 0 &&
               lbl_804BF958->mpCommand->mUnk04 != 5 &&
               (lbl_804BF958->mpCommand->mUnk44 & 1) != 0;
    case 33:
        return (lbl_804BF958->mpCommand->mUnk44 & 1) != 0 && (pObj->mUnk1E & 2) != 0;
    case 34:
        return pObj->mUnk108 < pObj->mUnk380;
    case 35:
        return (pObj->mpUnkE0->mUnk44 & 8) != 0 || (pObj->mpUnkE4->mUnk44 & 8) != 0 ||
               (pObj->mpUnkE8->mUnk44 & 8) != 0 || (pObj->mpUnkEC->mUnk44 & 8) != 0 ||
               (pObj->mpUnkF0->mUnk44 & 8) != 0 || (pObj->mpUnkF4->mUnk44 & 8) != 0;
    case 36:
        return (pObj->mpUnkE0->mUnk44 & 0x20) != 0 || (pObj->mpUnkE4->mUnk44 & 0x20) != 0 ||
               (pObj->mpUnkE8->mUnk44 & 0x20) != 0 || (pObj->mpUnkEC->mUnk44 & 0x20) != 0;
    case 37:
        return ArmFlag(pObj, 0x2000000);
    case 38:
        return lbl_804C4E1C <= pObj->mUnk3CC && pObj->mUnk3CC < lbl_804C4E18 &&
               pObj->mUnk74 == 1;
    case 39:
        return fn_802D98BC(pObj, 1) != 0 && pObj->mUnk74 == 1;
    }
    return 0;
}
