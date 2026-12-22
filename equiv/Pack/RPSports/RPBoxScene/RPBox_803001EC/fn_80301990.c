#include <Pack/types_pack.h>
#include <Pack/RPSports/RPBoxScene/RPBox_803001EC.h>

#include <nw4r/math.h>
#include <revolution/MTX.h>

// Extern Functions
extern "C" f32 fn_802D97B0(void* pObj);
extern "C" void fn_802FCE9C(void* pA, void* pB, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);

// Extern Data
extern f32 lbl_8039152C[];
extern f32 lbl_80391550[];
extern s8 lbl_804C4E08[];
extern f32 lbl_804C56A4;
extern f32 lbl_804C5698;
extern f32 lbl_804BF984;
extern f32 lbl_804BF988;

/**
 * @brief Block at 0xE4 of the object reached through Unk803002A4::unk00
 *
 * fabricated: the class has no symbol; only the fields this function reads are named.
 */
struct Unk80301990Block {
    u8 pad000[0x108];     // at 0x000
    Mtx unk108;           // at 0x108
    u8 pad138[0x33C - 0x138]; // at 0x138
    Mtx unk33C;           // at 0x33C
    u8 pad36C[0x3A8 - 0x36C]; // at 0x36C
    f32 unk3A8;           // at 0x3A8
    u8 pad3AC[0x3B8 - 0x3AC]; // at 0x3AC
    f32 unk3B8;           // at 0x3B8
    u8 pad3BC[0x3C8 - 0x3BC]; // at 0x3BC
    f32 unk3C8;           // at 0x3C8
};

/**
 * @brief Object reached through Unk803002A4::unk00: its block pointer sits at 0xE4
 *
 * fabricated: the class has no symbol; only the fields this function reads are named.
 */
struct Unk80301990Inner {
    u8 pad00[0xE4];             // at 0x00
    Unk80301990Block* unkE4;    // at 0xE4
};

/**
 * @brief Sub-object at 0x14C of Unk803002A4: three floats at 0x14, 0x18 and 0x1C
 *        receive the position, then fn_802FCE9C is called on it
 *
 * fabricated: the class has no symbol; only the fields this function reads are named.
 */
struct Unk80301990Sub {
    u8 pad00[0x14];  // at 0x00
    f32 unk14;       // at 0x14
    f32 unk18;       // at 0x18
    f32 unk1C;       // at 0x1C
};

/**
 * @brief Builds a point from the constant offset, moves it by the block's matrix
 *        and by a scaled vector, raises its height to fn_802D97B0's value when
 *        below it, maps it through the inverse of the block's second matrix, and
 *        stores it in the sub-object at 0x14C before calling fn_802FCE9C
 *
 * Does nothing while the flag 0x20 of unk394 is set.
 */
extern "C" void fn_80301990(Unk803002A4* pObj) {
    if (pObj->unk394 & 0x20) {
        return;
    }

    Unk80301990Block* pBlock = ((Unk80301990Inner*)pObj->unk00)->unkE4;

    nw4r::math::VEC3 v;
    v.x = (lbl_8039152C[0] + lbl_804C56A4) * (f32)lbl_804C4E08[pObj->unk148];
    v.y = lbl_8039152C[1];
    v.z = lbl_8039152C[2];
    PSMTXMultVec(pBlock->unk33C, (Vec*)&v, (Vec*)&v);

    f32 t = -(lbl_804BF984 + lbl_804BF988);
    v.x = pBlock->unk3A8 * t + v.x;
    v.y = pBlock->unk3B8 * t + v.y;
    v.z = pBlock->unk3C8 * t + v.z;

    if (v.y <= fn_802D97B0(pObj->unk00)) {
        v.y = fn_802D97B0(pObj->unk00);
    }

    Mtx m;
    PSMTXInverse(pBlock->unk108, m);
    PSMTXMultVec(m, (Vec*)&v, (Vec*)&v);

    Unk80301990Sub* pSub = (Unk80301990Sub*)pObj->unk14C;
    pSub->unk14 = v.x;
    pSub->unk18 = v.y;
    pSub->unk1C = v.z;

    f32 a = lbl_80391550[4];
    f32 b = lbl_80391550[5];
    fn_802FCE9C(pSub, pSub, a, b, a, b, lbl_804C5698, lbl_80391550[6]);
}
