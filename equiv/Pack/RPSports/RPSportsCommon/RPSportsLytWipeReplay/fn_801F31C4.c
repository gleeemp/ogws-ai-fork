// Behaviour-equivalent tier: the wipe's current scale, blended with the TV mode's ratio over the view's scale value.
#include <types.h>

#include <Pack/RPSports/RPSportsCommon/RPSportsLytWipeReplay.h>

#include <Pack/RPGraphics/RPGrpView.h>

// Extern Data
extern "C" s32 sTVMode__Q23EGG6Screen;
extern "C" u16 sTVModeWidths__Q23EGG6Screen[];
extern "C" f32 lbl_804C2050;
extern "C" f32 lbl_804C2060;
extern "C" f32 lbl_804C2064;
extern "C" f32 lbl_804C2068;

// The scale block at 0x10 of a view, and the value it holds at 0x8
struct WipeViewScale {
    char unk0[0x8];
    f32 mValue; // at 0x8
};

// Only the scale block at 0x10 of a view is read here
struct WipeViewLink {
    char unk0[0x10];
    WipeViewScale* mpScale; // at 0x10
};

/**
 * @brief Gets the scale of the wipe's current view, blended with the TV mode's ratio
 *
 * @param pObj Wipe object, its view table index picks the view
 * @return The blended scale
 */
extern "C" f32 fn_801F31C4(RPSportsWipeState* pObj) {
    f32 scale = lbl_804C2060;
    f32 tvRatio;
    f32 ratio;
    u16 width;
    RPGrpView* view;
    f32 value;
    u16 current;

    if (sTVMode__Q23EGG6Screen == 1) {
        tvRatio = lbl_804C2064;
    } else {
        tvRatio = lbl_804C2068;
    }

    width = sTVModeWidths__Q23EGG6Screen[sTVMode__Q23EGG6Screen];

    if (pObj->mUnk24 != -1) {
        view = pObj->mpEntries[pObj->mUnk24].mpView;
    } else {
        view = NULL;
    }

    value = ((WipeViewLink*)view)->mpScale->mValue;
    current = (u16)(s32)value;
    ratio = (f32)current / (f32)width;

    return scale * (tvRatio * (lbl_804C2050 - ratio) + lbl_804C2050 * ratio);
}
