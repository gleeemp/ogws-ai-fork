// Behaviour-equivalent tier (plan 96): the track icon's draw, as the unit's own C writes it.
#include <types.h>

#include <Pack/RPGraphics/RPGrpScreen.h>

#include <egg/gfxe/eggDrawGX.h>
#include <nw4r/math.h>

/**
 * @brief Object operated on by this unit: only the fields the icon draw reads
 */
struct Unk8020B904 {
    char unk00[0x1970];                       // at 0x0
    const EGG::ResTIMG* field_0x1970;         // at 0x1970
    RPGrpScreen* field_0x1974;                // at 0x1974
    char unk1978[0x198C - 0x1978];            // at 0x1978
    s32 field_0x198C;                         // at 0x198C
    s32 field_0x1990;                         // at 0x1990
    s32 field_0x1994;                         // at 0x1994
    char unk1998[0x19B0 - 0x1998];            // at 0x1998
    void* field_0x19B0;                       // at 0x19B0
};

// Data defined in this unit
extern "C" const u8 lbl_804C22B8;
extern "C" const u8 lbl_804C22B9;
extern "C" const u8 lbl_804C22BA;
extern "C" const u8 lbl_804C22BB;

// Functions defined in other units
extern "C" bool fn_801D1408(void* pObj);
extern "C" nw4r::math::VEC2 fn_801D14AC(void* pObj);

/**
 * @brief Draws the icon of the current position of the track
 *
 * @param pObj Object to read
 * @param arg1 Alpha of the icon
 */
extern "C" void fn_8020BC40(Unk8020B904* pObj, u8 arg1) {
    if (!fn_801D1408(pObj->field_0x19B0) || pObj->field_0x198C == 0 ||
        pObj->field_0x1994 == 1) {
        return;
    }

    f32 rate = (f32)arg1 / 255.0f;

    struct ColorSlot {
        u32 pad;
        GXColor c;
    } slot;
    GXColor& color = slot.c;
    color.r = lbl_804C22B8;
    color.g = lbl_804C22B9;
    color.b = lbl_804C22BA;
    color.a = (u8)((f32)lbl_804C22BB * rate);

    nw4r::math::VEC2 pos = fn_801D14AC(pObj->field_0x19B0);

    pObj->field_0x1974->BeginDrawQuadTexture(false);
    pObj->field_0x1974->DrawQuadTexture(pos.x - 5.0f, pos.y + 5.0f,
                                        pos.x + 5.0f, pos.y - 5.0f,
                                        pObj->field_0x1970, color);
}
