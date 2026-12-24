#ifndef RP_BOX_802CB9F4_H
#define RP_BOX_802CB9F4_H
#include <Pack/types_pack.h>

//! @addtogroup rp_box
//! @{

// Forward declarations
class RPSysKokeshiIcon;

/**
 * @brief Message block filled by fn_80306A48 and submitted to fn_80306FB4
 * @details fn_80306A48 stores m0C, m10 and m24 as f32 (stfs), but every
 * sender (fn_802CB9F4, fn_802CBBF0, fn_80306FB4) copies m0C and m10 with
 * word moves (lwz/stw) while m24 moves as f32, so both views of m0C and
 * m10 are declared.
 */
struct Unk80306A48 {
    s32 m00;                 // at 0x0
    u8 m04;                  // at 0x4
    // 3 bytes of alignment padding at 0x5
    s32 m08;                 // at 0x8
    union {
        struct {
            union {
                f32 m0C;     // at 0xC
                s32 m0Cw;    // at 0xC (word copy view)
            };
            union {
                f32 m10;     // at 0x10
                s32 m10w;    // at 0x10 (word copy view)
            };
            s32 m14;         // at 0x14
            s32 m18;         // at 0x18
        };
        u32 mBlock0C[4];     // at 0xC (block copy view)
    };
    s32 m1C;                 // at 0x1C
    s32 m20;                 // at 0x20
    f32 m24;                 // at 0x24
    s32 m28;                 // at 0x28
    s32 m2C;                 // at 0x2C
    RPSysKokeshiIcon* m30;   // at 0x30
    RPSysKokeshiIcon* m34;   // at 0x34
    union {
        struct {
            s32 m38;         // at 0x38
            s32 m3C;         // at 0x3C
        };
        const wchar_t* mText[2]; // at 0x38 (names shown under the icons)
        u32 mBlock38[2];     // at 0x38 (block copy view)
    };
    s32 m40;                 // at 0x40
    s32 m44;                 // at 0x44
};

/**
 * @brief Object fn_802CB9F4 and fn_802CBBF0 operate on, as seen by this unit
 */
struct Unk802CB9F4 {
    s32 m00;                     // at 0x0
    char unk04[0x2C - 0x4];      // at 0x4
    f32 m2C;                     // at 0x2C
    char unk30[0xCC - 0x30];     // at 0x30
    u8 mCC;                      // at 0xCC
    char unkCD[0xE8 - 0xCD];     // at 0xCD
    u32 mE8;                     // at 0xE8
};

//! @}

#endif
