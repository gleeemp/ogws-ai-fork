// Equivalent-tier body of fn_80335DB0 (Pack/RPSports/RPBowScene/RPBow_803349E0),
// written from the disassembly and certified by equiv_test, not by bytes.
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPAudio.h>
#include <Pack/RPKernel.h>

/**
 * @brief Animation state object reached from Unk80335DB0::p10
 */
struct Unk80335DB0State {
    char unk00[0x234];         // at 0x00
    s32 field_234;            // at 0x234
    char unk238[0x328 - 0x238]; // at 0x238
    s32 field_328;            // at 0x328
    s32 field_32C;            // at 0x32C
    char unk330[0x334 - 0x330]; // at 0x330
    u8 field_334;             // at 0x334
};

/**
 * @brief Selection object reached from Unk80335DB0::p14
 */
struct Unk80335DB0Sel {
    virtual void VF_0x08() = 0; // at 0x08
    virtual void VF_0x0C() = 0; // at 0x0C
    virtual void VF_0x10() = 0; // at 0x10
    virtual void VF_0x14() = 0; // at 0x14
    virtual s32 VF_0x18() = 0;  // at 0x18

    u8 pad_04[0x3A0 - 0x04];    // at 0x04
    Bowling::PinStatus pinStatus; // at 0x3A0
    u8 pad_3B4[0x3C8 - 0x3B4];  // at 0x3B4
    u8 field_3C8;              // at 0x3C8
    u8 field_3C9;              // at 0x3C9
};

/**
 * @brief Flags object reached from Unk80335DB0::p04
 */
struct Unk80335DB0Flags {
    u8 pad_00[0x07];           // at 0x00
    u8 field_07;               // at 0x07
    u8 pad_08[0x17 - 0x08];    // at 0x08
    u8 field_17;               // at 0x17
    u8 pad_18[0x1A - 0x18];    // at 0x18
    u8 field_1A;               // at 0x1A
    u8 pad_1B[0x1E - 0x1B];    // at 0x1B
    u8 field_1E;               // at 0x1E
    u8 pad_1F[0x20 - 0x1F];    // at 0x1F
    u8 field_20;               // at 0x20
    u8 pad_21;                 // at 0x21
    u8 field_22;               // at 0x22
};

/**
 * @brief Object fn_80335DB0 updates
 *
 * The same object the scene state machine in RPBow_803433E4.cpp drives; only
 * the members this function touches are modeled here.
 */
struct Unk80335DB0 {
    u8 pad_00[0x4];            // at 0x00
    Unk80335DB0Flags* p04;     // at 0x04
    u8 pad_08[0x10 - 0x08];    // at 0x08
    Unk80335DB0State* p10;     // at 0x10
    Unk80335DB0Sel* p14;       // at 0x14
    u8 pad_18[0x1C - 0x18];    // at 0x18
    Bowling::LaneContext* p1C; // at 0x1C
    u8 pad_20[0x24 - 0x20];    // at 0x20
    void* p24;                // at 0x24
    u8 pad_28[0x34 - 0x28];    // at 0x28
    s32 state;                // at 0x34
    s32 timer;                // at 0x38
    u8 field_0x3C;            // at 0x3C
    u8 pad_3D[0x48 - 0x3D];    // at 0x3D
    s32 field_0x48;           // at 0x48
    u8 pad_4C[0x50 - 0x4C];    // at 0x4C
    u8 field_0x50;            // at 0x50
    u8 field_0x51;            // at 0x51
    u8 pad_52[0x60 - 0x52];    // at 0x52
    u8 field_0x60;            // at 0x60
    u8 field_0x61;            // at 0x61
    u8 pad_62[0x68 - 0x62];    // at 0x62
    s32 field_0x68;           // at 0x68
};

// Declarations of functions defined in other units
extern "C" s32 fn_80347AC4(void* pObj);
extern "C" u32 fn_80347B0C(void* pObj);

namespace Bowling {
s32 fn_80324B10(LaneContext* pLane);
void ResetPinSetterState(LaneContext* pLane, u8 arg);
} // namespace Bowling

/**
 * @brief Updates the lane's pin state machine and sound flags
 *
 * @param p Object the scene state machine drives
 */
