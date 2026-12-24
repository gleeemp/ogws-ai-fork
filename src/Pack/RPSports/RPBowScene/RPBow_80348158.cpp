#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>
#include <cmath>
#include <string.h>

/**
 * @brief One entry of the object's track table
 */
struct BowEntry {
    // total size: 0x74
    u8 unk_00[0x20];             // at 0x0
    s32 field_0x20;              // at 0x20
    nw4r::math::_VEC3 field_0x24;  // at 0x24
    nw4r::math::_VEC3 field_0x30;  // at 0x30
    nw4r::math::VEC3 field_0x3C;  // at 0x3C
    f32 field_0x48;              // at 0x48
    f32 field_0x4C;              // at 0x4C
    f32 field_0x50;              // at 0x50
    f32 field_0x54;              // at 0x54
    f32 field_0x58;              // at 0x58
    nw4r::math::VEC3 field_0x5C;  // at 0x5C
    u8 field_0x68;               // at 0x68
    u8 unk_69[0x3];              // at 0x69
    f32 field_0x6C;              // at 0x6C
    s32 field_0x70;              // at 0x70
};

/**
 * @brief Matrix block written by fn_80348278
 */
struct UnkBowMtx {
    // total size: 0x2C
    nw4r::math::VEC3 field_0x00;  // at 0x0
    nw4r::math::VEC3 field_0x0C;  // at 0xC
    nw4r::math::VEC3 field_0x18;  // at 0x18
    f32 field_0x24;              // at 0x24
    s32 field_0x28;              // at 0x28
};

/**
 * @brief Object operated on by this unit
 */
struct Unk80348158 {
    // total size: 0x17D0
    u8 unk_00[0x4];           // at 0x0
    UnkBowMtx field_0x04;      // at 0x4
    u32 field_0x30;           // at 0x30
    BowEntry entries[0x34];   // at 0x34, size 0x1790
    f32 field_0x17C4;         // at 0x17C4
    f32 field_0x17C8;         // at 0x17C8
    u8 field_0x17CC;          // at 0x17CC
    u8 unk_17CD[0x3];         // at 0x17CD
};

extern "C" int sprintf(char* pBuf, const char* pFormat, ...);
extern "C" void fn_801C38B8(char* pStr, int arg, f32 x, f32 y, f32 scale, int flags);

// Declarations of functions defined in other units
extern "C" void fn_801F5634(void* pMgr, u32 arg0, u32 arg1, u8* pColor);

extern "C" {
u8 lbl_804C6654;
u8 lbl_804C6655;
u8 lbl_804C6656;
u8 lbl_804C6657;
}

/**
 * @brief Manager the sound calls go through
 */
struct Unk804BF730Mgr {
    u8 unk_00[0x6C];   // at 0x0
    void* field_0x6C;  // at 0x6C
};

extern "C" Unk804BF730Mgr* lbl_804BF730;

/**
 * @brief Rebuilds the profile of every track entry
 *
 * @param pObj Unknown object
 */
// TODO(fork): 99.64% registers: the 1.0 bound and the first sin result hold each
// other's FPR (retail one=f31, sin=f29; ours one=f29, sin=f31). Naming the bound
// as a literal 1.0f fixes those two but moves pi and step instead.
extern "C" void fn_803486B0(Unk80348158* pObj) {
    f32 pi = 3.14159f;
    f32 one = 1.0f;
    f32 step = 0.01f;
    for (int i = 0; i < 0x34; i++) {
        BowEntry* pEntry = &pObj->entries[i];
        f32 sum = 0.0f;
        f32 t = 0.0f;
        while (t <= one) {
            f32 v = t * (pEntry->field_0x50 - pEntry->field_0x4C) + pEntry->field_0x4C;
            f32 term = (f32)std::sin(pi * v) * (f32)std::sin(pi * v) * step;
            sum += term;
            t += step;
        }
        pEntry->field_0x6C = one / sum;
    }
}

/**
 * @brief Rebuilds the transform of the active track entry
 *
 * @param pObj Unknown object
 * @param pMtx Transform to fill
 * @param pEntry Active track entry
 * @param t Blend factor
 */
// TODO(fork): 95.39% registers: v0/v1 built component-wise now match; what is
// left is the FPR allocation of the angle block, the dir block's last sin
// temporary and the two stack temporaries (up-vector and pos+dir swapped).
extern "C" void fn_80348278(Unk80348158*, UnkBowMtx* pMtx,
                            const BowEntry* pEntry, f32 t) {
    nw4r::math::VEC3 v0(pEntry->field_0x24.x, pEntry->field_0x24.y, pEntry->field_0x24.z);
    nw4r::math::VEC3 v1(pEntry->field_0x30.x, pEntry->field_0x30.y, pEntry->field_0x30.z);

    f32 yaw0 = pEntry->field_0x3C.y / 180.0f * 3.14159f;
    f32 pitch0 = pEntry->field_0x3C.x / 180.0f * 3.14159f;
    f32 yaw1 = pEntry->field_0x48 / 180.0f * 3.14159f;
    f32 pitch1 = pEntry->field_0x3C.z / 180.0f * 3.14159f;
    f32 yaw = yaw0 + t * (yaw1 - yaw0);

    f32 pitch = pitch0 + t * (pitch1 - pitch0);

    pMtx->field_0x00 = v0 + (v1 - v0) * t;

    nw4r::math::VEC3 dir(
        std::sinf(pitch - 1.570795f) * std::sinf(yaw),
        std::cosf(pitch - 1.570795f),
        std::sinf(pitch - 1.570795f) * std::cosf(yaw));

    pMtx->field_0x18 = nw4r::math::VEC3(0.0f, 1.0f, 0.0f);
    pMtx->field_0x24 = pEntry->field_0x58;
    pMtx->field_0x28 = 2;
    pMtx->field_0x0C = pMtx->field_0x00 + dir;
    pMtx->field_0x00 += pEntry->field_0x5C;
    pMtx->field_0x0C += pEntry->field_0x5C;
}

