#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>
#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <nw4r/math.h>
#include <string.h>

/**
 * @brief Block of the object that fn_8031C078 clears
 */
struct Unk80319C98State {
    // total size: 0xDC
    u8 pad_00[0x14];      // offset 0x0, size 0x14
    f32 field_0x14;       // offset 0x14, size 0x4
    f32 field_0x18;       // offset 0x18, size 0x4
    u8 pad_1C[0x8];       // offset 0x1C, size 0x8
    s32 field_0x24;       // offset 0x24, size 0x4
    f32 field_0x28;       // offset 0x28, size 0x4
    u8 field_0x2C;        // offset 0x2C, size 0x1
    u8 pad_2D[0x3];       // offset 0x2D, size 0x3
    s32 field_0x30;       // offset 0x30, size 0x4
    s32 field_0x34;       // offset 0x34, size 0x4
    f32 field_0x38;       // offset 0x38, size 0x4
    s32 field_0x3C;       // offset 0x3C, size 0x4
    u8 pad_40[0x24];      // offset 0x40, size 0x24
    f32 field_0x64;       // offset 0x64, size 0x4
    f32 field_0x68;       // offset 0x68, size 0x4
    f32 field_0x6C;       // offset 0x6C, size 0x4
    u8 pad_70[0x18];      // offset 0x70, size 0x18
    f32 field_0x88;       // offset 0x88, size 0x4
    f32 field_0x8C;       // offset 0x8C, size 0x4
    s32 field_0x90;       // offset 0x90, size 0x4
    s32 field_0x94;       // offset 0x94, size 0x4
    f32 field_0x98;       // offset 0x98, size 0x4
    u8 pad_9C[0x1C];      // offset 0x9C, size 0x1C
    s32 field_0xB8;       // offset 0xB8, size 0x4
    u8 pad_BC[0x4];       // offset 0xBC, size 0x4
    f32 field_0xC0;       // offset 0xC0, size 0x4
    u8 pad_C4[0x10];      // offset 0xC4, size 0x10
    f32 field_0xD4;       // offset 0xD4, size 0x4
    bool field_0xD8;      // offset 0xD8, size 0x1
    u8 pad_D9[0x3];       // offset 0xD9, size 0x3
};

/**
 * @brief Camera track at 0x330 of the object
 *
 * The full object is Unk80348158, defined by RPBow_80348158.cpp; this unit
 * only reads the transform block it writes and the track lookup.
 */
struct Unk803330Track {
    // total size: 0x30
    u8 pad_00[0x4];             // offset 0x0, size 0x4
    nw4r::math::VEC3 position;  // offset 0x4, size 0xC
    nw4r::math::VEC3 target;    // offset 0x10, size 0xC
    nw4r::math::VEC3 up;        // offset 0x1C, size 0xC
    f32 angle;                 // offset 0x28, size 0x4
    s32 mode;                  // offset 0x2C, size 0x4
};

/**
 * @brief Object operated on by this unit
 *
 * The first 0x174 bytes are RPGrpCamera's: the object is a camera that the
 * bowling scene drives, and fn_8031B3F4 ends by calling its CalcMatrix.
 */
