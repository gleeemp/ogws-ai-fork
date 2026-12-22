#include <types.h>

#include <Pack/RPSports/RPBsbScene/RPBsbAreaHit.h>
#include <Pack/RPSports/RPBsbScene/RPBsbField.h>

#include <revolution/MTX.h>

#include <nw4r/math/math_types.h>

// Extern Data
extern "C" f32 lbl_804BDED8;
extern "C" f32 lbl_804BDEDC;
extern "C" f32 lbl_804BDEE0;
extern "C" f32 lbl_804BF78C;

// Extern Functions
extern "C" void fn_80254AD0(Vec* pOut, RPBsbFieldData* pData);
extern "C" void fn_80253060(Vec* pOut, RPBsbFieldData* pData);
extern "C" void fn_801BF308(Vec* pOut, const Vec* pA, const Vec* pB);
extern "C" void fn_80254AEC(RPBsbFieldData* pData, Vec* pIn);
extern "C" void fn_801BF3E8(Vec* pOut, const Vec* pA, const Vec* pB);
extern "C" void fn_801BF1CC(Vec* pOut, const Vec* pA, const Vec* pB);
extern "C" void fn_801BF32C(Vec* pOut, const Vec* pIn, f32 scale);
extern "C" void fn_802548BC(RPBsbFieldData* pObj, f32 scale, Vec* pVec);
extern "C" void fn_8025326C(RPBsbField* pObj);
extern "C" void fn_802532F4(RPBsbField* pObj, s32 arg);
extern "C" void fn_80253DBC(RPBsbField* pObj, s32 arg);

/**
 * @brief Object whose state is rebuilt from the value below
 */
struct Unk80256E68 {
    u8 pad_00[0xC]; // at 0x0
    s32 mUnk0C;     // at 0xC
    u8 pad_10[0x4]; // at 0x10
    u8 mUnk14;      // at 0x14
    u8 mUnk15;      // at 0x15
};

// Extern Functions
extern "C" s32 fn_8026E62C(void* pObj);

/**
 * @brief Tests the avatar's position and angle against the hit bound
 *
 * @param pBound Hit bound the avatar is tested against
 * @param pData2 Animation state the test reports to
 * @param pField Field whose position and direction are read
 * @return Whether the test hit and the avatar was not already flagged
 */
// TODO(fork): 96.74% scheduling: the flag load is scheduled after the vtable load
// (retail reads it between the two angle loads); every other instruction matches.
extern "C" s32 fn_80256B7C(RPBsbAreaHitBound* pBound, RPBsbFieldData2* pData2,
                           RPBsbField* pField) {
    RPBsbFieldData* pData = pField->mpData;
    Vec pos;
    Vec dir;

    fn_80254AD0(&pos, pData);
    fn_80253060(&dir, pData);

    f32 angle = pField->mUnk14 + lbl_804BF78C;
    pData2->mUnk10 = 2;
    u8 flag = pData->mUnkA9;
    s32 result = 0;

    if (pBound->unk0C(pData2, (nw4r::math::VEC3*)&pos, angle) != 0) {
        if (flag == 0) {
            result = 1;
        }

        Vec target;
        target.x = pData2->mUnk00;
        target.y = pData2->mUnk04;
        target.z = pData2->mUnk08;

        f32 dot = nw4r::math::VEC3Dot((const nw4r::math::VEC3*)&target,
                                     (const nw4r::math::VEC3*)&dir);
        if (pData2->mUnk14 != 0 && dot < 0.0f) {
            Vec projCopy;
            Vec crossCopy;
            Vec prevProj;
            Vec diff;
            Vec proj;
            Vec cross;
            Vec negProj;
            Vec offset;
            Vec newDir;

            pData->mUnkAB = result;

            fn_801BF308(&diff, &pos, &target);
            fn_80254AEC(pData, &diff);

            PSVECNormalize(&target, &target);
            fn_801BF3E8(&proj, &dir, &target);

            projCopy = proj;
            f32 mag = PSVECMag(&projCopy);

            fn_801BF1CC(&cross, &dir, &projCopy);

            crossCopy = cross;
            f32 scale = 0.998f;
            bool degenerate = crossCopy.x * crossCopy.x +
                                  crossCopy.y * crossCopy.y +
                                  crossCopy.z * crossCopy.z <=
                              0.00000011920929f;
            if (!degenerate) {
                scale = lbl_804BDEE0 / (1.0f + PSVECMag(&crossCopy));
            }
            if (scale > 1.0f) {
                scale = 1.0f;
            } else if (scale < 0.0f) {
                scale = 0.0f;
            }

            fn_801BF32C(&negProj, &projCopy, -1.0f);
            fn_801BF32C(&offset, &negProj, lbl_804BDEDC);

            prevProj = offset;

            crossCopy.x *= scale;
            crossCopy.y *= scale;
            crossCopy.z *= scale;

            fn_801BF308(&newDir, &prevProj, &crossCopy);
            dir = newDir;

            pData->mUnk6C = dir.x;
            pData->mUnk70 = dir.y;
            pData->mUnk74 = dir.z;

            fn_802548BC(pData, 1.0f, &target);

            if (mag > lbl_804BDED8 && flag == 0) {
                fn_8025326C(pField);
                fn_802532F4(pField, pData2->mUnk0C);
            }
        }

        if (pData2->mUnk0C == 9) {
            fn_80253DBC(pField, 0);
        }
    }

    return result;
}

/**
 * @brief Rebuilds the state of the object below
 *
 * @param pObj Object asked for its state
 * @param pState Object to rebuild
 */
// TODO(fork): 95.34% registers: the condition builds one instruction fewer than retail (mwcc
// falls through into mUnk14 = 0 where retail jumps to it) and keeps the 1 of mUnk15 in r0,
// where retail reuses the return register r3 for it.
extern "C" s32 fn_80256E68(void* pObj, Unk80256E68* pState) {
    if (fn_8026E62C(pObj) != 0) {
        pState->mUnk15 = 1;

        if (pState->mUnk0C < 13 && pState->mUnk0C >= 9) {
            pState->mUnk14 = 0;
        } else {
            pState->mUnk14 = 1;
        }

        return 1;
    }

    return 0;
}
