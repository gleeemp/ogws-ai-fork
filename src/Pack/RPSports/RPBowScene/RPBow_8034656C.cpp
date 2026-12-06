#include <Pack/RPSports/RPBowScene/bowling.h>

/**
 * @brief Entry of the table read by fn_80346BA4
 */
struct Entry0x24 {
    // total size: 0x24
    nw4r::math::VEC3 v[3]; // offset 0x0, size 0x24
};

// Declarations of data defined in other units
extern f32 lbl_80393168[]; // 6 floats
extern f32 lbl_804C6518;
extern f32 lbl_804C6520;
extern f32 lbl_804C6524;
extern f32 lbl_804C6528;
extern f32 lbl_804C6548;
extern Entry0x24 lbl_804BD150[];

/**
 * @brief Object operated on by this unit
 */
struct Unk8034656C {
    // total size: 0x1C
    u32 field_0x0;             // offset 0x0, size 0x4
    u32 field_0x4;             // offset 0x4, size 0x4
    u32 field_0x8;             // offset 0x8, size 0x4
    u8 field_0xC;              // offset 0xC, size 0x1
    u8 pad_0D[0x3];            // offset 0xD, size 0x3
    nw4r::math::VEC3 vec_0x10; // offset 0x10, size 0xC
};

/**
 * @brief Unused stub
 */
extern "C" void fn_80346E5C() {}

/**
 * @brief Sets two indices of this object
 *
 * @param pObj Unknown object
 * @param a First index
 * @param b Second index
 */
extern "C" void fn_80346B98(Unk8034656C* pObj, u32 a, u32 b) {
    pObj->field_0x4 = a;
    pObj->field_0x8 = b;
}

/**
 * @brief Stores a position offset by a table entry
 *
 * @param pObj Unknown object
 * @param pPos Position
 */
extern "C" void fn_803466B0(Unk8034656C* pObj, const nw4r::math::VEC3* pPos) {
    f32 y = pPos->y;
    f32 z = pPos->z;
    f32 x = pPos->x - lbl_80393168[pObj->field_0x4];

    pObj->vec_0x10.y = y;
    pObj->vec_0x10.z = z;
    pObj->vec_0x10.x = x;
}

/**
 * @brief Sums the three vectors of a table entry and scales the result
 *
 * @param pOut Output vector
 * @param pObj Unknown object
 */
extern "C" void fn_80346BA4(nw4r::math::VEC3* pOut, Unk8034656C* pObj) {
    Entry0x24& rEntry = lbl_804BD150[pObj->field_0x4];
    nw4r::math::VEC3 vec = rEntry.v[0] + rEntry.v[1] + rEntry.v[2];
    VEC3Scale(pOut, &vec, lbl_804C6548);
}

/**
 * @brief Eases a position between the origin and the target of this object
 *
 * @param pOut Output position
 * @param pObj Unknown object
 * @param frame Animation frame
 */
extern "C" void fn_8034656C(nw4r::math::VEC3* pOut, Unk8034656C* pObj,
                            f32 frame) {
    f32 t = frame / lbl_804C6520 / lbl_804C6524;
    u32 index = pObj->field_0x4;
    u32 sub = pObj->field_0x8;
    nw4r::math::VEC3& rOrigin = lbl_804BD150[index].v[sub];

    pObj->field_0xC = 0;
    *pOut = rOrigin -
            nw4r::math::VEC3(lbl_80393168[index], lbl_804C6518, lbl_804C6518);

    if (t > lbl_804C6528) {
        t = lbl_804C6528;
        pObj->field_0xC = 1;
    }

    const nw4r::math::VEC3& rVec = pObj->vec_0x10;
    *pOut = rVec + (*pOut - rVec) * t;
    pOut->x += lbl_80393168[index];
}