struct Unk80319C98 : public RPGrpCamera {
    // total size: 0x348
    RPGrpScreen* pScreen; // offset 0x178, size 0x4
    Unk80319C98State state;     // offset 0x17C, size 0xDC
    f32 field_0x258;            // offset 0x258, size 0x4
    f32 field_0x25C;            // offset 0x25C, size 0x4
    f32 field_0x260;            // offset 0x260, size 0x4
    f32 field_0x264;            // offset 0x264, size 0x4
    f32 field_0x268;            // offset 0x268, size 0x4
    f32 field_0x26C;            // offset 0x26C, size 0x4
    f32 field_0x270;            // offset 0x270, size 0x4
    f32 field_0x274;            // offset 0x274, size 0x4
    f32 field_0x278;            // offset 0x278, size 0x4
    f32 field_0x27C;            // offset 0x27C, size 0x4
    f32 field_0x280;            // offset 0x280, size 0x4
    f32 field_0x284;            // offset 0x284, size 0x4
    f32 field_0x288;            // offset 0x288, size 0x4
    f32 field_0x28C;            // offset 0x28C, size 0x4
    f32 field_0x290;            // offset 0x290, size 0x4
    f32 field_0x294;            // offset 0x294, size 0x4
    f32 field_0x298;            // offset 0x298, size 0x4
    f32 field_0x29C;            // offset 0x29C, size 0x4
    f32 field_0x2A0;            // offset 0x2A0, size 0x4
    f32 field_0x2A4;            // offset 0x2A4, size 0x4
    f32 field_0x2A8;            // offset 0x2A8, size 0x4
    f32 field_0x2AC;            // offset 0x2AC, size 0x4
    f32 field_0x2B0;            // offset 0x2B0, size 0x4
    f32 field_0x2B4;            // offset 0x2B4, size 0x4
    f32 field_0x2B8;            // offset 0x2B8, size 0x4
    f32 field_0x2BC;            // offset 0x2BC, size 0x4
    f32 field_0x2C0;            // offset 0x2C0, size 0x4
    f32 field_0x2C4;            // offset 0x2C4, size 0x4
    f32 field_0x2C8;            // offset 0x2C8, size 0x4
    f32 field_0x2CC;            // offset 0x2CC, size 0x4
    f32 field_0x2D0;            // offset 0x2D0, size 0x4
    f32 field_0x2D4;            // offset 0x2D4, size 0x4
    f32 field_0x2D8;            // offset 0x2D8, size 0x4
    f32 field_0x2DC;            // offset 0x2DC, size 0x4
    f32 field_0x2E0;            // offset 0x2E0, size 0x4
    f32 field_0x2E4;            // offset 0x2E4, size 0x4
    f32 field_0x2E8;            // offset 0x2E8, size 0x4
    f32 field_0x2EC;            // offset 0x2EC, size 0x4
    f32 field_0x2F0;            // offset 0x2F0, size 0x4
    f32 field_0x2F4;            // offset 0x2F4, size 0x4
    f32 field_0x2F8;            // offset 0x2F8, size 0x4
    f32 field_0x2FC;            // offset 0x2FC, size 0x4
    f32 field_0x300;            // offset 0x300, size 0x4
    f32 field_0x304;            // offset 0x304, size 0x4
    f32 field_0x308;            // offset 0x308, size 0x4
    f32 field_0x30C;            // offset 0x30C, size 0x4
    f32 field_0x310;            // offset 0x310, size 0x4
    s32 field_0x314;            // offset 0x314, size 0x4
    f32 field_0x318;            // offset 0x318, size 0x4
    f32 field_0x31C;            // offset 0x31C, size 0x4
    f32 field_0x320;            // offset 0x320, size 0x4
    f32 field_0x324;            // offset 0x324, size 0x4
    s32 field_0x328;            // offset 0x328, size 0x4
    s32 field_0x32C;            // offset 0x32C, size 0x4
    Unk803330Track* pTrack;     // offset 0x330, size 0x4
    u8 field_0x334;             // offset 0x334, size 0x1
    u8 pad_335[0x3];            // offset 0x335, size 0x3
    s32 field_0x338;            // offset 0x338, size 0x4
    s32 field_0x33C;            // offset 0x33C, size 0x4
    u8 field_0x340;             // offset 0x340, size 0x1
    u8 pad_341[0x3];            // offset 0x341, size 0x3
    s32 field_0x344;            // offset 0x344, size 0x4
};

// Declarations of functions defined in other units
extern "C" void fn_80348810(void* pUnk);
extern "C" void fn_803484C0(void* pObj);
extern "C" BOOL fn_80348694(void* pObj);
extern "C" void fn_803487C8(void* pObj, u32 id);
extern "C" void system_halt(char* pFile, int line, char* pMsg, ...);

// Declarations of data defined in other units
extern "C" char lbl_803980A8[];
extern "C" char lbl_8039808C[];
extern "C" s32 lbl_804C5BDC;
extern "C" s32 lbl_804C5B80;

/**
 * @brief View of the table of camera curves
 */
struct Unk804BF9A8Table {
    f32 values[0x525];                // offset 0x0, size 0x1494
    f32 fovyCurve[0x322];             // offset 0x1494, size 0xC88
    nw4r::math::VEC3 shakeOffsets[1]; // offset 0x211C, target offsets of the shake
};

/**
 * @brief Table holder pointed to by lbl_804BF9A8
 */
