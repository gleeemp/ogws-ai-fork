#include <Pack/types_pack.h>

// Extern Data
extern f32 lbl_804C5730;

/**
 * @brief Vector read from the camera manager (three floats at 0x68)
 */
struct Unk803037E4Vec {
    f32 x; // at 0x0
    f32 y; // at 0x4
    f32 z; // at 0x8
};

/**
 * @brief Camera manager at 0x1C0 of Unk803002A4
 *
 * fabricated: the class has no header here; only the vector this function
 * reads is named.
 */
struct Unk803037E4Cam {
    u8 pad00[0x68];               // at 0x00
    Unk803037E4Vec unk68;         // at 0x68
};

/**
 * @brief Object passed by the callers (Unk803002A4 of the unit source)
 *
 * fabricated: the class has no header here; only the fields this function
 * reads and writes are named.
 */
struct Unk803037E4Obj {
    u8 pad00[0x10];               // at 0x00
    f32 unk10;                    // at 0x10
    u8 pad14[0xC];                // at 0x14
    f32 unk20;                    // at 0x20
    u8 pad24[0xC];                // at 0x24
    f32 unk30;                    // at 0x30
    u8 pad34[0x1C0 - 0x34];       // at 0x34
    Unk803037E4Cam* mpCam;        // at 0x1C0
};

/**
 * @brief Copies the camera manager's vector into the object's position, with
 *        its height replaced by lbl_804C5730
 */
extern "C" void fn_803037E4(Unk803037E4Obj* pObj) {
    Unk803037E4Vec v = pObj->mpCam->unk68;
    v.y = lbl_804C5730;
    pObj->unk10 = v.x;
    pObj->unk20 = v.y;
    pObj->unk30 = v.z;
}
