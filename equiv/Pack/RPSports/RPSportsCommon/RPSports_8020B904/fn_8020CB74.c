// Behaviour-equivalent tier: draws the three sides of the triangle of the
// position copy, with the color's alpha scaled by the overlay's rate.
#include <types.h>

#include <nw4r/math.h>
#include <revolution/GX.h>

/**
 * @brief Object the draw is issued on; nothing of it is read here
 */
struct Unk8020B904;

/**
 * @brief Position copy holding the triangle corners (fabricated layout)
 */
struct Unk8020B904Copy {
    u8 field_00;              // at 0x0
    char unk01[0x4 - 0x1];     // at 0x1
    s32 field_04;             // at 0x4
    s32 field_08;             // at 0x8
    s32 field_0C;             // at 0xC
    nw4r::math::VEC3 field_10; // at 0x10
    nw4r::math::VEC3 field_1C; // at 0x1C
    nw4r::math::VEC3 field_28; // at 0x28
};

extern "C" void fn_8020C878(Unk8020B904* pObj, const f32* pPointA,
                           const f32* pPointB, GXColor color, f32 arg4,
                           f32 arg5, f32 arg6);

/**
 * @brief Draws the three sides of the triangle of the position copy
 *
 * @param pObj Object to draw on
 * @param pCopy Corners of the triangle
 * @param color Color of the sides
 * @param arg3 Alpha of the overlay
 */
extern "C" void fn_8020CB74(Unk8020B904* pObj, Unk8020B904Copy* pCopy,
                            GXColor color, u32 arg3) {
    nw4r::math::VEC3 pointA = pCopy->field_10;
    nw4r::math::VEC3 pointB = pCopy->field_28;
    nw4r::math::VEC3 pointC = pCopy->field_1C;

    GXColor shade = color;
    shade.a = (u8)((f32)shade.a * ((f32)arg3 / 255.0f));

    fn_8020C878(pObj, &pointA.x, &pointB.x, shade, 16.0f, 0.0f, 0.0f);
    fn_8020C878(pObj, &pointB.x, &pointC.x, shade, 16.0f, 0.0f, 0.0f);
    fn_8020C878(pObj, &pointC.x, &pointA.x, shade, 16.0f, 0.0f, 0.0f);
}