struct Unk804BF9A8 {
    u8 pad_00[0x4];  // offset 0x0, size 0x4
    f32* pTable;     // offset 0x4, size 0x4
};

extern "C" Unk804BF9A8* lbl_804BF9A8;

/**
 * @brief Sets the initial vectors and the field of view of the object
 *
 * @param pObj Object operated on
 * @param mode Which pair of vectors is used
 */
extern "C" void fn_80319C98(Unk80319C98* pObj, s32 mode) {
    nw4r::math::VEC3 position;
    nw4r::math::VEC3 target;

    if (mode == 0) {
        target = nw4r::math::VEC3(-2.2778399f, 4.42f, -183.574f);
        position = nw4r::math::VEC3(-6.03312f, 7.19999f, -179.143f);
    }

    if (mode == 1) {
        target = nw4r::math::VEC3(0.0f, 4.42f, -191.9f);
        position = nw4r::math::VEC3(0.0f, 8.08f, -197.2f);
    }

    if (mode == 2) {
        target = nw4r::math::VEC3(0.0f, 1.47f, -178.1f);
        position = nw4r::math::VEC3(0.0f, 1.69f, -174.7f);
    }

    pObj->mPosition =
        position + nw4r::math::VEC3(pObj->state.field_0x28, 0.0f, 0.0f);
    pObj->mTarget =
        target + nw4r::math::VEC3(pObj->state.field_0x28, 0.0f, 0.0f);
    pObj->mUp = nw4r::math::VEC3(0.0f, 1.0f, 0.0f);

    pObj->pScreen->SetFovy(45.0f);
}

/**
 * @brief Updates the vectors and the field of view of the object
 *
 * @param pObj Object operated on
 */
extern "C" void fn_80319E94(Unk80319C98* pObj) {
    if (pObj->field_0x32C == 0) {
        pObj->state.field_0xD4 = 10.0f;
        pObj->state.field_0xC0 = pObj->state.field_0x14 + pObj->state.field_0xD4;
    }

    nw4r::math::VEC3 v0(0.0f, pObj->field_0x2F8, pObj->field_0x304);
    nw4r::math::VEC3 v1(0.0f, pObj->field_0x2EC, pObj->state.field_0x14);

    f32 ratio = 182.6f;
    f32 t = -pObj->state.field_0x14 / ratio;

    if (t < 0.0f) {
        t = 0.0f;
    }

    if (t > 1.0f) {
        t = 1.0f;
    }

    f32 scaled = t * (f32)(lbl_804C5BDC - 3);
    s32 idx = (s32)scaled;
    f32 frac = scaled - (f32)idx;

    s32 next = idx + 1;
    f32 value = frac * (((Unk804BF9A8Table*)lbl_804BF9A8->pTable)->fovyCurve[next] -
                        ((Unk804BF9A8Table*)lbl_804BF9A8->pTable)->fovyCurve[idx]) +
                ((Unk804BF9A8Table*)lbl_804BF9A8->pTable)->fovyCurve[idx];

    pObj->mPosition =
        v0 + nw4r::math::VEC3(pObj->state.field_0x28, 0.0f, 0.0f);

    pObj->mTarget =
        v1 + nw4r::math::VEC3(pObj->state.field_0x28, 0.0f, 0.0f);

    pObj->mUp = nw4r::math::VEC3(0.0f, 1.0f, 0.0f);

    f32 angle =
        value * (pObj->field_0x300 - pObj->field_0x2D4) + pObj->field_0x2D4;
    pObj->pScreen->SetFovy(angle);
}

// TODO(fork): 6.9% big: the head is transcribed (the two frame counters, the
// table entry, its clamps and case 0); the sine/cosine ramp, the
// MTX34RotXYZFIdx and VEC3TransformNormal blocks, the four lerps and the two
// SetFovy arms are still to write.
/**
 * @brief Blends the camera between the four vectors of field_0x258 by table rate
 *
 * @param pObj Camera operated on
 * @param mode Which of the four mode blocks runs
 */
