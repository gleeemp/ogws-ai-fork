#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPSports/RPBowScene/RPBowSceneObjects.h>
#include <Pack/RPKernel.h>
#include <math.h>
#include <string.h>

/**
 * @brief One entry of the ring buffer in Unk8031C3C0Inner
 */
struct Unk8031C3F8Entry {
    nw4r::math::VEC3 field_0x00; // at 0x0
    nw4r::math::VEC3 field_0x0C; // at 0xC
    nw4r::math::VEC3 field_0x18; // at 0x18
    u8 pad_24[0xC];              // at 0x24
};

/**
 * @brief Object pointed to by 0x8 of the object this unit operates on
 */
struct Unk8031C3C0Inner {
    // total size: 0x1B8
    nw4r::math::VEC3 field_0x00[17]; // at 0x0
    u8 pad_CC[0x180 - 0xCC];         // at 0xCC
    s32 field_0x180;                 // at 0x180
    s32 field_0x184;                 // at 0x184
    s32 field_0x188;                 // at 0x188
    s32 field_0x18C;                 // at 0x18C
    s32 field_0x190;                 // at 0x190
    Unk8031C3F8Entry* pEntries;     // at 0x194
    s32 field_0x198;                 // at 0x198
    s32 field_0x19C;                 // at 0x19C
    s32 field_0x1A0;                 // at 0x1A0
    f32 field_0x1A4;                 // at 0x1A4
    f32 field_0x1A8;                 // at 0x1A8
    f32 field_0x1AC;                 // at 0x1AC
    f32 field_0x1B0;                 // at 0x1B0
    f32 field_0x1B4;                 // at 0x1B4
};

/**
 * @brief View of the global table pointed to by lbl_804BF9A8->mpTable
 */
struct Unk8031C3F8Table {
    u8 pad_00[0x50];    // at 0x0
    f32 field_0x50;     // at 0x50
    f32 field_0x54;     // at 0x54
    f32 field_0x58;     // at 0x58
    f32 field_0x5C;     // at 0x5C
    u8 pad_60[0x4];     // at 0x60
    f32 field_0x64;     // at 0x64
    f32 field_0x68;     // at 0x68
    f32 field_0x6C;     // at 0x6C
    f32 field_0x70;     // at 0x70
    s32 field_0x74;     // at 0x74
    u8 pad_78[0x98 - 0x78]; // at 0x78
    s32 field_0x98;     // at 0x98
    f32 field_0x9C;     // at 0x9C
    f32 field_0xA0;     // at 0xA0
    f32 field_0xA4;     // at 0xA4
    f32 field_0xA8;     // at 0xA8
    u8 pad_AC[0x4];     // at 0xAC
    f32 field_0xB0;     // at 0xB0
    f32 field_0xB4;     // at 0xB4
    f32 field_0xB8;     // at 0xB8
    s32 field_0xBC;     // at 0xBC
    f32 field_0xC0;     // at 0xC0
    f32 field_0xC4;     // at 0xC4
    u8 pad_C8[0x4];     // at 0xC8
    s32 field_0xCC;     // at 0xCC
    f32 field_0xD0;     // at 0xD0
};

/**
 * @brief Block of the object that fn_8031EB18 clears
 */
struct Unk8031EB18State {
    // total size: 0xDC, at 0x10 of Unk8031C388
    u8 field_0x00;                 // offset 0x00, size 0x1
    u8 field_0x01;                 // offset 0x01, size 0x1
    u8 field_0x02;                 // offset 0x02, size 0x1
    u8 field_0x03;                 // offset 0x03, size 0x1
    s32 field_0x04;                // offset 0x04, size 0x4
    u8 field_0x08;                 // offset 0x08, size 0x1
    u8 pad_09[0x3];                // offset 0x09, size 0x3
    s32 field_0x0C;                // offset 0x0C, size 0x4
    s32 field_0x10;                // offset 0x10, size 0x4
    f32 field_0x14;                // offset 0x14, size 0x4
    f32 field_0x18;                // offset 0x18, size 0x4
    f32 field_0x1C;                // offset 0x1C, size 0x4
    f32 field_0x20;                // offset 0x20, size 0x4
    f32 field_0x24;                // offset 0x24, size 0x4
    f32 field_0x28;                // offset 0x28, size 0x4
    u8 field_0x2C;                 // offset 0x2C, size 0x1
    u8 pad_2D[0x3];                // offset 0x2D, size 0x3
    f32 field_0x30;                // offset 0x30, size 0x4
    s32 field_0x34;                // offset 0x34, size 0x4
    s32 field_0x38;                // offset 0x38, size 0x4
    f32 field_0x3C;                // offset 0x3C, size 0x4
    f32 field_0x40;                // offset 0x40, size 0x4
    f32 field_0x44;                // offset 0x44, size 0x4
    f32 field_0x48;                // offset 0x48, size 0x4
    f32 field_0x4C;                // offset 0x4C, size 0x4
    s32 field_0x50;                // offset 0x50, size 0x4
    u8 field_0x54;                 // offset 0x54, size 0x1
    u8 pad_55[0x3];                // offset 0x55, size 0x3
    s32 field_0x58[2];             // offset 0x58, size 0x8
    f32 field_0x60;                // offset 0x60, size 0x4
    s32 field_0x64;                // offset 0x64, size 0x4
    s32 field_0x68;                // offset 0x68, size 0x4
    s32 field_0x6C;                // offset 0x6C, size 0x4
    u8 pad_70[0x14];               // offset 0x70, size 0x14
    f32 field_0x84;                // offset 0x84, size 0x4
    f32 field_0x88;                // offset 0x88, size 0x4
    s32 field_0x8C;                // offset 0x8C, size 0x4
    f32 field_0x90;                // offset 0x90, size 0x4
    f32 field_0x94;                // offset 0x94, size 0x4
    f32 field_0x98;                // offset 0x98, size 0x4
    f32 field_0x9C;                // offset 0x9C, size 0x4
    f32 field_0xA0;                // offset 0xA0, size 0x4
    s32 field_0xA4;                // offset 0xA4, size 0x4
    s32 field_0xA8;                // offset 0xA8, size 0x4
    u8 field_0xAC;                 // offset 0xAC, size 0x1
    u8 pad_AD[0x3];                // offset 0xAD, size 0x3
    s32 field_0xB0;                // offset 0xB0, size 0x4
    nw4r::math::VEC3 field_0xB4;   // offset 0xB4, size 0xC
    nw4r::math::VEC3 field_0xC0;   // offset 0xC0, size 0xC
    s32 field_0xCC;                // offset 0xCC, size 0x4
    nw4r::math::VEC3 field_0xD0;   // offset 0xD0, size 0xC
};

