#include <Pack/RPSports/RPBowScene/RPBowSceneObjects.h>
#include <Pack/RPSports/RPBowScene/bowling.h>
#include <Pack/RPKernel.h>
#include <Pack/RPGraphics/RPGrpCamera.h>
#include <Pack/RPGraphics/RPGrpScreen.h>
#include <nw4r/math.h>
#include <string.h>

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
extern "C" void fn_80319C98(Unk803CA2C0* pObj, s32 mode) {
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
extern "C" void fn_80319E94(Unk803CA2C0* pObj) {
    if (pObj->field_0x32C == 0) {
        pObj->state.field_0xD4 = 10.0f;
        pObj->state.field_0xC0 = pObj->state.field_0x0C.z + pObj->state.field_0xD4;
    }

    nw4r::math::VEC3 v0(0.0f, pObj->field_0x2F8, pObj->field_0x304);
    nw4r::math::VEC3 v1(0.0f, pObj->field_0x2EC, pObj->state.field_0x0C.z);

    f32 ratio = 182.6f;
    f32 t = -pObj->state.field_0x0C.z / ratio;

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

// TODO(fork): 10.3% big: the two frame counters, the table entry with its
// clamps and the three switch arms are transcribed; the sine/cosine ramp, the
// MTX34RotXYZFIdx and VEC3TransformNormal blocks, the four lerps of
// field_0x258..0x288, the mode 2 block behind field_0x348 with its three
// PSVECNormalize passes and the SetFovy arms are still to write.
/**
 * @brief Blends the camera between the four vectors of field_0x258 by table rate
 *
 * @param pObj Camera operated on
 * @param mode Which of the four mode blocks runs
 */
extern "C" void fn_8031A0E0(Unk803CA2C0* pObj, s32 mode) {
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

    case 1: {
        f32 roll = pTable[pObj->state.field_0x30 + 0xB1];
        f32 lean = pTable[pObj->state.field_0x34 + 0x1DD];

        if (roll < 0.0f) {
            roll = 0.0f;
        }

        if (lean < 0.0f) {
            lean = 0.0f;
        }

        if (roll > 1.0f) {
            roll = 1.0f;
        }

        if (lean > 1.0f) {
            lean = 1.0f;
        }

        if (pObj->state.field_0x30 < 0x12B) {
            pObj->state.field_0x30++;
        }

        if (pObj->state.field_0x34 < 0x12B) {
            if (pObj->state.field_0x18 != 0.0f) {
                pObj->state.field_0x34++;
            }
        }
        break;
    }

    case 2:
        if (pObj->state.field_0x3C < 0x3B) {
            pObj->state.field_0x3C++;
        }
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
extern "C" f32 fn_8031B388(Unk803CA2C0* pObj) {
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
static inline void FollowTrack(Unk803CA2C0* pObj) {
    fn_803484C0(pObj->pTrack);

    Unk803CA1C8* pTrack = pObj->pTrack;
    pObj->SetCameraType((RPGrpCamera::ECameraType)pTrack->mMode);

    pObj->mPosition =
        pTrack->mPosition + nw4r::math::VEC3(pObj->state.field_0x28, 0.0f, 0.0f);
    pObj->mTarget =
        pTrack->mTarget + nw4r::math::VEC3(pObj->state.field_0x28, 0.0f, 0.0f);
    pObj->mUp = pTrack->mUp;

    f32 angle = pTrack->mAngle;
    pObj->pScreen->SetFovy(angle);

    pObj->field_0x334 = fn_80348694(pObj->pTrack);
    pObj->state.field_0xD8 = !(pTrack->mTarget.z > pTrack->mPosition.z);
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
extern "C" void fn_8031B3F4(Unk803CA2C0* pObj) {
    if (pObj->field_0x328 < 0) {
        return;
    }

    if (pObj->field_0x32C < 0) {
        pObj->field_0x32C = 0;
    }

    switch (pObj->field_0x328) {
    case 0: {
        if (pObj->field_0x32C == 0) {
            Unk803CA1C8* pTrack = pObj->pTrack;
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
        fn_80319C98((Unk803CA2C0*)pObj, pObj->field_0x328 - 10);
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

extern "C" f32 fn_8031B3C0(Unk803CA2C0* pObj) {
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
extern "C" void fn_8031C078(Unk803CA2C0* pObj) {
    pObj->pScreen->SetNearZ(1.0f);
    fn_80348810(pObj->pTrack);
    memset(&pObj->state, 0, 0xDC);
    pObj->field_0x328 = -1;
    pObj->field_0x334 = 0;
}

// TODO(fork): 98.31% registers: every offset holds the same value as retail's, but retail narrows
// 0.96/-0.6/0.4/0.8 through a frame temp while ours narrows 0.04/15/40/0.8, which shifts the whole
// float register map and the four store positions.
extern "C" void fn_8031C0D4(Unk803CA2C0* pObj, RPGrpScreen* pScreen,
                            void* pUnk) {
    pObj->pScreen = pScreen;
    pObj->pTrack = (Unk803CA1C8*)pUnk;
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