extern "C" void fn_8031A0E0(Unk80319C98* pObj, s32 mode) {
    if (pObj->field_0x32C == 0) {
        pObj->state.field_0x90 = 0x32;
        pObj->state.field_0x94 = 0x32;
        pObj->state.field_0x2C = 0;
        pObj->state.field_0x98 = 1.0f;
        pObj->state.field_0xB8 = 0;
    }

    if (pObj->state.field_0x2C != 0) {
        pObj->state.field_0x94 = 0;
        pObj->state.field_0x90++;
    }

    if (pObj->state.field_0x2C == 0) {
        pObj->state.field_0x90 = 0;
        pObj->state.field_0x94++;
    }

    f32* pTable = lbl_804BF9A8->pTable;
    f32 rate;

    if (pObj->state.field_0x2C != 0) {
        s32 index = pObj->state.field_0x90;
        if (pTable[index * 4 + 0x438] < -0.5f || index >= 0x3C) {
            index--;
            pObj->state.field_0x90 = index;
        }
        rate = pTable[index * 4 + 0x438];
        pObj->state.field_0x98 = pTable[index * 4 + 0x436];
    } else {
        s32 index = pObj->state.field_0x94;
        if (pTable[index * 4 + 0x437] < -0.5f || index >= 0x3C) {
            index--;
            pObj->state.field_0x94 = index;
        }
        rate = pTable[index * 4 + 0x437];
        pObj->state.field_0x98 = pTable[index * 4 + 0x435];
    }

    if (pObj->state.field_0x98 > 1.0f) {
        pObj->state.field_0x98 = 1.0f;
    }

    if (pObj->state.field_0x98 < 0.0f) {
        pObj->state.field_0x98 = 0.0f;
    }

    if (rate > 0.99f) {
        rate = 1.0f;
    }

    if (rate < 0.01f) {
        rate = 0.0f;
    }

    // TODO(fork): the four lerps that rate feeds (field_0x258/0x25C/0x260/0x264
    // against field_0x26C/0x270/0x274/0x288) and the mode bodies that use them.

    switch (mode) {
    case 0:
        pObj->state.field_0x30 = 0;
        pObj->state.field_0x34 = 0;
        pObj->state.field_0x18 = 0.0f;
        pObj->state.field_0x38 = 0.0f;
        pObj->state.field_0x3C = 0;
        pObj->state.field_0x64 = 0.0f;
        pObj->state.field_0x68 = 0.0f;
        pObj->state.field_0x6C = 0.0f;
        pObj->state.field_0x88 = 0.0f;
        pObj->state.field_0x8C = 0.0f;
        pObj->state.field_0x24 = -1;
        break;
    default:
        break;
    }
}

/**
 * @brief Unknown, blend factor used while the state is 3 or 4
 *
 * @param pObj Unknown object
 */
extern "C" f32 fn_8031B388(Unk80319C98* pObj) {
    if ((u32)(pObj->field_0x328 - 3) <= 1) {
        return pObj->state.field_0x98 *
               ((1.0f - pObj->field_0x294) * pObj->state.field_0x38 +
                pObj->field_0x294);
    }

    return 1.0f;
}

/**
 * @brief Advances the camera's track and copies its transform into the camera
 *
 * @param pObj Camera operated on
 */
// fabricated
static inline void FollowTrack(Unk80319C98* pObj) {
    fn_803484C0(pObj->pTrack);

    Unk803330Track* pTrack = pObj->pTrack;
    pObj->SetCameraType((RPGrpCamera::ECameraType)pTrack->mode);

    pObj->mPosition =
        pTrack->position + nw4r::math::VEC3(pObj->state.field_0x28, 0.0f, 0.0f);
    pObj->mTarget =
        pTrack->target + nw4r::math::VEC3(pObj->state.field_0x28, 0.0f, 0.0f);
    pObj->mUp = pTrack->up;

    f32 angle = pTrack->angle;
    pObj->pScreen->SetFovy(angle);

    pObj->field_0x334 = fn_80348694(pObj->pTrack);
    pObj->state.field_0xD8 = !(pTrack->target.z > pTrack->position.z);
}

/**
 * @brief Advances the bowling camera state machine and computes its matrix
 *
 * Each case sets the camera track the camera follows, then copies the
 * track's transform into the camera. The follow update is inlined in every
 * case that uses it.
 *
 * @param pObj Camera operated on
 */