/**
 * @brief Advances the active track entry
 *
 * @param pObj Unknown object
 */
// TODO(fork): 99.91% registers: angle computed before delta fixes the FPR
// rotation of the angle block; left is the id temporary (retail keeps it in
// r31, ours r30) — a register-allocation wall that no source spelling tested
// moves.
extern "C" void fn_803484C0(Unk80348158* pObj) {
    u32 next;
    BowEntry* pEntry = &pObj->entries[pObj->field_0x30];
    UnkBowMtx* pMtx = &pObj->field_0x04;
    f32 rate = 1.0f / pEntry->field_0x54;
    f32 prev = pObj->field_0x17C4;
    f32 s, s2, angle, delta;

    if (pEntry->field_0x68 == 0 && pObj->field_0x17CC == 0) {
        pObj->field_0x17C4 += rate;
    }

    if (pObj->field_0x17C4 > 1.0f) {
        pObj->field_0x17C4 = 1.0f;
    }

    angle = pObj->field_0x17C4 * (pEntry->field_0x50 - pEntry->field_0x4C) + pEntry->field_0x4C;
    delta = pObj->field_0x17C4 - prev;
    s = (f32)std::sin(3.14159f * angle);
    s2 = (f32)std::sin(3.14159f * angle);
    s2 *= s;

    pObj->field_0x17C8 += delta * s2;
    if (pObj->field_0x17C8 > 1.0f) {
        pObj->field_0x17C8 = 1.0f;
    }

    switch (pEntry->field_0x20) {
    case 0:
        fn_80348278(pObj, pMtx, pEntry,
                    pObj->field_0x17C8 * pEntry->field_0x6C);
        break;
    }

    if (pEntry->field_0x70 != 0) {
        if (pObj->field_0x17C4 + rate >= 1.0f) {
            if ((u32)(pEntry->field_0x70 - 9) <= 2) {
                u8 color[4];

                color[0] = lbl_804C6654;
                color[1] = lbl_804C6655;
                color[2] = lbl_804C6656;
                color[3] = lbl_804C6657;
                fn_801F5634(lbl_804BF730->field_0x6C, 1, 0, color);
            }

            next = pEntry->field_0x70;
            memset(&pObj->field_0x17C4, 0, 0xC);
            pObj->field_0x30 = next;
        }
    }
}

/**
 * @brief Draws the debug text of the active track entry
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80348158(Unk80348158* pObj) {
    char buf[0x100];
    BowEntry* pEntry = &pObj->entries[pObj->field_0x30];

    sprintf(buf, "カメラ名:%s", pEntry);
    fn_801C38B8(buf, -1, 40.0f, 50.0f, 1.0f, 0);
    sprintf(buf, "レート:%3.2f", pObj->field_0x17C4);
    fn_801C38B8(buf, -1, 40.0f, 70.0f, 1.0f, 0);
    sprintf(buf, "最終レート:%3.2f", pObj->field_0x17C8 * pEntry->field_0x6C);
    fn_801C38B8(buf, -1, 40.0f, 90.0f, 1.0f, 0);
    sprintf(buf, "レートスケール:%3.2f", 1.0f / pEntry->field_0x6C);
    fn_801C38B8(buf, -1, 40.0f, 110.0f, 0.8f, 0);
}

/**
 * @brief Tests whether the object has reached its target height
 *
 * @param pObj Unknown object
 */
extern "C" BOOL fn_80348694(Unk80348158* pObj) {
    return pObj->field_0x17C4 >= 0.999f;
}

/**
 * @brief Clears the tracked heights and stores the new identifier
 *
 * @param pObj Unknown object
 * @param id Identifier to store
 */
extern "C" void fn_803487C8(Unk80348158* pObj, u32 id) {
    memset(&pObj->field_0x17C4, 0, 0xC);
    pObj->field_0x30 = id;
}

/**
 * @brief Clears the tracked heights and rebuilds the profile
 *
 * @param pObj Unknown object
 */
extern "C" void fn_80348810(Unk80348158* pObj) {
    memset(&pObj->field_0x17C4, 0, 0xC);
    pObj->field_0x30 = 0;
    fn_803486B0(pObj);
}