/**
 * @brief Object reset by fn_8031EB18 and fn_8031EB70
 */
struct Unk8031EB18 {
    // total size: 0xEC
    u8 pad_00[0xC];         // offset 0x0, size 0xC
    u8 field_0x0C;          // offset 0xC, size 0x1
    u8 pad_0D[0x3];         // offset 0xD, size 0x3
    Unk8031EB18State state; // offset 0x10, size 0xDC
};

/**
 * @brief Object operated on by this unit
 */
struct Unk8031C388 {
    // total size: 0x14C
    u8 pad_00[0x4];                // offset 0x0, size 0x4
    u32 field_0x04;                // offset 0x4, size 0x4
    Unk8031C3C0Inner* pInner;      // offset 0x8, size 0x4
    u8 field_0x0C;                 // offset 0xC, size 0x1
    u8 pad_0D[0x3];                // offset 0xD, size 0x3
    Unk8031EB18State state;        // offset 0x10, size 0xDC
    f32 field_0xEC;                // offset 0xEC, size 0x4
    f32 field_0xF0;                // offset 0xF0, size 0x4
    f32 field_0xF4;                // offset 0xF4, size 0x4
    f32 field_0xF8;                // offset 0xF8, size 0x4
    s32 field_0xFC;                // offset 0xFC, size 0x4
    f32 field_0x100;               // offset 0x100, size 0x4
    f32 field_0x104;               // offset 0x104, size 0x4
    s32 field_0x108;               // offset 0x108, size 0x4
    s32 field_0x10C;               // offset 0x10C, size 0x4
    s32 field_0x110;               // offset 0x110, size 0x4
    u8 field_0x114;                // offset 0x114, size 0x1
    u8 pad_115[0x3];               // offset 0x115, size 0x3
    f32 field_0x118;               // offset 0x118, size 0x4
    s32 field_0x11C;               // offset 0x11C, size 0x4
    s32 field_0x120;               // offset 0x120, size 0x4
    u8 pad_124[0x4];               // offset 0x124, size 0x4
    s32 field_0x128;               // offset 0x128, size 0x4
    f32 field_0x12C;               // offset 0x12C, size 0x4
    s32 field_0x130;               // offset 0x130, size 0x4
    f32 field_0x134;               // offset 0x134, size 0x4
    f32 field_0x138;               // offset 0x138, size 0x4
    s32 field_0x13C;               // offset 0x13C, size 0x4
    f32 field_0x140;               // offset 0x140, size 0x4
    f32 field_0x144;               // offset 0x144, size 0x4
    s32 field_0x148;               // offset 0x148, size 0x4
};

// Declarations of functions defined in other units
extern "C" void* fn_801C71F4(void* pObj, u32 arg);
extern "C" Unk803CA570* lbl_804BF9A8;
extern "C" void fn_801C6B64(Unk8031C3C0Inner* pInner,
                            const nw4r::math::VEC3* pPos);
extern "C" void fn_801C67B8(Unk8031C3C0Inner* pInner, s32 arg, f32 a, f32 b);

static inline Unk8031C3F8Table* GetBowTable() {
    return (Unk8031C3F8Table*)lbl_804BF9A8->mpTable;
}

static inline s32 WrapIndex(s32 index, Unk8031C3C0Inner* pInner) {
    while (index < 0) {
        index += pInner->field_0x190;
    }
    while (index >= pInner->field_0x190) {
        index -= pInner->field_0x190;
    }
    return index;
}

static inline Unk8031C3F8Entry* EntryAt(Unk8031C3C0Inner* pInner, s32 index) {
    return &pInner->pEntries[WrapIndex(index, pInner)];
}

/**
 * @brief Unused
 */
extern "C" void fn_8031ECB0() {}

/**
 * @brief Initializes the swing object and creates its state object
 *
 * @param pObj Unknown object
 * @param arg Unknown
 */
