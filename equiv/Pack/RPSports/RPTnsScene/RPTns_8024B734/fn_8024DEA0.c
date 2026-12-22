#include <Pack/types_pack.h>

/**
 * @brief Vector of three floats
 */
struct Vec3F {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

/**
 * @brief One 3x3 matrix of the shared table
 */
struct TblBEntry {
    u32 mWords[9]; // at 0x0
};

/**
 * @brief Object initialized by fn_8024DEA0
 *
 * TODO(fork): placeholder name and members; nothing in the binary names them.
 */
struct Unk8024DEA0 {
    u8 pad_00[0x8];   // at 0x0
    Vec3F mVec;       // at 0x8
    TblBEntry mEntry; // at 0x14
    f32 field_0x38;   // at 0x38
    u8 pad_3C[0x24];  // at 0x3C
    s32 field_0x60;   // at 0x60
    s32 field_0x64;   // at 0x64
};

extern Vec3F lbl_804A6400[];
extern TblBEntry lbl_804A63B8[];
extern const f32 lbl_804C322C;

/**
 * @brief Initializes the object from the shared tables
 *
 * @param pObj Object to initialize
 */
extern "C" void fn_8024DEA0(Unk8024DEA0* pObj) {
    pObj->field_0x60 = 0;
    s32 index = pObj->field_0x60;

    pObj->mVec = lbl_804A6400[index];
    pObj->mEntry = lbl_804A63B8[index];
    pObj->field_0x64 = index;
    pObj->field_0x38 = lbl_804C322C;
}
