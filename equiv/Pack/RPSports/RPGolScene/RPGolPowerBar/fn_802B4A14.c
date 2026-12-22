// Behaviour-equivalent tier: clears a power bar's gauge ratio table and its transient
// state. Every ratio pair is set to 0.0f, the table's index and the counters are zeroed.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolPowerBar.h>

extern "C" {

extern const f32 lbl_804C4694;

/**
 * @brief Clears the power bar's transient state
 */
void fn_802B4A14(RPGolPowerBar* pPowerBar) {
    RPGolPowerBarRatio ratio;

    ratio.width = lbl_804C4694;
    ratio.height = lbl_804C4694;

    for (s32 i = 0; i < pPowerBar->mRatios.mCount; i++) {
        pPowerBar->mRatios.mpData[i].width = ratio.width;
        pPowerBar->mRatios.mpData[i].height = ratio.height;
    }

    pPowerBar->mRatios.mIndex = 0;
    pPowerBar->field_0x08 = lbl_804C4694;
    pPowerBar->field_0x0C = lbl_804C4694;
    pPowerBar->field_0x18 = lbl_804C4694;
    pPowerBar->field_0x1C = lbl_804C4694;
    pPowerBar->field_0x20 = lbl_804C4694;
    pPowerBar->field_0x24 = lbl_804C4694;
    pPowerBar->field_0x28 = lbl_804C4694;
    pPowerBar->field_0x2C = lbl_804C4694;
    pPowerBar->field_0x30 = lbl_804C4694;
    pPowerBar->field_0x34 = lbl_804C4694;
    pPowerBar->field_0x3C = lbl_804C4694;
    pPowerBar->field_0x38 = lbl_804C4694;
    pPowerBar->field_0x8C = 0;
    pPowerBar->field_0x90 = 0;
    pPowerBar->field_0x94 = 0;
    pPowerBar->field_0x98 = lbl_804C4694;
}

}