extern "C" void fn_8031EBC8(Unk8031C388* pObj, u32 arg) {
    void* pChild;

    pObj->field_0x04 = arg;

    pChild = ::operator new(0x1B8);
    if (pChild != NULL) {
        pChild = fn_801C71F4(pChild, 0x200);
    }

    pObj->pInner = (Unk8031C3C0Inner*)pChild;

    pObj->field_0xEC = 0.5f;
    pObj->field_0xF0 = 2.0f;
    pObj->field_0xF4 = 1.2f;
    pObj->field_0xF8 = 1.2f;
    pObj->field_0xFC = 8;
    pObj->field_0x100 = 7.0f;
    pObj->field_0x104 = 3.8f;
    pObj->field_0x108 = 8;
    pObj->field_0x10C = 8;
    pObj->field_0x110 = 5;
    pObj->field_0x114 = 1;
    pObj->field_0x118 = 1.0f;
    pObj->field_0x11C = 3;
    pObj->field_0x120 = 6;
    pObj->field_0x128 = 6;
    pObj->field_0x12C = -0.15f;
    pObj->field_0x130 = 0x28;
    pObj->field_0x134 = -2.6f;
    pObj->field_0x138 = -0.6f;
    pObj->field_0x13C = 8;
    pObj->field_0x140 = -2.1991131f;
    pObj->field_0x144 = -0.6f;
    pObj->field_0x148 = 0xA;
}

/**
 * @brief Resets the state of the object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8031EB70(Unk8031EB18* pObj) {
    memset(&pObj->state, 0, 0xDC);
    memset(&pObj->field_0x0C, 0, 1);
    pObj->state.field_0x0C = 0;
    pObj->state.field_0x10 = -1;
}

/**
 * @brief Resets the state of the object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8031EB18(Unk8031EB18* pObj) {
    memset(&pObj->state, 0, 0xDC);
    memset(&pObj->field_0x0C, 0, 1);
    pObj->state.field_0x0C = 0;
    pObj->state.field_0x10 = -1;
}

// TODO(fork): 83.01% registers: stack slot order and a few inner-loop copies still differ
/**
 * @brief Updates the swing state from the sampled positions
 *
 * @param pObj Swing state object
 * @param pVecs Sampled positions
 * @param count Number of samples
 * @param flag Flag copied to the state
 * @param arg Mode argument
 * @param value Clamp value
 */
