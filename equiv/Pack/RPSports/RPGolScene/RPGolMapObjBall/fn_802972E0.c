// Behaviour-equivalent tier: the golf ball's per-frame animation and sound
// update, written from the disassembly; certified by equiv_test, not by bytes.
#include <Pack/types_pack.h>

#include <Pack/RPSports/RPGolScene/RPGolClub.h>
#include <Pack/RPSports/RPGolScene/RPGolSimulateManager.h>

//! The ball's sound object at RPGolSimulateManagerObj::field_144 (0x84 bytes,
//! the same layout as RPGolClubSound: its vtable sits at 0x78 and slot 0x48
//! positions its four sound actors).
//! fabricated name: fn_8029AB78 builds this object inline with the same vtable
//! lbl_803C7968 as the club's sound object; V16 takes the position argument
//! the club header's declaration leaves out.
struct RPGolBallSound : public RPGolClubSoundBase {
public:
    virtual void V0();  // at 0x8
    virtual void V1();  // at 0xC
    virtual void V2();  // at 0x10
    virtual void V3();  // at 0x14
    virtual void V4();  // at 0x18
    virtual void V5();  // at 0x1C
    virtual void V6();  // at 0x20
    virtual void V7();  // at 0x24
    virtual void V8();  // at 0x28
    virtual void V9();  // at 0x2C
    virtual void V10(); // at 0x30
    virtual void V11(); // at 0x34
    virtual void V12(); // at 0x38
    virtual void V13(); // at 0x3C
    virtual void V14(); // at 0x40
    virtual void V15(); // at 0x44
    virtual void V16(const nw4r::math::VEC3* pPos); // at 0x48
};

extern "C" {
extern f32 lbl_804C4030;
extern const f32 lbl_804C4034;
extern const f32 lbl_804C4044;

void fn_802B7AD0(RPGolBallSound* pSound, u32 type, f32 frame);
}

//! Maps a value from one range to another (fabricated)
static inline f32 RemapFrame(f32 value, f32 inMin, f32 outMin, f32 inMax,
                             f32 outMax) {
    f32 range = inMax - inMin;
    return (outMin == range) ? outMin
                             : outMin + (outMax * (value - inMin)) / range;
}

/**
 * @brief Updates the ball's animation frame and sound position
 *
 * @param pObj Object
 */
extern "C" void fn_802972E0(RPGolSimulateManagerObj* pObj) {
    if (pObj->field_5C != 0) {
        s32 flag = 0;
        if ((pObj->field_54 < 8 || pObj->field_90 == 0) &&
            pObj->field_98 != 1) {
            flag = 1;
        }
        if (!flag) {
            f32 frame = pObj->field_84;
            f32 max = lbl_804C4044;
            f32 min = lbl_804C4030;
            f32 ratio = RemapFrame(frame, min, min, max, lbl_804C4034);
            if (ratio < lbl_804C4030) {
                ratio = lbl_804C4030;
            } else if (ratio > lbl_804C4034) {
                ratio = lbl_804C4034;
            }
            fn_802B7AD0((RPGolBallSound*)pObj->field_144, pObj->field_90, ratio);
        }
    }
    ((RPGolBallSound*)pObj->field_144)->V16(pObj->mpUnk4C);
}