extern "C" void fn_8031B3F4(Unk80319C98* pObj) {
    if (pObj->field_0x328 < 0) {
        return;
    }

    if (pObj->field_0x32C < 0) {
        pObj->field_0x32C = 0;
    }

    switch (pObj->field_0x328) {
    case 0: {
        if (pObj->field_0x32C == 0) {
            Unk803330Track* pTrack = pObj->pTrack;
            s32 mode;
            if (pObj->field_0x344 == 0) {
                mode = 1;
            } else {
                mode = 3;
                if (pObj->field_0x344 == 1) {
                    mode = 2;
                }
            }
            fn_803487C8(pTrack, mode);
        }

        FollowTrack(pObj);
        break;
    }

    case 1: {
        if (pObj->field_0x32C == 0) {
            fn_803487C8(pObj->pTrack, 4);
        }

        FollowTrack(pObj);
        break;
    }

    case 2: {
        nw4r::math::VEC3 up;
        nw4r::math::VEC3 target;
        nw4r::math::VEC3 position;

        position.x = 6.42504f;
        position.y = 4.29835f;
        position.z = -2.00618f;
        pObj->mPosition = position;

        target.x = 5.24153f;
        target.y = 4.25234f;
        target.z = 1.9646f;
        pObj->mTarget = target;

        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        pObj->mUp = up;

        pObj->pScreen->SetFovy(39.0f);
        break;
    }

    case 3:
        fn_8031A0E0(pObj, 0);
        break;

    case 4:
        fn_8031A0E0(pObj, 1);
        break;

    case 5:
        fn_8031A0E0(pObj, 2);
        break;

    case 6:
        fn_8031A0E0(pObj, 3);
        break;

    case 7: {
        if (pObj->field_0x32C == 0) {
            if (pObj->field_0x340 == 0) {
                fn_803487C8(pObj->pTrack, (pObj->field_0x33C != 0) + 5);
            } else {
                fn_803487C8(pObj->pTrack, (pObj->field_0x33C != 0) + 7);
            }
        }

        FollowTrack(pObj);
        break;
    }

    case 8: {
        if (pObj->field_0x32C == 0) {
            fn_803487C8(pObj->pTrack, pObj->field_0x338 + 0xC);
        }

        FollowTrack(pObj);
        break;
    }

    case 9: {
        if (pObj->field_0x32C == 0) {
            fn_803487C8(pObj->pTrack, 9);
        }

        FollowTrack(pObj);
        break;
    }

    case 10:
    case 11:
    case 12:
        fn_80319C98((Unk80319C98*)pObj, pObj->field_0x328 - 10);
        break;

    case 13:
    case 14:
    case 15: {
        s32 mode = pObj->field_0x328 - 13;
        if (pObj->field_0x32C == 0) {
            if (mode == 0) {
                fn_803487C8(pObj->pTrack, pObj->field_0x338 + 0x2A);
            } else if (mode == 1) {
                fn_803487C8(pObj->pTrack, pObj->field_0x338 + 0x16);
            } else {
                fn_803487C8(pObj->pTrack, pObj->field_0x338 + 0x20);
            }
            pObj->state.field_0xB8 = 0;
        }

        FollowTrack(pObj);

        nw4r::math::VEC3 vec(0.0f, 0.0f, 0.0f);
        if (pObj->state.field_0xB8 != 0) {
            f32 value =
                pObj->field_0x30C *
                (f32)(pObj->state.field_0xB8 - pObj->field_0x314);
            s32 index = (s32)value;
            f32 frac = value - (f32)index;

            if (index >= 0 && index < lbl_804C5B80 - 1) {
                s32 next = index + 1;
                vec.x =
                    ((Unk804BF9A8Table*)lbl_804BF9A8->pTable)->shakeOffsets[index].x +
                    (((Unk804BF9A8Table*)lbl_804BF9A8->pTable)->shakeOffsets[next].x -
                     ((Unk804BF9A8Table*)lbl_804BF9A8->pTable)->shakeOffsets[index].x) * frac;
                vec.y =
                    ((Unk804BF9A8Table*)lbl_804BF9A8->pTable)->shakeOffsets[index].y +
                    (((Unk804BF9A8Table*)lbl_804BF9A8->pTable)->shakeOffsets[next].y -
                     ((Unk804BF9A8Table*)lbl_804BF9A8->pTable)->shakeOffsets[index].y) * frac;
                vec.z =
                    ((Unk804BF9A8Table*)lbl_804BF9A8->pTable)->shakeOffsets[index].z +
                    (((Unk804BF9A8Table*)lbl_804BF9A8->pTable)->shakeOffsets[next].z -
                     ((Unk804BF9A8Table*)lbl_804BF9A8->pTable)->shakeOffsets[index].z) * frac;

                f32 scale = pObj->field_0x310;
                vec *= scale;
            }

            pObj->state.field_0xB8++;
        }

        nw4r::math::VEC3 offset = vec * pObj->field_0x318;
        pObj->mTarget = pObj->mTarget + offset;
        break;
    }

    case 16:
        fn_80319E94(pObj);
        break;

    case 17:
        fn_80319C98(pObj, 2);
        break;

    default:
        break;
    }

    pObj->field_0x32C++;
    pObj->CalcMatrix();
}

