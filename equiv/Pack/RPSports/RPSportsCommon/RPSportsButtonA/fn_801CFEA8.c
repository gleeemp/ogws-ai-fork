// Behaviour-equivalent tier: the per-frame state update of one layout button. The state
// selects whether the layout is bound to its pane, recalculated and shown or hidden,
// and the pane's visible bit is then set from the button's flag.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPSportsCommon/RPSportsButtonA.h>

// Extern Functions
extern "C" void calc__11RPSysLayoutFv(void* pLayout);
extern "C" void unbindAllAnmObj__11RPSysLayoutFv(void* pLayout);
extern "C" void bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(void* pAnmObj, void* pPane,
                                                                              bool recursive);
extern "C" void RemoveChild__Q34nw4r3lyt4PaneFPQ34nw4r3lyt4Pane(void* pPane, void* pChild);

/**
 * @brief Animation object, as seen by this unit
 */
struct UnkAnmObj {
    u8 pad_00[0x4];  // at 0x0
    u8 unk04;        // at 0x4
    u8 unk05;        // at 0x5
    u16 unk06;       // at 0x6
    s16 unk08;       // at 0x8
    u8 pad_0A[0x6];  // at 0xA
    f32 unk10;       // at 0x10
    f32 unk14;       // at 0x14
};

/**
 * @brief Layout pane, as seen by this unit
 */
struct UnkPane {
    u8 pad_00[0xB7]; // at 0x0
    u8 unkB7;        // at 0xB7
};

/**
 * @brief Updates the button's state and the visibility of its pane
 */
extern "C" void fn_801CFEA8(UnkButtonA* pButton) {
    switch (pButton->unk1C) {
    case 0:
        pButton->unk20 = 0;
        break;

    case 1:
        if (reinterpret_cast<UnkAnmObj*>(pButton->unk04)->unk05 & 1) {
            UnkAnmObj* pAnm = reinterpret_cast<UnkAnmObj*>(pButton->unk0C);

            unbindAllAnmObj__11RPSysLayoutFv(pButton->unk00);
            bindAnmObjToPane__11RPSysLayoutFP14RPSysLytAnmObjPQ34nw4r3lyt4Paneb(pButton->unk0C, pButton->unk18,
                                                                          true);
            pAnm->unk14 = (f32)pAnm->unk08;
            pAnm->unk05 = 0;
            pAnm->unk06 = 1;
            pButton->unk1C = 2;
        }
        calc__11RPSysLayoutFv(pButton->unk00);
        pButton->unk20 = 1;
        break;

    case 2:
        calc__11RPSysLayoutFv(pButton->unk00);
        pButton->unk20 = 1;
        break;

    case 3:
        calc__11RPSysLayoutFv(pButton->unk00);
        pButton->unk20 = 0;
        if (reinterpret_cast<UnkAnmObj*>(pButton->unk08)->unk05 & 1) {
            pButton->unk1C = 0;
            if (pButton->unk14 != NULL) {
                RemoveChild__Q34nw4r3lyt4PaneFPQ34nw4r3lyt4Pane(pButton->unk14, pButton->unk10);
            }
        }
        break;

    default:
        break;
    }

    UnkPane* pPane = reinterpret_cast<UnkPane*>(pButton->unk10);
    pPane->unkB7 = (pPane->unkB7 & 0xFE) | pButton->unk21;
}
