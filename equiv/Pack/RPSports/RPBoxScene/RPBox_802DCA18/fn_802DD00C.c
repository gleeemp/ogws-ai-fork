#include <Pack/types_pack.h>

#include <Pack/RPUtility/RPUtlDohMath.h>
#include <nw4r/math.h>
#include <revolution/MTX/mtx.h>

// Extern Functions
extern "C" void fn_802F6928(void* pObj);
extern "C" void fn_80305A64(void* pObj);
extern "C" void fn_80305DE4(void* pObj);
extern "C" void fn_803044D0(void* pObj);
extern "C" void fn_803048C0(void* pObj);
extern "C" void fn_803055D8(void* pObj);
extern "C" void fn_80306BFC(void* pObj);

// Extern Data
extern const f32 lbl_804C4E10;
extern const f32 lbl_804C4E14;

/**
 * @brief Object with a vtable after a 0x144-byte data prefix
 *
 * fabricated: no symbol names this class; only the slot this function calls is
 * declared, at its vtable offset.
 */
class Unk802DD00CChild {
public:
    char unk00[0x144];  // at 0x0

    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24(f32 value);
    virtual void v28(); // at 0x28
};

/**
 * @brief Reset-state object held at 0xF8
 *
 * Two 0x20-byte records (ids at 0x8/0xC/0x10 and 0x2C/0x30, values at
 * 0x14/0x18 and 0x34/0x38), then two shorts, an id and two values.
 *
 * fabricated: the type has no symbol; members are named by offset.
 */
struct Unk802DD00CSub {
    char unk00[0x4];  // at 0x00
    s32 field_04;     // at 0x04
    s32 field_08;     // at 0x08
    s32 field_0C;     // at 0x0C
    s32 field_10;     // at 0x10
    f32 field_14;     // at 0x14
    f32 field_18;     // at 0x18
    s32 field_1C;     // at 0x1C
    char unk20[0x4];  // at 0x20
    s32 field_24;     // at 0x24
    s32 field_28;     // at 0x28
    s32 field_2C;     // at 0x2C
    s32 field_30;     // at 0x30
    f32 field_34;     // at 0x34
    f32 field_38;     // at 0x38
    s32 field_3C;     // at 0x3C
    char unk40[0x8];  // at 0x40
    u16 field_48;     // at 0x48
    u16 field_4A;     // at 0x4A
    s16 field_4C;     // at 0x4C
    char unk4E[0x6];  // at 0x4E
    f32 field_54;     // at 0x54
    f32 field_58;     // at 0x58
};

/**
 * @brief Scene object handled by fn_802DD00C
 *
 * fabricated: the type has no symbol; members are named by offset.
 */
struct Unk802DD00CObj {
    char unk00[0xB4];               // at 0x00
    void* field_B4;                 // at 0xB4
    char unkB8[0x10];               // at 0xB8
    void* field_C8;                 // at 0xC8
    void* field_CC;                 // at 0xCC
    void* field_D0;                 // at 0xD0
    void* field_D4;                 // at 0xD4
    void* field_D8;                 // at 0xD8
    void* field_DC;                 // at 0xDC
    Unk802DD00CChild* field_E0;     // at 0xE0
    Unk802DD00CChild* field_E4;     // at 0xE4
    Unk802DD00CChild* field_E8[2];  // at 0xE8
    Unk802DD00CChild* field_F0[2];  // at 0xF0
    Unk802DD00CSub* field_F8;       // at 0xF8
    char unkFC[0xC];               // at 0xFC
    f32 field_108;                 // at 0x108
    f32 field_10C;                 // at 0x10C
    char unk110[0x8];              // at 0x110
    f32 field_118;                 // at 0x118
    char unk11C[0x60];             // at 0x11C
    nw4r::math::MTX34 field_17C;    // at 0x17C
    nw4r::math::VEC3 field_1AC;     // at 0x1AC
    f32 field_1B8;                 // at 0x1B8
    char unk1BC[0x210];            // at 0x1BC
    f32 field_3CC;                 // at 0x3CC
    f32 field_3D0;                 // at 0x3D0
    s32 field_3D4;                 // at 0x3D4
    char unk3D8[0x4];              // at 0x3D8
    f32 field_3DC;                 // at 0x3DC
    u16 field_3E0;                 // at 0x3E0
    char unk3E2[0x2];              // at 0x3E2
    s32 field_3E4;                 // at 0x3E4
};

/**
 * @brief Resets the scene objects of this unit
 *
 * @param pObj Scene object
 */
extern "C" void fn_802DD00C(Unk802DD00CObj* pObj) {
    fn_802F6928(pObj->field_B4);
    fn_80305A64(pObj->field_D8);
    fn_80305DE4(pObj->field_D4);
    fn_803044D0(pObj->field_CC);
    fn_803048C0(pObj->field_C8);

    Unk802DD00CSub* pSub = pObj->field_F8;
    pSub->field_08 = -1;
    pSub->field_10 = -1;
    pSub->field_0C = -1;
    pSub->field_18 = lbl_804C4E10;
    pSub->field_14 = lbl_804C4E10;
    pSub->field_1C = 0;
    pSub->field_08 = 0;
    pSub->field_04 = 0;
    pSub->field_30 = -1;
    pSub->field_2C = -1;
    pSub->field_38 = lbl_804C4E10;
    pSub->field_34 = lbl_804C4E10;
    pSub->field_3C = 0;
    pSub->field_28 = 0;
    pSub->field_24 = 0;
    pSub->field_4A = 0;
    pSub->field_48 = 0;
    pSub->field_4C = -1;
    pSub->field_54 = lbl_804C4E10;
    pSub->field_58 = lbl_804C4E14;

    fn_803055D8(pObj->field_D0);
    fn_80306BFC(pObj->field_DC);

    for (int i = 0; i < 2; i++) {
        pObj->field_E8[i]->v28();
    }
    for (int i = 0; i < 2; i++) {
        pObj->field_F0[i]->v28();
    }
    pObj->field_E4->v28();
    pObj->field_E0->v28();

    pObj->field_3E0 = 0;
    pObj->field_118 = lbl_804C4E10;
    pObj->field_1AC = RPUtlDohMath::VEC3_ZERO;
    pObj->field_1B8 = lbl_804C4E10;
    pObj->field_3E4 = 0;
    pObj->field_10C = lbl_804C4E10;
    pObj->field_108 = lbl_804C4E10;
    pObj->field_3CC = lbl_804C4E10;
    pObj->field_3D0 = lbl_804C4E10;
    pObj->field_3D4 = 0;
    pObj->field_3DC = lbl_804C4E10;
    PSMTXIdentity(pObj->field_17C);
}