extern "C" void fn_80335DB0(Unk80335DB0* p) {

    if (p->timer == 0) {
        p->p1C->field_0x29D8 = 0;

        if (p->field_0x61 == 0) {
            Bowling::LaneContext* pLane = p->p1C;
            pLane->throwContext.flag_0xAC = 1;
            pLane->throwContext.flag_0x58 = 0;
            pLane->throwContext.field_0x104 = 0;
        }

        Unk80335DB0Flags* pFlags = p->p04;
        pFlags->field_07 = 1;
        pFlags->field_22 = 0;
        p->field_0x60 = 0;

        if (p->p14->VF_0x18() == 0) {
            pFlags = p->p04;
            pFlags->field_20 = 1;
            pFlags->field_22 = 0;
            p->field_0x60 = 1;
        }

        Bowling::LaneContext* pLane = p->p1C;
        pLane->field_0x2951 = 0;
        pLane->field_0x2950 = 0;
        p->field_0x68 = 0;
    }

    Bowling::LaneContext* pLane = p->p1C;
    if ((pLane->throwContext.flag_0xF9 != 0 && p->timer != 0 &&
         p->field_0x60 == 0) ||
        pLane->throwContext.field_0x104 > 0x5A) {
        Unk80335DB0Flags* pFlags = p->p04;
        pFlags->field_20 = 1;
        pFlags->field_22 = 0;
        if (p->field_0x51 != 0) {
            pFlags = p->p04;
            pFlags->field_1E = 1;
            pFlags->field_22 = 0;
        }
    }

    Bowling::ResetPinSetterState(p->p1C, 0);
    s32 flag = 0;

    if (p->field_0x61 != 0) {
        if (p->timer == 0) {
            Unk80335DB0Flags* pFlags = p->p04;
            pFlags->field_1A = 1;
            pFlags->field_22 = 0;
            Unk80335DB0State* pState = p->p10;
            if (pState->field_328 != 6) {
                pState->field_328 = 6;
                pState->field_32C = -1;
                pState->field_334 = 0;
            }
        }
        if (p->timer > 0xB4) {
            p->field_0x68 = 0xB4;
        }
    } else if (p->p14->pinStatus.GetStandingPinCount() == 0) {
        if (p->timer == 0) {
            Unk80335DB0State* pState = p->p10;
            if (pState->field_328 != 0xE) {
                pState->field_328 = 0xE;
                pState->field_32C = -1;
                pState->field_334 = 0;
            }
            Bowling::ThrowContext& rThrow = p->p1C->throwContext;
            rThrow.flag_0xAC = 1;
            rThrow.flag_0x58 = 0;
            rThrow.field_0x104 = 0;
            Bowling::LaneContext* pLane = p->p1C;
            pLane->field_0x2951 = 0;
            pLane->field_0x2950 = 0;
            p->p10->field_234 = 0;
        }
        if (p->timer == 0x78) {
            Bowling::ThrowContext& rThrow = p->p1C->throwContext;
            rThrow.flag_0xAC = 1;
            rThrow.flag_0x58 = 0;
            rThrow.field_0x104 = 0;
            Bowling::LaneContext* pLane = p->p1C;
            pLane->field_0x2951 = 0;
            pLane->field_0x2950 = 0;
            Unk80335DB0State* pState = p->p10;
            if (pState->field_328 != 0xF) {
                pState->field_328 = 0xF;
                pState->field_32C = -1;
                pState->field_334 = 0;
            }
            p->p10->field_234 = 0;
        }
        if (p->timer == 0xF0) {
            Bowling::ThrowContext& rThrow = p->p1C->throwContext;
            rThrow.flag_0xAC = 1;
            rThrow.flag_0x58 = 0;
            rThrow.field_0x104 = 0;
            Bowling::LaneContext* pLane = p->p1C;
            pLane->field_0x2951 = 0;
            pLane->field_0x2950 = 0;
            Unk80335DB0State* pState = p->p10;
            if (pState->field_328 != 0xD) {
                pState->field_328 = 0xD;
                pState->field_32C = -1;
                pState->field_334 = 0;
            }
            p->p10->field_234 = 0;
        }
        if (p->timer > 0x168 && Bowling::fn_80324B10(p->p1C) != 0 &&
            p->field_0x68 == 0) {
            p->field_0x68 = 1;
        }
    } else {
        if (p->timer == 0) {
            Unk80335DB0State* pState = p->p10;
            if (pState->field_328 != 0xD) {
                pState->field_328 = 0xD;
                pState->field_32C = -1;
                pState->field_334 = 0;
            }
            Bowling::ThrowContext& rThrow = p->p1C->throwContext;
            rThrow.flag_0xAC = 1;
            rThrow.flag_0x58 = 0;
            rThrow.field_0x104 = 0;
            Bowling::LaneContext* pLane = p->p1C;
            pLane->field_0x2951 = 0;
            pLane->field_0x2950 = 0;
        }
        if (p->timer > 0x78 && Bowling::fn_80324B10(p->p1C) != 0 &&
            p->field_0x68 == 0) {
            p->field_0x68 = 1;
        }
    }

    if (p->field_0x68 != 0) {
        p->field_0x68++;
        if (p->field_0x68 > 0x78) {
            flag = 1;
        }
        p->p1C->throwContext.flag_0xFB = 1;
    }

    if (p->field_0x3C != 0) {
        flag = 0;
    }

    if (p->timer > 5 && fn_80347AC4(p->p24) != 0) {
        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            "SE_TR_Common_Sports_DemoSkipButton", fn_80347B0C(p->p24));
        RPSndAudioMgr::instance()->startSystemSeWithRemote(
            "SE_TR_Common_Sports_DemoSkipButton_TVSP", fn_80347B0C(p->p24));
        flag = 1;
    }

    if (flag != 0) {
        if (p->p14->field_3C8 != 0) {
            p->state = 5;
            p->timer = -1;
        } else if (p->p14->field_3C9 != 0) {
            p->state = 1;
            p->timer = -1;
        } else {
            p->state = 2;
            p->timer = -1;
        }
        p->field_0x48++;

        Unk80335DB0Flags* pFlags = p->p04;
        pFlags->field_07 = 0;
        pFlags->field_22 = 0;
        pFlags = p->p04;
        pFlags->field_1E = 0;
        pFlags->field_22 = 0;
        pFlags = p->p04;
        pFlags->field_17 = 0;
        pFlags->field_22 = 0;
        pFlags = p->p04;
        pFlags->field_20 = 0;
        pFlags->field_22 = 0;
        pFlags = p->p04;
        pFlags->field_1A = 0;
        pFlags->field_22 = 0;
    }

    if (p->p1C->throwContext.field_0x104 != 0 && p->p10->field_234 == 0) {
        p->p10->field_234 = 1;
    }
}