extern "C" f32 fn_8031B3C0(Unk80319C98* pObj) {
    if ((u32)(pObj->field_0x328 - 3) <= 1) {
        return pObj->state.field_0x98 *
               (-pObj->field_0x290 * pObj->state.field_0x38 +
                pObj->field_0x290);
    }

    return 1.0f;
}

/**
 * @brief Resets the state of the object
 *
 * @param pObj Unknown object
 */
extern "C" void fn_8031C078(Unk80319C98* pObj) {
    pObj->pScreen->SetNearZ(1.0f);
    fn_80348810(pObj->pTrack);
    memset(&pObj->state, 0, 0xDC);
    pObj->field_0x328 = -1;
    pObj->field_0x334 = 0;
}

extern "C" void fn_8031C0D4(Unk80319C98* pObj, RPGrpScreen* pScreen,
                            void* pUnk) {
    pObj->pScreen = pScreen;
    pObj->pTrack = (Unk803330Track*)pUnk;
    pObj->field_0x300 = 4.0f;
    pObj->field_0x308 = 0.96;
    pObj->field_0x320 = -0.6;
    pObj->field_0x324 = 0.4;
    pObj->field_0x258 = -1.0f;
    pObj->field_0x25C = 160.0f;
    pObj->field_0x260 = 0.01f;
    pObj->field_0x264 = 10.0f;
    pObj->field_0x268 = -150.0f;
    pObj->field_0x26C = -15.0f;
    pObj->field_0x270 = 0.035f;
    pObj->field_0x274 = 191.0f;
    pObj->field_0x278 = 2.0f;
    pObj->field_0x27C = 0.0f;
    pObj->field_0x280 = 20.0f;
    pObj->field_0x284 = 20.0f;
    pObj->field_0x288 = 35.0f;
    pObj->field_0x28C = 6.0f;
    pObj->field_0x290 = 0.3f;
    pObj->field_0x294 = 0.25f;
    pObj->field_0x298 = 0.02f;
    pObj->field_0x29C = 5.0f;
    pObj->field_0x2A0 = 5.0f;
    pObj->field_0x2A4 = 3.0f;
    pObj->field_0x2A8 = 0.98f;
    pObj->field_0x2AC = 6.0f;
    pObj->field_0x2B0 = 6.0f;
    pObj->field_0x2B4 = 6.0f;
    pObj->field_0x2B8 = 6.0f;
    pObj->field_0x2BC = 6.0f;
    pObj->field_0x2C0 = 6.0f;
    pObj->field_0x2C4 = 7.0f;
    pObj->field_0x2C8 = 8.0f;
    pObj->field_0x2CC = 9.0f;
    pObj->field_0x2D0 = 10.0f;
    pObj->field_0x2D4 = 20.0f;
    pObj->field_0x2E0 = 0.5f;
    pObj->field_0x2D8 = -170.0f;
    pObj->field_0x2E4 = 1.5f;
    pObj->field_0x2DC = -150.0f;
    pObj->field_0x2E8 = 0.95f;
    pObj->field_0x2EC = 2.0f;
    pObj->field_0x2F0 = 0.02f;
    pObj->field_0x2F4 = 0.04f;
    pObj->field_0x2F8 = 15.0f;
    pObj->field_0x2FC = 10.0f;
    pObj->field_0x304 = 40.0f;
    pObj->field_0x31C = 0.03f;
    pObj->field_0x30C = 0.8;
    pObj->field_0x310 = 3.0f;
    pObj->field_0x314 = 20;
    pObj->field_0x318 = 0.03f;
}