extern "C" nw4r::math::VEC3* fn_8031C3F8(Unk8031C388* pObj,
                                         const Vec* pVecs,
                                         s32 count, u8 flag, u8 arg,
                                         f32 value) {
    Unk8031EB18State* pState = &pObj->state;
    nw4r::math::VEC3 vTarget;
    nw4r::math::VEC3 vOldA;
    nw4r::math::VEC3 vDelta;
    nw4r::math::VEC3 vEntry;
    nw4r::math::VEC3 vCase2A;
    nw4r::math::VEC3 vCase2B;
    nw4r::math::VEC3 vCase4;

    if (count != 0) {
        vTarget = nw4r::math::VEC3(0.0f, 0.0f, 0.0f);

        for (s32 i = 0; i < count; i++) {
            nw4r::math::VEC3 v(pVecs[i]);
            vTarget += v;
        }

        vTarget /= (f32)count;

        if (vTarget.x < -value) {
            vTarget.x = -value;
        }
        if (vTarget.x > value) {
            vTarget.x = value;
        }
        if (vTarget.y < -value) {
            vTarget.y = -value;
        }
        if (vTarget.y > value) {
            vTarget.y = value;
        }
        if (vTarget.z < -value) {
            vTarget.z = -value;
        }
        if (vTarget.z > value) {
            vTarget.z = value;
        }

        pState->field_0xD0 = vTarget;
    } else {
        vTarget = pState->field_0xD0;
    }

    pObj->pInner->field_0x1A4 = GetBowTable()->field_0x58;
    pObj->pInner->field_0x1A8 = GetBowTable()->field_0x5C;
    pObj->pInner->field_0x1AC = GetBowTable()->field_0x50;
    pObj->pInner->field_0x1B0 = GetBowTable()->field_0x54;
    pObj->pInner->field_0x1B4 = value;

    fn_801C6B64(pObj->pInner, &vTarget);

    vOldA = pState->field_0xB4;
    pState->field_0xB4 += (vTarget - vOldA) * 0.1f;
    vDelta = pState->field_0xB4 - vOldA;

    pState->field_0xC0 += (vTarget - pState->field_0xB4) * 0.5f;
    pState->field_0x68 = 0;

    vEntry = EntryAt(pObj->pInner, pObj->pInner->field_0x18C - 1)->field_0x0C;
    PSVECMag((const Vec*)&vEntry);

    if (pState->field_0x00 == 0) {
        if (PSVECMag((const Vec*)&vDelta) < GetBowTable()->field_0xD0) {
            pState->field_0xB0 = pState->field_0xB0 + 1;
        } else {
            pState->field_0xB0 = 0;
        }

        if (pState->field_0xB0 > pObj->field_0x13C) {
            pState->field_0xA4 = 0;
            f32 angle = (f32)atan2(pState->field_0xC0.z, -pState->field_0xC0.y);
            pState->field_0xA0 = angle;
            if (angle > pObj->field_0x134 && angle < pObj->field_0x138) {
                pState->field_0xAC = 1;
            } else {
                pState->field_0xAC = 0;
            }
        } else {
            pState->field_0xA4 = pState->field_0xA4 + 1;
        }
    }

    switch (pState->field_0x0C) {
    case 0: {
        if (PSVECMag((const Vec*)&vDelta) < GetBowTable()->field_0xD0) {
            pState->field_0x38 = pState->field_0x38 + 1;
        } else {
            pState->field_0x38 = 0;
        }

        bool cond = pState->field_0x38 < GetBowTable()->field_0xCC;
        if (cond) {
            pState->field_0x6C = 0;
        } else {
            pState->field_0x6C = pState->field_0x6C + 1;
        }

        f32 angle = (f32)atan2(pState->field_0xC0.z, -pState->field_0xC0.y);
        f32 prev = pState->field_0x14;
        pState->field_0x44 = prev;
        if (cond) {
            pState->field_0x14 = angle;
        } else {
            pState->field_0x14 = 0.1f * (angle - prev) + prev;
        }

        f32 value2 = pState->field_0x14;
        pState->field_0x3C = value2;
        if (cond && value2 > pObj->field_0x140 &&
            value2 < pObj->field_0x144) {
            pState->field_0xCC = pState->field_0xCC + 1;
        } else {
            pState->field_0xCC = 0;
        }

        if (pState->field_0xCC > pObj->field_0x148) {
            pState->field_0x68 = 2;
        } else {
            pState->field_0x68 = 1;
        }

        if (pState->field_0x6C < 0x78 && flag != 0) {
            pState->field_0x0C = 1;
            pState->field_0x10 = -1;
            pState->field_0x03 = 1;
        }
        break;
    }
    case 1: {
        bool ok = true;
        f32 angle = (f32)atan2(
            EntryAt(pObj->pInner, pObj->pInner->field_0x18C - 1)->field_0x00.z,
            -EntryAt(pObj->pInner, pObj->pInner->field_0x18C - 1)
                 ->field_0x00.y);
        f32 angle2 = (f32)atan2(
            EntryAt(pObj->pInner, pObj->pInner->field_0x18C - 2)->field_0x00.z,
            -EntryAt(pObj->pInner, pObj->pInner->field_0x18C - 2)
                 ->field_0x00.y);

        if (__fabs(angle - angle2) > GetBowTable()->field_0xC0) {
            ok = false;
        } else {
            for (s32 i = 0; i < GetBowTable()->field_0xBC; i++) {
                if (PSVECMag((const Vec*)&EntryAt(pObj->pInner,
                                                   pObj->pInner->field_0x18C -
                                                       1 - i)
                                  ->field_0x18) > GetBowTable()->field_0xC4) {
                    ok = false;
                    break;
                }
            }
        }

        if (angle > 0.0f || !ok) {
            pState->field_0x0C = 2;
            pState->field_0x10 = -1;
        }

        if (ok) {
            f32 next = (f32)atan2(
                EntryAt(pObj->pInner, pObj->pInner->field_0x18C - 1)
                    ->field_0x00.z,
                -EntryAt(pObj->pInner, pObj->pInner->field_0x18C - 1)
                     ->field_0x00.y);
            pState->field_0x44 = pState->field_0x14;
            pState->field_0x14 = next;
        }

        pState->field_0x3C = pState->field_0x14;
        if (flag == 0 && pState->field_0x00 == 0) {
            pState->field_0x18 = pState->field_0x14;
            pState->field_0x00 = 1;
            pState->field_0x0C = 5;
            pState->field_0x10 = -1;
            pState->field_0x48 = 0.0f;
        }
        break;
    }
    case 2: {
        if (pState->field_0x10 == 0) {
            f32 angle = pState->field_0x14;
            pState->field_0x40 = angle;
            pState->field_0x20 = 0.0f;
            pState->field_0x24 = 0.0f;
            pState->field_0x28 = 1.0f;
            pState->field_0x30 = angle;
        }

        vCase2A = EntryAt(pObj->pInner, pObj->pInner->field_0x18C - 1)
                      ->field_0x0C;
        {
            f32 mag = PSVECMag((const Vec*)&vCase2A);
            f32 prev = pState->field_0x24;
            pState->field_0x24 =
                0.2f * (__fabs(mag - 1.0f) * GetBowTable()->field_0x6C - prev) +
                prev;
        }

        if (pState->field_0x10 == 0) {
            f32 diff = pState->field_0x14 - pState->field_0x44;
            if (diff < 0.0f) {
                diff = 0.0f;
            }
            pState->field_0x24 = diff;
        }

        if (pState->field_0x14 > 1.570795f) {
            pState->field_0x28 = pState->field_0x28 - GetBowTable()->field_0x64;
        }
        if (pState->field_0x28 < 0.0f) {
            pState->field_0x28 = 0.0f;
        }

        f32 speed = pState->field_0x20 + pState->field_0x24;
        pState->field_0x20 = speed;
        if (speed > 1.0f) {
            pState->field_0x20 = 1.0f;
        }

        pState->field_0x14 = pState->field_0x28 *
                               (pState->field_0x20 * GetBowTable()->field_0x68) +
                           pState->field_0x14;

        f32 deviation;
        vCase2B = EntryAt(pObj->pInner, pObj->pInner->field_0x18C - 1)
                      ->field_0x0C;
        deviation = __fabs(PSVECMag((const Vec*)&vCase2B) - 1.0f);

        for (s32 i = 0; i < 2; i++) {
            f32 limit = (i == 1) ? 1.5f : 0.0f;
            if (pState->field_0x58[i] == 0) {
                f32 m2 = PSVECMag(
                    (const Vec*)&EntryAt(pObj->pInner,
                                         pObj->pInner->field_0x18C - 2)
                        ->field_0x00);
                if (m2 > limit) {
                    f32 m2b = PSVECMag(
                        (const Vec*)&EntryAt(pObj->pInner,
                                             pObj->pInner->field_0x18C - 2)
                            ->field_0x00);
                    f32 m1 = PSVECMag(
                        (const Vec*)&EntryAt(pObj->pInner,
                                             pObj->pInner->field_0x18C - 1)
                            ->field_0x00);
                    if (m2b >= m1) {
                        f32 m2c = PSVECMag(
                            (const Vec*)&EntryAt(pObj->pInner,
                                                 pObj->pInner->field_0x18C - 2)
                                ->field_0x00);
                        f32 m3 = PSVECMag(
                            (const Vec*)&EntryAt(pObj->pInner,
                                                 pObj->pInner->field_0x18C - 3)
                                ->field_0x00);
                        if (m2c > m3) {
                            pState->field_0x58[i] = pState->field_0x58[i] + 1;
                        }
                    }
                }
            } else if (pState->field_0x58[i] == 1) {
                f32 m2 = PSVECMag(
                    (const Vec*)&EntryAt(pObj->pInner,
                                         pObj->pInner->field_0x18C - 2)
                        ->field_0x00);
                if (m2 < 0.9f * pState->field_0x60 || i == 0) {
                    f32 m2b = PSVECMag(
                        (const Vec*)&EntryAt(pObj->pInner,
                                             pObj->pInner->field_0x18C - 2)
                            ->field_0x00);
                    f32 m1 = PSVECMag(
                        (const Vec*)&EntryAt(pObj->pInner,
                                             pObj->pInner->field_0x18C - 1)
                            ->field_0x00);
                    if (m2b <= m1) {
                        f32 m2c = PSVECMag(
                            (const Vec*)&EntryAt(pObj->pInner,
                                                 pObj->pInner->field_0x18C - 2)
                                ->field_0x00);
                        f32 m3 = PSVECMag(
                            (const Vec*)&EntryAt(pObj->pInner,
                                                 pObj->pInner->field_0x18C - 3)
                                ->field_0x00);
                        if (m2c < m3) {
                            pState->field_0x58[i] = pState->field_0x58[i] + 1;
                        }
                    }
                }
            }
        }

        if (pState->field_0x28 < 1.0f && pState->field_0x64 == 0) {
            if (pState->field_0x60 > 1.6f) {
                pState->field_0x64 = 2;
            } else {
                pState->field_0x64 = 1;
            }
        }

        {
            f32 m1 = PSVECMag(
                (const Vec*)&EntryAt(pObj->pInner,
                                     pObj->pInner->field_0x18C - 1)
                    ->field_0x00);
            if (pState->field_0x60 < m1) {
                pState->field_0x60 = PSVECMag(
                    (const Vec*)&EntryAt(pObj->pInner,
                                         pObj->pInner->field_0x18C - 1)
                        ->field_0x00);
            }
        }

        bool cond = false;
        if (pState->field_0x64 != 0) {
            if (pState->field_0x58[pState->field_0x64 - 1] >= 2) {
                cond = true;
            }
        }

        if (pState->field_0x28 < 0.3f && cond) {
            if (deviation > 0.8f) {
                if (__fabs(EntryAt(pObj->pInner,
                                 pObj->pInner->field_0x18C - 1)
                             ->field_0x00.x) < 3.5 &&
                    __fabs(EntryAt(pObj->pInner,
                                 pObj->pInner->field_0x18C - 1)
                             ->field_0x00.y) < 3.5 &&
                    __fabs(EntryAt(pObj->pInner,
                                 pObj->pInner->field_0x18C - 1)
                             ->field_0x00.z) < 3.5) {
                    pState->field_0x0C = 4;
                    pState->field_0x10 = -1;
                    pState->field_0x1C = pState->field_0x14;
                }
            }

            if (__fabs(EntryAt(pObj->pInner,
                             pObj->pInner->field_0x18C - 3)
                         ->field_0x00.x) < 3.5 &&
                __fabs(EntryAt(pObj->pInner,
                             pObj->pInner->field_0x18C - 3)
                         ->field_0x00.y) < 3.5 &&
                __fabs(EntryAt(pObj->pInner,
                             pObj->pInner->field_0x18C - 3)
                         ->field_0x00.z) < 3.5 &&
                __fabs(EntryAt(pObj->pInner,
                             pObj->pInner->field_0x18C - 2)
                         ->field_0x00.x) < 3.5 &&
                __fabs(EntryAt(pObj->pInner,
                             pObj->pInner->field_0x18C - 2)
                         ->field_0x00.y) < 3.5 &&
                __fabs(EntryAt(pObj->pInner,
                             pObj->pInner->field_0x18C - 2)
                         ->field_0x00.z) < 3.5 &&
                __fabs(EntryAt(pObj->pInner,
                             pObj->pInner->field_0x18C - 1)
                         ->field_0x00.x) < 3.5 &&
                __fabs(EntryAt(pObj->pInner,
                             pObj->pInner->field_0x18C - 1)
                         ->field_0x00.y) < 3.5 &&
                __fabs(EntryAt(pObj->pInner,
                             pObj->pInner->field_0x18C - 1)
                         ->field_0x00.z) < 3.5) {
                if (PSVECMag((const Vec*)&EntryAt(pObj->pInner,
                                                  pObj->pInner->field_0x18C -
                                                      1)
                                 ->field_0x18) > GetBowTable()->field_0xB0) {
                    pState->field_0x0C = 4;
                    pState->field_0x10 = -1;
                    pState->field_0x2C = 1;
                    pState->field_0x1C = pState->field_0x14;
                }
            }
        }

        pState->field_0x3C = pState->field_0x14;
        if (flag == 0 && pState->field_0x00 == 0) {
            pState->field_0x18 = pState->field_0x14;
            pState->field_0x00 = 1;
            pState->field_0x0C = 5;
            pState->field_0x10 = -1;
            pState->field_0x48 = PSVECMag(
                (const Vec*)&EntryAt(pObj->pInner,
                                     pObj->pInner->field_0x18C - 1)
                    ->field_0x00);
            pState->field_0x08 = 1;
        }
        break;
    }
    case 3: {
        f32 angle = (f32)atan2(
            EntryAt(pObj->pInner, pObj->pInner->field_0x18C - 1)->field_0x00.z,
            -EntryAt(pObj->pInner, pObj->pInner->field_0x18C - 1)
                 ->field_0x00.y);
        f32 angle2 = (f32)atan2(
            EntryAt(pObj->pInner, pObj->pInner->field_0x18C - 2)->field_0x00.z,
            -EntryAt(pObj->pInner, pObj->pInner->field_0x18C - 2)
                 ->field_0x00.y);
        f32 diff = __fabs(angle - angle2);
        if (PSVECMag((const Vec*)&EntryAt(pObj->pInner,
                                          pObj->pInner->field_0x18C - 1)
                         ->field_0x18) > GetBowTable()->field_0xB8 ||
            diff > GetBowTable()->field_0xB4) {
            pState->field_0x0C = 4;
            pState->field_0x10 = -1;
            pState->field_0x34 = 0;
        }
        pState->field_0x3C = pState->field_0x14;
        break;
    }
    case 4: {
        f32 penalty = 0.0f;
        s32 i;
        for (i = 0; i < 32; i++) {
            if (EntryAt(pObj->pInner, pObj->pInner->field_0x18C - 1 - i)
                    ->field_0x00.x < 3.5 &&
                EntryAt(pObj->pInner, pObj->pInner->field_0x18C - 1 - i)
                    ->field_0x00.y < 3.5 &&
                EntryAt(pObj->pInner, pObj->pInner->field_0x18C - 1 - i)
                    ->field_0x00.z < 3.5) {
                vCase4 =
                    EntryAt(pObj->pInner, pObj->pInner->field_0x18C - 1 - i)
                        ->field_0x0C;
                penalty = __fabs(PSVECMag((const Vec*)&vCase4) - 1.0f) *
                          GetBowTable()->field_0x70;
                break;
            }
        }

        pState->field_0x14 = pState->field_0x14 - penalty;
        if (pState->field_0x14 < -1.2217295f) {
            pState->field_0x14 = -1.2217295f;
        }

        if (flag == 0 && pState->field_0x00 == 0) {
            pState->field_0x00 = 1;
            pState->field_0x18 = pState->field_0x14;
            pState->field_0x50 = 1;
        }

        if (pState->field_0x34 == 0 && pState->field_0x00 != 0) {
            Unk8031C3C0Inner* pInner = pObj->pInner;
            for (s32 k = 0; k < 16; k++) {
                pInner->field_0x00[k] = pInner->pEntries[k].field_0x0C;
            }
            pInner->field_0x00[16] = pInner->pEntries[16].field_0x0C;
            pInner->field_0x180 = pInner->field_0x198;
            pInner->field_0x184 = pInner->field_0x19C;
            pInner->field_0x188 = pInner->field_0x1A0;

            fn_801C67B8(pInner, pObj->field_0xFC, pObj->field_0xF4,
                        pObj->field_0xF8);

            pState->field_0x0C = 5;
            pState->field_0x10 = -1;

            f32 maxMag = PSVECMag(
                (const Vec*)&EntryAt(pObj->pInner,
                                     pObj->pInner->field_0x18C - 1)
                    ->field_0x0C);
            pState->field_0x48 = 0.0f;
            for (s32 k = 0; k < 6; k++) {
                f32 mag = PSVECMag(
                    (const Vec*)&EntryAt(pObj->pInner,
                                         pObj->pInner->field_0x18C - 1 - k)
                        ->field_0x0C);
                if (maxMag < mag) {
                    maxMag = mag;
                }
                pState->field_0x48 =
                    pState->field_0x48 +
                    PSVECMag((const Vec*)&EntryAt(
                                 pObj->pInner,
                                 pObj->pInner->field_0x18C - 1 - k)
                                 ->field_0x0C);
            }
            pState->field_0x48 = maxMag;

            f32 neg = 0.0f;
            f32 pos = 0.0f;
            for (s32 k = 0; k < pObj->field_0x128; k++) {
                Unk8031C3F8Entry* e1 =
                    EntryAt(pObj->pInner, pObj->pInner->field_0x18C - 1 - k);
                Unk8031C3F8Entry* e2 =
                    EntryAt(pObj->pInner, pObj->pInner->field_0x18C - 2 - k);
                f32 cross =
                    e1->field_0x0C.y * e2->field_0x0C.z -
                    e1->field_0x0C.z * e2->field_0x0C.y;
                if (cross < 0.0f) {
                    neg = neg - cross;
                } else {
                    pos = pos + cross;
                }
            }

            if ((pos - neg) / pState->field_0x48 / (f32)pObj->field_0x128 <
                pObj->field_0x12C) {
                pState->field_0x48 = 0.0f;
            }
            if (pState->field_0xA4 < pObj->field_0x130 &&
                pState->field_0xAC != 0) {
                pState->field_0x48 = 0.0f;
            }

            pState->field_0xA8 = pState->field_0xA4;
            for (s32 k = 0; k < 16; k++) {
                pInner->pEntries[k].field_0x0C = pInner->field_0x00[k];
            }
            pInner->pEntries[16].field_0x0C = pInner->field_0x00[16];
            pInner->field_0x198 = pInner->field_0x180;
            pInner->field_0x19C = pInner->field_0x184;
            pInner->field_0x1A0 = pInner->field_0x188;
        }

        pState->field_0x3C = pState->field_0x14;
        break;
    }
    }

    pState->field_0x10 = pState->field_0x10 + 1;
    if (pState->field_0x0C >= 4) {
        pState->field_0x8C = pState->field_0x8C + 1;
        if (pState->field_0x50 > 2) {
            bool active =
                !(pObj->pInner->field_0x198 < 0 &&
                  pObj->pInner->field_0x19C < 0 &&
                  pObj->pInner->field_0x1A0 < 0);
            if (!active) {
                f32 maxMag = 0.0f;
                pState->field_0x94 = 0.0f;
                pState->field_0x90 = 0.0f;
                pState->field_0x98 = 0.0f;
                pState->field_0x9C = 0.0f;

                for (s32 i = 0; i < pState->field_0x50; i++) {
                    f32 mag = PSVECMag(
                        (const Vec*)&EntryAt(pObj->pInner,
                                             pObj->pInner->field_0x18C - 1 - i)
                            ->field_0x0C);
                    if (maxMag < mag) {
                        maxMag = mag;
                    }
                }

                for (s32 i = 0; i < pState->field_0x50; i++) {
                    nw4r::math::VEC3 v1 =
                        EntryAt(pObj->pInner,
                                pObj->pInner->field_0x18C - 1 - i)
                            ->field_0x0C;
                    nw4r::math::VEC3 v2 =
                        EntryAt(pObj->pInner,
                                pObj->pInner->field_0x18C - 2 - i)
                            ->field_0x0C;
                    f32 cross = v1.x * v2.z - v1.z * v2.x;
                    if (cross < 0.0f) {
                        pState->field_0x90 = pState->field_0x90 - cross;
                    } else {
                        pState->field_0x94 = pState->field_0x94 + cross;
                    }
                    if (v1.x < 0.0f) {
                        f32 v = -v1.x;
                        if (v > pState->field_0x98) {
                            pState->field_0x98 = v;
                        }
                    }
                    if (v1.x > 0.0f && v1.x > pState->field_0x9C) {
                        pState->field_0x9C = v1.x;
                    }
                }

                pState->field_0x90 = pState->field_0x90 / maxMag;
                pState->field_0x94 = pState->field_0x94 / maxMag;
            }
        }
    }

    {
        f32 angle = (f32)atan2(
            EntryAt(pObj->pInner, pObj->pInner->field_0x18C - 1)
                ->field_0x00.x,
            -EntryAt(pObj->pInner, pObj->pInner->field_0x18C - 1)
                 ->field_0x00.y);
        if (pState->field_0x50 != 0) {
            if (pState->field_0x50 >= pObj->field_0x10C &&
                pState->field_0x01 == 0) {
                bool active =
                    !(pObj->pInner->field_0x198 < 0 &&
                      pObj->pInner->field_0x19C < 0 &&
                      pObj->pInner->field_0x1A0 < 0);
                if (!active) {
                    pState->field_0x4C = 0.0f;
                    pState->field_0x84 = 0.0f;
                    pState->field_0x88 = 0.0f;
                    s32 n = pObj->field_0x10C + pObj->field_0x108;
                    f32 a[32];
                    f32 b[32];
                    if (n > 0) {
                        for (s32 i = 0; i < n; i++) {
                            a[i] = __fabs(
                                EntryAt(pObj->pInner,
                                        pObj->pInner->field_0x18C - 1 - i)
                                    ->field_0x0C.x);
                            b[i] = __fabs(
                                EntryAt(pObj->pInner,
                                        pObj->pInner->field_0x18C - 1 - i)
                                    ->field_0x0C.x -
                                EntryAt(pObj->pInner,
                                        pObj->pInner->field_0x18C - 2 - i)
                                    ->field_0x0C.x);
                        }
                    }
                    for (s32 i = 0; i < n - 1; i++) {
                        for (s32 j = i + 1; j < n; j++) {
                            if (a[i] < a[j]) {
                                f32 t = a[i];
                                a[i] = a[j];
                                a[j] = t;
                            }
                            if (b[i] < b[j]) {
                                f32 t = b[i];
                                b[i] = b[j];
                                b[j] = t;
                            }
                        }
                    }
                    for (s32 i = 0; i < pObj->field_0x110; i++) {
                        pState->field_0x84 = pState->field_0x84 + a[i];
                        pState->field_0x4C =
                            pState->field_0x4C +
                            (pObj->field_0xEC * a[i] +
                             pObj->field_0xF0 * b[i]);
                        pState->field_0x88 = pState->field_0x88 + b[i];
                    }
                    pState->field_0x01 = 1;
                    pState->field_0x4C =
                        (pState->field_0x4C / (f32)pObj->field_0x110) /
                        pState->field_0x48;
                }
            }
            pState->field_0x50 = pState->field_0x50 + 1;
        }

        if (pState->field_0x01 != 0 && pState->field_0x02 == 0) {
            if (pState->field_0x50 < GetBowTable()->field_0x74) {
                bool ok = true;
                for (s32 i = 0; i < GetBowTable()->field_0x98; i++) {
                    if (PSVECMag(
                            (const Vec*)&EntryAt(pObj->pInner,
                                                 pObj->pInner->field_0x18C -
                                                     1 - i)
                                ->field_0x18) > GetBowTable()->field_0x9C) {
                        ok = false;
                        break;
                    }
                }
                if (ok) {
                    f32 angleDeg =
                        180.0f *
                        (f32)atan2(
                            EntryAt(pObj->pInner,
                                    pObj->pInner->field_0x18C - 1)
                                ->field_0x00.x,
                            -EntryAt(pObj->pInner,
                                     pObj->pInner->field_0x18C - 1)
                                 ->field_0x00.y) /
                        3.14159f;
                    f32 len = (f32)sqrt(
                        EntryAt(pObj->pInner,
                                pObj->pInner->field_0x18C - 1)
                                ->field_0x00.x *
                            EntryAt(pObj->pInner,
                                    pObj->pInner->field_0x18C - 1)
                                ->field_0x00.x +
                        EntryAt(pObj->pInner,
                                pObj->pInner->field_0x18C - 1)
                                ->field_0x00.y *
                            EntryAt(pObj->pInner,
                                    pObj->pInner->field_0x18C - 1)
                                ->field_0x00.y);
                    pState->field_0x04 = 3;
                    if (len > GetBowTable()->field_0xA8) {
                        if (arg == 0) {
                            angleDeg = -angleDeg;
                        }
                        if (pObj->field_0x114 != 0) {
                            if (angleDeg >= GetBowTable()->field_0xA4 &&
                                angleDeg < GetBowTable()->field_0xA0) {
                                pState->field_0x04 = 2;
                            }
                        }
                        if (arg == 0) {
                            if (pState->field_0x04 == 0) {
                                pState->field_0x04 = 1;
                            } else if (pState->field_0x04 == 1) {
                                pState->field_0x04 = 0;
                            }
                        }
                    }
                    pState->field_0x02 = 1;
                }
            }
        }

        if (pState->field_0x50 == GetBowTable()->field_0x74 &&
            pState->field_0x02 == 0) {
            pState->field_0x04 = 3;
            pState->field_0x02 = 1;
        }
    }

    pState->field_0x54 = flag;

    for (s32 i = 0; i < GetBowTable()->field_0x98; i++) {
        if (PSVECMag((const Vec*)&EntryAt(pObj->pInner,
                                          pObj->pInner->field_0x18C - 1 - i)
                         ->field_0x18) > GetBowTable()->field_0x9C) {
            break;
        }
    }

    if (pObj->field_0x04 != 0) {
        s32 count2 = pObj->pInner->field_0x18C - 1;
        for (s32 k = 0; k < 0x20; k++) {
            EntryAt(pObj->pInner, count2 - k);
            EntryAt(pObj->pInner, count2 - k);
            EntryAt(pObj->pInner, count2 - k);
            k++;
            EntryAt(pObj->pInner, count2 - k);
            EntryAt(pObj->pInner, count2 - k);
            EntryAt(pObj->pInner, count2 - k);
        }
    }

    return (nw4r::math::VEC3*)((u8*)pObj + 0xC);
}

/**
 * @brief Tests whether any of the three counters is still running
 *
 * @param pObj Unknown object
 */
extern "C" BOOL fn_8031C3C0(Unk8031C388* pObj) {
    Unk8031C3C0Inner* pInner = pObj->pInner;

    if (pInner->field_0x198 < 0 && pInner->field_0x19C < 0 &&
        pInner->field_0x1A0 < 0) {
        return FALSE;
    }

    return TRUE;
}

/**
 * @brief Unknown, reports the index tracked by the state machine
 *
 * @param pObj Unknown object
 * @param[out] pOut Value written when the index is valid
 * @param[out] pIndex Index written when it is valid
 *
 * @return Whether the index was valid
 */
extern "C" BOOL fn_8031C388(Unk8031C388* pObj, f32* pOut, u32* pIndex) {
    if (pObj->state.field_0x50 != 0 && pObj->state.field_0x50 < pObj->field_0x11C) {
        *pOut = 1.0f;
        *pIndex = pObj->field_0x120;
        return TRUE;
    }

    return FALSE;
}
